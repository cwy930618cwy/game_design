# 14 — `LyraAbilitySimpleFailureMessage.h` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\Abilities\LyraAbilitySimpleFailureMessage.h`（**27 行**，**无 `.cpp`**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\AbilitySystem\Abilities\LyraAbilitySimpleFailureMessage.h`
> **用法**：照着下面代码逐行敲。**注释在每行上方，敲的时候整行 `//` 都不要抄**。
> ⚠️ **先建两级目录** `Source\LyraGame\AbilitySystem\Abilities\`。
> ⚠️ **本文件一个前置声明都没有** —— 不要补 `class APlayerController;`。
> ⚠️ **三处 `UPROPERTY(BlueprintReadWrite)` 没有 Category** —— 不要补。

---

## 一、`LyraAbilitySimpleFailureMessage.h`（27 行代码 / 42 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致结构体重复定义
#pragma once

// 引入引擎基础类型；FText、TObjectPtr 等都在这里
#include "CoreMinimal.h"
// 引入 GameplayTags 的标签容器；FGameplayTagContainer 在这里
#include "GameplayTagContainer.h"
// 引入原生 GameplayTag 宏；UE_DECLARE_GAMEPLAY_TAG_EXTERN 在这里
#include "NativeGameplayTags.h"

// UHT 生成的反射代码；★ 必须是最后一个 include
#include "LyraAbilitySimpleFailureMessage.generated.h"

// 声明一个原生标签（技能简单失败消息的频道名）
// ★ 本文件只声明；实际定义在 LyraGameplayAbility.cpp 第 41 行
// ★ 注意没有 LYRAGAME_API 前缀（对比 10 号 LyraNotificationMessage.h 有）
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_ABILITY_SIMPLE_FAILURE_MESSAGE);

// 声明为蓝图可见的结构体；没有 Const，消息可写
USTRUCT(BlueprintType)
// 技能「简单失败」消息；技能放不出来时用它告诉玩家原因
struct FLyraAbilitySimpleFailureMessage
{
	// UHT 生成的样板代码
	GENERATED_BODY()

public:
	// 失败的是哪个玩家；定向投递，只给他弹提示
	// 默认 nullptr；★ 本字段用到 APlayerController 但文件里没有前置声明或 include，靠间接包含
	UPROPERTY(BlueprintReadWrite)
	TObjectPtr<APlayerController> PlayerController = nullptr;

	// 失败原因标签（可多个）；如 Ability.Fail.Cooldown + Ability.Fail.Silenced
	UPROPERTY(BlueprintReadWrite)
	FGameplayTagContainer FailureTags;

	// 直接给玩家看的文字；用 FText 而不是 FString，为了支持本地化
	UPROPERTY(BlueprintReadWrite)
	FText UserFacingReason;
};
```

---

## 本段新元素

### ① `UE_DECLARE_GAMEPLAY_TAG_EXTERN` 无 `LYRAGAME_API`（第 19 行）

```cpp
LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Lyra_AddNotification_Message);   // 10 号：有导出宏
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_ABILITY_SIMPLE_FAILURE_MESSAGE);              // 14 号：无导出宏
```

```text
├─ 为什么 10 号要导出：通知消息的标签可能被其他模块（ShooterCore 等 GameFeature）订阅
├─ 为什么 14 号不导出：技能失败回执只在 LyraGame 模块内流转（GAS + UI 都在本模块）
└─ ★ 源项目原文如此，不要「统一」成一种
```

### ② 标签定义竟然在 `LyraGameplayAbility.cpp`（对应第 19 行的声明）

```text
实查结果（全工程搜索 TAG_ABILITY_SIMPLE_FAILURE_MESSAGE）：

├─ 声明：本文件第 19 行
├─ 定义：E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\Abilities\LyraGameplayAbility.cpp:33
│   UE_DEFINE_GAMEPLAY_TAG(TAG_ABILITY_SIMPLE_FAILURE_MESSAGE, "Ability.UserFacingSimpleActivateFail.Message");
└─ 使用：同上文件第 117 行 BroadcastMessage(TAG_ABILITY_SIMPLE_FAILURE_MESSAGE, Message)

结论：
├─ 「谁广播谁定义」—— 标签定义放在真正发送它的 .cpp 里
├─ 本文件（结构体 + 标签声明）只是「契约」，不含实现
├─ ★ 所以本文件没有 .cpp
└─ ★ 标签路径 "Ability.UserFacingSimpleActivateFail.Message" 要等 S10 建 LyraGameplayAbility.cpp 时才写
```

