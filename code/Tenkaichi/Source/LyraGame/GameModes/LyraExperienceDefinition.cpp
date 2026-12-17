// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraExperienceDefinition.h"
// 引入 GameFeature 动作基类头；第 24 / 28 / 71 行用到
#include "GameFeatureAction.h"

// 编辑器专属条件编译（DataValidation 头只在编辑器需要）
#if WITH_EDITOR
// 引入数据校验头；FDataValidationContext / EDataValidationResult 在这里
#include "Misc/DataValidation.h"
// 编辑器专属条件编译结束
#endif

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraExperienceDefinition)

// 定义本地化命名空间（LOCTEXT 宏需要）
#define LOCTEXT_NAMESPACE "LyraSystem"

// 构造函数：空实现
ULyraExperienceDefinition::ULyraExperienceDefinition()
{
}

// 编辑器专属条件编译
#if WITH_EDITOR
// 覆写 IsDataValid：校验 Actions 与继承链
EDataValidationResult ULyraExperienceDefinition::IsDataValid(FDataValidationContext& Context) const
{
	// 结果 = 父类校验结果 与 Valid 合并
	EDataValidationResult Result = CombineDataValidationResults(Super::IsDataValid(Context), EDataValidationResult::Valid);

	// 遍历 Actions 时的下标
	int32 EntryIndex = 0;
	// 遍历每个动作
	for (const UGameFeatureAction* Action : Actions)
	{
		// 动作非空
		if (Action)
		{
			// 让动作自己校验
			EDataValidationResult ChildResult = Action->IsDataValid(Context);
			// 合并子结果
			Result = CombineDataValidationResults(Result, ChildResult);
		}
		// 动作是空指针
		else
		{
			// 标为无效
			Result = EDataValidationResult::Invalid;
			// 加一条错误：Actions 第 {0} 项是空的
			Context.AddError(FText::Format(LOCTEXT("ActionEntryIsNull", "Null entry at index {0} in Actions"), FText::AsNumber(EntryIndex)));
		}

		// 下标 +1
		++EntryIndex;
	}

	// 确保用户没有「蓝图的蓝图」这样继承（蓝图层继承一次是允许的，不能继承两次）
	if (!GetClass()->IsNative())
	{
		// 取本类的父类
		const UClass* ParentClass = GetClass()->GetSuperClass();

		// 找原生的父类
		const UClass* FirstNativeParent = ParentClass;
		// 一路往上找，直到原生类或顶层
		while ((FirstNativeParent != nullptr) && !FirstNativeParent->IsNative())
		{
			// 再往上一层
			FirstNativeParent = FirstNativeParent->GetSuperClass();
		}

		// 找到的原生父类不是直接父类 → 说明中间隔了一层蓝图
		if (FirstNativeParent != ParentClass)
		{
			// 加错误：不支持「蓝图的蓝图」Experience，请改用 ActionSets 组合
			Context.AddError(FText::Format(LOCTEXT("ExperienceInheritenceIsUnsupported", "Blueprint subclasses of Blueprint experiences is not currently supported (use composition via ActionSets instead). Parent class was {0} but should be {1}."), 
				// 第 1 个实参：直接父类路径
				FText::AsCultureInvariant(GetPathNameSafe(ParentClass)),
				// 第 2 个实参：原生父类路径
				FText::AsCultureInvariant(GetPathNameSafe(FirstNativeParent))
			// 第 54 行开始的 FText::Format 调用结束
			));
			// 标为无效
			Result = EDataValidationResult::Invalid;
		}
	}

	// 返回校验结果
	return Result;
}
// 编辑器专属条件编译结束
#endif

// 仅编辑器数据条件编译
#if WITH_EDITORONLY_DATA
// 覆写 UpdateAssetBundleData：把每个动作的额外 Bundle 数据加进来
void ULyraExperienceDefinition::UpdateAssetBundleData()
{
	// 先调父类
	Super::UpdateAssetBundleData();

	// 遍历每个动作
	for (UGameFeatureAction* Action : Actions)
	{
		// 动作非空
		if (Action)
		{
			// 把动作的额外 Bundle 数据加进本资产的 AssetBundleData
			Action->AddAdditionalAssetBundleData(AssetBundleData);
		}
	}
}
// 仅编辑器数据条件编译结束（带注释版）
#endif // WITH_EDITORONLY_DATA

// 取消本地化命名空间宏
#undef LOCTEXT_NAMESPACE