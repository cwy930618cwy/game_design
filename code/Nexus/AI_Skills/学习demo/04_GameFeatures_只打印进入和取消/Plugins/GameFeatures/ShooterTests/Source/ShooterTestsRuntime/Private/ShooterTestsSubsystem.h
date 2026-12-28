#pragma once

#include "Subsystems/GameInstanceSubsystem.h"
#include "GameFeatureStateChangeObserver.h"
#include "ShooterTestsSubsystem.generated.h"

// 插件只监听自己的激活和停用事件。开关由 LyraGame 里的玩法管理组件负责。
UCLASS()
class UShooterTestsSubsystem final : public UGameInstanceSubsystem, public IGameFeatureStateChangeObserver
{
	GENERATED_BODY()

public:
	// UE 传入子系统集合，注册监听，无返回值。
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	// 游戏实例关闭时撤销监听，无参数和返回值。
	virtual void Deinitialize() override;

	// UE 传入已激活插件的数据和地址。只为自己的地址打印，无返回值。
	virtual void OnGameFeatureActivated(const UGameFeatureData* GameFeatureData, const FString& PluginURL) override;

	// UE 传入插件数据、停用上下文和地址。收到自己的停用通知时打印，无返回值。
	virtual void OnGameFeatureDeactivating(const UGameFeatureData* GameFeatureData,
		FGameFeatureDeactivatingContext& Context, const FString& PluginURL) override;

private:
	// UE 按本插件的文件名查到的地址，避免其他插件开关时也打印。
	FString ShooterTestsURL;
};
