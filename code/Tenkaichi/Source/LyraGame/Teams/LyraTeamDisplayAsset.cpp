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
