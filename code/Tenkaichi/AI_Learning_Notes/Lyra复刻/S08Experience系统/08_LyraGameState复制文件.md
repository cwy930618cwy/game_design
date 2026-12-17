# 08 — `GameModes\LyraGameState.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraGameState.h`（**98 行**）+ `.cpp`（**145 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\GameModes\LyraGameState.h` + `.cpp`
> **用法**：照下面逐行敲，**注释行整行 `//` 都不要抄**（`/** */` 块注释已译中文，`/**` `*/` 保留）。
> ⚠️ **S08 第 8 轮**。
> ⚠️ **全工程首次**：`AModularGameStateBase` 子类、`IAbilitySystemInterface` 接口、`UFUNCTION(NetMulticast, ...)`、`DECLARE_MULTICAST_DELEGATE_OneParam` **写在类体里**。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、`LyraGameState.h`（98 行代码 / 138 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次
#pragma once

// 引入能力系统接口头；IAbilitySystemInterface（本类的接口）在这里
#include "AbilitySystemInterface.h"
// 引入模块化游戏状态头；AModularGameStateBase（本类的父类）在这里
#include "ModularGameState.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "LyraGameState.generated.h"

// 前置声明消息结构；第 57 / 62 行的形参类型
struct FLyraVerbMessage;

// 前置声明玩家状态；第 41 / 42 / 68 / 71 / 93 行的类型
class APlayerState;
// 前置声明能力系统组件；第 47 行的返回类型
class UAbilitySystemComponent;
// 前置声明 Lyra 能力系统组件；第 52 / 84 行的类型
class ULyraAbilitySystemComponent;
// 前置声明 Experience 管理器组件；第 80 行的类型（S08 第 5 轮已建）
class ULyraExperienceManagerComponent;
// 前置声明 UObject；★ 本文件其实用不到（源项目原文，照抄）
class UObject;
// 前置结构 FFrame；★ 本文件其实用不到（源项目原文，照抄）
struct FFrame;

/**
 * ALyraGameState
 *
 *	本项目使用的基础游戏状态类。
 */
// 声明为 UCLASS；★ Config = Game（与 S07 03 号、S07 05 号同款）
UCLASS(Config = Game)
// 继承模块化游戏状态 + 实现能力系统接口；★ 带 LYRAGAME_API
class LYRAGAME_API ALyraGameState : public AModularGameStateBase, public IAbilitySystemInterface
{
	// UHT 生成的样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:

