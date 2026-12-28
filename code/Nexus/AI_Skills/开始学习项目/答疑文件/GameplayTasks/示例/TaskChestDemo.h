#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TaskChestDemo.generated.h"

class UGameplayTasksComponent;

UCLASS()
class NEXUS_API ATaskChestDemo : public AActor
{
    GENERATED_BODY()

public:
    ATaskChestDemo();

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY(VisibleAnywhere, Category = "Demo")
    TObjectPtr<UGameplayTasksComponent> Tasks;

    UPROPERTY(VisibleInstanceOnly, Category = "Demo")
    bool bIsOpen = false;

    UFUNCTION()
    void OpenChest();
};
