```cpp
// 版权归 Epic Games 所有，保留所有权利。
#include "LyraGameMode.h"
#include "Character/LyraCharacter.h"
#include "Character/LyraPawnData.h"
#include "Character/LyraPawnExtensionComponent.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "LyraExperienceDefinition.h"
#include "LyraExperienceManagerComponent.h"
#include "LyraGameState.h"
#include "LyraWorldSettings.h"
#include "Player/LyraPlayerController.h"
#include "Player/LyraPlayerState.h"
#include "System/LyraAssetManager.h"
#include "TimerManager.h"

// 填写类型。对象的创建与控制器的接管仍由 UE 负责。
ALyraGameMode::ALyraGameMode(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
    GameStateClass = ALyraGameState::StaticClass();
    PlayerControllerClass = ALyraPlayerController::StaticClass();
    PlayerStateClass = ALyraPlayerState::StaticClass();
    DefaultPawnClass = ALyraCharacter::StaticClass();
}

// 在引擎创建的游戏状态上订阅一次加载完成通知。
void ALyraGameMode::InitGameState()
{
    Super::InitGameState();

    // 游戏状态构造时就创建了这个组件，本局所有玩家共享同一个实例。
    ULyraExperienceManagerComponent* ExperienceComponent = GameState->FindComponentByClass<ULyraExperienceManagerComponent>();
    check(ExperienceComponent);
    ExperienceComponent->CallOrRegister_OnExperienceLoaded(
        FOnLyraExperienceLoaded::FDelegate::CreateUObject(this, &ThisClass::OnExperienceLoaded));
}

// 父类先处理地图和选项，再排到下一次调度，让 GameState 有机会先完成创建。
void ALyraGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
    Super::InitGame(MapName, Options, ErrorMessage);
    GetWorld()->GetTimerManager().SetTimerForNextTick(this, &ThisClass::HandleMatchAssignmentIfNotExpectingOne);
}

// 依次读取地图选项、关卡默认值、项目的默认体验。日常点击运行无需传参。
void ALyraGameMode::HandleMatchAssignmentIfNotExpectingOne()
{
    // 由原生类型名与具体体验蓝图的资产名共同组成。
    FPrimaryAssetId ExperienceId;
    // 记录本次使用的选择来源，方便定位配置问题。
    FString ExperienceIdSource;
    // 扫描表中的类型名来自体验定义的原生类。
    const FPrimaryAssetType ExperienceType(ULyraExperienceDefinition::StaticClass()->GetFName());

    if (UGameplayStatics::HasOption(OptionsString, TEXT("Experience")))
    {
        // 读取打开地图时可选的 Experience 参数。
        const FString ExperienceFromOptions = UGameplayStatics::ParseOption(OptionsString, TEXT("Experience"));
        ExperienceId = FPrimaryAssetId(ExperienceType, FName(*ExperienceFromOptions));
        ExperienceIdSource = TEXT("OptionsString");
    }

    // 旧地图可能仍然使用 UE 自带的世界设置，此时继续走默认体验。
    if (!ExperienceId.IsValid())
    {
        if (const ALyraWorldSettings* TypedWorldSettings = Cast<ALyraWorldSettings>(GetWorldSettings()))
        {
            ExperienceId = TypedWorldSettings->GetDefaultGameplayExperience();
            ExperienceIdSource = TEXT("WorldSettings");
        }
    }

    // 沿用 Lyra 的默认体验名。具体角色由该体验的数据决定。
    if (!ExperienceId.IsValid() || !ULyraAssetManager::Get().GetPrimaryAssetPath(ExperienceId).IsValid())
    {
        ExperienceId = FPrimaryAssetId(ExperienceType, TEXT("B_LyraDefaultExperience"));
        ExperienceIdSource = TEXT("Default");
    }

    OnMatchAssignmentGiven(ExperienceId, ExperienceIdSource);
}

// 把选定的体验交给游戏状态，资源缺失时报告标识和来源。
void ALyraGameMode::OnMatchAssignmentGiven(FPrimaryAssetId ExperienceId, const FString& ExperienceIdSource)
{
    if (!ensureMsgf(ULyraAssetManager::Get().GetPrimaryAssetPath(ExperienceId).IsValid(),
        TEXT("未找到体验 %s，选择来源 %s。请检查主资产扫描目录。"), *ExperienceId.ToString(), *ExperienceIdSource))
    {
        return;
    }

    // 取得之前登记回调的同一个组件。
    ULyraExperienceManagerComponent* ExperienceComponent = GameState->FindComponentByClass<ULyraExperienceManagerComponent>();
    ExperienceComponent->SetCurrentExperience(ExperienceId);
}

// 新玩家到达时读取组件状态，不在游戏模式里另外维护一份进度。
bool ALyraGameMode::IsExperienceLoaded() const
{
    return GameState->FindComponentByClass<ULyraExperienceManagerComponent>()->IsExperienceLoaded();
}

// 体验已经加载时沿用父类的出生流程，尚未加载的玩家交给就绪回调处理。
void ALyraGameMode::HandleStartingNewPlayer_Implementation(APlayerController* NewPlayer)
{
    if (IsExperienceLoaded())
    {
        Super::HandleStartingNewPlayer_Implementation(NewPlayer);
    }
}

// 对早于体验到达的玩家补一次出生，已接管角色的玩家不会重复生成。
void ALyraGameMode::OnExperienceLoaded(const ULyraExperienceDefinition* CurrentExperience)
{
    for (FConstPlayerControllerIterator Iterator = GetWorld()->GetPlayerControllerIterator(); Iterator; ++Iterator)
    {
        // 每轮检查一个已经进入当前世界的玩家控制器。
        APlayerController* PC = Iterator->Get();
        if (PC && !PC->GetPawn() && PlayerCanRestart(PC))
        {
            RestartPlayer(PC);
        }
    }
}

// 先找玩家保存的配置。首次出生时玩家状态也可能仍在等同一场广播。
const ULyraPawnData* ALyraGameMode::GetPawnDataForController(const AController* InController) const
{
    if (InController)
    {
        if (const ALyraPlayerState* LyraPS = InController->GetPlayerState<ALyraPlayerState>())
        {
            if (const ULyraPawnData* PawnData = LyraPS->GetPawnData<ULyraPawnData>())
            {
                return PawnData;
            }
        }
    }

    // 还没有个人配置时，先读体验的默认值，最后才用项目后备值。
    const ULyraExperienceManagerComponent* ExperienceComponent = GameState->FindComponentByClass<ULyraExperienceManagerComponent>();
    if (ExperienceComponent->IsExperienceLoaded())
    {
        // 从组件取出已经加载的体验类默认对象。
        const ULyraExperienceDefinition* Experience = ExperienceComponent->GetCurrentExperienceChecked();
        return Experience->DefaultPawnData ? Experience->DefaultPawnData.Get() : ULyraAssetManager::Get().GetDefaultPawnData();
    }
    return nullptr;
}

// 返回本次要生成的蓝图类。没有指定类时交回引擎的默认选择。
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

// 推迟完成构造，把角色数据交给 S01 的扩展组件，再让 UE 继续进入游戏。
APawn* ALyraGameMode::SpawnDefaultPawnAtTransform_Implementation(AController* NewPlayer, const FTransform& SpawnTransform)
{
    // 运行时角色不保存到地图中。出生位置和朝向来自引擎选定的出生点。
    FActorSpawnParameters SpawnInfo;
    SpawnInfo.Instigator = GetInstigator();
    SpawnInfo.ObjectFlags |= RF_Transient;
    SpawnInfo.bDeferConstruction = true;

    // 通过 UE 的可重写入口取得本次玩家对应的类。
    if (UClass* PawnClass = GetDefaultPawnClassForController(NewPlayer))
    {
        if (APawn* SpawnedPawn = GetWorld()->SpawnActor<APawn>(PawnClass, SpawnTransform, SpawnInfo))
        {
            if (ULyraPawnExtensionComponent* PawnExtComp = ULyraPawnExtensionComponent::FindPawnExtensionComponent(SpawnedPawn))
            {
                if (const ULyraPawnData* PawnData = GetPawnDataForController(NewPlayer))
                {
                    PawnExtComp->SetPawnData(PawnData);
                }
            }
            SpawnedPawn->FinishSpawning(SpawnTransform);
            return SpawnedPawn;
        }
    }
    return nullptr;
}