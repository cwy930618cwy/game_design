// 版权归 Epic Games 所有，保留所有权利。
#include "LyraCharacter.h"
#include "Character/LyraPawnExtensionComponent.h"

// 手写版已有。UE 创建角色时传入初始化器，构造函数没有返回值。
ALyraCharacter::ALyraCharacter(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
    // 你手写的 LyraCharacter.cpp 第 82 行。为当前角色创建组件，保存返回的指针。
    PawnExtComponent = CreateDefaultSubobject<ULyraPawnExtensionComponent>(TEXT("PawnExtensionComponent"));
}

// Lyra 补充。单机下控制器接管角色时，UE 传入新控制器，无出参、无返回值。
void ALyraCharacter::PossessedBy(AController* NewController)
{
    // 先让父类完成接管，之后组件才查得到新控制器。
    Super::PossessedBy(NewController);

    // 接管可能早于或晚于 BeginPlay。通知同一组件从当前进度重新检查。
    PawnExtComponent->HandleControllerChanged();
}