	// 构造函数声明；形参带默认值 = FObjectInitializer::Get()
	ALyraGameState(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	//~AActor 接口
	// 覆写：组件初始化前
	virtual void PreInitializeComponents() override;
	// 覆写：组件初始化后
	virtual void PostInitializeComponents() override;
	// 覆写：结束播放
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	// 覆写：每帧更新
	virtual void Tick(float DeltaSeconds) override;
	//~AActor 接口结束

	//~AGameStateBase 接口
	// 覆写：加入一个玩家状态
	virtual void AddPlayerState(APlayerState* PlayerState) override;
	// 覆写：移除一个玩家状态
	virtual void RemovePlayerState(APlayerState* PlayerState) override;
	// 覆写：无缝切换地图时的检查点
	virtual void SeamlessTravelTransitionCheckpoint(bool bToTransitionMap) override;
	//~AGameStateBase 接口结束

	//~IAbilitySystemInterface 接口
	// 覆写：取能力系统组件（接口要求的方法）
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	//~IAbilitySystemInterface 接口结束

	// 取用于全局玩意（主要是 GameplayCue）的能力系统组件
	// ★ 函数体直接写在头文件里（内联）；Category 带引号且含竖线
	UFUNCTION(BlueprintCallable, Category = "Lyra|GameState")
	// 内联实现：直接 return AbilitySystemComponent
	ULyraAbilitySystemComponent* GetLyraAbilitySystemComponent() const { return AbilitySystemComponent; }

	// 发一条所有客户端（大概率）会收到的消息
	// （只用于「丢了也能忍」的客户端通知，比如淘汰 / 加入之类的消息）
	// ★ NetMulticast 多播 + Unreliable 不可靠
	UFUNCTION(NetMulticast, Unreliable, BlueprintCallable, Category = "Lyra|GameState")
	// 形参是值传递的 FLyraVerbMessage
	void MulticastMessageToClients(const FLyraVerbMessage Message);

	// 发一条所有客户端**保证**会收到的消息
	// （只用于「丢了就不能忍」的客户端通知）
	// ★ NetMulticast 多播 + Reliable 可靠
	UFUNCTION(NetMulticast, Reliable, BlueprintCallable, Category = "Lyra|GameState")
	// 形参是值传递的 FLyraVerbMessage
	void MulticastReliableMessageToClients(const FLyraVerbMessage Message);

	// 取服务器的 FPS（会复制给客户端）
	float GetServerFPS() const;

	// 标记「本地玩家状态正在录制回放」
	void SetRecorderPlayerState(APlayerState* NewPlayerState);

	// 取录制回放的玩家状态（有效时）
	APlayerState* GetRecorderPlayerState() const;

	// 回放玩家状态变化时调用的委托（★ 在类体里声明委托类型）
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnRecorderPlayerStateChanged, APlayerState*);
	// 字段本体：该委托的实例
	FOnRecorderPlayerStateChanged OnRecorderPlayerStateChangedEvent;

// 访问修饰符 private
private:
	// 负责加载与管理当前玩法 Experience（S08 第 5 轮的类）
	UPROPERTY()
	// 字段本体：Experience 管理器组件指针
	TObjectPtr<ULyraExperienceManagerComponent> ExperienceManagerComponent;

	// 用于全局玩意（主要是 GameplayCue）的能力系统组件子对象
	UPROPERTY(VisibleAnywhere, Category = "Lyra|GameState")
	// 字段本体：Lyra 能力系统组件指针
	TObjectPtr<ULyraAbilitySystemComponent> AbilitySystemComponent;

// 访问修饰符 protected
protected:
	// 服务器 FPS（会复制给客户端）
	UPROPERTY(Replicated)
	// 字段本体：float
	float ServerFPS;

	// 录制回放的玩家状态（用来选对要跟随的 Pawn）
	// 只在回放流里设置，正常不会被复制
	UPROPERTY(Transient, ReplicatedUsing = OnRep_RecorderPlayerState)
	// 字段本体：玩家状态指针
	TObjectPtr<APlayerState> RecorderPlayerState;

