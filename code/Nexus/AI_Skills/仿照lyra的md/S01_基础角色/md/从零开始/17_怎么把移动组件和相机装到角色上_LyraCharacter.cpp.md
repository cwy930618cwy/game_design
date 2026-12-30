# 第 17 课 · 怎么把移动组件和相机装到角色上？

[上一课 · 角色头文件](16_角色为什么只声明相机不用再声明移动组件_LyraCharacter.h.md) · [学习目录](../../../00_学习目录.md) · [完整 S01 文件速查](../Source/LyraGame/Character/LyraCharacter.cpp.md)

打开你上节课写的 [LyraCharacter.h](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.h)。今天只接着它的两行往下写。

| 上节课写了什么 | 今天在 `LyraCharacter.cpp` 里补什么 |
| --- | --- |
| [第 25 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.h#L25)声明了 `ALyraCharacter(...)` | 给这个构造函数写实现，让父类用你的移动组件 |
| [第 30 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.h#L30)声明了 `CameraComponent` | 创建一台相机，把返回的指针存进这个成员 |

原版射击英雄 `B_Hero_ShooterMannequin` 继承了这套构造逻辑。**父类本来就会创建移动组件，所以 Lyra 提前告诉它用哪个类。相机由 Lyra 自己创建。**

[答疑 · 为什么相机用 CreateDefaultSubobject，移动用 SetDefaultSubobjectClass？](../答疑/17_为什么相机用CreateDefaultSubobject而移动用SetDefaultSubobjectClass.md)

## 1. 在 Rider 里新建一个文件

右键手写项目的 [Source/LyraGame/Character 文件夹](../../../../学习仿照lyra项目/Source/LyraGame/Character/) → 新建文件 → 输入 `LyraCharacter.cpp`。看一眼路径，确认带有 `AI_Skills/学习仿照lyra项目`。

    Character/
    ├── LyraCharacterMovementComponent.h
    ├── LyraCharacterMovementComponent.cpp
    ├── LyraCharacter.h       第 16 课，保持原样
    └── LyraCharacter.cpp     第 17 课，今天写这个

## 2. 今天手写的全部代码

对应原版 [LyraCharacter.cpp 第 30～31 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L30)和[第 72～73 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L72)。为了看清楚参数，把原版很长的 `Super(...)` 拆成了两行。

    // 版权归 Epic Games 所有，保留所有权利。

    // 引入第 16 课的角色声明，下面要实现它的构造函数。
    #include "LyraCharacter.h"

    // 引入第 14 课的相机类型，下面要创建它。
    #include "Camera/LyraCameraComponent.h"

    // 引入第 12 课的移动组件类型，下面要把它指定给父类。
    #include "LyraCharacterMovementComponent.h"

    // UE 构造角色时调用。入参 ObjectInitializer 由 UE 提供，无出参、无返回值。
    ALyraCharacter::ALyraCharacter(const FObjectInitializer& ObjectInitializer)
        // 先指定默认移动组件的类型，再把初始化器交给父类构造函数。
        : Super(ObjectInitializer.SetDefaultSubobjectClass<ULyraCharacterMovementComponent>(
            ACharacter::CharacterMovementComponentName))
    {
        // 给当前角色创建相机，将返回的组件指针保存到头文件第 30 行的成员中。
        CameraComponent = CreateDefaultSubobject<ULyraCameraComponent>(TEXT("CameraComponent"));

        // 设置相机初始相对位置，向后 300 厘米，左右不偏移，向上 75 厘米。
        CameraComponent->SetRelativeLocation(FVector(-300.0f, 0.0f, 75.0f));
    }

**写到这里就够了。** 下面按执行顺序读这几行。原版和完整 S01 里还有胶囊体、模型和角色扩展等代码，后面再逐步加。

## 3. 为什么还没进大括号，就要写 `: Super(...)`？

先看 UE 的 [Character.cpp 第 110 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L110)。这是父类 `ACharacter` 早就写好的代码，只读这一行。

    // 父类创建默认移动组件，并把返回的指针保存到自己的 CharacterMovement 成员。
    CharacterMovement = CreateDefaultSubobject<UCharacterMovementComponent>(ACharacter::CharacterMovementComponentName);

**等你进入自己的 `{ }` 时，这一行已经执行完了。** 所以想让父类在创建时就用你写的类，必须在调用父类构造函数时把选择交给它。

把今天最长的那句拆开看。

    : Super(                             调用直接父类 AModularCharacter 的构造函数
        ObjectInitializer                UE 交给你的初始化器
        .SetDefaultSubobjectClass        在初始化器里记下这次指定的类型
        <ULyraCharacterMovementComponent> 要用你第 12 课写的类
        (ACharacter::CharacterMovementComponentName)  用在哪个默认组件上
      )

为什么能对上？UE 在 [Character.cpp 第 32 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L32)把 `CharacterMovementComponentName` 定义为 `"CharMoveComp"`。Lyra 指定类型和 UE 创建组件用的都是这个名字。

    ① Lyra 先记下      CharMoveComp → ULyraCharacterMovementComponent
                                ↓
    ② 父类创建组件      这次要创建的名字正是 CharMoveComp
                                ↓
    ③ UE 按名字找到     使用 ULyraCharacterMovementComponent 创建组件
                                ↓
    ④ 回到你的 { }     角色现在已有一个移动组件，接下来创建相机

`SetDefaultSubobjectClass` 返回初始化器自身的引用，正好交给 `Super(...)`。**这一步只指定类型。整个过程只创建一个默认移动组件。**

## 4. 大括号里的相机是哪来的？

先看等号右边，再看左边。

    CreateDefaultSubobject<ULyraCameraComponent>(TEXT("CameraComponent"))
        │                  ↑                         ↑
        │              要创建的类              这个子对象在角色里的名字
        ↓ 返回新建的相机组件指针
    CameraComponent              ← 上节课第 30 行声明的成员
        ↓
    SetRelativeLocation(...)     ← 给刚创建的这台相机设置初始位置

第 15 课的 `FindCameraComponent(Pawn)` 现在也有东西可找了。看原版 [LyraHeroComponent.cpp 第 178 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L178)，英雄组件传入这个角色，按 `ULyraCameraComponent` 类型找到它已有的相机。查找时不用再传 `"CameraComponent"`。

这里的 `(-300, 0, 75)` 是相机组件的**初始相对位置**。原版运行时还会由[相机模式更新实际视角](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Camera/LyraCameraComponent.cpp#L55)。

## 5. 按 Alt+O 对照昨天和今天

| 你看到的区别 | 原因 |
| --- | --- |
| `ALyraCharacter::ALyraCharacter(...)` 写了两次类名 | `::` 左边说方法属于哪个类，右边是构造函数名。构造函数和类同名。 |
| 昨天有 `= FObjectInitializer::Get()`，今天没有 | 默认参数已经在头文件声明过一次。实现里直接使用传来的 `ObjectInitializer`。 |
| 昨天只有 `class ULyraCameraComponent;`，今天要引入头文件 | 昨天只保存指针。今天要创建相机、调用它的方法，需要看到完整类型。 |

<details>
<summary>想看 UE 在哪里记下类型，又在哪里取出来？</summary>

1. [UObjectGlobals.h 第 1417～1419 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/CoreUObject/Public/UObject/UObjectGlobals.h#L1417)把尖括号里的类转换成 `T::StaticClass()`。
2. [同文件第 1405～1409 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/CoreUObject/Public/UObject/UObjectGlobals.h#L1405)用 `SubobjectOverrides.Add(SubobjectName, Class)` 记下名字和类型，再用 `return *this` 返回初始化器。
3. [UObjectGlobals.cpp 第 5946 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/CoreUObject/Private/UObject/UObjectGlobals.cpp#L5946)创建组件时，按 `SubobjectFName` 查找指定的类型。
4. 回到项目对照 [S01 第 16～17 行](../../../../../Source/LyraGame/Character/LyraCharacter.cpp#L16)和[第 52～53 行](../../../../../Source/LyraGame/Character/LyraCharacter.cpp#L52)。手写版按原版第 11 行直接引入同目录的 `LyraCharacterMovementComponent.h`，S01 写了 `Character/` 前缀，指向同一份头文件。

</details>

**本课进度**　保存 `LyraCharacter.cpp`。这次只写构造函数里组装移动组件和相机的部分，暂时不用打开蓝图或编译。

[下一课 · 角色的胶囊体从哪来，怎么改尺寸？](18_角色的胶囊体从哪来_怎么改尺寸_LyraCharacter.cpp.md)
