# 14 — `AbilitySystem\Abilities\LyraAbilitySimpleFailureMessage.h` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\Abilities\LyraAbilitySimpleFailureMessage.h`（**27 行**，**无 `.cpp`**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\AbilitySystem\Abilities\LyraAbilitySimpleFailureMessage.h`
> **⚠️ S06 第 14 个文件**，组④ GAS 前置接口的第 1 轮，**第一个放在 `AbilitySystem\Abilities\` 子目录下的文件**。
> **⚠️ 本轮要新建两级目录**：`Source\LyraGame\AbilitySystem\Abilities\`。
> ✅ **本轮可独立编译**：只依赖 `CoreMinimal.h` / `GameplayTagContainer.h` / `NativeGameplayTags.h`。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：这是**技能失败原因的「回执单」**——技能没能放出来时，用它告诉玩家「为什么不行」。

```text
玩家按了技能键，但放不出来。为什么？

├─ 冷却没好
├─ 蓝不够
├─ 被沉默
├─ 目标超出距离
└─ 正在被击飞（状态不允许）

引擎的 GAS 只会静默失败（CanActivateAbility 返回 false），
玩家看到的就是「按了没反应」。

Lyra 的做法：
按 → GAS 判失败 → 填一张 FLyraAbilitySimpleFailureMessage
   → 通过消息系统广播 → UI 弹出「冷却中，还需 3 秒」
```

**三个字段怎么读**：

| 字段 | 类型 | 说明 |
|---|---|---|
| `PlayerController` | `TObjectPtr<APlayerController>` | 失败的是哪个玩家（定向投递，只给他弹提示） |
| `FailureTags` | `FGameplayTagContainer` | 失败原因标签（可多个），如 `Ability.Fail.Cooldown` + `Ability.Fail.Silenced` |
| `UserFacingReason` | `FText` | 直接给玩家看的文字（`FText` 为了本地化） |

> 🔑 与 10 号 `FLyraNotificationMessage` 的分工：
> - 10 号是**通用公告板**（频道 + 玩家 + 文字 + 载荷）
> - 14 号是**专用回执**（玩家 + 失败原因标签 + 文字），更窄、更聚焦，UI 可以按 `FailureTags` 做差异化表现（冷却显示转圈、蓝不够显示闪电图标）

---

## 二、五个设计要点

### ① `#include "NativeGameplayTags.h"` + 标签声明（第 7 / 11 行）

```cpp
#include "NativeGameplayTags.h"
...
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_ABILITY_SIMPLE_FAILURE_MESSAGE);
```

```text
├─ 与 10 号 LyraNotificationMessage.h 完全同款手法（声明在 .h、定义在 .cpp）
├─ ★ 但本文件**没有 .cpp**！
│   → 那这个标签定义在哪？
│   → 实查：定义在 `LyraGameplayAbility.cpp` 第 33 行
│     `UE_DEFINE_GAMEPLAY_TAG(TAG_ABILITY_SIMPLE_FAILURE_MESSAGE, "Ability.UserFacingSimpleActivateFail.Message");`
│   → 也就是说「谁广播谁定义」，跟本结构体放一起只是因为它是这条消息的契约
├─ 命名规范：TAG_ + 全大写 + 下划线（TAG_ABILITY_SIMPLE_FAILURE_MESSAGE）
│   对比 10 号：TAG_Lyra_AddNotification_Message（驼峰式）
│   ★ 两个文件命名风格不一致，源项目原文如此，照抄
└─ 本行**没有** LYRAGAME_API 前缀（对比 10 号第 18 行有）
```

### ② 本文件**没有** `LYRAGAME_API`（对比 10 号）

```text
├─ 10 号：LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(...)   ← 有导出宏
├─ 14 号：UE_DECLARE_GAMEPLAY_TAG_EXTERN(...)                ← 没有导出宏
├─ 同样 USTRUCT：
│   ├─ 10 号：struct LYRAGAME_API FLyraNotificationMessage
│   └─ 14 号：struct FLyraAbilitySimpleFailureMessage        ← 没有导出宏
└─ 为什么：本结构体只在 LyraGame 模块内用（GAS 子系统与 UI 都在本模块），不需要跨模块链接
```

### ③ `TObjectPtr<APlayerController>` 却**没有**前置声明（第 20 行）

```cpp
UPROPERTY(BlueprintReadWrite)
TObjectPtr<APlayerController> PlayerController = nullptr;
```

```text
★ 这是本文件最反直觉的地方：

├─ 前面所有用到指针类型的文件都会写 class Xxx; 前置声明
├─ 本文件**一个前置声明都没有**（没有 class APlayerController;）
├─ 那 APlayerController 从哪来？
│   └─ 实查：靠 GameplayTagContainer.h 或 CoreMinimal.h 的间接链带进来
│       （引擎头的包含关系不稳定，属于「能编过但脆弱」的写法）
├─ ★ 铁律：源项目原文如此，照抄不补前置声明
└─ 对比 09/10 号：那两个都规规矩矩写了 class UObject; / class APlayerState;
```

