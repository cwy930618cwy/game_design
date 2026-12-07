// 引入本模块的日志频道头文件；4 个频道的声明和函数声明都在这里
#include "LyraLogChannels.h"
// 引入 Actor 头文件；Cast<AActor>、GetLocalRole()、UActorComponent 都需要它
#include "GameFramework/Actor.h"

// 定义日志频道 LogLyra；与头文件里的 DECLARE_LOG_CATEGORY_EXTERN 配对，真正创建变量
DEFINE_LOG_CATEGORY(LogLyra);
// 定义日志频道 LogLyraExperience；Experience 系统专用
DEFINE_LOG_CATEGORY(LogLyraExperience);
// 定义日志频道 LogLyraAbilitySystem；GAS 专用
DEFINE_LOG_CATEGORY(LogLyraAbilitySystem);
// 定义日志频道 LogLyraTeams；队伍系统专用
DEFINE_LOG_CATEGORY(LogLyraTeams);

// 实现工具函数：根据传入对象返回「Server」/「Client」/ 编辑器上下文 / 空标记
// 参数 ContextObject 来自头文件声明，默认 nullptr
FString GetClientServerContextString(UObject* ContextObject)
{
	// 局部变量：先假定没有网络角色
	ENetRole Role = ROLE_None;

	// 情况一：传进来的是 Actor，取它的本地角色
	if (AActor* Actor = Cast<AActor>(ContextObject))
	{
		// GetLocalRole：服务端是 ROLE_Authority，客户端是 AutonomousProxy / SimulatedProxy
		Role = Actor->GetLocalRole();
	}
	// 情况二：传进来的是组件，取它 Owner 的角色
	else if (UActorComponent* Component = Cast<UActorComponent>(ContextObject))
	{
		// GetOwnerRole：转发到 Owner Actor 的 GetLocalRole
		Role = Component->GetOwnerRole();
	}

	// 拿到了角色（不是 ROLE_None）才开始判断服务端/客户端
	if (Role != ROLE_None)
	{
		// ROLE_Authority 就是服务端；其余（AutonomousProxy / SimulatedProxy）都是客户端
		return (Role == ROLE_Authority) ? TEXT("Server") : TEXT("Client");
	}
	// 没拿到角色，但当前在编辑器里跑（PIE）
	else
	{
// 编辑器专属代码：打包后这段被预处理器整段剔除
#if WITH_EDITOR
		// GIsEditor：是否处于编辑器进程
		if (GIsEditor)
		{
			// 声明外部全局变量；引擎定义的 PIE 上下文串，形如 "[Client 1]" / "[Server]"
			extern ENGINE_API FString GPlayInEditorContextString;
			// 直接返回它
			return GPlayInEditorContextString;
		}
#endif
	}

	// 兜底：既没有网络角色，也不在编辑器 → 返回空标记
	return TEXT("[]");
}