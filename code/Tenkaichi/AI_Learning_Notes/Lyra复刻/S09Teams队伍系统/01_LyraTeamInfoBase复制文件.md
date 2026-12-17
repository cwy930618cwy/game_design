# 01 — `Teams\LyraTeamInfoBase.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Teams\LyraTeamInfoBase.h`（**51 行**）+ `.cpp`（**85 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Teams\LyraTeamInfoBase.h` + `.cpp`
> **用法**：照下面逐行敲，**注释行整行 `//` 都不要抄**（`/** */` 块注释已译中文，`/**` `*/` 保留）。
> ⚠️ **S09 第 1 轮**（目录 `Source\LyraGame\Teams\` 已存在，S06 第 22 轮建过）。
> ⚠️ **全工程首次**：`AInfo` 派生、`UCLASS(Abstract)`、`friend ULyraTeamCreationComponent`、`namespace EEndPlayReason { enum Type : int; }`。
> ⚠️ ⚠️ **`.cpp` 第 7 行 `Teams/LyraTeamSubsystem.h` 是悬空依赖**（第 06 轮才建）→ 本轮 `.cpp` 现在编不过。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、`LyraTeamInfoBase.h`（51 行代码 / 82 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次
#pragma once

// 引入信息 Actor 头；AInfo（本类的父类）在这里
#include "GameFramework/Info.h"
// 引入标签栈容器头；FGameplayTagStackContainer 在这里
#include "System/GameplayTagStack.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "LyraTeamInfoBase.generated.h"

// 前置声明 EEndPlayReason 命名空间里的枚举；第 29 行的形参类型
namespace EEndPlayReason { enum Type : int; }

// 前置声明队伍创建组件；第 43 行的 friend 声明
class ULyraTeamCreationComponent;
// 前置声明队伍子系统；第 33 行的形参类型
class ULyraTeamSubsystem;
// 前置声明 UObject；★ 本文件其实用不到（源项目原文，照抄）
class UObject;
// 前置结构 FFrame；★ 本文件其实用不到（源项目原文，照抄）
struct FFrame;

// 声明为 UCLASS；★ Abstract 抽象类（不能直接放场景，只能派生子类用）
UCLASS(Abstract)
// 继承信息 Actor；★ A 前缀（AActor 派生）
class ALyraTeamInfoBase : public AInfo
{
	// UHT 生成的样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:
	// 构造函数声明；形参带默认值 = FObjectInitializer::Get()
	ALyraTeamInfoBase(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	// 取队伍 ID（内联在头里：直接 return TeamId）
	int32 GetTeamId() const { return TeamId; }

	//~AActor 接口
	// 覆写：开始播放时
	virtual void BeginPlay() override;
	// 覆写：结束播放时
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	//~AActor 接口结束

// 访问修饰符 protected
protected:
	// 把自己注册进队伍子系统（子类可覆写）
	virtual void RegisterWithTeamSubsystem(ULyraTeamSubsystem* Subsystem);
	// 若 TeamId 有效就尝试注册
	void TryRegisterWithTeamSubsystem();

// 访问修饰符 private
private:
	// 设置 TeamId（仅服务器）
	void SetTeamId(int32 NewTeamId);

	// 反射标记：这是复制回调
	UFUNCTION()
	// 复制回调：TeamId 变化时触发
	void OnRep_TeamId();

// 访问修饰符 public（第二次出现 —— 源项目原文）
public:
	// ★ 友元声明：允许 ULyraTeamCreationComponent 访问本类的私有成员（SetTeamId）
	friend ULyraTeamCreationComponent;

	// 网络复制标记
	UPROPERTY(Replicated)
	// 字段本体：队伍标签栈容器
	FGameplayTagStackContainer TeamTags;

// 访问修饰符 private（第二次出现 —— 源项目原文）
private:
	// 网络复制：值变化时调 OnRep_TeamId（★ = 两边无空格）
	UPROPERTY(ReplicatedUsing=OnRep_TeamId)
	// 字段本体：队伍 ID
	int32 TeamId;
};
```

---

## 二、`LyraTeamInfoBase.cpp`（85 行代码 / 124 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraTeamInfoBase.h"

// 引入世界头；GetWorld 需要
#include "Engine/World.h"
// 引入网络头；DOREPLIFETIME / DOREPLIFETIME_CONDITION 需要
#include "Net/UnrealNetwork.h"
// 引入队伍子系统头；ULyraTeamSubsystem 在这里
#include "Teams/LyraTeamSubsystem.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraTeamInfoBase)

// 前置声明生命周期属性
class FLifetimeProperty;

