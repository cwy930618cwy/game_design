// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "Teams/LyraTeamAgentInterface.h"

// 引入日志频道头文件；UE_LOG(LogLyraTeams, ...) 需要（S00 已建）
#include "LyraLogChannels.h"
// 引入 TScriptInterface 完整定义；GetObject() / GetInterface() 需要
#include "UObject/ScriptInterface.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraTeamAgentInterface)

// U 类构造函数实现（与 15 号同款）；转发给父类 UGenericTeamAgentInterface
ULyraTeamAgentInterface::ULyraTeamAgentInterface(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

// 静态函数实现：只有新旧队伍不同才广播
void ILyraTeamAgentInterface::ConditionalBroadcastTeamChanged(TScriptInterface<ILyraTeamAgentInterface> This, FGenericTeamId OldTeamID, FGenericTeamId NewTeamID)
{
	// 只有队伍真的变了才往下走
	if (OldTeamID != NewTeamID)
	{
		// 【注意】本行行尾有一个空格（源项目原文，别删）
		const int32 OldTeamIndex = GenericTeamIdToInteger(OldTeamID); 
		const int32 NewTeamIndex = GenericTeamIdToInteger(NewTeamID);

		// 取出 TScriptInterface 里的 UObject 指针
		UObject* ThisObj = This.GetObject();
		// Verbose 级别日志：客户端/服务端前缀 + 对象路径 + 新队伍号
		UE_LOG(LogLyraTeams, Verbose, TEXT("[%s] %s assigned team %d"), *GetClientServerContextString(ThisObj), *GetPathNameSafe(ThisObj), NewTeamIndex);

		// 取接口指针 → 取委托并断言非空 → 广播
		This.GetInterface()->GetTeamChangedDelegateChecked().Broadcast(ThisObj, OldTeamIndex, NewTeamIndex);
	}
}