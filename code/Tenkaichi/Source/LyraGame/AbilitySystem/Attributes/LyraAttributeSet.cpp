// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraAttributeSet.h"

// 引入 Lyra 能力系统组件头；ULyraAbilitySystemComponent 完整定义在这里
#include "AbilitySystem/LyraAbilitySystemComponent.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraAttributeSet)

// 前置声明世界类
class UWorld;


// 构造函数：空实现
ULyraAttributeSet::ULyraAttributeSet()
{
}

// 覆写 GetWorld：取外层对象的 World
UWorld* ULyraAttributeSet::GetWorld() const
{
	// 取外层对象（属性集一般挂在 ASC / 角色上）
	const UObject* Outer = GetOuter();
	// 外层对象必须存在
	check(Outer);

	// 用外层对象的 GetWorld
	return Outer->GetWorld();
}

// 取所属的 Lyra 能力系统组件（把基类结果 Cast 成本类）
ULyraAbilitySystemComponent* ULyraAttributeSet::GetLyraAbilitySystemComponent() const
{
	// GetOwningAbilitySystemComponent 给的是基类指针，再 Cast 成 ULyraAbilitySystemComponent
	return Cast<ULyraAbilitySystemComponent>(GetOwningAbilitySystemComponent());
}