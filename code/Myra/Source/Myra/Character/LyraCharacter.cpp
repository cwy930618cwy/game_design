#include "LyraCharacter.h"
#include "LyraHeroComponent.h"
#include "LyraPawnExtensionComponent.h"
#include "Engine/World.h"
#include "Camera/LyraCameraComponent.h"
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

    // 子组件挂在胶囊上，初始相对位置在身后 300、上方 75 厘米。
    CameraComponent = CreateDefaultSubobject<ULyraCameraComponent>(TEXT("CameraComponent"));
    CameraComponent->SetupAttachment(GetRootComponent());
    CameraComponent->SetRelativeLocation(FVector(-300, 0, 75));
    // 扩展组件没有空间位置，无需挂在胶囊上。
    PawnExtComponent = CreateDefaultSubobject<ULyraPawnExtensionComponent>(TEXT("PawnExtensionComponent"));
}

// 只在游戏世界中读取关卡实例上的练习数据。
void ALyraCharacter::PostInitializeComponents()
{
    Super::PostInitializeComponents();
    if (GetWorld()->IsGameWorld() && PracticePawnData)
    {
        PawnExtComponent->SetPawnData(PracticePawnData);
    }
}

// 入口由 UE 调用。保留父类已有的输入设置。
void ALyraCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    if (auto* Hero = FindComponentByClass<ULyraHeroComponent>())
    {
        Hero->SetupPlayerInputComponent(PlayerInputComponent);
    }
}