### ④ `UPROPERTY(BlueprintReadWrite)` 没有 Category（第 19 / 22 / 25 行）

```cpp
UPROPERTY(BlueprintReadWrite)
TObjectPtr<APlayerController> PlayerController = nullptr;
```

```text
├─ 三处逐字相同，都**只有 BlueprintReadWrite**，没有 Category
├─ 对比：
│   ├─ 09/10 号：UPROPERTY(BlueprintReadWrite, Category=Gameplay) / Category=Notification
│   └─ 14 号：UPROPERTY(BlueprintReadWrite)  ← 光秃秃
├─ 后果：编辑器细节面板里会落到默认分组
└─ ★ 源项目原文如此，照抄不补 Category
```

### ⑤ `public:` 显式写出（第 18 行）

```cpp
struct FLyraAbilitySimpleFailureMessage
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite)
	...
```

```text
├─ struct 默认成员就是 public，写 public: 是冗余的
├─ 但源项目写了 —— 与 UE 代码「宁可显式」的风格一致
├─ 对比：09/10/12 号都没写 public:（直接 GENERATED_BODY() 后接 UPROPERTY）
└─ ★ 照抄这个 public:
```

---

## 三、内部结构全景

```text
LyraAbilitySimpleFailureMessage.h（27 行代码 / 42 行含注释）
├─ 版权注释（1）
├─ #pragma once（4）
├─ #include "CoreMinimal.h"（6）
├─ #include "GameplayTagContainer.h"（7）
├─ #include "NativeGameplayTags.h"（8）
├─ #include "LyraAbilitySimpleFailureMessage.generated.h"（10）★ 必须最后
├─ 标签声明 UE_DECLARE_GAMEPLAY_TAG_EXTERN（12）
├─ USTRUCT(BlueprintType)（14）
├─ struct FLyraAbilitySimpleFailureMessage（15）
│  ├─ GENERATED_BODY()（18）
│  ├─ public:（21）
│  ├─ PlayerController  第 24~25 行
│  ├─ FailureTags       第 28~29 行
│  └─ UserFacingReason  第 32~33 行
└─ };（34）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `CoreMinimal.h` | 基础类型（`FText`、`TObjectPtr`） | 引擎 | ✅ |
| `FGameplayTagContainer` | `FailureTags` 字段 | 引擎 | ✅ |
| `UE_DECLARE_GAMEPLAY_TAG_EXTERN` | 标签声明宏 | 引擎 | ✅ |
| `APlayerController` | `PlayerController` 字段的模板参数 | 引擎（靠间接 include 带进） | ⚠️ 无显式 include/前置声明 |
| `TAG_ABILITY_SIMPLE_FAILURE_MESSAGE` 的定义 | 标签本体 | **`LyraGameplayAbility.cpp:33`**（S10 才建） | ⚠️ 现在还不存在 |

> ✅ **本轮 `.h` 单独可编译**（只声明标签，不定义）。
> ⚠️ **`TAG_ABILITY_SIMPLE_FAILURE_MESSAGE` 的实际定义在 `LyraGameplayAbility.cpp:33`**，那个文件要到 **S10** 才建。在那之前，任何**引用**这个标签的代码（如 `.cpp` 里广播）会报 `LNK2001 无法解析的外部符号`；只声明不引用的本 `.h` 不受影响。
> ⚠️ `APlayerController` 靠间接包含，属源项目写法，照抄不补。

---

## 五、怎么教（推进节奏）

1. 本轮只教 `.h` 一个文件（**没有 `.cpp`**）：总 md + 复制文件 md + 1 个 json。
2. ⚠️ **先建两级目录** `Source\LyraGame\AbilitySystem\Abilities\`。
3. ⚠️ **本文件一个前置声明都没有** —— 不补 `class APlayerController;`，源项目原文如此。
4. ⚠️ **三处 `UPROPERTY(BlueprintReadWrite)` 没有 Category** —— 不补。
5. ⚠️ **第 21 行的 `public:`** 是冗余但源项目写了 —— 照抄。
6. 敲完说「下一步」→ 剔注释逐字比对 → 通过才发 15 `AbilitySystem\LyraAbilitySourceInterface.h/.cpp`。

---

## 六、本文件在项目里的位置

```text
现在：一张还没人填的失败回执单
往后：
├─ S10 GAS：ULyraAbilitySystemComponent 在 TryActivateAbility 失败时填它并广播
├─ S18 UI：订阅该标签，按 FailureTags 弹不同提示
└─ 与 Messages 组的关系：
    本文件只定义「数据契约」，收发靠 11 号 Helpers + S01 消息子系统
```

---

**下一步**：第 15 轮 `Source\LyraGame\AbilitySystem\LyraAbilitySourceInterface.h` + `.cpp`（36 + 10 行，**第一个 UINTERFACE 纯接口**，教 `GENERATED_UINTERFACE_BODY` 与 `GENERATED_IINTERFACE_BODY` 的区别）。