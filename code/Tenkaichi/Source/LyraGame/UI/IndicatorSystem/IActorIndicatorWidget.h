// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致重复定义
#pragma once

// 引入引擎基础类型
#include "CoreMinimal.h"
// 引入 UObject 宏头文件；UCLASS / UINTERFACE / UFUNCTION 等宏定义在这里
// ★ 源项目显式写了这一行（多数文件靠 CoreMinimal 间接带进，不单独写）
#include "UObject/ObjectMacros.h"
// 引入接口基础设施；UInterface 与两个 GENERATED_BODY 的接口语义在这里
#include "UObject/Interface.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字必须与 .h 同名
// ★ 注意生成名用的是**文件名** IActorIndicatorWidget，不是类名
#include "IActorIndicatorWidget.generated.h"

// 前置声明 Actor；本文件其实没用到它，源项目原文保留
class AActor;
// 前置声明指示器描述符；第 42 / 46 行形参 UIndicatorDescriptor* 只用指针，前置声明够
class UIndicatorDescriptor;

// 声明 UINTERFACE 并带 BlueprintType；★ 与 23 号同款说明符（蓝图可用这个接口）
UINTERFACE(BlueprintType)
// U 类（壳）；★ 带 LYRAGAME_API 导出宏 —— 全工程第一次 U 类带导出宏（22 号是 I 类带）
// ★ 继承 UInterface（不继承任何引擎接口）
class LYRAGAME_API UIndicatorWidgetInterface : public UInterface
{
	// ★ 新写法宏（与 19/20/23 号一致）
	GENERATED_BODY()
};

// I 类（本体）；★ 不继承任何东西；★ 没有 LYRAGAME_API
// ★ 类名与上面的 U 类只差首字母，其余必须一致
class IIndicatorWidgetInterface
{
	// ★ 新写法宏（与 19/20/23 号一致）；★ 注意 I 类**没有** LYRAGAME_API
	GENERATED_BODY()

public:
	// 声明为蓝图可重写的原生事件；★ Category = "Indicator"（等号两边有空格）
	// ★ BlueprintNativeEvent = C++ 提供 _Implementation 默认实现，蓝图可以覆写它
	// ★ 注意声明里**不写 virtual**（UFUNCTION 宏自己会生成虚函数）
	UFUNCTION(BlueprintNativeEvent, Category = "Indicator")
	// 把指示器描述符绑定到这个控件上；形参是**非 const** 指针
	void BindIndicator(UIndicatorDescriptor* Indicator);

	// 第二个蓝图可重写事件；★ 声明符与上面逐字相同
	UFUNCTION(BlueprintNativeEvent, Category = "Indicator")
	// 解除绑定；★ 形参是 **const** 指针（与上面那个不同）
	// ★ 同样不写 virtual，同样没有 = 0
	void UnbindIndicator(const UIndicatorDescriptor* Indicator);
};