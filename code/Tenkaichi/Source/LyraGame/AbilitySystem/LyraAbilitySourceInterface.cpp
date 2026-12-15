// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraAbilitySourceInterface.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraAbilitySourceInterface)

// ★ 构造的是 U 类（壳），不是 I 类 —— I 类是纯虚抽象类，没有构造函数
// ★ 形参是 UE 的对象构造标准写法，可传初始值 / 替换子对象
// 函数体为空；★ { 与 } 紧邻写在同一行（源项目原文）
ULyraAbilitySourceInterface::ULyraAbilitySourceInterface(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{}