	// 反射标记：这是复制回调
	UFUNCTION()
	// 复制回调：RecorderPlayerState 变化时触发
	void OnRep_RecorderPlayerState();

};
```

---

## 二、`LyraGameState.cpp`（145 行代码 / 209 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraGameState.h"

// 引入 Lyra 能力系统组件头；ULyraAbilitySystemComponent 在这里
#include "AbilitySystem/LyraAbilitySystemComponent.h"
// 引入任务图接口头；GAverageFPS 相关 / 任务图
#include "Async/TaskGraphInterfaces.h"
// 引入玩法消息子系统头；UGameplayMessageSubsystem 在这里
#include "GameFramework/GameplayMessageSubsystem.h"
// 引入 Experience 管理器组件头（S08 第 5 轮已建）
#include "GameModes/LyraExperienceManagerComponent.h"
// 引入消息结构头；FLyraVerbMessage 在这里
#include "Messages/LyraVerbMessage.h"
// 引入 Lyra 玩家状态头；ALyraPlayerState 在这里
#include "Player/LyraPlayerState.h"
// 引入日志频道头；LogLyra 在这里
#include "LyraLogChannels.h"
// 引入网络头；DOREPLIFETIME / DOREPLIFETIME_CONDITION 需要
#include "Net/UnrealNetwork.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraGameState)

// 前置声明玩家状态（.h 里已有，这里再写一遍 —— 源项目原文）
class APlayerState;
// 前置声明生命周期属性
class FLifetimeProperty;

// 外部全局变量：引擎平均帧率
extern ENGINE_API float GAverageFPS;


// 构造函数：开 Tick + 建两个子对象（能力组件 / Experience 组件）
ALyraGameState::ALyraGameState(const FObjectInitializer& ObjectInitializer)
	// 初始化列表：转发给父类 AModularGameStateBase
	: Super(ObjectInitializer)
{
	// 每帧 Tick 打开
	PrimaryActorTick.bCanEverTick = true;
	// 创建时就开始 Tick
	PrimaryActorTick.bStartWithTickEnabled = true;

	// 用 ObjectInitializer 创建能力组件子对象
	AbilitySystemComponent = ObjectInitializer.CreateDefaultSubobject<ULyraAbilitySystemComponent>(this, TEXT("AbilitySystemComponent"));
	// 开启网络复制
	AbilitySystemComponent->SetIsReplicated(true);
	// 复制模式：Mixed（混合）
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

	// 创建 Experience 管理器组件子对象（★ 用的是 this->CreateDefaultSubobject，不是 ObjectInitializer）
	ExperienceManagerComponent = CreateDefaultSubobject<ULyraExperienceManagerComponent>(TEXT("ExperienceManagerComponent"));

	// 服务器 FPS 初始为 0
	ServerFPS = 0.0f;
}

// 覆写 PreInitializeComponents：只调父类
void ALyraGameState::PreInitializeComponents()
{
	// 调父类
	Super::PreInitializeComponents();
}

// 覆写 PostInitializeComponents：初始化能力组件
void ALyraGameState::PostInitializeComponents()
{
	// 先调父类
	Super::PostInitializeComponents();

	// 能力组件必须非空
	check(AbilitySystemComponent);
	// 初始化能力 Actor 信息（Owner 与 Avatar 都填 this）
	AbilitySystemComponent->InitAbilityActorInfo(/*Owner=*/ this, /*Avatar=*/ this);
}

// 覆写 GetAbilitySystemComponent：返回能力组件
UAbilitySystemComponent* ALyraGameState::GetAbilitySystemComponent() const
{
	// 返回能力组件
	return AbilitySystemComponent;
}

// 覆写 EndPlay：只调父类
void ALyraGameState::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// 先调父类
	Super::EndPlay(EndPlayReason);
}

// 覆写 AddPlayerState：只调父类
void ALyraGameState::AddPlayerState(APlayerState* PlayerState)
{
	// 调父类
	Super::AddPlayerState(PlayerState);
}

// 覆写 RemovePlayerState：只调父类
void ALyraGameState::RemovePlayerState(APlayerState* PlayerState)
{
	//@TODO: 目前这里不会被调用（只有「富」AGameMode 用它，AGameModeBase 不用）
	// 至少得把引擎代码注释一下，也许还要挪一挪
	// 调父类
	Super::RemovePlayerState(PlayerState);
}

// 覆写 SeamlessTravelTransitionCheckpoint：清理不活跃的与机器人玩家
void ALyraGameState::SeamlessTravelTransitionCheckpoint(bool bToTransitionMap)
{
	// 移除不活跃的和机器人
	for (int32 i = PlayerArray.Num() - 1; i >= 0; i--)
	{
		// 取第 i 个玩家状态
		APlayerState* PlayerState = PlayerArray[i];
		// 非空且（是机器人 或 不活跃）
		if (PlayerState && (PlayerState->IsABot() || PlayerState->IsInactive()))
		{
			// 移除它
			RemovePlayerState(PlayerState);
		}
	}
}

// 覆写 GetLifetimeReplicatedProps：登记两个复制属性
void ALyraGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	// 先调父类
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	// ServerFPS 正常复制
	DOREPLIFETIME(ThisClass, ServerFPS);
	// RecorderPlayerState 只在回放时复制
	DOREPLIFETIME_CONDITION(ThisClass, RecorderPlayerState, COND_ReplayOnly);
}

// 覆写 Tick：服务器每帧把平均帧率写进 ServerFPS
void ALyraGameState::Tick(float DeltaSeconds)
{
	// 先调父类
	Super::Tick(DeltaSeconds);

	// 服务器权威端才更新
	if (GetLocalRole() == ROLE_Authority)
	{
		// 把引擎平均帧率写进去
		ServerFPS = GAverageFPS;
	}
}

// 多播消息实现：客户端收到后广播到消息子系统
void ALyraGameState::MulticastMessageToClients_Implementation(const FLyraVerbMessage Message)
{
	// 只在客户端执行
	if (GetNetMode() == NM_Client)
	{
		// 往玩法消息子系统广播这条消息
		UGameplayMessageSubsystem::Get(this).BroadcastMessage(Message.Verb, Message);
	}
}

// 可靠多播消息实现：直接转调上面那个
void ALyraGameState::MulticastReliableMessageToClients_Implementation(const FLyraVerbMessage Message)
{
	// 直接调前一个实现
	MulticastMessageToClients_Implementation(Message);
}

// 取服务器 FPS
float ALyraGameState::GetServerFPS() const
{
	// 返回 ServerFPS
	return ServerFPS;
}

// 设置录制回放的玩家状态（只允许设一次）
void ALyraGameState::SetRecorderPlayerState(APlayerState* NewPlayerState)
{
	// 当前还没设过
	if (RecorderPlayerState == nullptr)
	{
		// 记下并手动调一次复制回调，让它做录制期初始化
		RecorderPlayerState = NewPlayerState;
		// 手动触发回调
		OnRep_RecorderPlayerState();
	}
	// 已经设过了
	else
	{
		// 打警告：本局游戏只应该在主用户上调用一次
		UE_LOG(LogLyra, Warning, TEXT("SetRecorderPlayerState was called on %s but should only be called once per game on the primary user"), *GetName());
	}
}

// 取录制回放的玩家状态
APlayerState* ALyraGameState::GetRecorderPlayerState() const
{
	// TODO: 也许为空时自动选一个？

	// 返回 RecorderPlayerState
	return RecorderPlayerState;
}

// 复制回调：广播给所有监听者
void ALyraGameState::OnRep_RecorderPlayerState()
{
	// 广播 RecorderPlayerState 给所有委托监听者
	OnRecorderPlayerStateChangedEvent.Broadcast(RecorderPlayerState);
}
```
---

