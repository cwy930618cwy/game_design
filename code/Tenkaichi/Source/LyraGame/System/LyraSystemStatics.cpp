// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraSystemStatics.h"
// 引入资产类型信息；FPrimaryAssetTypeInfo 在这里
#include "Engine/AssetManagerTypes.h"
// 引入引擎单例与工具；GEngine / FWorldContext / EGetWorldErrorMode 在这里
#include "Engine/Engine.h"
// 引入世界类；UWorld::ServerTravel 与 StripPIEPrefixFromPackageName 在这里
#include "Engine/World.h"
// 引入资产管理器；UAssetManager 在这里
#include "Engine/AssetManager.h"
// 引入 Lyra 日志频道；LogLyra 在这里（S00 已建）
#include "LyraLogChannels.h"
// 引入网格组件基类；UMeshComponent 与 SetScalarParameterValueOnMaterials 在这里
#include "Components/MeshComponent.h"
// ★ 引入用户可见体验定义；本文件现在不存在（S08 才建），照写，本轮编译不过属预期
// #include "GameModes/LyraUserFacingExperienceDefinition.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraSystemStatics)

// 实现头文件第 30 行的函数：把主资产 ID 转成软引用路径
TSoftObjectPtr<UObject> ULyraSystemStatics::GetTypedSoftObjectReferenceFromPrimaryAssetId(FPrimaryAssetId PrimaryAssetId, TSubclassOf<UObject> ExpectedAssetType)
{
	// 取资产管理器；未初始化时返回 nullptr，所以用 if 包起来
	if (UAssetManager* Manager = UAssetManager::GetIfInitialized())
	{
		// 局部变量：存放该资产类型的信息
		FPrimaryAssetTypeInfo Info;
		// 查到类型信息，且该类型不是「蓝图类」（蓝图类无法提前知道基类）
		if (Manager->GetPrimaryAssetTypeInfo(PrimaryAssetId.PrimaryAssetType, Info) && !Info.bHasBlueprintClasses)
		{
			// 取该类型已加载的资产基类
			if (UClass* AssetClass = Info.AssetBaseClassLoaded)
			{
				// 调用方没指定期望类型，或资产基类不是期望类型的子类 → 直接返回空
				if ((ExpectedAssetType == nullptr) || !AssetClass->IsChildOf(ExpectedAssetType))
				{
					// 类型不匹配，返回空软引用
					return nullptr;
				}
			}
			// 该类型的基类还没加载出来
			else
			{
				// 打警告说明无法校验类型，但仍返回路径
				UE_LOG(LogLyra, Warning, TEXT("GetTypedSoftObjectReferenceFromPrimaryAssetId(%s, %s) - AssetBaseClassLoaded was unset so we couldn't validate it, returning null"),
					// 第一个占位 %s：资产 ID 的字符串形式
					*PrimaryAssetId.ToString(),
					// 第二个占位 %s：期望类型的路径（安全取值，空指针也不崩）
					*GetPathNameSafe(*ExpectedAssetType));
			}

			// 用资产 ID 换出它的包路径，包成软引用返回
			return TSoftObjectPtr<UObject>(Manager->GetPrimaryAssetPath(PrimaryAssetId));
		}
	}
	// 上面任何一步失败都返回空软引用
	return nullptr;
}

// 实现头文件第 33 行的函数：把体验名转成主资产 ID
FPrimaryAssetId ULyraSystemStatics::GetPrimaryAssetIdFromUserFacingExperienceName(const FString& AdvertisedExperienceID)
{
	// 局部常量：资产类型名直接取 ULyraUserFacingExperienceDefinition 的类名
	// const FPrimaryAssetType Type(ULyraUserFacingExperienceDefinition::StaticClass()->GetFName());
	// 用「类型 + 名字」拼出主资产 ID
	// return FPrimaryAssetId(Type, FName(*AdvertisedExperienceID));
    return nullptr
}

// 实现头文件第 36 行的函数：重开下一局
void ULyraSystemStatics::PlayNextGame(const UObject* WorldContextObject)
{
	// 局部变量：从世界上下文对象取出 World；取不到就打日志并返回空
	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull);
	// World 为空说明调用方不在有效世界里，直接退出
	if (World == nullptr)
	{
		// 什么都不做
		return;
	}

	// 局部常量：拿到这个 World 的上下文结构
	const FWorldContext& WorldContext = GEngine->GetWorldContextFromWorldChecked(World);
	// 局部变量：复制上一次的 URL（要在这个基础上改选项）
	FURL LastURL = WorldContext.LastURL;

