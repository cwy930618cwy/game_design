// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraCosmeticAnimationTypes.h"

// 引入动画实例完整定义；TSubclassOf<UAnimInstance> 的用法与第 21 行比较需要
#include "Animation/AnimInstance.h"
// 引入骨骼网格体完整定义；第 39 行 Rule.Mesh != nullptr 与第 47 行返回需要
#include "Engine/SkeletalMesh.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraCosmeticAnimationTypes)

// 从层规则里挑出最合适的动画层
TSubclassOf<UAnimInstance> FLyraAnimLayerSelectionSet::SelectBestLayer(const FGameplayTagContainer& CosmeticTags) const
{
	// 遍历所有规则（★ const 引用，不拷贝）
	for (const FLyraAnimLayerSelectionEntry& Rule : LayerRules)
	{
		// 两个条件同时满足才算匹配：Layer 不为空 && 标签全包含
		if ((Rule.Layer != nullptr) && CosmeticTags.HasAll(Rule.RequiredTags))
		{
			// 第一条匹配的直接返回（后面的不再看）
			return Rule.Layer;
		}
	}

	// 一条都没匹配上 → 返回兜底默认层
	return DefaultLayer;
}

// 从体型规则里挑出最合适的骨骼网格体
USkeletalMesh* FLyraAnimBodyStyleSelectionSet::SelectBestBodyStyle(const FGameplayTagContainer& CosmeticTags) const
{
	// 遍历所有规则
	for (const FLyraAnimBodyStyleSelectionEntry& Rule : MeshRules)
	{
		// 两个条件同时满足：Mesh 不为空 && 标签全包含
		if ((Rule.Mesh != nullptr) && CosmeticTags.HasAll(Rule.RequiredTags))
		{
			// 第一条匹配的直接返回
			return Rule.Mesh;
		}
	}

	// 一条都没匹配上 → 返回兜底默认网格体
	return DefaultMesh;
}