## 本段新元素

### ① `AModularGameStateBase` 子类 + `IAbilitySystemInterface` 接口（`.h` 第 25 行）★

```cpp
class LYRAGAME_API ALyraGameState : public AModularGameStateBase, public IAbilitySystemInterface
```

```text
★ 全工程第一次继承 AModularGameStateBase（S01 插件的模块化游戏状态）

├─ 父类链：AModularGameStateBase → AGameStateBase → AInfo → AActor
├─ ★ 模块化：ModularGameplayActors 插件里的基类（S01 已建）
├─ 接口 IAbilitySystemInterface（GAS 的接口）：要求实现 GetAbilitySystemComponent()
│   → `.h` 第 47 行 override；`#include "AbilitySystemInterface.h"`
├─ 这与 S08 05 号的「多继承」同款（类 + 接口）
└─ ★ 带 LYRAGAME_API；UCLASS(Config = Game)（第 24 行，与 S07 03 / 05 号同款）
```

### ② 类体里声明委托（`.h` 第 74~75 行）★ 全工程首次

```cpp
DECLARE_MULTICAST_DELEGATE_OneParam(FOnRecorderPlayerStateChanged, APlayerState*);
FOnRecorderPlayerStateChanged OnRecorderPlayerStateChangedEvent;
```

```text
★ S08 05 号是在**文件作用域**（类外）声明委托；本轮**写在类体里**（public 区）