### ③ 完全没有前置声明（第 33 行）

```cpp
UPROPERTY(BlueprintReadWrite)
TObjectPtr<APlayerController> PlayerController = nullptr;
```

```text
前面 13 个文件里，凡是用到指针类型的都写了前置声明：
├─ 09 号：class UObject; class APlayerState;
├─ 10 号：class UObject; class APlayerState;
├─ 11 号：class UObject; class APlayerController; class APlayerState; struct FFrame;
├─ 12 号：class UObject; struct FLyraVerbMessageReplication; struct FNetDeltaSerializeInfo;
└─ 13 号：class UObject;

本文件：**零前置声明**

为什么能编过：
├─ CoreMinimal.h → 引擎基础链 → 间接带进 APlayerController 的声明
├─ 这种依赖「能编过但脆弱」，改了 include 顺序可能就断
└─ ★ 铁律：源项目原文如此，照抄不补
```

### ④ `UPROPERTY(BlueprintReadWrite)` 光秃秃，无 Category（第 32 / 36 / 40 行）

```text
├─ 三处逐字相同：`UPROPERTY(BlueprintReadWrite)`，括号里就一个说明符
├─ 对比：
│   ├─ 09 号：UPROPERTY(BlueprintReadWrite, Category=Gameplay)      ← 有分组
│   ├─ 10 号：UPROPERTY(BlueprintReadWrite, Category=Notification)  ← 有分组
│   └─ 14 号：UPROPERTY(BlueprintReadWrite)                          ← 无分组
├─ 后果：编辑器细节面板里落到默认分组（一般显示为「Default」）
└─ ★ 源项目原文如此，照抄不补 Category
```

### ⑤ 冗余的 `public:`（第 29 行）

```cpp
struct FLyraAbilitySimpleFailureMessage
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite)
```

```text
├─ struct 的成员默认就是 public，这行是冗余的
├─ 但源项目写了 —— 与 UE「宁可显式」风格一致
├─ 对比：
│   ├─ 09 号 FLyraVerbMessage：GENERATED_BODY() 后直接接 UPROPERTY（无 public:）
│   ├─ 10 号 FLyraNotificationMessage：同上（无 public:）
│   ├─ 12 号两个结构体：都没写 public:
│   └─ 14 号：写了 public:
└─ ★ 照抄，不删这行
```

### ⑥ `FText UserFacingReason` 为什么不是 `FString`（第 41 行）

```text
├─ 与 10 号 PayloadMessage 同款理由：给玩家看的文字必须能本地化
├─ "UserFacing" 这个前缀就是「面向玩家的」意思
├─ FString 是给日志 / 内部用的，FText 是给 UI 用的
└─ 字段名里的 Reason 表明这是「失败原因的人话描述」
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| 目录 | 新建了 `Source\LyraGame\AbilitySystem\Abilities\`（**两级**） |
| 行数 | 代码 27 行 / 含注释 42 行 |
| 文件数 | 只有 `.h`，**没有 `.cpp`** |
| 第 19 行 | `UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_ABILITY_SIMPLE_FAILURE_MESSAGE);` —— **无 LYRAGAME_API** |
| 前置声明 | **零个** —— 不补 `class APlayerController;` |
| 第 22 行 | `USTRUCT(BlueprintType)` —— 没有 Const |
| 第 29 行 | `public:` —— 冗余但源项目有，照抄 |
| 字段数 | **3 个**（PlayerController / FailureTags / UserFacingReason） |
| 第 32 / 36 / 40 行 | 三处 `UPROPERTY(BlueprintReadWrite)` —— **无 Category** |
| 第 33 行 | `TObjectPtr<APlayerController> PlayerController = nullptr;` |
| 第 41 行 | `FText UserFacingReason;` —— **FText 不是 FString** |
| 第 42 行 | `};` 结构体收尾**带分号** |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\Abilities\LyraAbilitySimpleFailureMessage.h:1-27`（全 27 行实查）
- 标签定义：`E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\Abilities\LyraGameplayAbility.cpp:33`
  `UE_DEFINE_GAMEPLAY_TAG(TAG_ABILITY_SIMPLE_FAILURE_MESSAGE, "Ability.UserFacingSimpleActivateFail.Message");`
- 标签使用：同文件第 117 行 `MessageSystem.BroadcastMessage(TAG_ABILITY_SIMPLE_FAILURE_MESSAGE, Message);`
- `NativeGameplayTags.h`：`GameplayTags\Public\NativeGameplayTags.h`