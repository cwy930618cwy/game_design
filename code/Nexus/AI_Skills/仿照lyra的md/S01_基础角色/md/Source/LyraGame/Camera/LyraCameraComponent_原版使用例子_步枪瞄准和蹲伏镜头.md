# 原版 Lyra 在哪用 LyraCameraComponent.h？看步枪瞄准和角色蹲伏

[你手写的头文件](../../../../../../学习仿照lyra项目/Source/LyraGame/Camera/LyraCameraComponent.h#L12) · [原版 Lyra 5.6 头文件](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Camera/LyraCameraComponent.h#L36) · [第 14 课](../../../从零开始/14_知道角色怎么找到它的相机_LyraCameraComponent.h.md)

**先打开原版 [LyraRangedWeaponInstance.cpp 第 197 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Weapons/LyraRangedWeaponInstance.cpp#L197)。** 这个文件写的是远程武器。步枪要计算子弹会散开多少，就在这里调用你写的 `FindCameraComponent(Pawn)`，读取持枪角色的相机状态。

沿用原版 `ShooterCore` 淘汰模式的射击英雄 [B_Hero_ShooterMannequin](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/GameFeatures/ShooterCore/Content/Game/B_Hero_ShooterMannequin.uasset)。把你头文件里的两个方法放回这个英雄身上看。

    步枪手里有持枪角色                         第 23 行
    持枪角色 ─── FindCameraComponent(Pawn) ───→ 角色身上的相机
                                                   │
    第三人称镜头已有这台相机                        │ 第 27 行
    持枪角色 ←──────── GetTargetActor() ───────────┘

**两个方法由不同的代码调用。** 步枪找相机，是为了读瞄准状态。镜头找角色，是为了读蹲伏状态。

## 1. 先看这个头文件被谁引入

在原版 `Source/LyraGame` 里，下面三个文件都写了这一行。

    // 引入相机组件的声明，让当前文件能使用 ULyraCameraComponent。
    #include "Camera/LyraCameraComponent.h"

| 谁引入 | 它在哪一行使用 | 拿相机做什么 |
| --- | --- | --- |
| [LyraCharacter.cpp 第 6 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L6) | [第 72 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L72) | 给正在创建的角色添加相机 |
| [LyraHeroComponent.cpp 第 17 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L17) | [第 178～180 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L178) | 找到相机，告诉它该找谁选择镜头模式 |
| [LyraRangedWeaponInstance.cpp 第 7 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Weapons/LyraRangedWeaponInstance.cpp#L7) | [第 197～203 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Weapons/LyraRangedWeaponInstance.cpp#L197) | 找到相机，读取瞄准标签和权重 |

`#include` 让编译器认识这个类。**真正给角色创建相机**的是 `ALyraCharacter` 构造函数里的这一句。

    // LyraCharacter.cpp 第 72 行。把新建的相机保存在这个角色的 CameraComponent 成员里。
    CameraComponent = CreateDefaultSubobject<ULyraCameraComponent>(TEXT("CameraComponent"));

所以英雄组件和武器拿同一个角色去查，就能找到同一台相机。

还有一处很短的调用在 [LyraPlayerCameraManager.cpp 第 59～63 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Camera/LyraPlayerCameraManager.cpp#L59)。调试显示时，管理器用 `PCOwner->GetPawn()` 取得玩家控制的角色，用 `FindCameraComponent(Pawn)` 找到相机，再调用 `CameraComponent->DrawDebug(Canvas)` 画出调试信息。

## 2. 你的第 23 行，步枪怎么调用它？

打开 [LyraRangedWeaponInstance.cpp 第 166 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Weapons/LyraRangedWeaponInstance.cpp#L166)，找到 `ULyraRangedWeaponInstance::UpdateMultipliers`。下面从这个函数摘出和相机有关的几行。

    // 第 170 行。取出装备这把枪的角色。
    APawn* Pawn = GetPawn();

    // 第 196 行。先按没有瞄准处理。
    float AimingAlpha = 0.0f;

    // 第 197 行。把持枪角色传给你学的静态方法，返回值存进局部变量 CameraComponent。
    if (const ULyraCameraComponent* CameraComponent = ULyraCameraComponent::FindCameraComponent(Pawn))
    {
        // 第 199～200 行。准备两个变量，等相机把结果写进来。
        float TopCameraWeight;
        FGameplayTag TopCameraTag;

        // 第 201 行。相机把镜头权重写入第一个变量，把镜头标签写入第二个变量。
        CameraComponent->GetBlendInfo(TopCameraWeight, TopCameraTag);

        // 第 203 行。标签匹配瞄准镜头时采用它的权重，否则用 0。
        AimingAlpha = (TopCameraTag == TAG_Lyra_Weapon_SteadyAimingCamera) ? TopCameraWeight : 0.0f;
    }

把第 197 行和[你的声明](../../../../../../学习仿照lyra项目/Source/LyraGame/Camera/LyraCameraComponent.h#L23)上下对齐，就知道到底要传什么了。

    // 你的声明。Actor 是方法接收参数时用的名字。
    static ULyraCameraComponent* FindCameraComponent(const AActor* Actor);

    // 原版武器的调用。Pawn 是调用者手里那个持枪角色。
    ULyraCameraComponent::FindCameraComponent(Pawn)

- **`Pawn` 从哪来？** [装备管理器第 86 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Equipment/LyraEquipmentManagerComponent.cpp#L86)创建装备实例时把所属角色作为 `Outer`。[GetPawn() 第 55～58 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Equipment/LyraEquipmentInstance.cpp#L55)取回这个对象并转成 `APawn*`。`APawn` 继承 `AActor`，可以直接传给 `const AActor*`。
- **为什么用 `::`？** 你把 `FindCameraComponent` 声明成了 `static`。手里只有角色时，就能通过类名调用它。
- **为什么下一句改用 `->`？** 此时已经拿到了具体的相机，能向它读取数据。没找到相机时，`if` 里的代码会跳过，`AimingAlpha` 保持为 0。

### 右键瞄准后，这些数据真的用在哪？

原版资源里可以顺着这条线找到瞄准镜头。ADS 指举枪瞄准。

    IMC_ShooterGame              鼠标右键 → IA_ADS
    InputData_ShooterGame_AddOns IA_ADS  → InputTag.Weapon.ADS
    AbilitySet_ShooterHero       这个标签对应 GA_ADS 技能
    GA_ADS                       引用瞄准镜头模式 CM_ThirdPersonADS
    CM_ThirdPersonADS            Camera Type Tag = Lyra.Weapon.SteadyAimingCamera

对应资源依次是 [按键映射](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/GameFeatures/ShooterCore/Content/Input/Mappings/IMC_ShooterGame.uasset)、[输入配置](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/GameFeatures/ShooterCore/Content/Input/Actions/InputData_ShooterGame_AddOns.uasset)、[技能集](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/GameFeatures/ShooterCore/Content/Game/AbilitySet_ShooterHero.uasset)、[瞄准技能](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/GameFeatures/ShooterCore/Content/Input/Abilities/GA_ADS.uasset) 和 [瞄准镜头](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/GameFeatures/ShooterCore/Content/Camera/CM_ThirdPersonADS.uasset)。最后这个标签正是[武器第 13 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Weapons/LyraRangedWeaponInstance.cpp#L13)定义并在第 203 行比较的值。

**按右键负责请求瞄准，武器每次更新时读取相机。** [武器状态组件第 38 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Weapons/LyraWeaponStateComponent.cpp#L38)调用当前武器的 `Tick`，再由 [Tick 第 79 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Weapons/LyraRangedWeaponInstance.cpp#L79)调用 `UpdateMultipliers`。

在原版 [B_WeaponInstance_Rifle](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/GameFeatures/ShooterCore/Content/Weapons/Rifle/B_WeaponInstance_Rifle.uasset) 里，`SpreadAngleMultiplier_Aiming` 配的是 **0.65**。只看[第 205～208 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Weapons/LyraRangedWeaponInstance.cpp#L205)计算的瞄准这一项。

| 相机返回的信息 | `AimingAlpha` | 瞄准这一项的散布倍率 |
| --- | --- | --- |
| 标签不匹配，或没有找到相机 | 0 | 1.00 |
| 标签匹配，且返回的权重为 1 | 1 | 0.65 |

[第 212～213 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Weapons/LyraRangedWeaponInstance.cpp#L212)还会乘上站立、蹲伏和腾空的倍率。[开枪时第 391～397 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Weapons/LyraGameplayAbility_RangedWeapon.cpp#L391)再用散布角计算子弹方向。因此 `0.65` 只代表瞄准这一项。

## 3. 你的第 27 行，镜头为什么要找回角色？

接着看原版英雄按左 Ctrl 蹲下。默认镜头 [CM_ThirdPerson](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Content/Characters/Cameras/CM_ThirdPerson.uasset) 和瞄准镜头 [CM_ThirdPersonADS](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/GameFeatures/ShooterCore/Content/Camera/CM_ThirdPersonADS.uasset) 的 C++ 父类都是 `ULyraCameraMode_ThirdPerson`。它们共用下面的蹲伏处理。

**第一处**，打开 [LyraCameraMode_ThirdPerson.cpp 第 74～90 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Camera/LyraCameraMode_ThirdPerson.cpp#L74)。`UpdateForTarget` 要知道当前角色有没有蹲下。

    // 第 77 行。先拿到目标，再确认它是角色。
    if (const ACharacter* TargetCharacter = Cast<ACharacter>(GetTargetActor()))
    {
        // 第 79 行。现在才能问这个角色有没有蹲下。
        if (TargetCharacter->IsCrouched())
        {
            // 第 81 行。读取这个角色类的默认对象，取得配置的两种眼睛高度。
            const ACharacter* TargetCharacterCDO = TargetCharacter->GetClass()->GetDefaultObject<ACharacter>();

            // 第 82 行。用蹲下时的眼睛高度减去站立时的眼睛高度。
            const float CrouchedHeightAdjustment = TargetCharacterCDO->CrouchedEyeHeight - TargetCharacterCDO->BaseEyeHeight;

            // 第 84～86 行。只改变上下方向的目标偏移，结束本次计算。
            SetTargetCrouchOffset(FVector(0.f, 0.f, CrouchedHeightAdjustment));
            return;
        }
    }

    // 第 90 行。没有蹲下时，目标偏移回到零。
    SetTargetCrouchOffset(FVector::ZeroVector);

**第二处**，上面的 `GetTargetActor()` 先进入[相机模式的同名函数](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Camera/LyraCameraMode.cpp#L75)。看清楚 `->` 左边的对象。

    // LyraCameraMode.cpp 第 75～80 行。这个函数属于相机模式。
    AActor* ULyraCameraMode::GetTargetActor() const
    {
        // 取到这个镜头模式所属的相机组件。
        const ULyraCameraComponent* LyraCameraComponent = GetLyraCameraComponent();

        // 这里才调用你学的相机组件方法。
        return LyraCameraComponent->GetTargetActor();
    }

**第三处**，进入[原版 LyraCameraComponent.h 第 41 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Camera/LyraCameraComponent.h#L41)。和[你手写的第 27 行](../../../../../../学习仿照lyra项目/Source/LyraGame/Camera/LyraCameraComponent.h#L27)一样。

    // 相机已经知道自己属于谁，所以括号里不用传任何参数。
    virtual AActor* GetTargetActor() const { return GetOwner(); }

第 1 节里创建相机的是持枪角色，所以这里返回持枪角色。即使准星正对着敌人，`IsCrouched()` 检查的也是自己。拿到结果后，[第三人称模式第 37～40 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Camera/LyraCameraMode_ThirdPerson.cpp#L37)把蹲伏偏移加到镜头基准点上。

## 4. 在 Rider 里只跟这两条线

    步枪更新散布
    LyraRangedWeaponInstance.cpp:197
        └─ FindCameraComponent(Pawn)   → 你手写的第 23 行
           └─ 相机返回给步枪，步枪接着读 GetBlendInfo()

    第三人称镜头更新蹲伏高度
    LyraCameraMode_ThirdPerson.cpp:77
        └─ LyraCameraMode.cpp:79
           └─ 相机的 GetTargetActor()  → 你手写的第 27 行
              └─ 角色返回给镜头，镜头接着查 IsCrouched()

在原版工程里打开上面两个入口，光标放在方法名上按 `F12`。原版把 `FindCameraComponent` 的实现直接写在[头文件第 38 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Camera/LyraCameraComponent.h#L38)。手写课把它拆到了 `.cpp`，而 `GetBlendInfo` 和镜头模式是原版已有的后续功能，当前练习只需看懂两个查找方法。
