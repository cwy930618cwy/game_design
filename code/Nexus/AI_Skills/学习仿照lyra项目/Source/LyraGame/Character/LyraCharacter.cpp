// 版权归 Epic Games 所有，保留所有权利。

// 引入第 16 课的角色声明，下面要实现它的构造函数。
#include "LyraCharacter.h"

// 引入胶囊体组件的完整定义，下面要调用它的尺寸初始化方法。
#include "Components/CapsuleComponent.h"

// 引入骨骼网格组件的完整定义，下面要设置它的相对旋转。
#include "Components/SkeletalMeshComponent.h"

// 引入第 14 课的相机类型，下面要创建它。
#include "Camera/LyraCameraComponent.h"

// 引入扩展组件的完整定义，构造函数创建组件时要用到它。
#include "Character/LyraPawnExtensionComponent.h"

// 引入第 12 课的移动组件类型，下面要把它指定给父类。
#include "LyraCharacterMovementComponent.h"

// 胶囊体负责角色与场景的移动碰撞，名称来自 DefaultEngine.ini。
static const FName NAME_LyraCharacterCollisionProfile_Capsule(TEXT("LyraPawnCapsule"));
// 骨骼网格使用独立的查询规则，避免与胶囊体重复阻挡。
static const FName NAME_LyraCharacterCollisionProfile_Mesh(TEXT("LyraPawnMesh"));

// UE 构造角色时调用。入参 ObjectInitializer 由 UE 提供，无出参、无返回值。
ALyraCharacter::ALyraCharacter(const FObjectInitializer& ObjectInitializer)
    // 先指定默认移动组件的类型，再把初始化器交给父类构造函数。
    : Super(ObjectInitializer.SetDefaultSubobjectClass<ULyraCharacterMovementComponent>(
        ACharacter::CharacterMovementComponentName))
{
    // 角色自身不注册主 Tick。各组件保留各自的更新方式。
    PrimaryActorTick.bCanEverTick = false;
    // 角色主 Tick 初始也不启用。
    PrimaryActorTick.bStartWithTickEnabled = false;
    // 传入网络距离阈值的平方，单位是平方厘米。无出参和返回值。
    SetNetCullDistanceSquared(900000000.0f);
    // 取出父类为当前角色创建的胶囊体。无入参，返回现有组件的指针。
    UCapsuleComponent* CapsuleComp = GetCapsuleComponent();

    // 按原版 Lyra 的尺寸初始化。第一个参数是半径，第二个是半高，单位厘米。无返回值。
    CapsuleComp->InitCapsuleSize(40.0f, 90.0f);
    
    // 传入胶囊碰撞预设名，让胶囊使用该预设。
    CapsuleComp->SetCollisionProfileName(NAME_LyraCharacterCollisionProfile_Capsule);

    // 取出父类为当前角色创建的骨骼网格组件。无入参，返回已有组件的指针。
    USkeletalMeshComponent* MeshComp = GetMesh();

    // 设置网格相对胶囊体的旋转。依次传入俯仰 0°、偏航 −90°、翻滚 0°。无返回值。
    MeshComp->SetRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));

    // 传入网格碰撞预设名，让模型使用另一份预设。
    MeshComp->SetCollisionProfileName(NAME_LyraCharacterCollisionProfile_Mesh);

    // 取回当前角色已有的移动组件。传入父类指针，返回指向同一个组件的 Lyra 子类指针。
    ULyraCharacterMovementComponent* LyraMoveComp = CastChecked<ULyraCharacterMovementComponent>(GetCharacterMovement());

    // 重力倍率设为 1，沿用基础重力。
    LyraMoveComp->GravityScale = 1.0f;

    // 最大加速度设为 2400 厘米/秒²，使用原版 Lyra 的数值。
    LyraMoveComp->MaxAcceleration = 2400.0f;

    // 制动时，把选中的摩擦值乘以这个倍率。1 表示保持原值。
    LyraMoveComp->BrakingFrictionFactor = 1.0f;

    // 单独的制动摩擦值。只有开启独立制动摩擦时才会选用它。
    LyraMoveComp->BrakingFriction = 6.0f;

    // 地面摩擦，影响移动方向改变的快慢。默认也用于地面制动。
    LyraMoveComp->GroundFriction = 8.0f;

    // 地面制动时，沿当前速度的反方向施加恒定减速度，单位为厘米/秒²。
    LyraMoveComp->BrakingDecelerationWalking = 1400.0f;

    // 关闭移动组件按控制器期望朝向逐渐转身的功能。
    LyraMoveComp->bUseControllerDesiredRotation = false;

    // 关闭移动组件按加速度方向自动转身的功能，让角色可以横移。
    LyraMoveComp->bOrientRotationToMovement = false;

    // 设置移动组件自动转向时的角速度上限，依次为俯仰、偏航、翻滚，单位为度/秒。
    LyraMoveComp->RotationRate = FRotator(0.0f, 720.0f, 0.0f);

    // 动画提供根运动时，跳过移动组件的 PhysicsRotation 转向步骤。
    LyraMoveComp->bAllowPhysicsRotationDuringAnimRootMotion = false;

    // 让当前移动组件支持蹲伏。这里只开启能力，角色仍然站着。
    LyraMoveComp->GetNavAgentPropertiesRef().bCanCrouch = true;

    // 允许角色蹲着走下平台边缘，仍然受总开关 bCanWalkOffLedges 控制。
    LyraMoveComp->bCanWalkOffLedgesWhenCrouching = true;

    // 设置蹲伏时的胶囊体半高。传入 65 厘米，无出参、无返回值。
    LyraMoveComp->SetCrouchedHalfHeight(65.0f);

    // 给当前角色创建扩展组件。传入子对象名，返回组件指针，保存到 PawnExtComponent。
    PawnExtComponent = CreateDefaultSubobject<ULyraPawnExtensionComponent>(TEXT("PawnExtensionComponent"));

    // 给当前角色创建相机，将返回的组件指针保存到头文件第 30 行的成员中。
    CameraComponent = CreateDefaultSubobject<ULyraCameraComponent>(TEXT("CameraComponent"));

    // 设置相机初始相对位置，向后 300 厘米，左右不偏移，向上 75 厘米。
    CameraComponent->SetRelativeLocation(FVector(-300.0f, 0.0f, 75.0f));

    // 上下看时，角色整体保留自己的俯仰角。
    bUseControllerRotationPitch = false;

    // 左右转动视角时，让角色整体跟随控制器的水平朝向。
    bUseControllerRotationYaw = true;

    // 视角左右侧倾时，角色整体保留自己的翻滚角。
    bUseControllerRotationRoll = false;

    // 设置站立时的默认眼高，从碰撞胶囊中心向上量 80 厘米。
    BaseEyeHeight = 80.0f;

    // 设置蹲伏时的眼高，从蹲下后的碰撞胶囊中心向上量 50 厘米。
    CrouchedEyeHeight = 50.0f;
}

