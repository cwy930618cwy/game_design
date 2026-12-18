// 版权声明：Epic Games 保留所有权利
// Copyright Epic Games, Inc. All Rights Reserved.

// 只编译一次
#pragma once

// 引入数据资产头；UDataAsset（本类父类）在这里
#include "Engine/DataAsset.h"
// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "LyraTeamDisplayAsset.generated.h"

// 前置声明属性变化事件结构；第 52 行的形参类型
struct FPropertyChangedEvent;

// 前置声明动态材质实例
class UMaterialInstanceDynamic;
// 前置声明网格组件
class UMeshComponent;
// 前置声明 Niagara 组件
class UNiagaraComponent;
// 前置声明 Actor
class AActor;
// 前置声明纹理
class UTexture;

// 表示「队伍定义」的显示信息（例如颜色、显示名、纹理等）
// Represents the display information for team definitions (e.g., colors, display names, textures, etc...)
// 声明为 UCLASS；★ BlueprintType（蓝图里可当变量类型）
UCLASS(BlueprintType)
// 继承数据资产 UDataAsset（不是 UPrimaryDataAsset）；★ 无 LYRAGAME_API
class ULyraTeamDisplayAsset : public UDataAsset
{
// UHT 生成的样板代码
	GENERATED_BODY()
	
// 访问修饰符 public
public:
// 可在任意处编辑、蓝图只读
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
// 字段本体：标量参数表（名字 → 数值）
	TMap<FName, float> ScalarParameters;

// 可在任意处编辑、蓝图只读
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
// 字段本体：颜色参数表（名字 → 线性颜色）
	TMap<FName, FLinearColor> ColorParameters;

// 可在任意处编辑、蓝图只读
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
// 字段本体：纹理参数表（名字 → 纹理指针）
	TMap<FName, TObjectPtr<UTexture>> TextureParameters;

// 可在任意处编辑、蓝图只读
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
// 字段本体：队伍简称（本地化文本）
	FText TeamShortName;

// 访问修饰符 public（第二次出现 —— 源项目原文）
public:
// 蓝图可调用；分类 Teams
	UFUNCTION(BlueprintCallable, Category=Teams)
// 把本资产的所有参数应用到动态材质实例上
	void ApplyToMaterial(UMaterialInstanceDynamic* Material);

// 蓝图可调用；分类 Teams
	UFUNCTION(BlueprintCallable, Category=Teams)
// 把本资产的参数应用到网格组件的所有材质上
	void ApplyToMeshComponent(UMeshComponent* MeshComponent);

// 蓝图可调用；分类 Teams
	UFUNCTION(BlueprintCallable, Category=Teams)
// 把本资产的参数应用到 Niagara 组件上
	void ApplyToNiagaraComponent(UNiagaraComponent* NiagaraComponent);

// 蓝图可调用；分类 Teams；meta 里 DefaultToSelf 自动填自己为 TargetActor
	UFUNCTION(BlueprintCallable, Category=Teams, meta=(DefaultToSelf="TargetActor"))
// 把本资产应用到 Actor 的所有组件上（bIncludeChildActors 默认 true）
	void ApplyToActor(AActor* TargetActor, bool bIncludeChildActors = true);

// 访问修饰符 public（第三次出现 —— 源项目原文）
public:

//~UObject 接口
	//~UObject interface
// 编辑器专属条件编译
#if WITH_EDITOR
// 覆写：编辑器里属性变化时的回调（用来通知队伍子系统）
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
// 编辑器专属条件编译结束
#endif
//~UObject 接口结束
	//~End of UObject interface
};
