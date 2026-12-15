# 16 — `LyraTaggedActor.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\LyraTaggedActor.h`（**36 行**）+ `.cpp`（**30 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\AbilitySystem\LyraTaggedActor.h` + `.cpp`
> **用法**：照着下面代码逐行敲。**注释在每行上方，敲的时候整行 `//` 都不要抄**（英文块注释已译成中文，`/**` `*/` 保留）。
> ⚠️ **第一个 AActor 子类** + **第一次多继承 UCLASS + 接口**。
> ⚠️ **`#if WITH_EDITOR` / `#endif` 两处都要有，且顶格不缩进**。

---

## 一、`LyraTaggedActor.h`（36 行代码 / 49 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止重复定义
#pragma once

// 引入 Actor 基类；AActor 在这里
#include "GameFramework/Actor.h"
// 引入标签资产接口；IGameplayTagAssetInterface 在这里（引擎 GameplayTags 模块）
#include "GameplayTagAssetInterface.h"
// 引入标签容器；FGameplayTagContainer 在这里
#include "GameplayTagContainer.h"

// UHT 生成的反射代码；★ 必须是最后一个 include
#include "LyraTaggedActor.generated.h"

// 一个实现了「标签资产接口」的 Actor
// 声明这是一个 UCLASS；空括号表示不额外加说明符
UCLASS()
// ★ 第一个 AActor 子类；★ 第一次多继承：主基类 AActor + 引擎现成接口
// ★ 注意用的是 GENERATED_BODY()，不是 15 号那两个接口专用宏
class ALyraTaggedActor : public AActor, public IGameplayTagAssetInterface
{
	// UHT 生成的样板代码
	GENERATED_BODY()

public:

	// 构造函数；★ 默认参数 = FObjectInitializer::Get() 只写在 .h，.cpp 不重复
	ALyraTaggedActor(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	//~IGameplayTagAssetInterface 接口开始
	// 接口唯一必须实现的虚函数；形参是非 const 引用，函数往里填标签，末尾 const
	virtual void GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const override;
	//~IGameplayTagAssetInterface 接口结束

	//~UObject 接口开始
// 编辑器专属：CanEditChange 与 FProperty 在打包构建里不存在，必须包条件编译
#if WITH_EDITOR
	// 编辑器里问「这个属性能不能改」；用来禁掉 AActor 原生的 Tags 字段
	virtual bool CanEditChange(const FProperty* InProperty) const override;
#endif
	//~UObject 接口结束

protected:
	// 与本 Actor 相关联的玩法标签
	// ★ EditAnywhere 可编辑、BlueprintReadOnly 蓝图只读（对比 14 号 BlueprintReadWrite）、Category=Actor
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Actor)
	FGameplayTagContainer StaticGameplayTags;
};
```

---

## 二、`LyraTaggedActor.cpp`（30 行代码 / 39 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraTaggedActor.h"
// 引入属性反射头文件；FProperty 的完整定义在这里（InProperty->GetFName() 需要）
// ★ 源项目里这两个 include 挨着写，中间没有空行
#include "UObject/UnrealType.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraTaggedActor)

// 构造函数实现；★ .cpp 里形参不重复写 = FObjectInitializer::Get()
ALyraTaggedActor::ALyraTaggedActor(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

// 把本 Actor 的标签追加到调用方给的容器里
void ALyraTaggedActor::GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const
{
	// ★ AppendTags 是「追加」不是「覆盖」：调用方容器里已有的标签会保留
	TagContainer.AppendTags(StaticGameplayTags);
}

// 编辑器专属实现；★ 与 .h 里的 #if WITH_EDITOR 成对出现
#if WITH_EDITOR
bool ALyraTaggedActor::CanEditChange(const FProperty* InProperty) const
{
	// 禁止编辑另一个标签属性（AActor 原生的 Tags 字段）
	// 强制所有标签走 StaticGameplayTags，避免两套标签体系混用
	if (InProperty->GetFName() == GET_MEMBER_NAME_CHECKED(AActor, Tags))
	{
		return false;
	}

	// 其他属性交给父类正常判断
	return Super::CanEditChange(InProperty);
}
#endif
```

