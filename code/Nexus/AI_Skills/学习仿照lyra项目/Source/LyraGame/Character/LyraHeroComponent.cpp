// 版权归 Epic Games 所有，保留所有权利。
// 先引入本组件的声明。
#include "LyraHeroComponent.h"
// 后面要读取当前组件所属的 Pawn。
#include "GameFramework/Pawn.h"
// 取得四个初始化标签。
#include "LyraGameplayTags.h"
// 读取扩展组件声明的静态功能名。
#include "Character/LyraPawnExtensionComponent.h"
// 取得玩家控制器和它关联的本地玩家。
#include "GameFramework/PlayerController.h"
// 读取玩家状态对象的拥有者。
#include "GameFramework/PlayerState.h"
// 引入管理器的完整声明，用它按功能名查询进度。
#include "Components/GameFrameworkComponentManager.h"
// 这里会访问 Params 里面的功能名和新阶段。
#include "Components/GameFrameworkComponentDelegates.h"
// 定义项目的输入组件，提供 BindNativeAction。
#include "Input/LyraInputComponent.h"
// 定义本地玩家对象，提供取子系统的方法。
#include "Engine/LocalPlayer.h"
// 定义增强输入的本地玩家子系统。
#include "EnhancedInputSubsystems.h"
// 提供英雄蓝图选用的按键映射资产类型。
#include "InputMappingContext.h"
// 提供向玩家输入设置登记映射的方法。
#include "UserSettings/EnhancedInputUserSettings.h"
// 引入世界对象的定义，用它查询本帧经过的秒数。
#include "Engine/World.h"

// 摇杆满幅时每秒的旋转角度，沿用 Lyra 的默认值。
namespace LyraHero
{
    // 水平方向的旋转速度。
    static constexpr float LookYawRate = 300.0f;
    // 垂直方向的旋转速度。
    static constexpr float LookPitchRate = 165.0f;
}

// 与 Game Feature 的输入扩展约定使用同一个事件名。
const FName ULyraHeroComponent::NAME_BindInputsNow("BindInputsNow");

// 全部角色共用功能名，具体状态由管理器按角色分别保存。
const FName ULyraHeroComponent::NAME_ActorFeatureName("Hero");

// 将初始化器交给父类，之后只在事件到达时工作。
ULyraHeroComponent::ULyraHeroComponent(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
    PrimaryComponentTick.bCanEverTick = false;
}

// 组件注册时登记功能，使其他组件能够等待它。
void ULyraHeroComponent::OnRegister()
{
    Super::OnRegister();
    RegisterInitStateFeature();
}

// 监听角色扩展组件，进入已生成状态并尝试继续。
void ULyraHeroComponent::BeginPlay()
{
    Super::BeginPlay();
    BindOnActorInitStateChanged(ULyraPawnExtensionComponent::NAME_ActorFeatureName, FGameplayTag(), false);
    ensure(TryToChangeInitState(LyraGameplayTags::InitState_Spawned));
    CheckDefaultInitialization();
}

// 等待角色扩展确认数据已初始化。
void ULyraHeroComponent::OnActorInitStateChanged(const FActorInitStateChangedParams& Params)
{
    if (Params.FeatureName == ULyraPawnExtensionComponent::NAME_ActorFeatureName && Params.FeatureState == LyraGameplayTags::InitState_DataInitialized)
    {
        CheckDefaultInitialization();
    }
}

// 先注销功能，再让父类处理引擎传来的离场原因。
void ULyraHeroComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    UnregisterInitStateFeature();
    Super::EndPlay(EndPlayReason);
}

// 开局或收到初始化通知时，从 Hero 当前阶段继续检查。无入参、无出参、无返回值。
void ULyraHeroComponent::CheckDefaultInitialization()
{
    // 四个阶段的顺序与 LyraGameInstance::Init 中登记的顺序一致。
    static const TArray<FGameplayTag> StateChain = {
        LyraGameplayTags::InitState_Spawned, LyraGameplayTags::InitState_DataAvailable,
        LyraGameplayTags::InitState_DataInitialized, LyraGameplayTags::InitState_GameplayReady
    };

    // 传入阶段数组，由 UE 逐步调用 CanChangeInitState。管理器已记录进度，无需再保存返回的阶段。
    ContinueInitStateChain(StateChain);
}

