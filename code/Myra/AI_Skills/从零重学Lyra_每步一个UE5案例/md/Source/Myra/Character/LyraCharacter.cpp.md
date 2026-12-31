# 构造函数怎样设置胶囊

[回到第 06 课](../../../课堂记录/06_写出第一个C++角色类.md) · [课堂目录](../../../课堂记录/00_课堂目录.md)

**文件位置**　`Source/Myra/Character/LyraCharacter.cpp`

Super 先接收初始化信息。父类创建的胶囊此时已经存在，GetCapsuleComponent 取得它的地址，箭头运算符调用它的方法。

```cpp
#include "LyraCharacter.h"
#include "Components/CapsuleComponent.h"

// 先让父类创建胶囊等组件，再设置这个角色的默认尺寸。
ALyraCharacter::ALyraCharacter(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
    // 两个参数分别是半径、半高，单位为厘米。全高为 180 厘米。
    GetCapsuleComponent()->InitCapsuleSize(40.0f, 90.0f);
}
```

InitCapsuleSize 的参数按半径、半高排列，单位为厘米。半高 90 对应全高 180。这个类目前沿用引擎移动组件，后续再加入原版角色用到的自定义组件。

[Myra 项目描述](../../../Myra.uproject.md) · [查看引擎的 InitCapsuleSize](<D:/ue5/Epic Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/Components/CapsuleComponent.h#L182>) · [对照蓝图数值](../../../课堂记录/07_用LyraCharacter创建角色蓝图.md)

<!-- S01-STEP-CODE -->

[第 09 课](#s09) · [第 10 课](#s10) · [第 17 课](#s17) · [第 18 课](#s18)

下面按课号给出文件的完整内容。已有文件请对照当前课号合并，不要把两个版本首尾相接。

<a id="s09"></a>

## 第 09 课 · 移动组件和胶囊碰撞

[回到本课](../../../课堂记录/S01_从空白到角色移动/09_移动组件和胶囊碰撞.md) · [总入口](../../../课堂记录/S01_从空白到角色移动/00_明天从这里开始.md)

~~~cpp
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
~~~

<a id="s10"></a>

## 第 10 课 · 让相机跟随角色

[回到本课](../../../课堂记录/S01_从空白到角色移动/10_让相机跟随角色.md) · [总入口](../../../课堂记录/S01_从空白到角色移动/00_明天从这里开始.md)

~~~cpp
#include "LyraCharacter.h"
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
}
~~~

<a id="s17"></a>

## 第 17 课 · 角色数据与四个初始化状态

[回到本课](../../../课堂记录/S01_从空白到角色移动/17_角色数据与四个初始化状态.md) · [总入口](../../../课堂记录/S01_从空白到角色移动/00_明天从这里开始.md)

~~~cpp
#include "LyraCharacter.h"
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
~~~

<a id="s18"></a>

## 第 18 课 · 让Hero接通W键

[回到本课](../../../课堂记录/S01_从空白到角色移动/18_让Hero接通W键.md) · [总入口](../../../课堂记录/S01_从空白到角色移动/00_明天从这里开始.md)

~~~cpp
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
~~~