---

## 本段新元素

### ① 多继承 `public AActor, public IGameplayTagAssetInterface`（`.h` 第 21 行）

```cpp
class ALyraTaggedActor : public AActor, public IGameplayTagAssetInterface
```

```text
★ 全工程第一个 AActor 子类，也是第一次「UCLASS + 接口」多继承

├─ AActor 必须放第一个：UHT 要求 UCLASS 的第一个基类是 UObject 派生类
├─ IGameplayTagAssetInterface 是引擎现成接口（GameplayTags 模块），带 I 前缀
├─ ★ 与 15 号的关键区别：
│   ├─ 15 号：本文件自己定义 UINTERFACE 壳类 + I 本体类
│   └─ 16 号：直接用引擎接口，本文件不定义任何接口
└─ 实现接口要重写 GetOwnedGameplayTags（见 ③）
```

### ② `UCLASS()` + `GENERATED_BODY()`（`.h` 第 18 / 24 行）

```text
├─ UCLASS() 空括号，零说明符
├─ ★ GENERATED_BODY() —— 因为这是 UCLASS，用普通版
├─ 对比 15 号：UINTERFACE 必须拆成 GENERATED_UINTERFACE_BODY / GENERATED_IINTERFACE_BODY
└─ 说明本类不需要蓝图继承、不需要当蓝图变量类型
```

### ③ 构造函数默认参数 `= FObjectInitializer::Get()`（`.h` 第 29 行）

```cpp
ALyraTaggedActor(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
```

```text
├─ ★ 全工程第一次「默认值写在构造函数形参上」
├─ FObjectInitializer::Get() 返回临时默认初始化器
├─ 好处：既能被 UE 带参构造，又能被代码无参构造
├─ ★ 默认值只写在 .h；.cpp 第 13 行只有形参、没有 = FObjectInitializer::Get()
│   （写了会报「默认参数重定义」）
└─ 对比 15 号 .cpp 构造形参：那里没有默认值
```

### ④ `GetOwnedGameplayTags` 与 `AppendTags`（`.cpp` 第 19~23 行）

```cpp
void ALyraTaggedActor::GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const
{
	TagContainer.AppendTags(StaticGameplayTags);
}
```

```text
├─ 接口唯一必须实现的虚函数，签名由引擎约定
├─ 形参是非 const 引用：调用方给空容器，函数往里填
├─ ★ AppendTags 是「追加」不是「覆盖」：调用方容器里已有标签会保留
│   （对比 Reset / = 赋值，那些会清掉原有内容）
├─ 末尾 const：不改自身
└─ 典型调用：
    FGameplayTagContainer Tags;
    if (IGameplayTagAssetInterface* I = Cast<IGameplayTagAssetInterface>(Actor))
        I->GetOwnedGameplayTags(Tags);
```

### ⑤ `#if WITH_EDITOR` 条件编译（`.h` 第 38 / 41 行，`.cpp` 第 26 / 39 行）

```text
★ 全工程第一次出现条件编译宏

├─ WITH_EDITOR：只在编辑器构建（Editor / PIE）为 1，打包后为 0
├─ 为什么必须包：CanEditChange 与 FProperty 在打包构建里可能不存在 / 签名不同
├─ .h 的声明与 .cpp 的定义**两处都要包**（源项目两处都有）
├─ ★ #if / #endif 顶格写、不缩进（源项目原文）
└─ ★ 注意 .h 第 37 行 `// 编辑器专属：...` 这行中文注释在 #if 外面，也要顶格
```

### ⑥ `GET_MEMBER_NAME_CHECKED(AActor, Tags)`（`.cpp` 第 31 行）

```cpp
if (InProperty->GetFName() == GET_MEMBER_NAME_CHECKED(AActor, Tags))
{
	return false;
}
```

```text
├─ 目的：禁掉 AActor 原生的 Tags（FName 数组，编辑器老字段）
│   强制所有标签走 StaticGameplayTags，避免两套体系混用
├─ GET_MEMBER_NAME_CHECKED 是编译期检查宏：
│   「AActor 里真有 Tags 这个成员吗」→ 没有就编译报错
│   拼错成员名不会拖到运行时才出事
├─ InProperty->GetFName() 取属性名（FName），与宏返回的 FName 比较
└─ 其他属性走 return Super::CanEditChange(InProperty); 正常判断
```

### ⑦ `.cpp` 的 `#include "UObject/UnrealType.h"`（`.cpp` 第 7 行）