// 构造函数：初始化列表里设 TeamId = INDEX_NONE，并开启网络复制
ALyraTeamInfoBase::ALyraTeamInfoBase(const FObjectInitializer& ObjectInitializer)
	// 初始化列表 1：转发给父类 AInfo
	: Super(ObjectInitializer)
	// 初始化列表 2：TeamId 初始为 INDEX_NONE（-1，表示无效）
	, TeamId(INDEX_NONE)
{
	// 开启复制
	bReplicates = true;
	// 对所有客户端都相关（不裁剪）
	bAlwaysRelevant = true;
	// 网络优先级 3.0
	NetPriority = 3.0f;
	// 关闭复制移动（它是信息 Actor，不移动）
	SetReplicatingMovement(false);
}

// 网络复制属性登记
void ALyraTeamInfoBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	// 先调父类
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	// TeamTags 正常复制
	DOREPLIFETIME(ThisClass, TeamTags);
	// TeamId 只在初始时复制一次
	DOREPLIFETIME_CONDITION(ThisClass, TeamId, COND_InitialOnly);
}

// 覆写 BeginPlay：尝试注册进队伍子系统
void ALyraTeamInfoBase::BeginPlay()
{
	// 先调父类
	Super::BeginPlay();

	// 尝试注册
	TryRegisterWithTeamSubsystem();
}

// 覆写 EndPlay：从队伍子系统注销
void ALyraTeamInfoBase::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// TeamId 有效才需要注销
	if (TeamId != INDEX_NONE)
	{
		// 取世界上的队伍子系统
		ULyraTeamSubsystem* TeamSubsystem = GetWorld()->GetSubsystem<ULyraTeamSubsystem>();
		// 子系统可能已经先销毁了
		if (TeamSubsystem)
		{
			// EndPlay 可能在子系统已经销毁的时机发生（所以先判空）
			TeamSubsystem->UnregisterTeamInfo(this);
		}
	}

	// 最后调父类
	Super::EndPlay(EndPlayReason);
}

// 把自己注册进队伍子系统
void ALyraTeamInfoBase::RegisterWithTeamSubsystem(ULyraTeamSubsystem* Subsystem)
{
	// 让子系统登记本对象
	Subsystem->RegisterTeamInfo(this);
}

// 若 TeamId 有效就尝试注册
void ALyraTeamInfoBase::TryRegisterWithTeamSubsystem()
{
	// TeamId 有效
	if (TeamId != INDEX_NONE)
	{
		// 取世界上的队伍子系统
		ULyraTeamSubsystem* TeamSubsystem = GetWorld()->GetSubsystem<ULyraTeamSubsystem>();
		// 子系统必须存在（ensure 失败打日志）
		if (ensure(TeamSubsystem))
		{
			// 执行注册
			RegisterWithTeamSubsystem(TeamSubsystem);
		}
	}
}

// 设置 TeamId（仅服务器）
void ALyraTeamInfoBase::SetTeamId(int32 NewTeamId)
{
	// 必须是权威端
	check(HasAuthority());
	// 只能设一次
	check(TeamId == INDEX_NONE);
	// 新 ID 必须有效
	check(NewTeamId != INDEX_NONE);

	// 记下新 ID
	TeamId = NewTeamId;

	// 尝试注册进子系统
	TryRegisterWithTeamSubsystem();
}

// 复制回调：TeamId 复制过来时尝试注册
void ALyraTeamInfoBase::OnRep_TeamId()
{
	// 尝试注册进子系统
	TryRegisterWithTeamSubsystem();
}
```
---

## 本段新元素

### ① `AInfo` 派生 + `#include "GameFramework/Info.h"`（`.h` 第 18 行）★

```cpp
class ALyraTeamInfoBase : public AInfo
```

```text
★ 全工程第一次继承 AInfo（信息 Actor）

├─ AInfo 是什么：AActor 的子类，「不移动、不做表现」的信息载体
│   —— 引擎的 GameState / GameMode / GameSession 都是 AInfo 派生
├─ 为什么队伍信息用 AInfo：它要跨网络同步给客户端（Actor 才能复制），
│   但它又不是场景里看得见的东西 → 用 AInfo 最合适
├─ 类名带 **A** 前缀（AActor 派生）
└─ ★ 对比 `ULyraTeamSubsystem` 是 UWorldSubsystem（不是 Actor，不能复制）
```

### ② `UCLASS(Abstract)`（`.h` 第 17 行）★ 全工程首次

```cpp
UCLASS(Abstract)
```

```text
★ 之前出现过的 UCLASS 写法回顾：

| 轮 | 写法 |
|---|---|
| S08 10 | `UCLASS(Blueprintable, Abstract)` |
| **S09 01（本轮）** | **`UCLASS(Abstract)`**（只有 Abstract，没有 Blueprintable） |
| S08 05 | `UCLASS()`（空） |

├─ Abstract：**抽象类，不能直接在编辑器里放 / spawn** —— 只能 spawn 子类
├─ ★ 注意只有 `Abstract` 一个说明符、没有括号空（`UCLASS(Abstract)` 有括号内容）
└─ ★ 对比 S08 10 号是 `UCLASS(Blueprintable, Abstract)`（多了 Blueprintable）
```