├─ 在类体里声明多播委托也是合法的（宏展开后就是一个类型定义）
├─ 委托参数：APlayerState*
├─ 立即定义成员：`FOnRecorderPlayerStateChanged OnRecorderPlayerStateChangedEvent;`
├─ 广播：`OnRecorderPlayerStateChangedEvent.Broadcast(RecorderPlayerState)`（.cpp 第 144 行）
└─ ★ 注意宏**末尾有分号**（第 74 行）
```

### ③ `UFUNCTION(NetMulticast, ...)`（`.h` 第 56 / 61 行）★ 全工程首次

```cpp
UFUNCTION(NetMulticast, Unreliable, BlueprintCallable, Category = "Lyra|GameState")
void MulticastMessageToClients(const FLyraVerbMessage Message);

UFUNCTION(NetMulticast, Reliable, BlueprintCallable, Category = "Lyra|GameState")
void MulticastReliableMessageToClients(const FLyraVerbMessage Message);
```

```text
★ 全工程第一次出现「网络多播 RPC」：

| 说明符 | 含义 |
|---|---|
| `NetMulticast` | 服务器调用 → 所有客户端都执行 |
| `Unreliable` | 不可靠（可能丢） |
| `Reliable` | 可靠（保证到） |

├─ ★ **形参按值传** `const FLyraVerbMessage Message`（不是 const&）—— 源项目原文
├─ ★ 实现里函数名要带 `_Implementation` 后缀（.cpp 第 103 / 111 行）
│   —— 这是 NetMulticast UFUNCTION 的规则
├─ ★ 这两个函数的 `_Implementation` 在 .h 里**不声明**（UHT 自动补）
└─ ★ Category 带引号且含竖线：`"Lyra|GameState"`
```

### ④ `GetLyraAbilitySystemComponent()` 内联在头里（`.h` 第 51~52 行）★

```cpp
UFUNCTION(BlueprintCallable, Category = "Lyra|GameState")
ULyraAbilitySystemComponent* GetLyraAbilitySystemComponent() const { return AbilitySystemComponent; }
```

```text
├─ ★ 第一次见到「函数体直接写在 .h 里的 UFUNCTION」
├─ 函数体只有一句 return（内联）
├─ 与 `.h` 第 47 行的 `GetAbilitySystemComponent()` 区别：
│   ├─ 47 行：接口要求，返回基类 UAbilitySystemComponent*，实现在 .cpp
│   └─ 52 行：返回具体类型 ULyraAbilitySystemComponent*，内联在 .h
└─ ★ 第 51 行 Category 里 `=` 两边有空格
```

### ⑤ 构造函数里两种创建子对象的写法（`.cpp` 第 28 / 32 行）★

```cpp
AbilitySystemComponent = ObjectInitializer.CreateDefaultSubobject<ULyraAbilitySystemComponent>(this, TEXT("AbilitySystemComponent"));
...
ExperienceManagerComponent = CreateDefaultSubobject<ULyraExperienceManagerComponent>(TEXT("ExperienceManagerComponent"));
```

```text
★ 同一构造函数里两种写法并存：

| 行 | 写法 | 实参 |
|---|---|---|
| 28 | `ObjectInitializer.CreateDefaultSubobject<T>(this, TEXT("..."))` | **显式传 this** |
| 32 | `CreateDefaultSubobject<T>(TEXT("..."))` | **不传 this**（隐式 this） |

