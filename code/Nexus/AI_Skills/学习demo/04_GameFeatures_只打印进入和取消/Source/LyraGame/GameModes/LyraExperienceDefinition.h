#pragma once

#include "Engine/DataAsset.h"
#include "LyraExperienceDefinition.generated.h"

// 一局玩法的配置。单机教学版直接使用 C++ 类默认值，省去创建玩法蓝图。
UCLASS(BlueprintType, Const)
class LYRAGAME_API ULyraExperienceDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	// 这一局要开启哪些插件？名字取自 .uplugin 文件名，去掉扩展名。
	UPROPERTY(EditDefaultsOnly, Category = Gameplay)
	TArray<FString> GameFeaturesToEnable = { TEXT("ShooterTests") };
};
