#include "LyraCharacter.h"
#include "LyraCharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"

// 把替换类型传给父类，让它只创建一个移动组件。
ALyraCharacter::ALyraCharacter(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer.SetDefaultSubobjectClass<ULyraCharacterMovementComponent>(
        ACharacter::CharacterMovementComponentName))
{
    // 由根胶囊挡路，骨骼网格不重复碰撞。
    GetCapsuleComponent()->InitCapsuleSize(40.0f, 90.0f);
    GetCapsuleComponent()->SetCollisionProfileName(TEXT("LyraPawnCapsule"));
    GetMesh()->SetCollisionProfileName(TEXT("LyraPawnMesh"));

    // 身体只跟随控制器的水平朝向。
    bUseControllerRotationYaw = true;
    bUseControllerRotationPitch = false;
    bUseControllerRotationRoll = false;
    GetCharacterMovement()->bOrientRotationToMovement = false;
}
