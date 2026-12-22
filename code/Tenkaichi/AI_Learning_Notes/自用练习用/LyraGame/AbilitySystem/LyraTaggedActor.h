// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止重复定义
#pragma once

// 引入 Actor 基类；AActor 在这里
#include "GameFramework/Actor.h"
// 引入标签资产接口；IGameplayTagAssetInterface 在这里（引擎 GameplayTags 模块）
#include "GameplayTagAssetInterface.h"
// 引入标签容器；FGameplayTagContainer 在这里
#include "GameplayTagContainer.h"

// UHT 生成的反射代码；★ 必须是最后一个 include
#include "LyraTaggedActor.generated.h"

// 一个实现了「标签资产接口」的 Actor
// 声明这是一个 UCLASS；空括号表示不额外加说明符
UCLASS()
// ★ 第一个 AActor 子类；★ 第一次多继承：主基类 AActor + 引擎现成接口
// ★ 注意用的是 GENERATED_BODY()，不是 15 号那两个接口专用宏
class ALyraTaggedActor : public AActor, public IGameplayTagAssetInterface
{
	// UHT 生成的样板代码
	GENERATED_BODY()

public:

	// 构造函数；★ 默认参数 = FObjectInitializer::Get() 只写在 .h，.cpp 不重复
	ALyraTaggedActor(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	//~IGameplayTagAssetInterface 接口开始
	// 接口唯一必须实现的虚函数；形参是非 const 引用，函数往里填标签，末尾 const
	virtual void GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const override;
	//~IGameplayTagAssetInterface 接口结束

	//~UObject 接口开始
// 编辑器专属：CanEditChange 与 FProperty 在打包构建里不存在，必须包条件编译
#if WITH_EDITOR
	// 编辑器里问「这个属性能不能改」；用来禁掉 AActor 原生的 Tags 字段
	virtual bool CanEditChange(const FProperty* InProperty) const override;
#endif
	//~UObject 接口结束

protected:
	// 与本 Actor 相关联的玩法标签
	// ★ EditAnywhere 可编辑、BlueprintReadOnly 蓝图只读（对比 14 号 BlueprintReadWrite）、Category=Actor
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Actor)
	FGameplayTagContainer StaticGameplayTags;
};