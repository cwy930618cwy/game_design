# 16 — `AbilitySystem\LyraTaggedActor.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\LyraTaggedActor.h`（**36 行**）+ `.cpp`（**30 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\AbilitySystem\LyraTaggedActor.h` + `.cpp`
> **⚠️ S06 第 16 个文件 —— 全工程第一个 `AActor` 子类**（前 15 个全是 UObject 数据资产 / 接口 / 函数库 / USTRUCT）。
> **⚠️ 组④ GAS 前置接口收尾**（14~16 共 3 轮）。
> ✅ **本轮可独立编译**：只依赖引擎的 `GameFramework/Actor.h` 与 `GameplayTags` 模块。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：这是**给场景里的 Actor 贴「标签铭牌」的底座**——让一个摆在关卡里的 Actor 能被 GameplayTag 系统识别。

```text
GAS 里到处都要问：「这个东西带了哪些标签？」
├─ 技能能不能以它为目标（要 TargetTags）
├─ 伤害计算要不要额外加成（要 SourceTags）
├─ 交互提示该不该出现（要 Interaction 相关标签）
└─ UI 指示器要不要显示（要 Indicator 相关标签）

普通 AActor 没有「标签」概念，只有一个 AActor::Tags（FName 数组，编辑器用的老字段）。
Lyra 不想用它，而是统一走 GameplayTag。

于是：ALyraTaggedActor : public AActor, public IGameplayTagAssetInterface
├─ 继承 AActor → 能摆进关卡、有 Transform、能复制
├─ 实现 IGameplayTagAssetInterface → 别人可以「用统一方式问它要标签」
└─ 加一个 StaticGameplayTags 成员存标签
```

**为什么需要一个专门的基类**：策划在编辑器里往关卡拖一个「带标签的空 Actor」，就能当触发器 / 标记点 / 测试靶子，无需为每个用途写 C++ 类。

---

## 二、八个设计要点

### ① 多继承 `public AActor, public IGameplayTagAssetInterface`（第 21 行）

```cpp
class ALyraTaggedActor : public AActor, public IGameplayTagAssetInterface
```

```text
★ 全工程第一次「UCLASS + 接口」多继承，也是第一个 AActor 子类

├─ AActor 是主基类（必须第一个，UHT 要求 UCLASS 的第一个基类是 UObject 派生）
├─ IGameplayTagAssetInterface 是引擎自带的接口（GameplayTags 模块）
│   注意它带 I 前缀 → 是「接口本体」，与 15 号的 I 类同理
├─ ★ 与 15 号的关键区别：
│   ├─ 15 号自己定义 UINTERFACE 壳类 + I 类
│   └─ 16 号直接用引擎现成的 IGameplayTagAssetInterface，本文件不定义接口
└─ 实现接口要重写 GetOwnedGameplayTags（见 ③）
```

### ② `UCLASS()` 空括号 + `GENERATED_BODY()`（第 18 / 24 行）

```cpp
UCLASS()
class ALyraTaggedActor : public AActor, public IGameplayTagAssetInterface
{
	GENERATED_BODY()
```

```text
├─ UCLASS() 空括号，零说明符（对比 05 号一长串、14 号 USTRUCT(BlueprintType)）
├─ ★ GENERATED_BODY() —— 是 UCLASS，用普通版
│   对比 15 号 UINTERFACE 必须拆成 GENERATED_UINTERFACE_BODY / GENERATED_IINTERFACE_BODY
└─ 说明本类不需要蓝图继承、不需要当蓝图变量类型
```

### ③ 构造函数带默认参数 `= FObjectInitializer::Get()`（第 29 行）

```cpp
ALyraTaggedActor(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
```

```text
├─ ★ 全工程第一次「默认值写在构造函数形参上」
├─ FObjectInitializer::Get() 返回一个临时的默认初始化器
├─ 好处：既能被 UE 用带参方式构造（传真正的 ObjectInitializer），
│        又能被代码用 ALyraTaggedActor() 无参方式构造
├─ ★ 默认值只写在 .h 声明，.cpp 实现处**不重复**（第 8 行 cpp 只有形参无默认值）
└─ 对比 15 号 .cpp：那里构造形参没有默认值，因为没有任何地方需要无参构造
```

