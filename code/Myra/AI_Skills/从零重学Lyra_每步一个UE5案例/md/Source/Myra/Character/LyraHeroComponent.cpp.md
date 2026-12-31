# Source/Myra/Character/LyraHeroComponent.cpp

<!-- S01-STEP-CODE -->

[第 18 课](#s18)

下面按课号给出文件的完整内容。已有文件请对照当前课号合并，不要把两个版本首尾相接。

<a id="s18"></a>

## 第 18 课 · 让Hero接通W键

[回到本课](../../../课堂记录/S01_从空白到角色移动/18_让Hero接通W键.md) · [总入口](../../../课堂记录/S01_从空白到角色移动/00_明天从这里开始.md)

~~~cpp
#include "LyraHeroComponent.h"
#include "LyraPawnExtensionComponent.h"
#include "Input/LyraInputComponent.h"
#include "LyraGameplayTags.h"
#include "Engine/World.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/PlayerController.h"
#include "EnhancedInputSubsystems.h"

// 组件登记到当前角色，只有游戏世界才需要跟踪状态。
void ULyraHeroComponent::OnRegister()
{
    Super::OnRegister();
    if (GetWorld() && GetWorld()->IsGameWorld()) RegisterInitStateFeature();
}

// 开始时先尝试一轮。条件不足时由后续回调重试。
void ULyraHeroComponent::BeginPlay()
{
    Super::BeginPlay();
    CheckDefaultInitialization();
}

// 销毁前撤销登记。
void ULyraHeroComponent::EndPlay(const EEndPlayReason::Type Reason)
{
    UnregisterInitStateFeature();
    Super::EndPlay(Reason);
}

// 只前进到满足条件的最后一站。
void ULyraHeroComponent::CheckDefaultInitialization()
{
    using namespace LyraGameplayTags;
    static const TArray<FGameplayTag> Chain = {
        InitState_Spawned, InitState_DataAvailable, InitState_DataInitialized, InitState_GameplayReady
    };
    // 先从空状态进入第一站，后面的函数只能从表里已有的一站继续。
    if (!GetInitState().IsValid())
    {
        TryToChangeInitState(InitState_Spawned);
    }
    ContinueInitStateChain(Chain);
}

// 本地玩家接管时 UE 可能重建输入组件。新组件需要自己的绑定。
void ULyraHeroComponent::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    if (!Cast<ULyraInputComponent>(PlayerInputComponent))
    {
        UE_LOG(LogTemp, Warning, TEXT("S01 expected LyraInputComponent"));
        return;
    }
    if (PendingInput.Get() == PlayerInputComponent) return;
    PendingInput = PlayerInputComponent;
    if (GetInitState() == LyraGameplayTags::InitState_GameplayReady)
    {
        InitializePlayerInput(PlayerInputComponent);
        return;
    }
    CheckDefaultInitialization();
}

// 先检查本地控制器、输入组件和角色数据，再进入绑定阶段。
bool ULyraHeroComponent::CanChangeInitState(UGameFrameworkComponentManager* Manager, FGameplayTag Current, FGameplayTag Desired) const
{
    using namespace LyraGameplayTags;
    APawn* Pawn = GetPawn<APawn>();
    if (!Pawn) return false;
    if (!Current.IsValid() && Desired == InitState_Spawned) return true;
    if (Current == InitState_Spawned && Desired == InitState_DataAvailable)
    {
        APlayerController* PC = Cast<APlayerController>(Pawn->GetController());
        auto* Ext = Pawn->FindComponentByClass<ULyraPawnExtensionComponent>();
        return HasBegunPlay() && PC && PC->GetLocalPlayer() && Cast<ULyraInputComponent>(PendingInput.Get())
            && Ext && Ext->GetPawnData() && Ext->GetPawnData()->InputConfig;
    }
    if (Current == InitState_DataAvailable && Desired == InitState_DataInitialized) return true;
    return Current == InitState_DataInitialized && Desired == InitState_GameplayReady;
}

// 管理器成功批准数据初始化时才绑定，不在每一帧查询标签。
void ULyraHeroComponent::HandleChangeInitState(UGameFrameworkComponentManager* Manager, FGameplayTag Current, FGameplayTag Desired)
{
    if (Desired == LyraGameplayTags::InitState_DataInitialized)
    {
        InitializePlayerInput(PendingInput.Get());
    }
}

// 第 18 课只需要 Move，第 20 课添加 Look 后重新播放就能一起绑定。
void ULyraHeroComponent::InitializePlayerInput(UInputComponent* PlayerInputComponent)
{
    APawn* Pawn = GetPawn<APawn>();
    auto* PC = CastChecked<APlayerController>(Pawn->GetController());
    auto* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer());
    if (!ensure(Subsystem)) return;
    for (const auto& Entry : DefaultInputMappings)
    {
        if (const auto* IMC = Entry.InputMapping.LoadSynchronous())
        {
            Subsystem->AddMappingContext(IMC, Entry.Priority);
        }
    }
    const auto* Data = Pawn->FindComponentByClass<ULyraPawnExtensionComponent>()->GetPawnData();
    auto* Input = CastChecked<ULyraInputComponent>(PlayerInputComponent);
    Input->BindNativeAction(Data->InputConfig.Get(), LyraGameplayTags::InputTag_Move, ETriggerEvent::Triggered,
        this, &ThisClass::Input_Move, true);
    Input->BindNativeAction(Data->InputConfig.Get(), LyraGameplayTags::InputTag_Look_Mouse, ETriggerEvent::Triggered,
        this, &ThisClass::Input_LookMouse, false);
    UE_LOG(LogTemp, Display, TEXT("S01 Hero Config=%s Mappings=%d Bindings=%d"),
        *Data->InputConfig->GetName(), DefaultInputMappings.Num(), Input->GetActionEventBindings().Num());
}

// 只用控制器的水平角。X 管左右，Y 管前后。
void ULyraHeroComponent::Input_Move(const FInputActionValue& Value)
{
    APawn* Pawn = GetPawn<APawn>();
    if (!Pawn || !Pawn->GetController()) return;
    const FVector2D Axis = Value.Get<FVector2D>();
    const FRotator Yaw(0, Pawn->GetControlRotation().Yaw, 0);
    Pawn->AddMovementInput(Yaw.RotateVector(FVector::RightVector), Axis.X);
    Pawn->AddMovementInput(Yaw.RotateVector(FVector::ForwardVector), Axis.Y);
}

// Enhanced Input 提供鼠标增量，不额外乘帧间隔。
void ULyraHeroComponent::Input_LookMouse(const FInputActionValue& Value)
{
    if (APawn* Pawn = GetPawn<APawn>())
    {
        const FVector2D Axis = Value.Get<FVector2D>();
        Pawn->AddControllerYawInput(Axis.X);
        Pawn->AddControllerPitchInput(-Axis.Y);
    }
}
~~~
