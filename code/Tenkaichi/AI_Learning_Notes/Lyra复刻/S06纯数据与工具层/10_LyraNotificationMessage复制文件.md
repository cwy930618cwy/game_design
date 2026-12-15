# 10 — `LyraNotificationMessage.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Messages\LyraNotificationMessage.h`（**40 行**）+ `.cpp`（**9 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Messages\LyraNotificationMessage.h` + `.cpp`
> **用法**：照着下面代码逐行敲。**注释在每行上方，敲的时候整行 `//` 都不要抄**（英文块注释要保留，中文说明写在它上方）。
> ⚠️ **`.h` 第 18 行 `LYRAGAME_API` 在宏前面** —— 导出的是「全局标签变量」。
> ⚠️ **`.h` 第 30 行 `LYRAGAME_API` 在结构体名前面** —— 与 09 号只导出函数不同。
> ⚠️ **`.cpp` 第 6~8 行是两个连续空行**，源项目原文如此。

---

## 一、`LyraNotificationMessage.h`（40 行代码 / 59 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致结构体重复定义
#pragma once

// 引入原生 GameplayTag 宏；UE_DECLARE_GAMEPLAY_TAG_EXTERN 在这里
#include "NativeGameplayTags.h"

// UHT 生成的反射代码；★ 必须是最后一个 include
#include "LyraNotificationMessage.generated.h"

// 前置声明 UObject；第 58 行 TObjectPtr<UObject> 用到
class UObject;

// 声明一个原生标签；★ 本文件只声明，定义在 .cpp 第 11 行
// ★ LYRAGAME_API 在宏前面，导出的是「全局标签变量」而非类或函数
// ★ 宏名 = TAG_ + 路径用下划线（Lyra.AddNotification.Message）
LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Lyra_AddNotification_Message);

// 前置声明玩家状态；第 43 行 TObjectPtr<APlayerState> 用到
// ★ 注意它排在标签宏之后（源项目原文顺序如此）
class APlayerState;

// 一条投递给临时日志的消息（如击杀播报、拾取流）
// ★ 源项目原文注释（保留）
// 一条投递给临时日志的消息（如击杀播报流、拾取流）
// 声明为蓝图可见的结构体；同样没有 Const，消息可写
USTRUCT(BlueprintType)
// ★ 整个结构体都导出（对比 09 号只导出 ToString 函数）—— 本结构体没有成员函数
struct LYRAGAME_API FLyraNotificationMessage
{
	// UHT 生成的样板代码
	GENERATED_BODY()

	// 目标频道；如 UI.Channel.EliminationFeed / UI.Channel.Pickup
	// 原注释含义：目标频道
	UPROPERTY(BlueprintReadWrite, Category=Notification)
	FGameplayTag TargetChannel;

	// 目标玩家；留空表示所有本地玩家都能看到
	// 原注释含义：目标玩家（不设置时对所有本地玩家显示）
	UPROPERTY(BlueprintReadWrite, Category=Notification)
	TObjectPtr<APlayerState> TargetPlayer = nullptr;

	// 要显示的文字；用 FText 而不是 FString，为了支持本地化
	// 原注释含义：要显示的消息
	UPROPERTY(BlueprintReadWrite, Category=Notification)
	FText PayloadMessage;

	// 附带的标签；如样式 UI.Style.Warning
	// 原注释含义：目标频道专用的附加载荷（如样式或定义资产）
	UPROPERTY(BlueprintReadWrite, Category=Notification)
	FGameplayTag PayloadTag;

	// 附带的资源对象；如一个图标资产或定义资产
	// 原注释含义与上一字段完全相同（源项目就重复写了两遍）：目标频道专用的附加载荷（如样式或定义资产）
	UPROPERTY(BlueprintReadWrite, Category=Notification)
	TObjectPtr<UObject> PayloadObject = nullptr;
};
```

---

## 二、`LyraNotificationMessage.cpp`（9 行代码 / 14 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraNotificationMessage.h"

// ★ 源项目这里有两个连续空行，照抄，不要压成一个


// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraNotificationMessage)

// 定义头文件第 18 行声明的原生标签；★ 字符串是标签的真实路径，一个字都不能改
// ★ 全工程只在这里定义一次
UE_DEFINE_GAMEPLAY_TAG(TAG_Lyra_AddNotification_Message, "Lyra.AddNotification.Message");
```

---

## 本段新元素

### ① `NativeGameplayTags.h` + 两个宏（`.h` 第 6 行 / 第 14 行、`.cpp` 第 11 行）

```text
┌─ 头文件：NativeGameplayTags.h（GameplayTags 模块自带）
├─ 两个核心宏配对使用：
│   ├─ UE_DECLARE_GAMEPLAY_TAG_EXTERN(名称)   → 放 .h，只声明
│   └─ UE_DEFINE_GAMEPLAY_TAG(名称, "路径")   → 放 .cpp，只定义一次
├─ 展开成什么（大致）：
│   ├─ 声明：extern LYRAGAME_API FNativeGameplayTag TAG_Lyra_AddNotification_Message;
│   ├─ 定义：FNativeGameplayTag TAG_Lyra_AddNotification_Message(TEXT("Lyra.AddNotification.Message"));
│   └─ 它是一个「带 FGameplayTag 成员的全局对象」，可隐式转成 FGameplayTag
├─ 为什么用原生标签而不是 ini 里的标签：
│   ├─ 编译期存在，IDE 能跳转、能重命名
│   ├─ 拼错直接编译报错，而不是运行时静默返回空标签
│   └─ 属于「代码契约」，适合放 C++
└─ 命名约定：TAG_ + 原路径的 . 换成 _（Lyra.AddNotification.Message → TAG_Lyra_AddNotification_Message）
```

