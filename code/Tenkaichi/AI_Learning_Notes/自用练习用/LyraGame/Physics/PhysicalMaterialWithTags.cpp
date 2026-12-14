// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "PhysicalMaterialWithTags.h"

// UE5 新特性：把 UHT 为本文件生成的反射代码内联进来
// 参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(PhysicalMaterialWithTags)

// 构造函数实现；把 ObjectInitializer 原样交给父类 UPhysicalMaterial
// 函数体为空：本类没有任何需要在构造时初始化的东西
UPhysicalMaterialWithTags::UPhysicalMaterialWithTags(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}