// 只有编辑器构建才有 PIE（Play In Editor）环境，所以下面这段要包在条件编译里
#if WITH_EDITOR
	// To transition during PIE we need to strip the PIE prefix from maps.
	// 在 PIE 下跳图要先把 PIE 前缀从地图名上剥掉，否则会跳到一个不存在的地图
	LastURL.Map = UWorld::StripPIEPrefixFromPackageName(LastURL.Map, WorldContext.World()->StreamingLevelsPrefix);
// 结束编辑器专用分支
#endif

	// Add seamless travel option as we want to keep clients connected. This will fall back to hard travel if seamless is disabled
	// 加上「无缝跳图」选项，客户端能保持连接；如果项目禁用了无缝跳图，引擎会自动退回普通跳图
	LastURL.AddOption(TEXT("SeamlessTravel"));

	// 局部变量：把 FURL 转成字符串（ServerTravel 要字符串）
	FString URL = LastURL.ToString();
	// If we don't remove the host/port info the server travel will fail.
	// 必须去掉 host:port 前缀，否则 ServerTravel 会失败
	URL.RemoveFromStart(LastURL.GetHostPortString());
	
	// 局部常量：用相对跳图（不覆盖整个 URL）
	const bool bAbsolute = false; // we want to use TRAVEL_Relative
	// 局部常量：跳图时不通知游戏代码（跳过 NotifyGameChanged）
	const bool bShouldSkipGameNotify = false;
	// 执行服务器跳图
	World->ServerTravel(URL, bAbsolute, bShouldSkipGameNotify);
}

// 实现头文件第 40 行的函数：给所有网格组件设置标量材质参数
void ULyraSystemStatics::SetScalarParameterValueOnAllMeshComponents(AActor* TargetActor, const FName ParameterName, const float ParameterValue, bool bIncludeChildActors)
{
	// 目标 Actor 为空时什么都不做
	if (TargetActor != nullptr)
	{
		// 遍历该 Actor 上所有 UMeshComponent，lambda 按值捕获参数
		TargetActor->ForEachComponent<UMeshComponent>(bIncludeChildActors, [=](UMeshComponent* InComponent)
		{
			// 在该组件的所有材质段上设置标量参数
			InComponent->SetScalarParameterValueOnMaterials(ParameterName, ParameterValue);
		});
	}
}

// 实现头文件第 44 行的函数：给所有网格组件设置 Vector 材质参数
void ULyraSystemStatics::SetVectorParameterValueOnAllMeshComponents(AActor* TargetActor, const FName ParameterName, const FVector ParameterValue, bool bIncludeChildActors)
{
	// 目标 Actor 为空时什么都不做
	if (TargetActor != nullptr)
	{
		// 遍历该 Actor 上所有 UMeshComponent
		TargetActor->ForEachComponent<UMeshComponent>(bIncludeChildActors, [=](UMeshComponent* InComponent)
		{
			// 在该组件的所有材质段上设置 Vector 参数
			InComponent->SetVectorParameterValueOnMaterials(ParameterName, ParameterValue);
		});
	}
}

// 实现头文件第 48 行的函数：给所有网格组件设置颜色材质参数
void ULyraSystemStatics::SetColorParameterValueOnAllMeshComponents(AActor* TargetActor, const FName ParameterName, const FLinearColor ParameterValue, bool bIncludeChildActors)
{
	// 颜色本来就是 Vector4，直接转成 FVector 交给上面的 Vector 版本，避免重复写遍历
	SetVectorParameterValueOnAllMeshComponents(TargetActor, ParameterName, FVector(ParameterValue), bIncludeChildActors);
}

// 实现头文件第 52 行的函数：找出 Actor 上所有某类组件
TArray<UActorComponent*> ULyraSystemStatics::FindComponentsByClass(AActor* TargetActor, TSubclassOf<UActorComponent> ComponentClass, bool bIncludeChildActors)
{
	// 局部变量：存放结果
	TArray<UActorComponent*> Components;
	// 目标 Actor 为空时返回空数组
	if (TargetActor != nullptr)
	{
		// 收集所有匹配组件；注释 /*out*/ 提示这是输出参数
		TargetActor->GetComponents(ComponentClass, /*out*/ Components, bIncludeChildActors);

	}
	// 用 MoveTemp 把局部数组的资源搬走，避免深拷贝
	return MoveTemp(Components);
}