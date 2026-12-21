// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraPawnData.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraPawnData)

// 构造函数实现；把 ObjectInitializer 原样交给父类
ULyraPawnData::ULyraPawnData(const FObjectInitializer& ObjectInitializer)
	// 初始化列表：调用父类构造函数并传入 ObjectInitializer
	: Super(ObjectInitializer)
{
	// // 默认 Pawn 类置空
	// PawnClass = nullptr;
	// // 默认输入配置置空
	// InputConfig = nullptr;
	// // 默认相机模式置空
	// DefaultCameraMode = nullptr;
}