### ② `LYRAGAME_API` 的三种位置（本文件占两种）

```text
全工程到目前为止的三处用法：

├─ 05 号 LyraPawnData.h 第 37 行：
│     class LYRAGAME_API ULyraPawnData : public UPrimaryDataAsset
│     → 导出「类」（类有 vtable，跨 DLL 必须导出）
│
├─ 09 号 LyraVerbMessage.h 第 60 行：
│     LYRAGAME_API FString ToString() const;
│     → 导出「成员函数」（实现在别的 .cpp 里）
│
├─ 10 号本文件第 14 行：
│     LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(...);
│     → 导出「全局变量」
│
└─ 10 号本文件第 23 行：
      struct LYRAGAME_API FLyraNotificationMessage
      → 导出「结构体」

规则：宏紧贴被导出的那个实体，位置随实体走。
```

### ③ `FText` 而不是 `FString`（`.h` 第 39 行）

```text
┌─ FText 是什么：引擎的「本地化文本」类型
├─ 与 FString 的区别：
│   ├─ FString → 纯字符串，不参与本地化
│   ├─ FText   → 带本地化键与命名空间，切换语言时自动替换
├─ 为什么要用 FText 存要显示的文字：
│   └─ 击杀播报要给不同语言的玩家看，必须能本地化
├─ 怎么用：
│   ├─ 从字符串造：FText::FromString(TEXT("Killed!"))  ← 不走本地化
│   ├─ 从表里取：NSLOCTEXT("Lyra", "KillFeed", "Killed!")  ← 走本地化
│   └─ 格式化：FText::Format(LOCTEXT("Kill", "{0} eliminated {1}"), A, B)
└─ ★ 源项目把 FText 当消息载荷，就是要求 UI 侧必须能本地化显示
```

### ④ `TObjectPtr<APlayerState>` + 留空语义（`.h` 第 35 行）

```text
┌─ 为什么用 APlayerState 而不是 APlayerController / APawn：
│   ├─ PlayerState 跨 Pawn 存活（死亡复活不会换 PlayerState）
│   ├─ 播报「某个玩家拿了一血」时，玩家可能已经换了 Pawn
│   └─ PlayerState 是最稳定的「玩家身份」载体
├─ 留空 = 所有本地玩家都看：
│   ├─ 分屏双人游戏里，广播一条「服务器即将重启」给两边
│   └─ 若填了某个 PlayerState，就只投给那一端
└─ 源项目注释明确写了：(if none is set then it will display for all local players)
```

### ⑤ 为什么整个结构体要 `LYRAGAME_API`（`.h` 第 23 行）

```text
09 号 vs 10 号的对比：

├─ 09 号 FLyraVerbMessage
│   ├─ 有 ToString() 成员函数，实现在别的 .cpp
│   ├─ 结构体本身不导出 → 按值传递时依赖 UHT 生成的代码
│   └─ 只需导出 ToString()
│
└─ 10 号 FLyraNotificationMessage
    ├─ 一个成员函数都没有（纯数据）
    ├─ 要跨模块按值传递时，MSVC 可能报 C4251「导出类含私有成员」之类的警告
    └─ 干脆导出整个结构体，最稳

★ 这是「纯数据结构体也要考虑 DLL 边界」的实际案例。
```

### ⑥ 两个 `Payload` 字段的注释完全重复（`.h` 第 42 / 46 行）

```text
源项目第 33 行与第 37 行的英文注释逐字相同：
    // Extra payload specific to the target channel (e.g., a style or definition asset)

├─ 一个是 PayloadTag，一个是 PayloadObject
├─ 作者用同一句话解释了两种载荷
└─ ★ 铁律：源项目重复项不许去重，注释也照抄两遍
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| `.h` 行数 | 代码 40 行 / 含注释 59 行 |
| `.cpp` 行数 | 代码 9 行 / 含注释 14 行 |
| `.h` 第 18 行 | `LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Lyra_AddNotification_Message);` |
| `.h` 第 30 行 | `struct LYRAGAME_API FLyraNotificationMessage` —— **整个结构体导出** |
| `.h` 第 13 / 22 行 | 两个前置声明，`UObject` 在标签宏**之前**、`APlayerState` 在**之后** |
| `.h` 字段数 | **5 个**（TargetChannel / TargetPlayer / PayloadMessage / PayloadTag / PayloadObject） |
| `.h` 第 37/42/47/52/57 行 | 五处 `UPROPERTY(BlueprintReadWrite, Category=Notification)` **逐字相同** |
| `.h` 第 48 行 | `FText PayloadMessage;` —— **FText 不是 FString** |
| `.cpp` 第 6~8 行 | **两个连续空行**（源项目原文） |
| `.cpp` 第 14 行 | `UE_DEFINE_GAMEPLAY_TAG(TAG_Lyra_AddNotification_Message, "Lyra.AddNotification.Message");` |
| 标签字符串 | `"Lyra.AddNotification.Message"` **一个字都不能改** |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\Messages\LyraNotificationMessage.h:1-40`（全 40 行实查）
- `E:\ue5\LyraStarterGame\Source\LyraGame\Messages\LyraNotificationMessage.cpp:1-9`（全 9 行实查）
- `NativeGameplayTags.h`：`GameplayTags\Public\NativeGameplayTags.h`
- `UE_DECLARE_GAMEPLAY_TAG_EXTERN` / `UE_DEFINE_GAMEPLAY_TAG`：同上