### ③ `friend ULyraTeamCreationComponent;`（`.h` 第 43 行）★ 全工程首次

```cpp
public:
	friend ULyraTeamCreationComponent;
```

```text
★ 全工程第一次出现「友元声明」

├─ 作用：允许 `ULyraTeamCreationComponent`（S09 第 07 轮才建）直接调用本类的
│   **private 成员**（这里是 `SetTeamId` 和 `OnRep_TeamId`）
├─ 写法：`friend ULyraTeamCreationComponent;`（**没有 `class` 关键字**）
├─ ★ 源项目原文：把它放在 `public:` 区（其实 friend 放哪个访问区都一样）
└─ ★ 为什么需要：`SetTeamId` 是 private，创建组件要能调它
```

### ④ `namespace EEndPlayReason { enum Type : int; }`（`.h` 第 10 行）★ 全工程首次

```cpp
namespace EEndPlayReason { enum Type : int; }
```

```text
★ 全工程第一次见到「命名空间里前置声明枚举」的写法

├─ `EndPlay` 的形参是 `EEndPlayReason::Type`（引擎的枚举，定义在别处）
├─ 这里只写前置声明，不需要 include 完整定义
├─ ★ 写法：`namespace EEndPlayReason { enum Type : int; }` —— 一行写完
├─ ★ 对比 S08 09 号的 `enum class ECommonSessionOnlineMode : uint8;`：
│   那个是 enum class，这个是「命名空间 + 普通枚举」的老式写法
└─ ★ 源项目原文，照抄
```

### ⑤ `FGameplayTagStackContainer TeamTags`（`.h` 第 45~46 行）

```cpp
UPROPERTY(Replicated)
FGameplayTagStackContainer TeamTags;
```

```text
├─ `FGameplayTagStackContainer` 来自 `System/GameplayTagStack.h`（★ S06 已建，122 行）
├─ 它是什么：标签 → 层数（栈）的容器，用来记「这队有哪些标签、各几层」
├─ `UPROPERTY(Replicated)`：要网络复制
├─ `.cpp` 第 27 行 `DOREPLIFETIME(ThisClass, TeamTags);`
└─ ★ 源项目的 GameState / PlayerState 上也都有这种容器
```

### ⑥ `UPROPERTY(ReplicatedUsing=OnRep_TeamId)`（`.h` 第 49 行）

```cpp
UPROPERTY(ReplicatedUsing=OnRep_TeamId)
int32 TeamId;
```

```text
★ 对比 S08 05 / 08 号：

| 轮 | 写法 |
|---|---|
| S08 05 `.h` 80 | `UPROPERTY(ReplicatedUsing=OnRep_CurrentExperience)`（**无空格**） |
| S08 08 `.h` 92 | `UPROPERTY(Transient, ReplicatedUsing = OnRep_RecorderPlayerState)`（**有空格**） |
| **S09 01 `.h` 49（本轮）** | **`UPROPERTY(ReplicatedUsing=OnRep_TeamId)`（无空格）** |

├─ `.h` 第 39 行 `UFUNCTION()` 包着 `OnRep_TeamId()`，第 40 行声明
└─ `.cpp` 第 28 行 `DOREPLIFETIME_CONDITION(ThisClass, TeamId, COND_InitialOnly);` —— **只复制一次**
```

### ⑦ 构造函数里设置 4 个网络相关字段（`.cpp` 17~20）

```cpp
bReplicates = true;
bAlwaysRelevant = true;
NetPriority = 3.0f;
SetReplicatingMovement(false);
```

```text
★ 全工程首次见到的 4 个 AActor 网络属性：

| 字段 | 值 | 含义 |
|---|---|---|
| `bReplicates` | `true` | 这个 Actor 要网络复制 |
| `bAlwaysRelevant` | `true` | 对所有客户端都相关（不因距离裁剪） |
| `NetPriority` | `3.0f` | 复制优先级 |
| `SetReplicatingMovement(false)` | — | 关掉复制移动（它是信息 Actor，不移动） |

├─ ★ 前三个是直接赋值；第四个是**函数调用**（不是 bReplicatesMovement = false）
└─ ★ 初始化列表里还设了 `TeamId(INDEX_NONE)`（无效值 = -1）
```

### ⑧ `COND_InitialOnly`（`.cpp` 第 28 行）★ 全工程首次

```cpp
DOREPLIFETIME(ThisClass, TeamTags);
DOREPLIFETIME_CONDITION(ThisClass, TeamId, COND_InitialOnly);
```

