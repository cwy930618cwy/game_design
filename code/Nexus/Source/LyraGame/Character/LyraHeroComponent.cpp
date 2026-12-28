// Copyright Epic Games, Inc. All Rights Reserved.
// 版权归 Epic Games 所有，保留所有权利。
#include "LyraHeroComponent.h"
#include "Components/GameFrameworkComponentManager.h"
#include "Components/GameFrameworkComponentDelegates.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "LyraGameplayTags.h"
#include "Character/LyraPawnExtensionComponent.h"
#include "Input/LyraInputComponent.h"
#include "Engine/LocalPlayer.h"
#include "Engine/World.h"
#include "GameFramework/PlayerState.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "UserSettings/EnhancedInputUserSettings.h"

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

// 先注销功能，再让父类处理引擎传来的离场原因。
void ULyraHeroComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UnregisterInitStateFeature();
	Super::EndPlay(EndPlayReason);
}

// 等待角色扩展确认数据已初始化。
void ULyraHeroComponent::OnActorInitStateChanged(const FActorInitStateChangedParams& Params)
{
	if (Params.FeatureName == ULyraPawnExtensionComponent::NAME_ActorFeatureName && Params.FeatureState == LyraGameplayTags::InitState_DataInitialized)
	{
		CheckDefaultInitialization();
	}
}

// 由引擎依次验证状态转换，等待中的组件会在下一次通知时继续。
void ULyraHeroComponent::CheckDefaultInitialization()
{
	// 状态顺序与游戏实例中的注册顺序一致。
	static const TArray<FGameplayTag> StateChain = {
		LyraGameplayTags::InitState_Spawned, LyraGameplayTags::InitState_DataAvailable,
		LyraGameplayTags::InitState_DataInitialized, LyraGameplayTags::InitState_GameplayReady
	};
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
	if (CurrentState == LyraGameplayTags::InitState_DataAvailable && DesiredState == LyraGameplayTags::InitState_DataInitialized)
	{
		return Manager->HasFeatureReachedInitState(Pawn, ULyraPawnExtensionComponent::NAME_ActorFeatureName, LyraGameplayTags::InitState_DataInitialized);
	}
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

	// 所有原生动作从同一份输入配置查找，无需写死资产路径。
	const ULyraInputConfig* InputConfig = PawnData->InputConfig;
	LyraIC->BindNativeAction(InputConfig, LyraGameplayTags::InputTag_Move, ETriggerEvent::Triggered, this, &ThisClass::Input_Move);
	LyraIC->BindNativeAction(InputConfig, LyraGameplayTags::InputTag_Look_Mouse, ETriggerEvent::Triggered, this, &ThisClass::Input_LookMouse);
	LyraIC->BindNativeAction(InputConfig, LyraGameplayTags::InputTag_Look_Stick, ETriggerEvent::Triggered, this, &ThisClass::Input_LookStick);

	bReadyToBindInputs = true;
	UGameFrameworkComponentManager::SendGameFrameworkComponentExtensionEvent(PC, NAME_BindInputsNow);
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
