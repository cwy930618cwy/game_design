# 第 16 课 · 角色为什么要声明相机，却不用再声明移动组件？

[上一课 · 传入角色后怎么找到相机](15_传入角色后怎么找到相机_LyraCameraComponent.cpp.md) · [学习目录](../../../00_学习目录.md) · [完整 S01 文件速查](../Source/LyraGame/Character/LyraCharacter.h.md)

上一课你写完了 `FindCameraComponent(Actor)`。它能找到角色身上**已经有的**相机。那这台相机是谁放上去的？

在原版 Lyra 的射击英雄 `B_Hero_ShooterMannequin` 身上，答案要沿着父类往上找。

    B_Hero_ShooterMannequin
      ↑ 继承
    B_Hero_Default
      ↑ 继承
    Character_Default
      ↑ 继承
    ALyraCharacter           ← 今天写这个 C++ 类，声明 CameraComponent
      ↑ 继承
    AModularCharacter        ← 你已经复制进来的插件
      ↑ 继承
    ACharacter               ← UE 在这里已经声明了 CharacterMovement

**移动组件的成员由 `ACharacter` 保存。相机组件的成员由 `ALyraCharacter` 保存。** 今天在头文件里给相机声明一个成员，下一课再在构造函数里给它赋值。

## 1. 在 Rider 里新建哪个文件？

打开手写项目的 [Source/LyraGame/Character 文件夹](../../../../学习仿照lyra项目/Source/LyraGame/Character/)。这里已经有你写的移动组件。右键 **Character → 新建文件**，输入 `LyraCharacter.h`。

    AI_Skills/学习仿照lyra项目/Source/LyraGame/
    ├── Camera/
    │   ├── LyraCameraComponent.h
    │   └── LyraCameraComponent.cpp
    └── Character/
        ├── LyraCharacterMovementComponent.h
        ├── LyraCharacterMovementComponent.cpp
        └── LyraCharacter.h                  ← 这次只建它

文件名用 `LyraCharacter.h`，里面的类名写 `ALyraCharacter`。这个 `A` 是 Actor 类的前缀。

## 2. 今天手写到这里

