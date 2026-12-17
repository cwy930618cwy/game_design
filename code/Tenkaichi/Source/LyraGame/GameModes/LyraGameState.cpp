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