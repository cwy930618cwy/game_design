// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraActorUtilities.h"

// 引入 Actor.h；AActor 与 UActorComponent 的完整定义在这里，Cast 与 GetNetMode 都需要
#include "GameFramework/Actor.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraActorUtilities)

// 实现头文件第 60 行声明的静态函数
EBlueprintExposedNetMode ULyraActorUtilities::SwitchOnNetMode(const UObject* WorldContextObject)
{
	// 局部变量：网络模式先按单机兜底
	ENetMode NetMode = NM_Standalone;
	// 沿 Outer 链往上爬，找一个能拿到网络模式的对象
	// ★ 源项目 bug：下面两个 Cast 用的是 WorldContextObject 而不是 TestObject，照抄
	for (const UObject* TestObject = WorldContextObject; TestObject != nullptr; TestObject = TestObject->GetOuter())
	{
		// 如果是 ActorComponent，就用它自己的网络模式
		if (const UActorComponent* Component = Cast<const UActorComponent>(WorldContextObject))
		{
			// 记下网络模式
			NetMode = Component->GetNetMode();
			// 找到就退出循环
			break;
		}
		// 如果是 Actor，就用它自己的网络模式
		else if (const AActor* Actor = Cast<const AActor>(WorldContextObject))
		{
			// 记下网络模式
			NetMode = Actor->GetNetMode();
			// 找到就退出循环
			break;
		}
	}

	// 把引擎的 ENetMode 翻译成蓝图可见的 EBlueprintExposedNetMode
	switch (NetMode)
	{
	// 网络客户端
	case NM_Client:
		return EBlueprintExposedNetMode::Client;
	// 单机
	case NM_Standalone:
		return EBlueprintExposedNetMode::Standalone;
	// 专用服务器
	case NM_DedicatedServer:
		return EBlueprintExposedNetMode::DedicatedServer;
	// 监听服务器
	case NM_ListenServer:
		return EBlueprintExposedNetMode::ListenServer;
	// 其余情况（理论上不会出现）
	default:
		// 断言失败并打日志，方便开发期发现问题
		ensure(false);
		// 兜底返回单机，避免未定义行为
		return EBlueprintExposedNetMode::Standalone;
	}
}