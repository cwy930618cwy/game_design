# 04 — `Teams\LyraTeamDisplayAsset.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Teams\LyraTeamDisplayAsset.h`（**36 行**）+ `.cpp`（**102 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Teams\LyraTeamDisplayAsset.h` + `.cpp`
> **本文件已由 AI 直接写入 `Source\LyraGame\Teams\`**（用户 2026-12-17 授权），与磁盘内容一致。

---

## 一、`LyraTeamDisplayAsset.h`（36 行代码 / 94 行含注释）

```cpp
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
```

---

## 二、`LyraTeamDisplayAsset.cpp`（102 行代码 / 174 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利
// Copyright Epic Games, Inc. All Rights Reserved.

// 引入自己的头文件
#include "LyraTeamDisplayAsset.h"

// 引入网格组件头；UMeshComponent 需要
#include "Components/MeshComponent.h"
// 引入 Niagara 组件头；UNiagaraComponent 需要
#include "NiagaraComponent.h"
// 引入动态材质实例头；UMaterialInstanceDynamic 需要
#include "Materials/MaterialInstanceDynamic.h"
// 引入纹理头；UTexture 需要
#include "Engine/Texture.h"
// 引入队伍子系统头；ULyraTeamSubsystem 需要（第 114 行 TObjectRange 要用）
#include "Teams/LyraTeamSubsystem.h"
// 引入 UObject 遍历头；TObjectRange 需要
#include "UObject/UObjectIterator.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraTeamDisplayAsset)

// 应用本资产到动态材质实例：标量 / 颜色 / 纹理三类参数逐个设
void ULyraTeamDisplayAsset::ApplyToMaterial(UMaterialInstanceDynamic* Material)
{
// 材质非空
	if (Material)
	{
// 遍历标量参数（KVP.Key 名字 / KVP.Value 值）
		for (const auto& KVP : ScalarParameters)
		{
// 设标量参数
			Material->SetScalarParameterValue(KVP.Key, KVP.Value);
		}

// 遍历颜色参数
		for (const auto& KVP : ColorParameters)
		{
// 设向量参数（FLinearColor 转成 FVector）
			Material->SetVectorParameterValue(KVP.Key, FVector(KVP.Value));
		}

// 遍历纹理参数
		for (const auto& KVP : TextureParameters)
		{
// 设纹理参数
			Material->SetTextureParameterValue(KVP.Key, KVP.Value);
		}
	}
}

// 应用本资产到网格组件的所有材质
void ULyraTeamDisplayAsset::ApplyToMeshComponent(UMeshComponent* MeshComponent)
{
// 组件非空
	if (MeshComponent)
	{
// 遍历标量参数
		for (const auto& KVP : ScalarParameters)
		{
// 对组件所有材质设标量参数
			MeshComponent->SetScalarParameterValueOnMaterials(KVP.Key, KVP.Value);
		}

// 遍历颜色参数
		for (const auto& KVP : ColorParameters)
		{
// 对组件所有材质设向量参数
			MeshComponent->SetVectorParameterValueOnMaterials(KVP.Key, FVector(KVP.Value));
		}

// 取组件的所有材质接口
		const TArray<UMaterialInterface*> MaterialInterfaces = MeshComponent->GetMaterials();
// 逐个材质索引遍历
		for (int32 MaterialIndex = 0; MaterialIndex < MaterialInterfaces.Num(); ++MaterialIndex)
		{
// 材质接口非空
			if (UMaterialInterface* MaterialInterface = MaterialInterfaces[MaterialIndex])
			{
// 尝试 Cast 成动态材质实例
				UMaterialInstanceDynamic* DynamicMaterial = Cast<UMaterialInstanceDynamic>(MaterialInterface);
// 不是动态实例
				if (!DynamicMaterial)
				{
// 创建并设成本索引的动态材质实例
					DynamicMaterial = MeshComponent->CreateAndSetMaterialInstanceDynamic(MaterialIndex);
				}

// 遍历纹理参数
				for (const auto& KVP : TextureParameters)
				{
// 在动态实例上设纹理参数
					DynamicMaterial->SetTextureParameterValue(KVP.Key, KVP.Value);
				}
			}
		}
	}
}

// 应用本资产到 Niagara 组件
void ULyraTeamDisplayAsset::ApplyToNiagaraComponent(UNiagaraComponent* NiagaraComponent)
{
// 组件非空
	if (NiagaraComponent)
	{
// 遍历标量参数
		for (const auto& KVP : ScalarParameters)
		{
// 设浮点变量
			NiagaraComponent->SetVariableFloat(KVP.Key, KVP.Value);
		}

// 遍历颜色参数
		for (const auto& KVP : ColorParameters)
		{
// 设线性颜色变量
			NiagaraComponent->SetVariableLinearColor(KVP.Key, KVP.Value);
		}

// 遍历纹理参数
		for (const auto& KVP : TextureParameters)
		{
// 取纹理指针
			UTexture* Texture = KVP.Value;
// 设纹理变量
			NiagaraComponent->SetVariableTexture(KVP.Key, Texture);
		}
	}
}

// 应用本资产到 Actor 的所有组件（bIncludeChildActors 决定是否含子 Actor）
void ULyraTeamDisplayAsset::ApplyToActor(AActor* TargetActor, bool bIncludeChildActors)
{
// 目标 Actor 非空
	if (TargetActor != nullptr)
	{
// ForEachComponent 遍历组件（拿 lambda 过滤）
		TargetActor->ForEachComponent(bIncludeChildActors, [this](UActorComponent* InComponent)
		{
// 是网格组件
			if (UMeshComponent* MeshComponent = Cast<UMeshComponent>(InComponent))
			{
// 应用到网格组件
				ApplyToMeshComponent(MeshComponent);
			}
// 是 Niagara 组件
			else if (UNiagaraComponent* NiagaraComponent = Cast<UNiagaraComponent>(InComponent))
			{
// 应用到 Niagara 组件
				ApplyToNiagaraComponent(NiagaraComponent);
			}
		// lambda 结束
		});
	}
}

// 编辑器专属条件编译
#if WITH_EDITOR
// 覆写：编辑器里属性变化时，通知所有队伍子系统「显示资产被改了」
void ULyraTeamDisplayAsset::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
// 先调父类
	Super::PostEditChangeProperty(PropertyChangedEvent);

// 遍历所有 ULyraTeamSubsystem 实例（TObjectRange）
	for (ULyraTeamSubsystem* TeamSubsystem : TObjectRange<ULyraTeamSubsystem>())
	{
// 通知它显示资产被修改
		TeamSubsystem->NotifyTeamDisplayAssetModified(this);
	}
}
// 编辑器专属条件编译结束
#endif
```
