#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "GameFramework/Actor.h"
#include "HelloAbilityDemo.generated.h"

class UAbilitySystemComponent;

// 技能本身只负责本次释放的逻辑。
UCLASS()
class NEXUS_API UGA_Hello : public UGameplayAbility
{
	GENERATED_BODY()

public:

protected
};

// 放进关卡或在单机 PIE 中生成，才会运行这个演示。
UCLASS()
class NEXUS_API AHelloAbilityDemo : public AActor
{
	GENERATED_BODY()

public:
	AHelloAbilityDemo();

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(VisibleAnywhere, Category = "GAS")
	TObjectPtr<UAbilitySystemComponent> AbilitySystem;
};