### ④ `GetOwnedGameplayTags` 重写接口（第 33 行）

```cpp
//~IGameplayTagAssetInterface
virtual void GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const override;
//~End of IGameplayTagAssetInterface
```

```text
├─ 接口唯一必须实现的虚函数，签名由引擎约定
├─ 形参是非 const 引用：调用方给一个空容器，函数往里**填**
├─ const：不改自身
├─ .cpp 第 15 行实现：TagContainer.AppendTags(StaticGameplayTags);
│   ★ AppendTags 是「追加」不是「覆盖」——调用方容器里已有的标签会保留
└─ `//~` 章节标记与 12/13 号同款习惯
```

### ⑤ `#if WITH_EDITOR` 条件编译（`.h` 第 38~41 行 / `.cpp` 第 26~39 行）

```cpp
//~UObject interface
#if WITH_EDITOR
	virtual bool CanEditChange(const FProperty* InProperty) const override;
#endif
//~End of UObject interface
```

```text
★ 全工程第一次出现条件编译宏

├─ WITH_EDITOR：只在编辑器构建（Editor / PIE）为 1，打包后为 0
├─ 为什么必须包：
│   CanEditChange 与 FProperty 在打包构建里可能不存在 / 签名不同
│   不包 → 打包编译报错
├─ .h 的声明与 .cpp 的定义**两处都要包**（源项目两处都有）
└─ ★ #if / #endif 顶格写，不缩进（源项目原文）
```

### ⑥ `CanEditChange` 里禁掉 AActor 原生 `Tags`（`.cpp` 第 31~34 行）

```cpp
// Prevent editing of the other tags property   ← 源项目英文，已译中文
if (InProperty->GetFName() == GET_MEMBER_NAME_CHECKED(AActor, Tags))
{
	return false;
}
return Super::CanEditChange(InProperty);
```

```text
├─ 目的：不让策划在编辑器里改 AActor::Tags（那个 FName 老字段）
│   强制所有标签都走 StaticGameplayTags，避免两套标签体系混用
├─ GET_MEMBER_NAME_CHECKED(AActor, Tags)：编译期检查「AActor 里真有 Tags 成员」
│   拼错成员名 → 直接编译报错，而不是运行时悄悄返回错
├─ GetFName() 取属性的 FName，与宏返回的 FName 比较
└─ 其他属性交给 Super::CanEditChange 正常判断
```

### ⑦ `.cpp` 的 `#include "UObject/UnrealType.h"`（第 7 行）

```cpp
#include "LyraTaggedActor.h"
#include "UObject/UnrealType.h"
```

```text
├─ ★ FProperty 的完整定义在这里（InProperty->GetFName() 需要）
├─ 为什么 .h 不需要：.h 里只是 `const FProperty*`，指针只需前置声明级信息，
│   Actor.h 的包含链已经带进了 FProperty 声明
├─ 对比前面所有 .cpp：这是第一次为「编辑器属性反射」单独 include 头文件
└─ ★ 源项目把两个 include 挨着写、中间没有空行（与 13 号 .cpp 的空行不同）
```

### ⑧ `UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Actor)`（第 47 行）

```cpp
UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Actor)
FGameplayTagContainer StaticGameplayTags;
```

```text
├─ EditAnywhere：编辑器和蓝图默认值里都能改
├─ BlueprintReadOnly：蓝图能读、不能写（★ 对比 14 号 BlueprintReadWrite）
├─ Category=Actor：归到细节面板的 Actor 分组
├─ protected：派生类可读，外部不可
└─ ★ 14 号三处 UPROPERTY 都没有 Category，本文件有
```

---

## 三、内部结构全景