├─ 两种都能用（一个是走 ObjectInitializer 成员，一个是 this 的成员函数）
├─ ★ 源项目原文 —— 照抄别统一
└─ 能力组件还要设置复制：`SetIsReplicated(true)` + `SetReplicationMode(EGameplayEffectReplicationMode::Mixed)`
```

### ⑥ `extern ENGINE_API float GAverageFPS;`（`.cpp` 第 19 行）★

```cpp
extern ENGINE_API float GAverageFPS;
```

```text
★ 全工程第一次出现 `extern` 声明引擎全局变量

├─ 引擎里的全局变量：平均帧率（每帧由引擎更新）
├─ `ENGINE_API`：它导出在引擎模块，不是本模块
├─ 用法：.cpp 第 99 行 `ServerFPS = GAverageFPS;`
└─ ★ 只在 .cpp 里声明（.h 里没有）
```

### ⑦ `DOREPLIFETIME_CONDITION`（`.cpp` 第 90 行）★

```cpp
DOREPLIFETIME(ThisClass, ServerFPS);
DOREPLIFETIME_CONDITION(ThisClass, RecorderPlayerState, COND_ReplayOnly);
```

```text
★ 对比 S08 05 号只有 `DOREPLIFETIME`，本轮多了条件版：

| 宏 | 含义 |
|---|---|
| `DOREPLIFETIME(类, 字段)` | 正常复制 |
| `DOREPLIFETIME_CONDITION(类, 字段, 条件)` | 满足条件才复制 |

