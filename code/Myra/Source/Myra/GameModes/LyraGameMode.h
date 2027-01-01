#pragma once

#include "GameFramework/GameModeBase.h"
#include "LyraGameMode.generated.h"

class ULyraExperienceDefinition;
class ULyraPawnData;

// 本工程的自动出生游戏模式：读体验、取 PawnData、生成角色并交数据。
UCLASS()
class MYRA_API ALyraGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    ALyraGameMode();
    // 启动下一帧再决定用哪份体验。
    virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
    // 在 GameState 就绪后登记体验加载完成回调。
    virtual void InitGameState() override;
    // Experience 尚未加载完成时，暂缓启动玩家；加载完成后由 OnExperienceLoaded 统一出生。
    virtual void HandleStartingNewPlayer_Implementation(APlayerController* NewPlayer) override;
    // 返回本控制器要生成的角色类，来自 PawnData->PawnClass。
    virtual UClass* GetDefaultPawnClassForController_Implementation(AController* InController) override;
    // 生成角色后把 PawnData 交给扩展组件。
    virtual APawn* SpawnDefaultPawnAtTransform_Implementation(AController* NewPlayer, const FTransform& SpawnTransform) override;
private:
    // 按优先级确定体验 ID，没有更高来源时读世界设置。
    void HandleMatchAssignmentIfNotExpectingOne();
    // 把体验 ID 交给 GameState 上的体验组件去加载。
    void OnMatchAssignmentGiven(FPrimaryAssetId ExperienceId, const FString& ExperienceIdSource);
    // 体验加载完成后，为还没有 Pawn 的玩家控制器生成角色。
    void OnExperienceLoaded(const ULyraExperienceDefinition* CurrentExperience);
    // 依次从玩家状态、体验、资产管理器后备值取 PawnData。
    const ULyraPawnData* GetPawnDataForController(const AController* InController) const;
};