```text
★ 对比 S08 08 号的 COND_ReplayOnly：

| 条件 | 含义 |
|---|---|
| `COND_ReplayOnly`（S08 08） | 只在回放时复制 |
| **`COND_InitialOnly`**（本轮） | **只在初始时复制一次**（值不会变） |

├─ TeamId 定下来就不改了，所以只复制一次
└─ TeamTags 用普通 `DOREPLIFETIME`（可能一直变）
```

### ⑨ `SetTeamId` 三个 check（`.cpp` 70~79）

```cpp
void ALyraTeamInfoBase::SetTeamId(int32 NewTeamId)
{
	check(HasAuthority());
	check(TeamId == INDEX_NONE);
	check(NewTeamId != INDEX_NONE);

	TeamId = NewTeamId;

	TryRegisterWithTeamSubsystem();
}
```

```text
├─ 三个 check：必须权威端 / TeamId 必须是空 / 新 ID 必须有效
├─ 设完 TeamId 立刻调 TryRegisterWithTeamSubsystem（注册进子系统）
└─ ★ `INDEX_NONE` = -1（UE 的「无效索引」常量）
```

### ⑩ `GetTeamId()` 内联在头里（`.h` 第 25 行）

```cpp
int32 GetTeamId() const { return TeamId; }
```

```text
├─ 与 S08 08 号的 `GetLyraAbilitySystemComponent() const { return AbilitySystemComponent; }` 同款
└─ 没有 UFUNCTION（不是蓝图可调，只是 C++ 内联）
```

### ⑪ `EndPlay` 里先判空再调（`.cpp` 42~47）

```cpp
ULyraTeamSubsystem* TeamSubsystem = GetWorld()->GetSubsystem<ULyraTeamSubsystem>();
if (TeamSubsystem)
{
	// EndPlay can happen at weird times where the subsystem has already been destroyed
	TeamSubsystem->UnregisterTeamInfo(this);
}
```

- 注释解释：EndPlay 可能发生在子系统已经销毁的时机 → 所以先判空

### ⑫ `.cpp` 第 11 行前置声明 `class FLifetimeProperty;`

```cpp
class FLifetimeProperty;
```

- `.h` 里没有（因为 .h 没用到 FLifetimeProperty）

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| `.h` 行数 | 代码 51 行 / 含注释 82 行 |
| `.cpp` 行数 | 代码 85 行 / 含注释 124 行 |
| `.h` 第 10 行 | `namespace EEndPlayReason { enum Type : int; }` ★ 一行写法 |
| `.h` 第 17 行 | `UCLASS(Abstract)` ★ 只有 Abstract |
| `.h` 第 18 行 | `class ALyraTeamInfoBase : public AInfo` —— **AInfo 派生** |
| `.h` 第 23 行 | 构造函数带默认值 `= FObjectInitializer::Get()` |
| `.h` 第 25 行 | `int32 GetTeamId() const { return TeamId; }` —— 内联在头里 |
| `.h` 第 43 行 | `friend ULyraTeamCreationComponent;` ★ 无 `class` 关键字 |
| `.h` 第 45~46 行 | `UPROPERTY(Replicated)` + `FGameplayTagStackContainer TeamTags;` |
| `.h` 第 49 行 | `UPROPERTY(ReplicatedUsing=OnRep_TeamId)` ★ `=` 两边无空格 |
| `.h` 第 32 / 42 / 48 行 | `protected:` / `public:`（第二次）/ `private:`（第二次） |
| `.cpp` 第 14~15 行 | 初始化列表两行：`: Super(ObjectInitializer)` / `, TeamId(INDEX_NONE)` |
| `.cpp` 第 17~20 行 | `bReplicates` / `bAlwaysRelevant` / `NetPriority = 3.0f` / `SetReplicatingMovement(false)` |
| `.cpp` 第 28 行 | `DOREPLIFETIME_CONDITION(ThisClass, TeamId, COND_InitialOnly);` ★ 首次 |
| `.cpp` 第 42 行 | `GetWorld()->GetSubsystem<ULyraTeamSubsystem>()` |
| `.cpp` 第 62 行 | 同理 |
| `.cpp` 第 11 行 | `class FLifetimeProperty;` |
| `.cpp` 第 7 行 | `#include "Teams/LyraTeamSubsystem.h"` ← **悬空依赖（第 06 轮）** |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\Teams\LyraTeamInfoBase.h:1-51`
- `E:\ue5\LyraStarterGame\Source\LyraGame\Teams\LyraTeamInfoBase.cpp:1-85`
- `AInfo`：`GameFramework/Info.h`
- `FGameplayTagStackContainer`：`System/GameplayTagStack.h`（**S06 已建**）
- `ULyraTeamSubsystem`：**S09 第 06 轮才建**
- `ULyraTeamCreationComponent`：**S09 第 07 轮才建**（.h 第 12 行前置声明 + 第 43 行 friend）