// 每次只检查相邻的两个状态，返回真时由管理器执行这次转换。
bool ULyraHeroComponent::CanChangeInitState(UGameFrameworkComponentManager* Manager, FGameplayTag CurrentState, FGameplayTag DesiredState) const
{
    // 从当前组件的拥有者取得 Pawn。
    APawn* Pawn = GetPawn<APawn>();
    if (!CurrentState.IsValid() && DesiredState == LyraGameplayTags::InitState_Spawned)
    {
        return Pawn != nullptr;
    }

    // 从 Spawned 进入 DataAvailable，要先确认玩家关系和本地输入。
    if (CurrentState == LyraGameplayTags::InitState_Spawned && DesiredState == LyraGameplayTags::InitState_DataAvailable)
    {
        // 玩家状态和控制器必须已配对，模拟代理无需本地输入。
        const AController* Controller = Pawn->GetController();
        if (!Pawn->GetPlayerState() || (Pawn->GetLocalRole() != ROLE_SimulatedProxy &&
            (!Controller || Controller->PlayerState != Pawn->GetPlayerState() || Pawn->GetPlayerState()->GetOwner() != Controller)))
        {
            return false;
        }
        // 只对本地玩家等待输入组件和本地玩家对象。
        const APlayerController* PC = Cast<APlayerController>(Controller);
        return !Pawn->IsLocallyControlled() || Pawn->IsBotControlled() || (Pawn->InputComponent && PC && PC->GetLocalPlayer());
    }

    // 开始用数据前，先读同一个 Pawn 身上扩展组件的进度。
    if (CurrentState == LyraGameplayTags::InitState_DataAvailable && DesiredState == LyraGameplayTags::InitState_DataInitialized)
    {
        return Manager->HasFeatureReachedInitState(Pawn, ULyraPawnExtensionComponent::NAME_ActorFeatureName, LyraGameplayTags::InitState_DataInitialized);
    }
    // 最后只放行 DataInitialized 到 GameplayReady。
    return CurrentState == LyraGameplayTags::InitState_DataInitialized && DesiredState == LyraGameplayTags::InitState_GameplayReady;
}

// 等角色数据准备完毕后，只给本地玩家绑定输入。
void ULyraHeroComponent::HandleChangeInitState(UGameFrameworkComponentManager* Manager, FGameplayTag CurrentState, FGameplayTag DesiredState)
{
    if (CurrentState == LyraGameplayTags::InitState_DataAvailable && DesiredState == LyraGameplayTags::InitState_DataInitialized)
    {
        // 控制器在接管本地玩家时会创建对应的输入组件。
        APawn* Pawn = GetPawnChecked<APawn>();
        if (Pawn->IsLocallyControlled() && Pawn->InputComponent && GetController<APlayerController>())
        {
            InitializePlayerInput(Pawn->InputComponent);
        }
    }
}

