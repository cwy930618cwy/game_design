// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致类重复定义
#pragma once

// 引入蓝图函数库基类；UBlueprintFunctionLibrary 在这里
#include "Kismet/BlueprintFunctionLibrary.h"
// 引入软引用指针；TSoftObjectPtr 在这里 —— 第 30 行按值返回它，所以必须完整定义
#include "UObject/SoftObjectPtr.h"

// UHT 生成的反射代码；★ 必须是最后一个 include
#include "LyraSystemStatics.generated.h"

// 前置声明模板类 TSubclassOf；★ 模板类的前置声明要带 template 头，写法与普通类不同
template <typename T> class TSubclassOf;

// 前置声明 Actor 基类；第 40/44/48/52 行形参 AActor* TargetActor 用到
class AActor;
// 前置声明组件基类；第 52 行 TSubclassOf<UActorComponent> 与返回值 TArray<UActorComponent*> 用到
class UActorComponent;
// 前置声明 UObject；第 30/33 行形参 TSubclassOf<UObject> 与返回值 TSoftObjectPtr<UObject> 用到
class UObject;
// 前置声明 FFrame；UHT 展开下面七个 UFUNCTION 时生成的 thunk 函数要用它
struct FFrame;

// 声明 UCLASS；空括号表示不额外加说明符，蓝图函数库不需要
UCLASS()
// 系统工具函数库；七个静态函数全部暴露给蓝图
class ULyraSystemStatics : public UBlueprintFunctionLibrary
{
	// UHT 生成的样板代码
	GENERATED_BODY()

public:

	/**
	 * Returns the soft object reference associated with a Primary Asset Id, this works even if the asset is not loaded
	 */
	// 把主资产 ID 转成软引用路径；★ 即使资产没加载也能返回路径
	// ★ DeterminutesOutputType=ExpectedAssetType 让蓝图返回引脚自动变成 TSoftObjectPtr<ExpectedAssetType>
	// ★ BlueprintPure 表示这是纯函数，没有执行引脚
	UFUNCTION(BlueprintPure, Category = "AssetManager", meta=(DeterminesOutputType=ExpectedAssetType))
	static TSoftObjectPtr<UObject> GetTypedSoftObjectReferenceFromPrimaryAssetId(FPrimaryAssetId PrimaryAssetId, TSubclassOf<UObject> ExpectedAssetType);

	// 把「用户可见的体验名」字符串转成主资产 ID；内部拿 ULyraUserFacingExperienceDefinition 的类名当资产类型
	// UFUNCTION(BlueprintCallable)
	// static FPrimaryAssetId GetPrimaryAssetIdFromUserFacingExperienceName(const FString& AdvertisedExperienceID);

	// 重开下一局；★ 只允许在服务端调用（BlueprintAuthorityOnly），★ 形参是 WorldContext 所以蓝图隐藏该引脚
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category="Lyra", meta = (WorldContext = "WorldContextObject"))
	static void PlayNextGame(const UObject* WorldContextObject);

	// 给 TargetActor 上所有 MeshComponent 的所有材质段设置一个标量参数
	// ★ DefaultToSelf=TargetActor 让蓝图里该引脚默认连到 Self
	UFUNCTION(BlueprintCallable, Category = "Rendering|Material", meta=(DefaultToSelf="TargetActor"))
	static void SetScalarParameterValueOnAllMeshComponents(AActor* TargetActor, const FName ParameterName, const float ParameterValue, bool bIncludeChildActors = true);

	// 给 TargetActor 上所有 MeshComponent 的所有材质段设置一个 Vector 参数
	UFUNCTION(BlueprintCallable, Category = "Rendering|Material", meta=(DefaultToSelf="TargetActor"))
	static void SetVectorParameterValueOnAllMeshComponents(AActor* TargetActor, const FName ParameterName, const FVector ParameterValue, bool bIncludeChildActors = true);

	// 给 TargetActor 上所有 MeshComponent 的所有材质段设置一个颜色参数
	UFUNCTION(BlueprintCallable, Category = "Rendering|Material", meta=(DefaultToSelf="TargetActor"))
	static void SetColorParameterValueOnAllMeshComponents(AActor* TargetActor, const FName ParameterName, const FLinearColor ParameterValue, bool bIncludeChildActors = true);

	// 找出 TargetActor 上所有继承自 ComponentClass 的组件
	// ★ ComponentClass="/Script/Engine.ActorComponent" 给这个引脚一个默认类，蓝图里可以改
	// ★ DeterminesOutputType="ComponentClass" 让返回数组的元素类型跟着 ComponentClass 变
	UFUNCTION(BlueprintCallable, Category = "Actor", meta=(DefaultToSelf="TargetActor", ComponentClass="/Script/Engine.ActorComponent", DeterminesOutputType="ComponentClass"))
	static TArray<UActorComponent*> FindComponentsByClass(AActor* TargetActor, TSubclassOf<UActorComponent> ComponentClass, bool bIncludeChildActors = true);
};