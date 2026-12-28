#include "LyraExperienceManagerComponent.h"
#include "LyraExperienceDefinition.h"
#include "GameFeaturesSubsystem.h"

// 开启。GameMode 传入本局玩法，这里只处理插件清单，无返回值。
void ULyraExperienceManagerComponent::SetCurrentExperience(const ULyraExperienceDefinition* CurrentExperience)
{
	// UE 提供的插件管理器。
	UGameFeaturesSubsystem& Features = UGameFeaturesSubsystem::Get();

	// 第一步。逐个读取插件名，本例只有 ShooterTests。
	for (const FString& PluginName : CurrentExperience->GameFeaturesToEnable)
	{
		// 输入插件名，UE 把查到的地址写入 PluginURL。
		FString PluginURL;
		if (Features.GetPluginURLByName(PluginName, PluginURL))
		{
			GameFeaturePluginURLs.AddUnique(PluginURL);
		}
	}

	// 第二步。按地址加载并激活。插件自己监听状态，游戏端不需要完成回调。
	for (const FString& PluginURL : GameFeaturePluginURLs)
	{
		Features.LoadAndActivateGameFeaturePlugin(PluginURL, FGameFeaturePluginLoadComplete());
	}
}

// 关闭。UE 在本局结束时传入结束原因，无返回值。
void ULyraExperienceManagerComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	// 逐个取出开局保存的地址，停用这一局的插件。
	for (const FString& PluginURL : GameFeaturePluginURLs)
	{
		UGameFeaturesSubsystem::Get().DeactivateGameFeaturePlugin(PluginURL);
	}
}