```text
LyraTaggedActor.h（36 行代码 / 49 行含注释）
├─ 版权注释（1）
├─ #pragma once（4）
├─ #include "GameFramework/Actor.h"（7）
├─ #include "GameplayTagAssetInterface.h"（9）
├─ #include "GameplayTagContainer.h"（11）
├─ #include "LyraTaggedActor.generated.h"（14）★ 必须最后
├─ 注释：实现了标签资产接口的 Actor（16）
├─ UCLASS()（18）
├─ class ALyraTaggedActor : public AActor, public IGameplayTagAssetInterface（21）
│  ├─ GENERATED_BODY()（24）
│  ├─ public:（26）
│  ├─ 构造函数（29）
│  ├─ //~IGameplayTagAssetInterface 接口开始（31）
│  ├─ GetOwnedGameplayTags（33）
│  ├─ //~IGameplayTagAssetInterface 接口结束（34）
│  ├─ //~UObject 接口开始（36）
│  ├─ #if WITH_EDITOR（38）
│  ├─ CanEditChange（40）
│  ├─ #endif（41）
│  ├─ //~UObject 接口结束（42）
│  ├─ protected:（44）
│  ├─ UPROPERTY（47）
│  └─ StaticGameplayTags（48）
└─ };（49）

LyraTaggedActor.cpp（30 行代码 / 39 行含注释）
├─ 版权注释（1）
├─ #include 自己（4）
├─ #include "UObject/UnrealType.h"（7）★ FProperty 需要
├─ #include UE_INLINE_GENERATED_CPP_BY_NAME（10）
├─ 构造函数（13~16）：: Super(ObjectInitializer) {}
├─ GetOwnedGameplayTags 实现（19~23）：AppendTags
├─ #if WITH_EDITOR（26）
├─ CanEditChange 实现（27~38）
│  ├─ GET_MEMBER_NAME_CHECKED(AActor, Tags)（31）
│  ├─ return false（33）
│  └─ return Super::CanEditChange(InProperty)（37）
└─ #endif（39）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `AActor` | 主基类 | `GameFramework/Actor.h` | ✅ |
| `IGameplayTagAssetInterface` | 接口（多继承第二个基类） | `GameplayTagAssetInterface.h`（GameplayTags 模块） | ✅ |
| `FGameplayTagContainer` | `StaticGameplayTags` 成员 + 函数形参 | `GameplayTagContainer.h` | ✅ |
| `FObjectInitializer` | 构造函数形参 | 引擎（Actor.h 间接带） | ✅ |
| `FProperty` | `CanEditChange` 形参 | `.cpp` 的 `UObject/UnrealType.h` | ✅ |

> ✅ **本轮零悬空依赖，可独立编译**。
> ★ 组④ GAS 前置接口（14/15/16）全部完成。

---

## 五、怎么教（推进节奏）

1. 本轮教 `.h` + `.cpp`：总 md + 复制文件 md + 2 个 json。
2. ⚠️ **第一个 AActor 子类** + **第一次多继承 UCLASS + 接口**。
3. ⚠️ **用的是 `GENERATED_BODY()`**（UCLASS），不是 15 号那两个 UINTERFACE 专用宏。
4. ⚠️ **构造函数默认值 `= FObjectInitializer::Get()` 只在 `.h`**，`.cpp` 不重复。
5. ⚠️ **`#if WITH_EDITOR` / `#endif` 两处都要有**（.h 与 .cpp），且**顶格不缩进**。
6. ⚠️ `.cpp` 的 **`#include "UObject/UnrealType.h"`** 不能漏（`FProperty` 需要）。
7. ⚠️ 源项目的三处英文注释（`.h` 第 11 / 32 行、`.cpp` 第 21 行）**已译成中文**。
8. 敲完说「下一步」→ 剔注释逐字比对 → 通过才发 17（组⑤ Interaction）。

---

## 六、本文件在项目里的位置

```text
现在：一个能贴标签的空 Actor 底座
往后：
├─ S14 玩法：关卡里拖一个 BP_LyraTaggedActor 当目标点 / 触发器
├─ S16 交互：交互系统靠它身上的标签判断「能不能交互」
└─ S18 UI：指示器系统靠它的标签决定显示什么图标

组④ GAS 前置接口闭环（14 → 15 → 16）：
  14 失败回执数据契约
   ↓
  15 技能来源接口（怎么算衰减）
   ↓
  16 标签 Actor 底座（怎么让场景物带标签）
```

---

**下一步**：第 17 轮进入组⑤ Interaction，具体文件按 `S06_阶段总md.md` 进度表执行。