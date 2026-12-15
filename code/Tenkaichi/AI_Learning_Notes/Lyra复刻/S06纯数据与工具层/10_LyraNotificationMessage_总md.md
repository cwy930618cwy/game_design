# 10 — `Messages\LyraNotificationMessage.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Messages\LyraNotificationMessage.h`（**40 行**）+ `.cpp`（**9 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Messages\LyraNotificationMessage.h` + `.cpp`
> **⚠️ S06 第 10 个文件**，第一次出现 **`UE_DECLARE_GAMEPLAY_TAG_EXTERN` + `UE_DEFINE_GAMEPLAY_TAG`** 这对原生标签宏。
> **✅ 本轮可独立编译**：只依赖 `NativeGameplayTags.h`（引擎 GameplayTags 模块自带的）。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：这是**公告板的纸条**——「这条消息投到哪个频道、给哪个玩家看、写什么字、附什么图标」。

```text
如果没有它：
├─ 击杀播报 → 各写一套 UI 调用，每个播报点都要找到 HUD
├─ 拾取提示 → 又写一套
├─ 成就提示 → 再写一套
└─ 而且这些播报往往只该给「本地玩家」看，客户端/服务端判断散落各处

有了它：
├─ 任何系统只要填一张 FLyraNotificationMessage
├─ 通过 TAG_Lyra_AddNotification_Message 这条消息标签广播出去
└─ UI 层统一订阅，按 TargetChannel 分流到不同面板
```

**五个字段怎么读**：

| 字段 | 类型 | 说明 |
|---|---|---|
| `TargetChannel` | `FGameplayTag` | 投到哪个频道，如 `UI.Channel.EliminationFeed` / `UI.Channel.Pickup` |
| `TargetPlayer` | `TObjectPtr<APlayerState>` | 给哪个玩家看；**留空 = 所有本地玩家都看** |
| `PayloadMessage` | `FText` | 要显示的文字（`FText` 支持本地化） |
| `PayloadTag` | `FGameplayTag` | 附带的标签，如样式 `UI.Style.Warning` |
| `PayloadObject` | `TObjectPtr<UObject>` | 附带的资源，如一个图标资产 / 定义资产 |

---

## 二、六个设计要点

### ① `NativeGameplayTags.h`（第 7 行）—— 本文件最重要的新东西

```cpp
#include "NativeGameplayTags.h"
```

```text
┌─ 是什么：GameplayTags 模块提供的「原生标签」头文件
├─ 原生标签 vs 编辑器标签：
│   ├─ 编辑器标签 → 在 DefaultGameplayTags.ini 或标签表里手填
│   └─ 原生标签   → 用 C++ 宏声明，编译期就存在，可被 IDE 跳转
├─ 提供两个核心宏：
│   ├─ UE_DECLARE_GAMEPLAY_TAG_EXTERN(名称) → 放在 .h，声明
│   └─ UE_DEFINE_GAMEPLAY_TAG(名称, "字符串") → 放在 .cpp，定义
└─ 为什么 Lyra 用原生标签写消息名：
    消息名属于「代码契约」，改动频率低、需要编译期校验，
    放在 C++ 里比放 ini 更安全
```

### ② `LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(...)`（第 18 行）

```cpp
LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Lyra_AddNotification_Message);
```

```text
├─ LYRAGAME_API 在宏前面 —— 导出的变量符号
│   对比 05 号：class LYRAGAME_API ULyraPawnData（导出类）
│   对比 09 号：LYRAGAME_API FString ToString()（导出函数）
│   本行：导出「全局标签变量」
├─ 宏展开后大致是：
│   extern LYRAGAME_API FNativeGameplayTag TAG_Lyra_AddNotification_Message;
│   → 一个全局的 FNativeGameplayTag 对象
├─ 为什么必须导出：.cpp 里定义了它，别的模块要引用同一个对象
└─ 命名约定：TAG_ 前缀 + 层级路径用下划线（Lyra.AddNotification.Message → TAG_Lyra_AddNotification_Message）
```

### ③ `class APlayerState;` 放在**中间**（第 22 行）

```text
本文件的前置声明顺序很特别：
├─ 第 13 行 class UObject;                      ← 在标签宏之前
├─ 第 18 行 标签宏
└─ 第 22 行 class APlayerState;                 ← 在标签宏之后！

为什么这样排：
├─ UObject 在第 58 行用到（TObjectPtr<UObject>）
├─ APlayerState 在第 43 行用到（TObjectPtr<APlayerState>）
├─ 但第 18 行标签宏与两者都无关
└─ → 源项目就是「想到哪写到哪」的顺序，照抄不改
```

### ④ `struct LYRAGAME_API FLyraNotificationMessage`（第 30 行）

```cpp
struct LYRAGAME_API FLyraNotificationMessage
```

```text
★ 与 09 号 FLyraVerbMessage 的关键区别：

├─ 09 号：struct FLyraVerbMessage              （结构体不导出）
│         LYRAGAME_API FString ToString() const;（只导出函数）
└─ 10 号：struct LYRAGAME_API FLyraNotificationMessage  （整个结构体导出）

为什么本文件要导出整个结构体：
├─ 09 号有 ToString() 在别的 .cpp 里实现 → 只需导出那个函数
└─ 10 号没有任何成员函数 → 若要跨模块按值传递，必须导出结构体本身
   （MSVC 下不导出的话，跨 DLL 传值可能报 C4251 警告或链接问题）
```

