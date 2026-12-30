# 第 17 课答疑 · 为什么相机用 CreateDefaultSubobject，移动用 SetDefaultSubobjectClass？

[回到第 17 课](../从零开始/17_怎么把移动组件和相机装到角色上_LyraCharacter.cpp.md) · [打开你手写的 LyraCharacter.cpp](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.cpp#L13)

**移动组件和相机最后都用了 `CreateDefaultSubobject`。你只看到了相机的那一句，因为创建移动组件的那一句已经写在 UE 父类里了。**

## 1. 把两个文件放在一起看

先打开 [UE 的 Character.cpp 第 110 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L110)。这一句在 `ACharacter` 的构造函数里。

    // UE 父类创建移动组件，把结果保存在父类的 CharacterMovement 成员里。
    CharacterMovement = CreateDefaultSubobject<UCharacterMovementComponent>(ACharacter::CharacterMovementComponentName);

再看[你写的 LyraCharacter.cpp 第 19 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.cpp#L19)。这一句在 `ALyraCharacter` 的构造函数里。

    // Lyra 角色创建相机，把结果保存在你声明的 CameraComponent 成员里。
    CameraComponent = CreateDefaultSubobject<ULyraCameraComponent>(TEXT("CameraComponent"));

现在两句就对上了。**两处创建代码都已经找到了。那你第 15～16 行多写的 `SetDefaultSubobjectClass` 是干嘛的？**

## 2. 父类本来要创建 UE 的移动组件，Lyra 想用自己写的那个

你在[第 12 课第 14 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacterMovementComponent.h#L14)写过这段继承关系。

    // Lyra 的移动组件继承 UE 的移动组件，里面重写了 CanAttemptJump()。
    class ULyraCharacterMovementComponent : public UCharacterMovementComponent

如果沿用父类的默认选择，它就创建 `UCharacterMovementComponent`。你在子类里写的 `CanAttemptJump()` 怎么才能用上？让父类一开始就创建 `ULyraCharacterMovementComponent`。

这就是[你第 15～16 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.cpp#L15)的作用，和[原版 Lyra 第 31 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L31)一样。

    // 父类等会儿创建这个名字的默认组件时，请使用我指定的类。
    : Super(ObjectInitializer.SetDefaultSubobjectClass<ULyraCharacterMovementComponent>(
        ACharacter::CharacterMovementComponentName))

| 这一段 | 它回答的问题 |
| --- | --- |
| `ACharacter::CharacterMovementComponentName` | 指定哪个默认组件？[UE 第 32 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L32)给它取的名字是 `CharMoveComp`。 |
| `<ULyraCharacterMovementComponent>` | 这次用什么类创建？用你写的移动组件类。它继承了父类要求的类型。 |
| `ObjectInitializer.SetDefaultSubobjectClass(...)` | 做完得到什么？记下“名字 → 类”的对应关系，返回初始化器自身的引用。 |
| `: Super(...)` | 把初始化器交给谁？交给直接父类 `AModularCharacter`，沿继承关系传到 `ACharacter`。 |

### 为什么要写在左大括号前面？

构造子类时，先执行父类构造函数，再进入子类的构造函数体。按这次创建一个角色的顺序读。

    ① 你写的 LyraCharacter.cpp 第 15～16 行
       先记下  CharMoveComp → ULyraCharacterMovementComponent
                         ↓
    ② UE 的 Character.cpp 第 110 行
       父类要创建 CharMoveComp，查到了你指定的类
       创建一个 ULyraCharacterMovementComponent，保存到 CharacterMovement
                         ↓
    ③ 你写的 LyraCharacter.cpp 第 17 行  {
       现在才进入你的大括号。移动组件已经创建好了。
                         ↓
    ④ 你写的 LyraCharacter.cpp 第 19 行
       父类没有替这个角色创建 Lyra 相机，轮到你创建并保存它。

所以移动组件只创建了一次。**第 15 行选类型，父类第 110 行才创建。** 等进了第 17 行的大括号，父类那次创建已经结束了。

## 3. 如果我偏要两边写成一样，会发生什么？

### 都用 `CreateDefaultSubobject`，在大括号里再建一个移动组件

假如拿掉第 15 行的类型指定，让父类照常创建默认移动组件，然后在自己的大括号里用另一个名字再创建一个 Lyra 移动组件，就会得到下面的结果。

    同一个角色
    ├── 父类的 CharacterMovement → UE 默认移动组件   ← 角色检查跳跃时仍然问它
    └── 你另起名字加的组件       → Lyra 移动组件     ← 不会自动接替上面的成员

证据就在 [UE 的 Character.cpp 第 310 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L310)。

    // 角色直接问自己保存的 CharacterMovement。
    bool bJumpIsAllowed = CharacterMovement->CanAttemptJump();

这就是为什么“再加一个”解决不了问题。若连名字也用同一个 `CharMoveComp`，还会触发 [UE 对重复创建同名默认子对象的检查](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/CoreUObject/Private/UObject/UObjectGlobals.cpp#L5966)。

### 都用 `SetDefaultSubobjectClass`，只提前指定相机类型

`SetDefaultSubobjectClass` 只记录“将来创建这个名字的组件时用哪个类”。这条角色继承链里，父类没有创建名为 `CameraComponent` 的相机。删掉第 19 行又没有别的创建代码，就没有相机可交给[你声明的成员](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.h#L30)，第 22 行也就没有有效的相机可以设置位置。

## 4. 相机也能像移动组件那样写吗？UE 自己就这样写过

看 UE 5.6 自带的电影相机。这里换了一条继承关系，`ACineCameraActor` 继承 `ACameraActor`。

[父类 CameraActor.cpp 第 25 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Camera/CameraActor.cpp#L25)已经负责创建相机。

    // 父类默认创建普通相机组件。
    CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));

[子类 CineCameraActor.cpp 第 14～17 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/CinematicCamera/Private/CineCameraActor.cpp#L14)希望同一台相机使用电影相机组件，于是这样写。

    // UE 传入初始化器。请父类创建 CameraComponent 时用电影相机类。
    ACineCameraActor::ACineCameraActor(const FObjectInitializer& ObjectInitializer)
        : Super(ObjectInitializer
            .SetDefaultSubobjectClass<UCineCameraComponent>(TEXT("CameraComponent"))
        )

和你的移动组件写法一样。**以后只问一个问题，父类会不会创建我要用的这个默认组件？**

| 父类的情况 | 你的做法 |
| --- | --- |
| 已经会创建，默认类型就够用 | 直接用父类提供的组件 |
| 已经会创建，想换成自己的派生类 | 在 `Super(...)` 里用 `SetDefaultSubobjectClass` 指定类型 |
| 没有创建，想给每个角色新增这个组件 | 在构造函数体里用 `CreateDefaultSubobject` 创建 |

[查看 UE 记下类型的代码](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/CoreUObject/Public/UObject/UObjectGlobals.h#L1405) · [查看 UE 创建时按名字取出类型的代码](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/CoreUObject/Private/UObject/UObjectGlobals.cpp#L5946) · [回到原版 Lyra 创建相机的第 72 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L72)
