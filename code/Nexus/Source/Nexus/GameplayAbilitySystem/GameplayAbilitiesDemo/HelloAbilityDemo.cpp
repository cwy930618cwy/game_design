#include "HelloAbilityDemo.h"

#include "AbilitySystemComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/Engine.h"

AHelloAbilityDemo::AHelloAbilityDemo()
{
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
	AbilitySystem = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystem"));
}

void AHelloAbilityDemo::BeginPlay()
{
	Super::BeginPlay();
	if (!HasAuthority())
	{
		return;
	}

	// 这个 Actor 既持有技能，也负责施放技能。
	AbilitySystem->InitAbilityActorInfo(this, this);
	const FGameplayAbilitySpecHandle HelloHandle =
		AbilitySystem->GiveAbility(FGameplayAbilitySpec(UGA_Hello::StaticClass(), 1));
	if (!HelloHandle.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("[GAS01] GiveAbility failed"));
		return;
	}

	UE_LOG(LogTemp, Display, TEXT("[GAS01] 1. Granted GA_Hello"));
	if (!AbilitySystem->TryActivateAbility(HelloHandle))
	{
		UE_LOG(LogTemp, Warning, TEXT("[GAS01] Activation rejected"));
	}
}

UGA_Hello::UGA_Hello()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerOnly;
}

void UGA_Hello::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		UE_LOG(LogTemp, Warning, TEXT("[GAS01] Commit failed"));
		EndAbility(Handle, ActorInfo, ActivationInfo, false, true);
		return;
	}

	UE_LOG(LogTemp, Display, TEXT("[GAS01] 2. Hello, GAS!"));
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(INDEX_NONE, 5.f, FColor::Green, TEXT("Hello, GAS!"));
	}

	EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
	UE_LOG(LogTemp, Display, TEXT("[GAS01] 3. Ended GA_Hello"));
}
