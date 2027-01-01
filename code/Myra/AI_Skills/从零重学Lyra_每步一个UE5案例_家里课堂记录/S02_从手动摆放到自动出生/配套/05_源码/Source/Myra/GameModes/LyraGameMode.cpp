#include "LyraGameMode.h"
#include "AssetRegistry/AssetData.h"
#include "LyraGameState.h"
#include "LyraWorldSettings.h"
#include "LyraExperienceDefinition.h"
#include "LyraExperienceManagerComponent.h"
#include "Player/LyraPlayerController.h"
#include "Player/LyraPlayerState.h"
#include "Character/LyraCharacter.h"
#include "Character/LyraPawnData.h"
#include "Character/LyraPawnExtensionComponent.h"
#include "System/LyraAssetManager.h"
#include "Engine/AssetManager.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

// 指定本模式使用的状态、控制器、玩家状态和角色类。
ALyraGameMode::ALyraGameMode()
{
    GameStateClass = ALyraGameState::StaticClass();
    PlayerControllerClass = ALyraPlayerController::StaticClass();
    PlayerStateClass = ALyraPlayerState::StaticClass();
    DefaultPawnClass = ALyraCharacter::StaticClass();
}

// 下一 tick 再决定体验，避开启动阶段顺序未定的问题。
void ALyraGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
    Super::InitGame(MapName, Options, ErrorMessage);
    GetWorld()->GetTimerManager().SetTimerForNextTick(this, &ALyraGameMode::HandleMatchAssignmentIfNotExpectingOne);
}

// 对照 Lyra Source/LyraGame/GameModes/LyraGameMode.cpp:88-165。
// Myra 没有 DeveloperSettings、DedicatedServer 登录与后备体验，保留 OptionsString / WorldSettings 两段与校验。
void ALyraGameMode::HandleMatchAssignmentIfNotExpectingOne()
{
    FPrimaryAssetId ExperienceId;
    FString ExperienceIdSource;

    UWorld* World = GetWorld();

    if (!ExperienceId.IsValid() && UGameplayStatics::HasOption(OptionsString, TEXT("Experience")))
    {
        const FString ExperienceFromOptions = UGameplayStatics::ParseOption(OptionsString, TEXT("Experience"));
        ExperienceId = FPrimaryAssetId(FPrimaryAssetType(ULyraExperienceDefinition::StaticClass()->GetFName()), FName(*ExperienceFromOptions));
        ExperienceIdSource = TEXT("OptionsString");
    }

    // see if the world settings has a default experience
    if (!ExperienceId.IsValid())
    {
        if (ALyraWorldSettings* TypedWorldSettings = Cast<ALyraWorldSettings>(GetWorldSettings()))
        {
            ExperienceId = TypedWorldSettings->GetDefaultGameplayExperience();
            ExperienceIdSource = TEXT("WorldSettings");
        }
    }

    ULyraAssetManager& AssetManager = ULyraAssetManager::Get();
    FAssetData Dummy;
    if (ExperienceId.IsValid() && !AssetManager.GetPrimaryAssetData(ExperienceId, /*out*/ Dummy))
    {
        UE_LOG(LogTemp, Error, TEXT("EXPERIENCE: Wanted to use %s but couldn't find it, falling back to the default)"), *ExperienceId.ToString());
        ExperienceId = FPrimaryAssetId();
    }

    OnMatchAssignmentGiven(ExperienceId, ExperienceIdSource);
}

// 对照 Lyra Source/LyraGame/GameModes/LyraGameMode.cpp:289-298。
// Myra 没有 LogLyraExperience，日志用 LogTemp。
void ALyraGameMode::OnMatchAssignmentGiven(FPrimaryAssetId ExperienceId, const FString& ExperienceIdSource)
{
    if (ExperienceId.IsValid())
    {
        UE_LOG(LogTemp, Log, TEXT("Identified experience %s (Source: %s)"), *ExperienceId.ToString(), *ExperienceIdSource);

        ULyraExperienceManagerComponent* ExperienceComponent = GameState->FindComponentByClass<ULyraExperienceManagerComponent>();
        check(ExperienceComponent);
        ExperienceComponent->SetCurrentExperience(ExperienceId);
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("Failed to identify experience, loading screen will stay up forever"));
    }
}

