# Lyra 原版淘汰模式 · B_Hero_ShooterMannequin 在哪用移动组件？

[第 12 课](../../../从零开始/12_角色怎么判断能不能跳_LyraCharacterMovementComponent.h.md) · [你的头文件第 22 行](../../../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacterMovementComponent.h#L22) · [相机的例子](../Camera/LyraCameraComponent_原版使用例子_英雄和相机怎么互相找到.md)

**先打开原版 [LyraCharacter.cpp 第 428 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L428)。** 这里是射击英雄切换蹲伏的代码，可以直接看到你学的类名。

    // 从当前角色身上取出它已有的 Lyra 移动组件。
    const ULyraCharacterMovementComponent* LyraMoveComp =
        CastChecked<ULyraCharacterMovementComponent>(GetCharacterMovement());

`GetCharacterMovement()` 取组件，`CastChecked` 确认它是 Lyra 移动组件，并让后面的代码可以用这个类型访问它。`LyraMoveComp` 就指向当前角色身上的那一个组件。

下面在原版 Lyra 5.6 的 **ShooterCore 淘汰模式**里，跟着同一个英雄看两个操作。按键取自原版默认键盘配置。

    左 Ctrl → 蹲伏 → 角色直接拿到移动组件，问「现在在地上吗？」
    空格    → 跳跃 → 技能先问角色，角色再问移动组件「允许尝试跳吗？」
                                            ↑
                                   你写的 CanAttemptJump()

## 1. 在原版工程里找到这个英雄

在 Lyra 的内容浏览器中搜索下面的资源名。找不到 `ShooterCore` 的资源时，在内容浏览器的「设置」里勾选「显示插件内容」。

1. 打开 [B_ShooterGame_Elimination](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/GameFeatures/ShooterCore/Content/Experiences/B_ShooterGame_Elimination.uasset)，在「类默认值」里看 `Default Pawn Data`，它指向 `HeroData_ShooterGame`。
2. 打开 [HeroData_ShooterGame](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/GameFeatures/ShooterCore/Content/Game/HeroData_ShooterGame.uasset)，看 `Pawn Class`。这里选的是 `B_Hero_ShooterMannequin`。同一份数据还配了输入和技能。
3. 打开 [B_Hero_ShooterMannequin](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/GameFeatures/ShooterCore/Content/Game/B_Hero_ShooterMannequin.uasset)，看左边组件树里的 `Character Movement`。想查它从哪继承，点「类设置」，看「父类」。

    HeroData_ShooterGame
    ├── Pawn Class    → B_Hero_ShooterMannequin    生成哪个角色
    ├── Input Config  → InputData_Hero             输入动作对应哪个标签
    └── Ability Sets  → AbilitySet_ShooterHero      这个角色有哪些技能

原版 [LyraGameMode.cpp 第 338、354 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameMode.cpp#L338)先取 `PawnData->PawnClass`，再用这个类生成角色。沿着蓝图的父类向上找，实际是这四层。

    B_Hero_ShooterMannequin      ShooterCore 里的射击英雄
      ↑ 父类
    B_Hero_Default               /Game/Characters/Heroes/B_Hero_Default
      ↑ 父类
    Character_Default            /Game/Characters/Character_Default
      ↑ 父类
    ALyraCharacter               C++ 角色，编辑器里显示为 LyraCharacter

到最下面这层就找到了组件的来源。看 [LyraCharacter.cpp 第 30～31 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L30)。

    // 创建角色自带的移动组件时，让父类使用 ULyraCharacterMovementComponent。
    ALyraCharacter::ALyraCharacter(const FObjectInitializer& ObjectInitializer)
        : Super(ObjectInitializer.SetDefaultSubobjectClass<ULyraCharacterMovementComponent>(
            ACharacter::CharacterMovementComponentName))

`ACharacter::CharacterMovementComponentName` 指定角色自带的移动组件，尖括号里指定它实际使用的类。所以第 428 行能直接取到它，蓝图里也不用再添加一份。

## 2. 按左 Ctrl，Lyra 直接拿这个组件做什么？

[IMC_Default](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Content/Input/Mappings/IMC_Default.uasset) 里左 Ctrl 对应 `IA_Crouch`。[InputData_Hero](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Content/Input/InputData_Hero.uasset) 把它配在 `Native Input Actions` 里，标签是 `InputTag.Crouch`。

    IA_Crouch
      ↓ 英雄组件绑定的蹲伏回调
    ULyraHeroComponent::Input_Crouch()
      ↓ Character->ToggleCrouch()
    ALyraCharacter::ToggleCrouch()
      ↓ GetCharacterMovement()
    拿到本角色的 ULyraCharacterMovementComponent

点开 [LyraHeroComponent.cpp 第 288 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L288)看绑定，[第 455 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L455)看调用。接着看 [LyraCharacter.cpp 第 430～437 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L430)，这里用到了开头取出的 `LyraMoveComp`。

    // 已经蹲下，或已经请求蹲下，再按一次就请求站起。
    if (IsCrouched() || LyraMoveComp->bWantsToCrouch)
    {
        UnCrouch();
    }
    // 否则，只有移动组件确认正在地面移动时，才请求蹲下。
    else if (LyraMoveComp->IsMovingOnGround())
    {
        Crouch();
    }

**站在地上按左 Ctrl**，会走到 `Crouch()`。**站立起跳后在半空第一次按左 Ctrl**，`IsMovingOnGround()` 返回 `false`，这里就不会请求蹲下。

这一路用的是移动组件的 `bWantsToCrouch` 和 `IsMovingOnGround()`。接下来看你在头文件第 22 行写的那个方法。

## 3. 再按空格，谁会调用你的 CanAttemptJump()？

在原版里打开下面三个资源，找同一个 `InputTag.Jump`。

| 原版资源 | 看哪个字段 | 配置内容 |
| --- | --- | --- |
| [IMC_Default](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Content/Input/Mappings/IMC_Default.uasset) | `Mappings` | 空格 → `IA_Jump` |
| [InputData_Hero](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Content/Input/InputData_Hero.uasset) | `Ability Input Actions` | `IA_Jump` → `InputTag.Jump` |
| [AbilitySet_ShooterHero](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/GameFeatures/ShooterCore/Content/Game/AbilitySet_ShooterHero.uasset) | `Granted Gameplay Abilities` | `InputTag.Jump` 对应 `GA_Hero_Jump` |

原版[英雄组件把输入标签交给技能系统](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L351)。技能系统[按标签找到对应技能](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/AbilitySystem/LyraAbilitySystemComponent.cpp#L186)，处理输入时[尝试激活它](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/AbilitySystem/LyraAbilitySystemComponent.cpp#L283)。

打开 [GA_Hero_Jump](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Content/Characters/Heroes/Abilities/GA_Hero_Jump.uasset) 看「类设置 → 父类」，就能找到 C++ 的 `ULyraGameplayAbility_Jump`。从它的激活检查往下走。

    Lyra 跳跃技能  CanActivateAbility()                    第 28 行
       ↓ LyraCharacter->CanJump()
    UE 角色        CanJump()                              第 299 行
       ↓ CanJumpInternal()
    Lyra 角色      CanJumpInternal_Implementation()        第 464 行
       ↓ JumpIsAllowedInternal()
    UE 角色        JumpIsAllowedInternal()                第 310 行
       ↓ CharacterMovement->CanAttemptJump()
    Lyra 移动组件  CanAttemptJump()                       第 42 行
       └── 把 true 或 false 返回给 UE 角色

源码顺序为 [跳跃技能](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/AbilitySystem/Abilities/LyraGameplayAbility_Jump.cpp#L28) → [UE 角色](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L299) → [Lyra 角色](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L464) → [UE 调用移动组件](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L310) → [Lyra 移动组件](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacterMovementComponent.cpp#L42)。

**为什么搜 Lyra 工程找不到直接调用？** 写着 `CharacterMovement->CanAttemptJump()` 的那一行在 UE 引擎里。第 1 步已经把这个英雄的移动组件指定为 Lyra 的类，所以通过虚函数调用时，执行的正是你学的 `override` 版本。

    // 原版 LyraCharacterMovementComponent.cpp 第 45～46 行。
    // 移动组件允许跳跃，并且当前在地面或处于 Falling 模式。
    return IsJumpAllowed() &&
        (IsMovingOnGround() || IsFalling());

## 4. 那蹲着按跳跃，究竟是哪两行让英雄先站起来再跳？

看原版 [LyraGameplayAbility_Jump.cpp 的 CharacterJumpStart() 第 49～58 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/AbilitySystem/Abilities/LyraGameplayAbility_Jump.cpp#L49)。对本地控制且还没按下跳跃标记的角色，技能依次发出两个请求。

    // 第 55 行。先请求解除蹲伏。
    LyraCharacter->UnCrouch();

    // 第 56 行。再请求起跳。
    LyraCharacter->Jump();

现在把这两处对起来看。`CanAttemptJump()` 返回 `true`，只说明移动状态允许继续检查，角色还会检查跳跃次数等条件。技能执行到 `CharacterJumpStart()` 时，才有上面这两句。

**回到你手写的文件**，只需要对上 [第 22 行的声明](../../../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacterMovementComponent.h#L22)和原版 [第 42 行的实现](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacterMovementComponent.cpp#L42)。上面的射击英雄、输入配置和技能都来自原版 Lyra 工程。
