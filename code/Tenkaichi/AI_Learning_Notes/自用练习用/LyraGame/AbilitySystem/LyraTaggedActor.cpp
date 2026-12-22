// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraTaggedActor.h"
// 引入属性反射头文件；FProperty 的完整定义在这里（InProperty->GetFName() 需要）
// ★ 源项目里这两个 include 挨着写，中间没有空行
#include "UObject/UnrealType.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraTaggedActor)

// 构造函数实现；★ .cpp 里形参不重复写 = FObjectInitializer::Get()
ALyraTaggedActor::ALyraTaggedActor(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

// 把本 Actor 的标签追加到调用方给的容器里
void ALyraTaggedActor::GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const
{
	// ★ AppendTags 是「追加」不是「覆盖」：调用方容器里已有的标签会保留
	TagContainer.AppendTags(StaticGameplayTags);
}

// 编辑器专属实现；★ 与 .h 里的 #if WITH_EDITOR 成对出现
#if WITH_EDITOR
bool ALyraTaggedActor::CanEditChange(const FProperty* InProperty) const
{
	// 禁止编辑另一个标签属性（AActor 原生的 Tags 字段）
	// 强制所有标签走 StaticGameplayTags，避免两套标签体系混用
	if (InProperty->GetFName() == GET_MEMBER_NAME_CHECKED(AActor, Tags))
	{
		return false;
	}

	// 其他属性交给父类正常判断
	return Super::CanEditChange(InProperty);
}
#endif