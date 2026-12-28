#include "ShooterTestsSubsystem.h"
#include "GameFeaturesSubsystem.h"

// UE 创建游戏实例时传入子系统集合。这里只登记监听，无返回值。
void UShooterTestsSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	// 向 UE 查询本插件地址，并监听功能插件状态变化。
	UGameFeaturesSubsystem& Features = UGameFeaturesSubsystem::Get();
	Features.GetPluginURLByName(TEXT("ShooterTests"), ShooterTestsURL);
	Features.AddObserver(this);
}

// UE 已激活某个插件。GameFeatureData 是插件数据，PluginURL 是它的地址，无返回值。
void UShooterTestsSubsystem::OnGameFeatureActivated(const UGameFeatureData* GameFeatureData, const FString& PluginURL)
{
	if (PluginURL == ShooterTestsURL)
	{
		UE_LOG(LogTemp, Display, TEXT("进入了"));
	}
}

// UE 正在停用某个插件。Context 是停用上下文，数据和地址同上，无返回值。
void UShooterTestsSubsystem::OnGameFeatureDeactivating(const UGameFeatureData* GameFeatureData,
	FGameFeatureDeactivatingContext& Context, const FString& PluginURL)
{
	if (PluginURL == ShooterTestsURL)
	{
		UE_LOG(LogTemp, Display, TEXT("取消了"));
	}
}

// UE 关闭游戏实例时移除监听，无参数和返回值。
void UShooterTestsSubsystem::Deinitialize()
{
	UGameFeaturesSubsystem::Get().RemoveObserver(this);
	Super::Deinitialize();
}
