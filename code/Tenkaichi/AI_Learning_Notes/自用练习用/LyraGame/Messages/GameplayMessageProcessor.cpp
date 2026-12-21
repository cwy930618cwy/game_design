// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "GameplayMessageProcessor.h"

// 引入 World；GetWorld() 与 GetGameState() 需要
#include "Engine/World.h"
// 引入 GameState 基类；GetServerWorldTimeSeconds() 需要
#include "GameFramework/GameStateBase.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(GameplayMessageProcessor)

// 组件开始运行
void UGameplayMessageProcessor::BeginPlay()
{
	// 先调父类，保证组件自身初始化完成
	Super::BeginPlay();

	// 调虚钩子，派生类在这里注册订阅
	StartListening();
}

// 组件停止
void UGameplayMessageProcessor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// 先调父类
	Super::EndPlay(EndPlayReason);

	// 调虚钩子，派生类在这里做自己的清理
	StopListening();

	// Remove any listener handles
	// 统一退订本组件注册的所有监听，避免消息来时组件已销毁导致崩溃
	UGameplayMessageSubsystem& MessageSubsystem = UGameplayMessageSubsystem::Get(this);
	// 遍历所有句柄逐个退订
	for (FGameplayMessageListenerHandle& Handle : ListenerHandles)
	{
		// 从子系统注销该监听
		MessageSubsystem.UnregisterListener(Handle);
	}
	// 清空数组；Empty 保留已分配的容量以便复用
	ListenerHandles.Empty();
}

// 基类空实现；派生类重写
void UGameplayMessageProcessor::StartListening()
{

}

// 基类空实现；派生类重写
void UGameplayMessageProcessor::StopListening()
{
}

// 把句柄存进数组
void UGameplayMessageProcessor::AddListenerHandle(FGameplayMessageListenerHandle&& Handle)
{
	// MoveTemp 把临时对象的内部资源直接转过来，避免拷贝
	ListenerHandles.Add(MoveTemp(Handle));
}

// 取服务器世界时间
double UGameplayMessageProcessor::GetServerTime() const
{
	// 局部变量：从 World 取 GameState
	if (AGameStateBase* GameState = GetWorld()->GetGameState())
	{
		// 服务器世界时间（秒），所有客户端与服务端同步的同一个时钟
		return GameState->GetServerWorldTimeSeconds();
	}
	else
	{
		// 拿不到 GameState 时返回 0，避免未定义行为
		return 0.0;
	}
}