这是 [S01 的 LyraCharacter.h](../../../../../Source/LyraGame/Character/LyraCharacter.h) 中和父类、构造函数、相机有关的部分。后面学到角色扩展和输入时，会回到这个文件继续补。

    // 版权归 Epic Games 所有，保留所有权利。

    // 避免同一个头文件在本次编译中被重复包含。
    #pragma once

    // 引入角色的父类 AModularCharacter。
    #include "ModularCharacter.h"

    // UE 自动生成，放在这个文件所有 #include 的最后。
    #include "LyraCharacter.generated.h"

    // 先告诉编译器，ULyraCameraComponent 是一个类。下面要保存它的指针。
    class ULyraCameraComponent;

    // 通用角色父类，负责把各个角色共用的组件组织起来。
    UCLASS(MinimalAPI, Config=Game, Meta=(ShortTooltip="包含移动、碰撞、相机和角色扩展的基础角色。"))
    class ALyraCharacter : public AModularCharacter
    {
        // 接入 UE 为 ALyraCharacter 生成的代码。
        GENERATED_BODY()

    public:
        // UE 创建角色时调用。入参 ObjectInitializer 由 UE 提供。
        // 它让角色能指定默认移动组件的类型。构造函数无出参、无返回值。
        LYRAGAME_API ALyraCharacter(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

    private:
        // 保存当前角色自己的相机组件。构造函数创建它并赋值，蓝图可以读取。
        UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Lyra|Character", Meta=(AllowPrivateAccess="true"))
        TObjectPtr<ULyraCameraComponent> CameraComponent;
    };

**写到最后的 `};` 就停。** 后面出现的 `.cpp` 代码只用来对照，今天不用抄进头文件。

## 3. 昨天写的相机类，今天怎么用上了？

先把最后一行拆开读。

    TObjectPtr<ULyraCameraComponent>   CameraComponent;
               ↑                     ↑
               你第 14 课写的类        当前角色用这个变量保存自己的相机

**这里要手动传什么？** 什么都不用填。看原版 [LyraCharacter.cpp 第 72 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L72)，等号右边创建相机，左边就是你刚写的成员。

    // 只读。给正在构造的这个角色创建一台 Lyra 相机，把指针存进成员。
    CameraComponent = CreateDefaultSubobject<ULyraCameraComponent>(TEXT("CameraComponent"));

| 这行里出现的名字 | 它表示什么 |
| --- | --- |
| 左边的 `CameraComponent` | 你今天声明的成员变量，保存创建结果 |
| 尖括号里的 `ULyraCameraComponent` | 要创建的组件类型，来自[你写的相机头文件第 14 行](../../../../学习仿照lyra项目/Source/LyraGame/Camera/LyraCameraComponent.h#L14) |
| 引号里的 `"CameraComponent"` | 这个角色内部的默认子对象名称。不同角色可以各有一个同名组件 |

再看上一课[你写的第 14 行](../../../../学习仿照lyra项目/Source/LyraGame/Camera/LyraCameraComponent.cpp#L14)。它在传入的角色身上按**类型**找组件，所以不需要知道上面引号里的名字。

    角色构造时
    CreateDefaultSubobject  ──创建──→  角色身上的相机  ←── 成员 CameraComponent 指向它
                                           ↑
    英雄组件初始化时                         │
    FindCameraComponent(Pawn) ──按类型查找───┘

原版 [LyraHeroComponent.cpp 第 178 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L178)把查找结果也命名为 `CameraComponent`。那里是函数里的局部变量，这里是角色的成员变量。两处名字相同，查找成功后都可以指向同一台相机。

## 4. 那移动组件为什么少写一行？

打开 UE 的 [Character.h 第 259 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/GameFramework/Character.h#L259)。父类早就写好了这一行。

    // 只读。UE 的 ACharacter 已经保存了自己的移动组件。
    TObjectPtr<UCharacterMovementComponent> CharacterMovement;

原版 [LyraCharacter.cpp 第 31 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L31)借助你今天声明的 `ObjectInitializer`，让父类创建默认移动组件时采用 `ULyraCharacterMovementComponent`。随后 [UE 在 Character.cpp 第 110 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L110)创建它，仍然用上面这个成员保存。

    同一个 ALyraCharacter 实例
    ├── 父类保存的 CharacterMovement  →  第 12、13 课的 ULyraCharacterMovementComponent
    └── 自己保存的 CameraComponent    →  第 14、15 课的 ULyraCameraComponent

以后想拿移动组件，沿用父类的 [GetCharacterMovement()](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/GameFramework/Character.h#L401) 就行。原版角色在 [LyraCharacter.cpp 第 49 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L49)就是这么取的。

<details>
<summary>为什么相机只写 class，父类却要 #include？其余关键字又是什么意思？</summary>

- `#include "ModularCharacter.h"` 让编译器看到[父类的完整定义](../../../../学习仿照lyra项目/Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularCharacter.h#L10)，这样才能继承它。第 03 课的 [Build.cs 第 20 行](../../../../学习仿照lyra项目/Source/LyraGame/LyraGame.Build.cs#L20)已经引入这个模块。
- `class ULyraCameraComponent;` 叫前置声明。当前只保存指针，先知道类名就够了。实际创建相机时，[原版 .cpp 第 6 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L6)会引入相机头文件。
- `UCLASS` 让 UE 识别这个类。`MinimalAPI` 限制默认导出的内容，`Config=Game` 指定类的配置类别，`ShortTooltip` 提供简短提示。提示描述的是完整 S01 角色。
- `public` 下面是构造函数。`const FObjectInitializer&` 表示以只读引用接收初始化器，`= FObjectInitializer::Get()` 表示省略实参时取当前初始化器。原版 [第 104 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.h#L104)的 `UE_API` 在[第 13 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.h#L13)被定义成了 `LYRAGAME_API`。
- `private` 限制其他 C++ 类直接访问成员。`VisibleAnywhere` 让详情面板能显示该属性，`BlueprintReadOnly` 让蓝图可以读这个引用，`AllowPrivateAccess` 允许这个私有成员按上述设置暴露给蓝图。`Category` 指定它所在的分组。

原版 [LyraCharacter.h 第 97～104 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.h#L97)还实现了技能、标签、队伍等接口。今天沿用 S01 的简化继承关系。相机成员可以对照[原版第 200～201 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.h#L200)。

</details>

**本课进度**　保存 `LyraCharacter.h` 即可。构造函数现在只有声明，下一课在 `LyraCharacter.cpp` 写实现。今天不用编译，也不用打开蓝图。

[下一课 · 怎么把移动组件和相机装到角色上？](17_怎么把移动组件和相机装到角色上_LyraCharacter.cpp.md)