// 使用角色数据选择输入配置，使用英雄蓝图选择默认按键映射。
void ULyraHeroComponent::InitializePlayerInput(UInputComponent* PlayerInputComponent)
{
    // 每个本地玩家拥有独立的增强输入子系统。
    APlayerController* PC = GetController<APlayerController>();
    // 从控制器找到对应的本地玩家。
    ULocalPlayer* LP = PC->GetLocalPlayer();
    // 映射只添加到这个本地玩家。
    UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LP);
    // 输入组件类型由项目输入设置指定。
    ULyraInputComponent* LyraIC = Cast<ULyraInputComponent>(PlayerInputComponent);
    // 通过扩展组件取得本角色的数据。
    const ULyraPawnExtensionComponent* PawnExtComp = ULyraPawnExtensionComponent::FindPawnExtensionComponent(GetOwner());
    // 角色数据决定同一组标签具体对应哪些动作。
    const ULyraPawnData* PawnData = PawnExtComp ? PawnExtComp->GetPawnData<ULyraPawnData>() : nullptr;
    if (!Subsystem || !LyraIC || !PawnData || !PawnData->InputConfig)
    {
        return;
    }

    // 依次添加英雄蓝图指定的输入映射，保留已有控制器的其他映射。
    for (const FInputMappingContextAndPriority& Mapping : DefaultInputMappings)
    {
        // IMC 将具体按键映射为输入动作。
        if (UInputMappingContext* IMC = Mapping.InputMapping.LoadSynchronous())
        {
            if (Mapping.bRegisterWithSettings)
            {
                // 启用玩家设置时登记可重映射的按键。
                if (UEnhancedInputUserSettings* Settings = Subsystem->GetUserSettings())
                {
                    Settings->RegisterInputMappingContext(IMC);
                }
            }
            Subsystem->AddMappingContext(IMC, Mapping.Priority);
        }
    }

    // 从第 62 课已取到的角色数据里读取动作对照表。
    const ULyraInputConfig* InputConfig = PawnData->InputConfig;

    // 让移动动作触发时回调当前 Hero 的 Input_Move。
    LyraIC->BindNativeAction(InputConfig, LyraGameplayTags::InputTag_Move, ETriggerEvent::Triggered, this, &ThisClass::Input_Move);

    // 把鼠标视角动作交给本组件的鼠标回调。
    LyraIC->BindNativeAction(InputConfig, LyraGameplayTags::InputTag_Look_Mouse, ETriggerEvent::Triggered, this, &ThisClass::Input_LookMouse);

    // 把手柄视角动作交给本组件的摇杆回调。
    LyraIC->BindNativeAction(InputConfig, LyraGameplayTags::InputTag_Look_Stick, ETriggerEvent::Triggered, this, &ThisClass::Input_LookStick);

    // 标记当前英雄已经执行完第一轮输入设置。
    bReadyToBindInputs = true;
    // 把 BindInputsNow 事件发给针对玩家控制器登记的扩展。
    UGameFrameworkComponentManager::SendGameFrameworkComponentExtensionEvent(PC, NAME_BindInputsNow);
    // 用同一个名字通知针对角色登记的扩展。
    UGameFrameworkComponentManager::SendGameFrameworkComponentExtensionEvent(GetOwner(), NAME_BindInputsNow);
}

// 将二维动作转换为水平移动方向，抬头或低头不改变移动速度。
void ULyraHeroComponent::Input_Move(const FInputActionValue& InputActionValue)
{
    // 使用此组件所属的角色。
    APawn* Pawn = GetPawnChecked<APawn>();
    // 角色的控制器提供水平方向。
    if (AController* Controller = Pawn->GetController())
    {
        // X 表示左右，Y 表示前后。
        const FVector2D Value = InputActionValue.Get<FVector2D>();
        // 只取偏航角，忽略俯仰和翻滚。
        const FRotator MovementRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        Pawn->AddMovementInput(MovementRotation.RotateVector(FVector::RightVector), Value.X);
        Pawn->AddMovementInput(MovementRotation.RotateVector(FVector::ForwardVector), Value.Y);
    }
}

// 鼠标已经提供本帧的移动增量，直接传给控制器。
void ULyraHeroComponent::Input_LookMouse(const FInputActionValue& InputActionValue)
{
    // 获取输入所控制的角色。
    APawn* Pawn = GetPawnChecked<APawn>();
    // 水平分量控制转身，垂直分量控制视角俯仰。
    const FVector2D Value = InputActionValue.Get<FVector2D>();
    Pawn->AddControllerYawInput(Value.X);
    Pawn->AddControllerPitchInput(Value.Y);
}

// 摇杆读数表示持续的方向和力度，乘以帧时长得到本帧转角。
void ULyraHeroComponent::Input_LookStick(const FInputActionValue& InputActionValue)
{
    // 获取输入所控制的角色。
    APawn* Pawn = GetPawnChecked<APawn>();
    // 读取摇杆两轴的输入幅度。
    const FVector2D Value = InputActionValue.Get<FVector2D>();
    // 当前世界距离上一帧经过的秒数。
    const float DeltaSeconds = GetWorld()->GetDeltaSeconds();
    Pawn->AddControllerYawInput(Value.X * LyraHero::LookYawRate * DeltaSeconds);
    Pawn->AddControllerPitchInput(Value.Y * LyraHero::LookPitchRate * DeltaSeconds);
}
