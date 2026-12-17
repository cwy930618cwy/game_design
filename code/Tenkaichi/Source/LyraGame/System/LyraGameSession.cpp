// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraGameSession.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraGameSession)


// 构造函数：转发 ObjectInitializer 给父类
ALyraGameSession::ALyraGameSession(const FObjectInitializer& ObjectInitializer)
	// 初始化列表：转发给父类 AGameSession
	: Super(ObjectInitializer)
{
}

// 覆写 ProcessAutoLogin：直接返回 true（登录交给 GameMode 做）
bool ALyraGameSession::ProcessAutoLogin()
{
	// 这其实是在 LyraGameMode::TryDedicatedServerLogin 里处理的
	return true;
}

// 覆写 HandleMatchHasStarted：只调父类
void ALyraGameSession::HandleMatchHasStarted()
{
	// 调父类的同名函数
	Super::HandleMatchHasStarted();
}

// 覆写 HandleMatchHasEnded：只调父类
void ALyraGameSession::HandleMatchHasEnded()
{
	// 调父类的同名函数
	Super::HandleMatchHasEnded();
}