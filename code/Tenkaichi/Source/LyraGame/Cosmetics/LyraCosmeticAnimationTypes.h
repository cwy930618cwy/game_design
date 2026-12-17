// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致重复定义
#pragma once

// 引入 GameplayTags 的标签容器；FGameplayTagContainer 在这里
// ★ 注意本文件**没有** include CoreMinimal.h（对比 25 号）—— 源项目原文如此
#include "GameplayTagContainer.h"
// 引入 TSubclassOf 模板；TSubclassOf<UAnimInstance> 用到
#include "Templates/SubclassOf.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字必须与 .h 同名
#include "LyraCosmeticAnimationTypes.generated.h"

// 前置声明动画实例；TSubclassOf<UAnimInstance> 的模板参数
class UAnimInstance;
// 前置声明物理资产；第 103 行 TObjectPtr<UPhysicsAsset> 用到
class UPhysicsAsset;
// 前置声明骨骼网格体；第 76 / 98 行 TObjectPtr<USkeletalMesh> 用到
class USkeletalMesh;

//////////////////////////////////////////////////////////////////////

// 声明为蓝图可见结构体
USTRUCT(BlueprintType)
// 一条「动画层选择规则」：条件是什么 + 满足后用哪个动画层
struct FLyraAnimLayerSelectionEntry
{
	// UHT 生成的样板代码
	GENERATED_BODY()

	// 标签匹配时应用的动画层
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UAnimInstance> Layer;

	// 需要的 Cosmetic 标签（必须**全部**存在才算匹配）
	// ★ 有 meta=(Categories="Cosmetic") —— 编辑器里只列出 Cosmetic 分类的标签
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(Categories="Cosmetic"))
	FGameplayTagContainer RequiredTags;
};

// 声明为蓝图可见结构体
USTRUCT(BlueprintType)
// 一套「动画层选择规则表」：一串规则 + 兜底默认值
struct FLyraAnimLayerSelectionSet
{
	// UHT 生成的样板代码
	GENERATED_BODY()
		
	// 要应用的层规则列表；第一条匹配的会被采用
	// ★ 有 meta=(TitleProperty=Layer) —— 编辑器里每行显示 Layer 列名
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(TitleProperty=Layer))
	TArray<FLyraAnimLayerSelectionEntry> LayerRules;

	// 所有 LayerRules 都没匹配上时使用的层
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UAnimInstance> DefaultLayer;

	// 根据规则挑出最合适的动画层；实现在 .cpp 第 15~29 行
	TSubclassOf<UAnimInstance> SelectBestLayer(const FGameplayTagContainer& CosmeticTags) const;
};

//////////////////////////////////////////////////////////////////////

// 声明为蓝图可见结构体
USTRUCT(BlueprintType)
// 一条「体型选择规则」：条件是什么 + 满足后用哪个网格体
struct FLyraAnimBodyStyleSelectionEntry
{
	// UHT 生成的样板代码
	GENERATED_BODY()

	// 标签匹配时应用的网格体（骨架）
	// ★ 类型是 TObjectPtr<USkeletalMesh>（硬对象引用）不是 TSubclassOf
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<USkeletalMesh> Mesh = nullptr;

	// 需要的 Cosmetic 标签（必须**全部**存在才算匹配）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(Categories="Cosmetic"))
	FGameplayTagContainer RequiredTags;
};

// 声明为蓝图可见结构体
USTRUCT(BlueprintType)
// 一套「体型选择规则表」：一串规则 + 兜底默认网格 + 强制物理资产
struct FLyraAnimBodyStyleSelectionSet
{
	// UHT 生成的样板代码
	GENERATED_BODY()
		
	// 要应用的网格体规则列表；第一条匹配的会被采用
	// ★ 有 meta=(TitleProperty=Mesh) —— 编辑器里每行显示 Mesh 列名
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(TitleProperty=Mesh))
	TArray<FLyraAnimBodyStyleSelectionEntry> MeshRules;

	// 所有 MeshRules 都没匹配上时使用的网格体
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<USkeletalMesh> DefaultMesh = nullptr;

	// 如果设置了，就保证一定使用这个物理资产
	// ★ 只有 EditAnywhere，**没有 BlueprintReadWrite**
	UPROPERTY(EditAnywhere)
	TObjectPtr<UPhysicsAsset> ForcedPhysicsAsset = nullptr;

	// 根据规则挑出最合适的体型网格体；实现在 .cpp 第 33~47 行
	USkeletalMesh* SelectBestBodyStyle(const FGameplayTagContainer& CosmeticTags) const;
};