### ⑤ `Category=Notification`（第 37/42/47/52/57 行）

```text
├─ 五个字段全部 Category=Notification（无空格无引号，与 09 号 Category=Gameplay 同款）
└─ 与 09 号的区别只是分组名不同：Gameplay → Notification
```

### ⑥ `.cpp` 只有 9 行，且**定义**了标签（第 14 行）

```cpp
UE_DEFINE_GAMEPLAY_TAG(TAG_Lyra_AddNotification_Message, "Lyra.AddNotification.Message");
```

```text
┌─ 这行是本轮的「定义」部分，与 .h 第 18 行的「声明」配对
├─ 字符串 "Lyra.AddNotification.Message" 是标签的真实路径
│   ★ 一个字都不能改，改了运行时标签查询就找不到
├─ 只在这一处定义（整个工程只有一份）
└─ 为什么放 .cpp：避免多个编译单元重复定义同一个全局对象
```

---

## 三、内部结构全景

```text
LyraNotificationMessage.h（40 行代码 / 59 行含注释）
├─ 版权注释（1）
├─ #pragma once（4）
├─ #include "NativeGameplayTags.h"（7）
├─ #include "LyraNotificationMessage.generated.h"（10）★ 必须最后
├─ class UObject;（13）
├─ 标签声明 LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN（18）
├─ class APlayerState;（22）
├─ 中英块注释（24~27）
├─ USTRUCT(BlueprintType)（28）
├─ struct LYRAGAME_API FLyraNotificationMessage（30）★ 结构体带 API 宏
│  ├─ GENERATED_BODY()（33）
│  ├─ TargetChannel   第 37~38 行
│  ├─ TargetPlayer    第 42~43 行
│  ├─ PayloadMessage  第 47~48 行
│  ├─ PayloadTag      第 52~53 行
│  └─ PayloadObject   第 57~58 行
└─ };（59）

LyraNotificationMessage.cpp（9 行代码 / 14 行含注释）
├─ 版权注释（1）
├─ #include 自己（4）
├─ 空行（5~8）★ 源项目有两个连续空行，照抄
├─ #include UE_INLINE_GENERATED_CPP_BY_NAME（10）
├─ 空行（11）
├─ 标签定义 UE_DEFINE_GAMEPLAY_TAG（14）
└─ 结尾
```

---

## 四、依赖分析

| 依赖 | 作用 | 源码位置 |
|---|---|---|
| `NativeGameplayTags.h` | `UE_DECLARE_GAMEPLAY_TAG_EXTERN` / `UE_DEFINE_GAMEPLAY_TAG` | `GameplayTags\Public\NativeGameplayTags.h` |
| `FGameplayTag` | `TargetChannel` / `PayloadTag` 的类型 | 由 `NativeGameplayTags.h` 间接带进 |
| `FText` | `PayloadMessage` 的类型 | 由 `NativeGameplayTags.h` → `CoreMinimal.h` 间接带进 |
| `UObject` | 第 13 行前置声明，`PayloadObject` 用 | —— |
| `APlayerState` | 第 22 行前置声明，`TargetPlayer` 用 | `GameFramework\PlayerState.h`（只在别处 include） |
| `TObjectPtr` | 两个成员的类型 | 由 CoreMinimal 间接带进 |

> ✅ **本轮不需要任何 Lyra 自定义文件**。
> ⚠️ **本文件是 `Messages\` 组里少数「自己声明标签」的文件** —— 后面 11~13 号用的是这里声明的 `TAG_Lyra_AddNotification_Message`。

---

## 五、怎么教（推进节奏）

1. 本轮教 `.h` + `.cpp`：总 md + 复制文件 md + 2 个 json。
2. ⚠️ **第 18 行的 `LYRAGAME_API` 在宏前面**，导出的是「全局标签变量」而不是类或函数 —— 本文件三种 `LYRAGAME_API` 用法占了两样（结构体 + 变量）。
3. ⚠️ **`.cpp` 第 6~8 行是两个连续空行**，源项目原文如此，别压成一个。
4. ⚠️ **标签字符串 `"Lyra.AddNotification.Message"` 一个字都不能改**，且全工程只定义这一次。
5. 敲完说「下一步」→ 剔注释逐字比对 → 通过才发 11 `Messages\LyraVerbMessageHelpers.h/.cpp`。

---

## 六、本文件在项目里的位置

```text
现在：一张没人填的公告板纸条 + 一个没人用的标签
往后：
├─ 11 号 VerbMessageHelpers：这里声明的 TAG_Lyra_AddNotification_Message
│   只是「消息名」，11 号负责把它包成发送函数
├─ 17 号表现层：填 FLyraNotificationMessage，广播到 UI.Channel.EliminationFeed
└─ 18 号 UI：订阅该频道，把 PayloadMessage 显示成击杀播报

★ 与 09 号 FLyraVerbMessage 的分工：
├─ 09 号 verb message  → 给「游戏逻辑」听（伤害、治疗、得分），要网络复制
└─ 10 号 notification  → 给「UI」听（飘字、播报），通常只在本地广播，不复制
```

---

**下一步**：第 11 个文件 `Source\LyraGame\Messages\LyraVerbMessageHelpers.h` + `.cpp`（35 + 97 行，第一个依赖 S01 插件的文件，含 09 号的 `ToString()` 实现）。