#include "LyraGameMode.h"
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

// 优先看 URL 的 Experience 选项，其次问世界设置要默认体验。
void ALyraGameMode::HandleMatchAssignmentIfNotExpectingOne()
{
    FPrimaryAssetId ExperienceId;
    FString ExperienceIdSource;

    if (UGameplayStatics::HasOption(OptionsString, TEXT("Experience")))
    {
        const FString FromOptions = UGameplayStatics::ParseOption(OptionsString, TEXT("Experience"));
        ExperienceId = FPrimaryAssetId(FPrimaryAssetType(TEXT("LyraExperienceDefinition")), FName(*FromOptions));
        ExperienceIdSource = TEXT("OptionsString");
    }

    if (!ExperienceId.IsValid())
    {
        if (ALyraWorldSettings* TypedWorldSettings = Cast<ALyraWorldSettings>(GetWorldSettings()))
        {
            ExperienceId = TypedWorldSettings->GetDefaultGameplayExperience();
            ExperienceIdSource = TEXT("WorldSettings");
        }
    }

    // 校验体验确实被扫描到，找不到就放弃本次指定。
    if (ExperienceId.IsValid() && !ULyraAssetManager::Get().GetPrimaryAssetPath(ExperienceId).IsValid())
    {
        UE_LOG(LogTemp, Error, TEXT("S02 Wanted experience %s but couldn't find it"), *ExperienceId.ToString());
        ExperienceId = FPrimaryAssetId();
    }

    if (ExperienceId.IsValid())
    {
        UE_LOG(LogTemp, Display, TEXT("S02 Identified experience %s (Source: %s)"), *ExperienceId.ToString(), *ExperienceIdSource);
        OnMatchAssignmentGiven(ExperienceId, ExperienceIdSource);
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("S02 Failed to identify experience"));
    }
}

// 让 GameState 上的体验组件加载这份体验。
void ALyraGameMode::OnMatchAssignmentGiven(FPrimaryAssetId ExperienceId, const FString& ExperienceIdSource)
{
    ULyraExperienceManagerComponent* ExperienceComponent = GameState->FindComponentByClass<ULyraExperienceManagerComponent>();
    if (ExperienceComponent)
    {
        ExperienceComponent->SetCurrentExperience(ExperienceId);
    }
}

// Experience 尚未加载完成时，不调用父类默认启动流程，避免提前生成基础 LyraCharacter。
void ALyraGameMode::HandleStartingNewPlayer_Implementation(APlayerController* NewPlayer)
{
    ULyraExperienceManagerComponent* ExperienceComponent =
        GameState ? GameState->FindComponentByClass<ULyraExperienceManagerComponent>() : nullptr;

    if (ExperienceComponent && ExperienceComponent->IsExperienceLoaded())
    {
        Super::HandleStartingNewPlayer_Implementation(NewPlayer);
    }
    else
    {
        UE_LOG(LogTemp, Display,
            TEXT("S02 Delaying player start until Experience is loaded: %s"),
            *GetNameSafe(NewPlayer));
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

// 依次从玩家状态、体验、资产管理器后备值取 PawnData。

const ULyraPawnData* ALyraGameMode::GetPawnDataForController(const AController* InController) const
{
    UE_LOG(LogTemp, Warning, TEXT("S02 DEBUG: GetPawnDataForController entered"));

    if (InController)
    {
        UE_LOG(LogTemp, Warning, TEXT("S02 DEBUG: Controller = %s"),
            *GetNameSafe(InController));

        if (const ALyraPlayerState* PS = InController->GetPlayerState<ALyraPlayerState>())
        {
            UE_LOG(LogTemp, Warning, TEXT("S02 DEBUG: PlayerState PawnData = %s"),
                *GetNameSafe(PS->GetPawnData()));

            if (const ULyraPawnData* PawnData = PS->GetPawnData())
            {
                return PawnData;
            }
        }
        else
        {
            UE_LOG(LogTemp, Error, TEXT("S02 DEBUG: ALyraPlayerState not found"));
        }
    }

    ULyraExperienceManagerComponent* ExperienceComponent =
        GameState->FindComponentByClass<ULyraExperienceManagerComponent>();

    UE_LOG(LogTemp, Warning, TEXT("S02 DEBUG: ExperienceComponent = %s"),
        *GetNameSafe(ExperienceComponent));

    if (ExperienceComponent)
    {
        UE_LOG(LogTemp, Warning, TEXT("S02 DEBUG: IsExperienceLoaded = %d"),
            ExperienceComponent->IsExperienceLoaded());

        if (ExperienceComponent->IsExperienceLoaded())
        {
            const ULyraExperienceDefinition* Experience =
                ExperienceComponent->GetCurrentExperienceChecked();

            UE_LOG(LogTemp, Warning, TEXT("S02 DEBUG: Experience = %s"),
                *GetNameSafe(Experience));

            if (Experience)
            {
                UE_LOG(LogTemp, Warning, TEXT("S02 DEBUG: DefaultPawnData = %s"),
                    *GetNameSafe(Experience->DefaultPawnData));

                if (Experience->DefaultPawnData)
                {
                    return Experience->DefaultPawnData;
                }
            }

            const ULyraPawnData* Fallback =
                ULyraAssetManager::Get().GetDefaultPawnData();

            UE_LOG(LogTemp, Warning, TEXT("S02 DEBUG: Fallback PawnData = %s"),
                *GetNameSafe(Fallback));

            return Fallback;
        }
    }

    UE_LOG(LogTemp, Error, TEXT("S02 DEBUG: PawnData is nullptr"));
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