├─ `COND_ReplayOnly`：只在回放时复制（对应 .h 第 91 行注释）
└─ 全工程首次出现
```

### ⑧ `UFUNCTION(NetMulticast, ...)` 的 `_Implementation` 后缀（`.cpp` 103 / 111）

```cpp
void ALyraGameState::MulticastMessageToClients_Implementation(const FLyraVerbMessage Message)
{
	if (GetNetMode() == NM_Client)
	{
		UGameplayMessageSubsystem::Get(this).BroadcastMessage(Message.Verb, Message);
	}
}
```

```text
├─ 所有 NetMulticast / Server / Client RPC 的实现在 .cpp 都带 `_Implementation` 后缀
├─ `.h` 里只声明不带后缀的名字，UHT 会生成带后缀的转发
├─ 第 107 行 `UGameplayMessageSubsystem::Get(this).BroadcastMessage(Message.Verb, Message)`：
│   把消息广播进消息子系统（S01 GameplayMessageRouter 插件）
└─ ★ 第 111 行的实现直接转调上面那个实现
```

### ⑨ `SetRecorderPlayerState` 手动调复制回调（`.cpp` 121~133）

```cpp
if (RecorderPlayerState == nullptr)
{
	RecorderPlayerState = NewPlayerState;
	OnRep_RecorderPlayerState();
}
else
{
	UE_LOG(LogLyra, Warning, TEXT("SetRecorderPlayerState was called on %s but should only be called once per game on the primary user"), *GetName());
}
```

```text
├─ 只在第一次设置时生效（之后打警告）
├─ ★ 手动调 `OnRep_RecorderPlayerState()`（复制回调）：让本地也走一遍同样的通知
└─ 与 S08 05 号的 `OnRep_CurrentExperience` 同款命名约定（`OnRep_` 前缀）
```

### ⑩ `SeamlessTravelTransitionCheckpoint` 倒序遍历删除（`.cpp` 72~83）

```cpp
for (int32 i = PlayerArray.Num() - 1; i >= 0; i--)
{
	APlayerState* PlayerState = PlayerArray[i];
	if (PlayerState && (PlayerState->IsABot() || PlayerState->IsInactive()))
	{
		RemovePlayerState(PlayerState);
	}
}
```

```text
├─ ★ **倒序遍历**（从后往前）—— 边遍历边删除的标准写法
├─ 判断：`IsABot() || IsInactive()`（机器人 或 不活跃）
├─ 调 `RemovePlayerState(...)`（本文件第 65 行那个覆写）
└─ ★ 顺带：`.cpp` 第 16~17 行重复前置声明 `APlayerState` / `FLifetimeProperty`（.h 里已有）
```

### ⑪ `.cpp` 第 16~17 行重复前置声明

```cpp
class APlayerState;
class FLifetimeProperty;
```

- `.h` 第 12 行已有 `class APlayerState;` —— `.cpp` 又写一遍（源项目原文）
- `FLifetimeProperty` 是新声明的

### ⑫ `.cpp` 第 21 行是**纯空行**（`.h` 里也没 Tab 空行）

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| `.h` 行数 | 代码 98 行 / 含注释 138 行 |
| `.cpp` 行数 | 代码 145 行 / 含注释 209 行 |
| `.h` 第 24 行 | `UCLASS(Config = Game)` |
| `.h` 第 25 行 | `class LYRAGAME_API ALyraGameState : public AModularGameStateBase, public IAbilitySystemInterface` |
| `.h` 第 31 行 | 构造函数带默认值 `= FObjectInitializer::Get()` |
| `.h` 第 52 行 | `GetLyraAbilitySystemComponent() const { return AbilitySystemComponent; }` —— **内联在头里** |
| `.h` 第 56 / 61 行 | `UFUNCTION(NetMulticast, Unreliable, ...)` / `UFUNCTION(NetMulticast, Reliable, ...)` |
| `.h` 第 57 / 62 行 | 形参**按值传** `const FLyraVerbMessage Message` |
| `.h` 第 74~75 行 | `DECLARE_MULTICAST_DELEGATE_OneParam(...)` 写在**类体里**（带分号）+ 委托成员 |
| `.h` 第 92 行 | `UPROPERTY(Transient, ReplicatedUsing = OnRep_RecorderPlayerState)` —— ★ 这里 `=` 两边**有空格**（对比 05 号的 `ReplicatedUsing=OnRep_CurrentExperience` **无空格**） |
| `.h` 第 87 行 | `UPROPERTY(Replicated)` |
| `.h` 第 79 / 83 行 | `UPROPERTY()` / `UPROPERTY(VisibleAnywhere, Category = "Lyra\|GameState")` |
| `.cpp` 第 19 行 | `extern ENGINE_API float GAverageFPS;` |
| `.cpp` 第 28 / 32 行 | 两种子对象创建写法并存（`ObjectInitializer.CreateDefaultSubobject` / `CreateDefaultSubobject`） |
| `.cpp` 第 30 行 | `SetReplicationMode(EGameplayEffectReplicationMode::Mixed);` |
| `.cpp` 第 47 行 | `InitAbilityActorInfo(/*Owner=*/ this, /*Avatar=*/ this);` |
| `.cpp` 第 90 行 | `DOREPLIFETIME_CONDITION(ThisClass, RecorderPlayerState, COND_ReplayOnly);` |
| `.cpp` 第 103 / 111 行 | `_Implementation` 后缀 |
| `.cpp` 第 75 行 | `for (int32 i = PlayerArray.Num() - 1; i >= 0; i--)` —— 倒序遍历 |
| `.cpp` 第 16~17 行 | 重复前置声明 `APlayerState` / `FLifetimeProperty` |
| `.cpp` 第 137 行 | `// TODO: Maybe auto select it if null?` 已译中文 |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraGameState.h:1-98`
- `E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraGameState.cpp:1-145`
- `AModularGameStateBase`：`ModularGameState.h`（S01 插件）
- `IAbilitySystemInterface`：`AbilitySystemInterface.h`
- `UGameplayMessageSubsystem`：`GameFramework/GameplayMessageSubsystem.h`（S01 插件）
- `ULyraAbilitySystemComponent`：**S10 才建**（`.cpp` 第 5 行 include → 现在编不过）
- `FLyraVerbMessage`：**S06 已建**（`Messages/LyraVerbMessage.h`）
- `ALyraPlayerState`：**S12 才建**（`.cpp` 第 10 行 include → 现在编不过）