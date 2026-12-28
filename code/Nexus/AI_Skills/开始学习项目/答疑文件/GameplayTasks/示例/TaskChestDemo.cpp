#include "TaskChestDemo.h"

#include "Components/SceneComponent.h"
#include "GameplayTasksComponent.h"
#include "Tasks/GameplayTask_WaitDelay.h"

ATaskChestDemo::ATaskChestDemo()
{
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
    Tasks = CreateDefaultSubobject<UGameplayTasksComponent>(TEXT("Tasks"));
}

void ATaskChestDemo::BeginPlay()
{
    Super::BeginPlay();

    UGameplayTask_WaitDelay* Delay =
        UGameplayTask_WaitDelay::TaskWaitDelay(*Tasks, 2.0f);

    if (!Delay)
    {
        UE_LOG(LogTemp, Error, TEXT("[GT01] Cannot create delay task"));
        return;
    }

    Delay->OnFinish.AddDynamic(this, &ATaskChestDemo::OpenChest);

    UE_LOG(LogTemp, Display, TEXT("[GT01] 1. Start waiting"));
    Delay->ReadyForActivation();
    UE_LOG(LogTemp, Display, TEXT("[GT01] 2. Still running, open=%d"), bIsOpen ? 1 : 0);
}

void ATaskChestDemo::OpenChest()
{
    bIsOpen = true;
    UE_LOG(LogTemp, Display, TEXT("[GT01] 3. OpenChest, open=%d"), bIsOpen ? 1 : 0);
}
