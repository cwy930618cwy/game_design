// 版权声明：Epic Games 保留所有权利

// 只编译一次
#pragma once

// 引入数据资产头；UPrimaryDataAsset（本类的父类）在这里
#include "Engine/DataAsset.h"
// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "LyraExperienceActionSet.generated.h"

// 前置声明 GameFeature 动作基类；第 36 行的数组元素类型
class UGameFeatureAction;

/**
 * 进入某个 Experience 时要执行的一组动作的定义
 */
// 声明为 UCLASS；★ BlueprintType 可当蓝图变量，NotBlueprintable 禁止拿它派生蓝图子类
UCLASS(BlueprintType, NotBlueprintable)
// 继承主数据资产；★ 没有 LYRAGAME_API
class ULyraExperienceActionSet : public UPrimaryDataAsset
{
	// UHT 生成的样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:
	// 构造函数声明；实现在 .cpp 第 14~16 行（空实现）
	ULyraExperienceActionSet();

	//~UObject 接口
// 编辑器专属条件编译（IsDataValid 只在编辑器有）
#if WITH_EDITOR
	// 覆写：数据校验（与 01 号同款）
	virtual EDataValidationResult IsDataValid(class FDataValidationContext& Context) const override;
// 编辑器专属条件编译结束
#endif
	//~UObject 接口结束

	//~UPrimaryDataAsset 接口
// 仅编辑器数据条件编译（UpdateAssetBundleData 只在编辑器数据里）
#if WITH_EDITORONLY_DATA
	// 覆写：更新资产的 Bundle 数据（与 01 号同款）
	virtual void UpdateAssetBundleData() override;
// 仅编辑器数据条件编译结束
#endif
	//~UPrimaryDataAsset 接口结束

// 访问修饰符 public（第二次出现 —— 源项目原文）
public:
	// 这个 Experience 加载 / 激活 / 停用 / 卸载时要执行的动作列表
	// ★ EditAnywhere（对比 01 号的 EditDefaultsOnly）；Category 带引号且含空格
	UPROPERTY(EditAnywhere, Instanced, Category="Actions to Perform")
	// 字段本体：GameFeature 动作指针数组
	TArray<TObjectPtr<UGameFeatureAction>> Actions;

	// 这个 Experience 想要激活的 Game Feature 插件列表
	// ★ Category 带引号且含空格
	UPROPERTY(EditAnywhere, Category="Feature Dependencies")
	// 字段本体：插件名字符串数组
	TArray<FString> GameFeaturesToEnable;
};