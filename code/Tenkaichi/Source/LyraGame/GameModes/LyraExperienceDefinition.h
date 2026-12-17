// 版权声明：Epic Games 保留所有权利

// 只编译一次
#pragma once

// 引入数据资产头；UPrimaryDataAsset（本类的父类）在这里
#include "Engine/DataAsset.h"
// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "LyraExperienceDefinition.generated.h"

// 前置声明 GameFeature 动作基类；第 47 行的数组元素类型
class UGameFeatureAction;
// 前置声明 Pawn 配置数据；第 43 行的 TObjectPtr 模板实参
class ULyraPawnData;
// 前置声明 Experience 动作集合；第 51 行的数组元素类型
class ULyraExperienceActionSet;

/**
 * 一个 Experience（一局玩法）的定义
 */
// 声明为 UCLASS；★ BlueprintType 允许蓝图当变量类型，Const 表示数据资产不可改
UCLASS(BlueprintType, Const)
// 继承主数据资产；★ 没有 LYRAGAME_API
class ULyraExperienceDefinition : public UPrimaryDataAsset
{
	// UHT 生成的样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:
	// 构造函数声明；实现在 .cpp 第 14~16 行（空实现）
	ULyraExperienceDefinition();

	//~UObject 接口
// 编辑器专属条件编译（IsDataValid 只在编辑器有）
#if WITH_EDITOR
	// 覆写：数据校验（编辑器里校验这个资产是否合法）
	virtual EDataValidationResult IsDataValid(class FDataValidationContext& Context) const override;
// 编辑器专属条件编译结束
#endif
	//~UObject 接口结束

	//~UPrimaryDataAsset 接口
// 仅编辑器数据条件编译（UpdateAssetBundleData 只在编辑器数据里）
#if WITH_EDITORONLY_DATA
	// 覆写：更新资产的 Bundle 数据（编辑器烘焙时收集依赖）
	virtual void UpdateAssetBundleData() override;
// 仅编辑器数据条件编译结束
#endif
	//~UPrimaryDataAsset 接口结束

// 访问修饰符 public（第二次出现 —— 源项目原文）
public:
	// 这个 Experience 想要激活的 Game Feature 插件列表
	// ★ 注意 Category = Gameplay 等号两边有空格
	UPROPERTY(EditDefaultsOnly, Category = Gameplay)
	// 字段本体：插件名字符串数组
	TArray<FString> GameFeaturesToEnable;

	/** 玩家出生时用的默认 Pawn 类 */
	// ★ 源项目留的 TODO（注释保留英文）
	//@TODO: Make soft?
	// 声明成可编辑属性（默认值可编辑，分类 Gameplay）
	UPROPERTY(EditDefaultsOnly, Category=Gameplay)
	// 字段本体：指向 const ULyraPawnData 的对象指针
	TObjectPtr<const ULyraPawnData> DefaultPawnData;

	// 这个 Experience 加载 / 激活 / 停用 / 卸载时要执行的动作列表
	// ★ Instanced：数组里的对象随本资产内联保存（不共享）
	UPROPERTY(EditDefaultsOnly, Instanced, Category="Actions")
	// 字段本体：GameFeature 动作指针数组
	TArray<TObjectPtr<UGameFeatureAction>> Actions;

	// 要组合进本 Experience 的额外动作集合列表
	UPROPERTY(EditDefaultsOnly, Category=Gameplay)
	// 字段本体：Experience 动作集合指针数组
	TArray<TObjectPtr<ULyraExperienceActionSet>> ActionSets;
};