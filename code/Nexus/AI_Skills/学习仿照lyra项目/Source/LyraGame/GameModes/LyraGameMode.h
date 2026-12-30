// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "ModularGameMode.h"
#include "LyraGameMode.generated.h"

// 体验就绪时交给本游戏模式的配置。
class ULyraExperienceDefinition;
// 玩家状态或本局体验提供的角色数据。
class ULyraPawnData;

// 仅在服务端或单机运行，负责选择本局体验并安排玩家出生。
UCLASS(Config=Game)
class LYRAGAME_API ALyraGameMode : public AModularGameModeBase
{
    GENERATED_BODY()

public:
    // 引擎提供对象初始化器，指定本项目的状态、控制器和角色类型。
    ALyraGameMode(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

    // 传入要生成角色的控制器，返回玩家专属配置或默认配置。未就绪时可能为空。
    UFUNCTION(BlueprintCallable, Category="Lyra|Pawn")
    const ULyraPawnData* GetPawnDataForController(const AController* InController) const;

    // 引擎传入地图名、启动选项，ErrorMessage 接收出错原因。无返回值。
    virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;

    // 引擎创建 GameState 后订阅体验就绪通知。无参数，无返回值。
    virtual void InitGameState() override;

    // 引擎传入新玩家 NewPlayer，体验就绪后才允许正常出生。无返回值。
    virtual void HandleStartingNewPlayer_Implementation(APlayerController* NewPlayer) override;

    // 传入控制器，返回角色配置指定的 Pawn 类或父类的后备类型。
    virtual UClass* GetDefaultPawnClassForController_Implementation(AController* InController) override;

    // 传入控制器 NewPlayer 和出生变换 SpawnTransform，返回新 Pawn，生成失败时返回空。
    virtual APawn* SpawnDefaultPawnAtTransform_Implementation(AController* NewPlayer, const FTransform& SpawnTransform) override;

protected:
    // 下一次计时器调度时选择本局体验。无参数，无返回值。
    void HandleMatchAssignmentIfNotExpectingOne();

    // 接收选中的标识 ExperienceId 和选择来源 ExperienceIdSource，交给体验组件。无返回值。
    void OnMatchAssignmentGiven(FPrimaryAssetId ExperienceId, const FString& ExperienceIdSource);

    // 体验组件传入本局体验 CurrentExperience，安排已加入且尚无 Pawn 的玩家出生。无返回值。
    void OnExperienceLoaded(const ULyraExperienceDefinition* CurrentExperience);

    // 无入参，返回本局体验是否已就绪。
    bool IsExperienceLoaded() const;
};