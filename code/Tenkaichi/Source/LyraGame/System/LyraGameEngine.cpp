// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraGameEngine.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraGameEngine)

// 前置声明引擎主循环接口（.h 里已经声明过，这里重复一次 —— 源项目原文）
class IEngineLoop;


// 构造函数：转发 ObjectInitializer 给父类
ULyraGameEngine::ULyraGameEngine(const FObjectInitializer& ObjectInitializer)
	// 初始化列表：转发给父类 UGameEngine
	: Super(ObjectInitializer)
{
}

// 覆写 Init：只调父类
void ULyraGameEngine::Init(IEngineLoop* InEngineLoop)
{
	// 把主循环接口原样传给父类
	Super::Init(InEngineLoop);
}