```text
├─ FProperty 的完整定义在这里（InProperty->GetFName() 需要）
├─ 为什么 .h 不需要：.h 里只是 const FProperty*，指针只需类型名，
│   Actor.h 的包含链已带进声明
├─ 对比前面所有 .cpp：第一次为「编辑器属性反射」单独 include
└─ ★ 两个 include 挨着写，中间没有空行（与 13 号 .cpp 习惯不同）
```

### ⑧ `UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Actor)`（`.h` 第 47 行）

```text
├─ EditAnywhere：编辑器和蓝图默认值里都能改
├─ BlueprintReadOnly：蓝图能读、不能写
│   ★ 对比 14 号 UPROPERTY(BlueprintReadWrite)：那个可写、且没有 Category
├─ Category=Actor：归到细节面板的 Actor 分组
├─ protected：派生类可读，外部不可
└─ 类型 FGameplayTagContainer：按值成员（与 14 号一样必须 include 完整定义）
```

### ⑨ 三处英文注释已译中文

```text
源项目原文里有三处英文注释，本讲义已全部译成中文：

├─ .h 第 11 行 `// An actor that implements the gameplay tag asset interface`
│   → `// 一个实现了「标签资产接口」的 Actor`
├─ .h 第 32 行 `// Gameplay-related tags associated with this actor`
│   → `// 与本 Actor 相关联的玩法标签`
└─ .cpp 第 21 行 `// Prevent editing of the other tags property`
    → `// 禁止编辑另一个标签属性（AActor 原生的 Tags 字段）`
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| `.h` 行数 | 代码 36 行 / 含注释 49 行 |
| `.cpp` 行数 | 代码 30 行 / 含注释 39 行 |
| `.h` 第 18 行 | `UCLASS()` —— **空括号** |
| `.h` 第 21 行 | `class ALyraTaggedActor : public AActor, public IGameplayTagAssetInterface` —— **双基类** |
| `.h` 第 24 行 | `GENERATED_BODY()` —— **普通版，不是接口专用宏** |
| `.h` 第 29 行 | 构造函数带 `= FObjectInitializer::Get()` —— **只在 .h** |
| `.h` 第 33 行 | `virtual void GetOwnedGameplayTags(...) const override;` |
| `.h` 第 31 / 34 行 | `//~IGameplayTagAssetInterface 接口开始` / `接口结束` |
| `.h` 第 36 / 42 行 | `//~UObject 接口开始` / `接口结束` |
| `.h` 第 38 / 41 行 | `#if WITH_EDITOR` / `#endif` —— **顶格，不缩进** |
| `.h` 第 47 行 | `UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Actor)` |
| `.cpp` 第 7 行 | `#include "UObject/UnrealType.h"` —— 与第 4 行**紧邻无空行** |
| `.cpp` 第 13 行 | 构造形参**不重复** `= FObjectInitializer::Get()` |
| `.cpp` 第 22 行 | `TagContainer.AppendTags(StaticGameplayTags);` —— **AppendTags 不是 Reset** |
| `.cpp` 第 31 行 | `GET_MEMBER_NAME_CHECKED(AActor, Tags)` |
| `.cpp` 第 26 / 39 行 | `#if WITH_EDITOR` / `#endif` —— **顶格** |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\LyraTaggedActor.h:1-36`（全 36 行实查）
- `E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\LyraTaggedActor.cpp:1-30`（全 30 行实查）
- `IGameplayTagAssetInterface`：`GameplayTags\Public\GameplayTagAssetInterface.h`
- `FProperty`：`CoreUObject\Public\UObject\UnrealType.h`
- `GET_MEMBER_NAME_CHECKED`：`UObject\UnrealType.h`