// 体验加载完成后，为尚无 Pawn 的本地玩家控制器生成角色。
void ALyraGameMode::OnExperienceLoaded(const ULyraExperienceDefinition* CurrentExperience)
{
    for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
    {
        APlayerController* PC = Cast<APlayerController>(*It);
        if (PC && PC->GetPawn() == nullptr && PlayerCanRestart(PC))
        {
            RestartPlayer(PC);
        }
    }
}

// GameState 就绪后登记体验加载回调，保证生成角色时体验已加载。
void ALyraGameMode::InitGameState()
{
    Super::InitGameState();
    ULyraExperienceManagerComponent* ExperienceComponent = GameState->FindComponentByClass<ULyraExperienceManagerComponent>();
    if (ExperienceComponent)
    {
        ExperienceComponent->CallOrRegister_OnExperienceLoaded(FOnLyraExperienceLoaded::FDelegate::CreateUObject(this, &ALyraGameMode::OnExperienceLoaded));
    }
}

// 对照 Lyra Source/LyraGame/GameModes/LyraGameMode.cpp:45-78。
const ULyraPawnData* ALyraGameMode::GetPawnDataForController(const AController* InController) const
{
    // See if pawn data is already set on the player state
    if (InController != nullptr)
    {
        if (const ALyraPlayerState* LyraPS = InController->GetPlayerState<ALyraPlayerState>())
        {
            if (const ULyraPawnData* PawnData = LyraPS->GetPawnData<ULyraPawnData>())
            {
                return PawnData;
            }
        }
    }

    // If not, fall back to the the default for the current experience
    check(GameState);
    ULyraExperienceManagerComponent* ExperienceComponent = GameState->FindComponentByClass<ULyraExperienceManagerComponent>();
    check(ExperienceComponent);

    if (ExperienceComponent->IsExperienceLoaded())
    {
        const ULyraExperienceDefinition* Experience = ExperienceComponent->GetCurrentExperienceChecked();
        if (Experience->DefaultPawnData != nullptr)
        {
            return Experience->DefaultPawnData;
        }

        // Experience is loaded and there's still no pawn data, fall back to the default for now
        return ULyraAssetManager::Get().GetDefaultPawnData();
    }

    // Experience not loaded yet, so there is no pawn data to be had
    return nullptr;
}

// 控制器要生成的角色类由 PawnData 指定。
UClass* ALyraGameMode::GetDefaultPawnClassForController_Implementation(AController* InController)
{
    if (const ULyraPawnData* PawnData = GetPawnDataForController(InController))
    {
        if (PawnData->PawnClass)
        {
            return PawnData->PawnClass;
        }
    }
    return Super::GetDefaultPawnClassForController_Implementation(InController);
}

// 生成角色后，把 PawnData 交给角色上的扩展组件。
APawn* ALyraGameMode::SpawnDefaultPawnAtTransform_Implementation(AController* NewPlayer, const FTransform& SpawnTransform)
{
    FActorSpawnParameters SpawnInfo;
    SpawnInfo.Instigator = GetInstigator();
    SpawnInfo.ObjectFlags |= RF_Transient;
    SpawnInfo.bDeferConstruction = true;

    if (UClass* PawnClass = GetDefaultPawnClassForController(NewPlayer))
    {
        if (APawn* SpawnedPawn = GetWorld()->SpawnActor<APawn>(PawnClass, SpawnTransform, SpawnInfo))
        {
            if (ULyraPawnExtensionComponent* PawnExtComp = SpawnedPawn->FindComponentByClass<ULyraPawnExtensionComponent>())
            {
                if (const ULyraPawnData* PawnData = GetPawnDataForController(NewPlayer))
                {
                    PawnExtComp->SetPawnData(PawnData);
                }
                else
                {
                    UE_LOG(LogTemp, Error, TEXT("S02 Game mode was unable to set PawnData on [%s]"), *GetNameSafe(SpawnedPawn));
                }
            }
            SpawnedPawn->FinishSpawning(SpawnTransform);
            return SpawnedPawn;
        }
    }
    return nullptr;
}