// 玩家或 AI 接管，父类先保存新控制器。
void ALyraCharacter::PossessedBy(AController* NewController)
{
    Super::PossessedBy(NewController);
    PawnExtComponent->HandleControllerChanged();
}

// 父类先解除控制，再通知扩展组件。
void ALyraCharacter::UnPossessed()
{
    Super::UnPossessed();
    PawnExtComponent->HandleControllerChanged();
}

// 客户端收到控制器后继续准备角色。
void ALyraCharacter::OnRep_Controller()
{
    Super::OnRep_Controller();
    PawnExtComponent->HandleControllerChanged();
}

// 玩家状态同步完成后继续检查初始化条件。
void ALyraCharacter::OnRep_PlayerState()
{
    Super::OnRep_PlayerState();
    PawnExtComponent->HandlePlayerStateReplicated();
}

// 输入组件由引擎创建，角色只负责把就绪事件转给扩展组件。
void ALyraCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    PawnExtComponent->SetupPlayerInputComponent();
}

// 英雄组件每次触发蹲伏输入时调用。读取当前角色状态并发出请求，无入参、无出参、无返回值。
void ALyraCharacter::ToggleCrouch()
{
    // 取出这个角色已有的移动组件。本方法通过该指针只读取状态。
    const ULyraCharacterMovementComponent* LyraMoveComp = CastChecked<ULyraCharacterMovementComponent>(GetCharacterMovement());

    // 已经蹲下，或者已经请求蹲下但还没执行，就请求起身或取消待执行的蹲伏。
    if (IsCrouched() || LyraMoveComp->bWantsToCrouch)
    {
        // 清除蹲伏请求。使用默认参数，无返回值。
        UnCrouch();
    }
    // 当前没有蹲伏请求，而且处于地面移动模式，才发起新的蹲伏请求。
    else if (LyraMoveComp->IsMovingOnGround())
    {
        // 请求当前角色蹲下。使用默认参数，无返回值。
        Crouch();
    }
}

// UE 查询角色能否跳跃时调用。无入参、无出参，返回引擎其余跳跃条件的判断结果。
bool ALyraCharacter::CanJumpInternal_Implementation() const
{
    // 沿用 UE 的移动状态、跳跃次数和按住时间检查，去掉角色层的蹲伏限制。
    return JumpIsAllowedInternal();
}