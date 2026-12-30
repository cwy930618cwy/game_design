# 第 14 课 · 知道角色，怎么找到它的相机？

[上一课 · 角色移动组件](13_跳起来还在上升为什么IsFalling也为真_LyraCharacterMovementComponent.cpp.md) · [学习目录](../../../00_学习目录.md) · [本文件速查](../Source/LyraGame/Camera/LyraCameraComponent.h.md)

假设你控制的英雄站在一座桥上，镜头正对着桥。现在你手里只有这个英雄，想找到他身上的相机。**把英雄传给 `FindCameraComponent`，就能拿到他身上的 Lyra 相机组件。**

拿到相机后，如果你想知道它属于谁，调用 `GetTargetActor()`。在这版代码里，得到的还是那个英雄。镜头正对着桥，也不会返回桥。

    英雄  ──── FindCameraComponent(英雄) ────→  英雄身上的相机
    英雄  ←────── 相机的 GetTargetActor() ────  英雄身上的相机

这是同一个角色和同一个相机，箭头表示两种查找方向。用哪个方法，就看你手里已经有什么。

## 1. 今天只建一个头文件

上两课写的移动组件管角色怎么移动。今天写的相机组件管玩家从哪里看。以后写角色构造函数时，两者会装在同一个角色上。`CanAttemptJump()` 和这两个相机方法之间没有调用关系。

1. 打开手写项目的 [Source/LyraGame](../../../../学习仿照lyra项目/Source/LyraGame/)。
2. 右键 **LyraGame** → 新建文件夹 → 输入 `Camera`，和 `Character` 平级。
3. 右键 **Camera** → 新建文件 → 输入 `LyraCameraComponent.h`。

新文件放在这里。

    学习仿照lyra项目/Source/LyraGame/
    ├── Character/       上两课的移动组件
    ├── System/          前面写的游戏实例
    └── Camera/
        └── LyraCameraComponent.h

## 2. 头文件完整内容

从版权注释开始，最后一行是 `};`。

    // 版权归 Epic Games 所有，保留所有权利。

    // 避免同一个头文件在一次编译中被重复包含。
    #pragma once

    // 引入 UE 自带的相机组件，作为下面这个类的父类。
    #include "Camera/CameraComponent.h"

    // 由 UE 的头文件工具自动生成，放在本文件所有 #include 的最后。
    #include "LyraCameraComponent.generated.h"

    // 继承 UE 的基础相机功能，提供两个查询方法。
    UCLASS()
    class LYRAGAME_API ULyraCameraComponent : public UCameraComponent
    {
        // 接入 UE 为这个类生成的代码。
        GENERATED_BODY()

    public:
        // C++ 或蓝图调用。入参 Actor 是要查找相机的对象，无出参。
        // 返回该对象身上的 Lyra 相机组件指针。没找到时返回 nullptr。
        UFUNCTION(BlueprintPure, Category="Lyra|Camera")
        static ULyraCameraComponent* FindCameraComponent(const AActor* Actor);

        // 在已有的相机组件上调用。无入参、无出参。
        // 默认返回拥有这个相机组件的 Actor 指针。
        virtual AActor* GetTargetActor() const { return GetOwner(); }
    };

## 3. 第一个方法，谁把 Actor 传进来？

看原版 Lyra 里的一个真实用法。下面两句从同一个函数里摘出来，省略了中间的步骤。**只看，不用抄到头文件里。**

    // 原版第 149 行。英雄组件先拿到自己所属的 Pawn，本例就是桥上的英雄。
    APawn* Pawn = GetPawn<APawn>();

    // 原版第 178 行的查找部分。把刚才拿到的英雄传进去，保存返回的相机指针。
    ULyraCameraComponent* CameraComponent = ULyraCameraComponent::FindCameraComponent(Pawn);

这一步最容易混淆的是 `Pawn` 和 `Actor`。它们是两处代码给同一个对象起的变量名。

    调用方写    FindCameraComponent(Pawn)
                                     ↓  把英雄的地址传进去
    方法声明    FindCameraComponent(const AActor* Actor)
                                                   ↓
                                       去这个英雄身上找相机

| 写法 | 怎么理解 |
| --- | --- |
| `static` | 你还没拿到相机，所以用类名 `ULyraCameraComponent::` 就能发起查找。 |
| `const AActor* Actor` | 传入一个对象的指针。方法通过这个指针读取对象。`APawn` 继承自 `AActor`，所以能传入上面的 `Pawn`。 |
| `ULyraCameraComponent*` | 返回找到的相机组件指针。对象身上没有这种组件时，返回空指针 `nullptr`。这个方法不会新建相机。 |
| `BlueprintPure` | 在蓝图里提供一个没有白色执行引脚的查询节点。`Category` 指定它在菜单中的分类。 |

## 4. 第二个方法，括号里没传角色，怎么知道是谁？

你已经拿到了相机。假设它确实属于桥上的英雄，下面这句就能从相机找回英雄。

    // 通过刚才找到的相机调用方法，返回拥有这个相机的角色。
    AActor* Target = CameraComponent->GetTargetActor();

答案就在你写的 `{ return GetOwner(); }` 里。`GetOwner()` 是 UE 组件继承来的方法，它知道哪个 Actor 拥有这个组件。

    相机的主人是英雄    →    GetOwner() 返回英雄    →    Target 指向英雄

方法前的 `virtual` 允许子类以后改变“以谁为目标”的规则。当前直接返回组件的主人。末尾的 `const` 表示这次调用只查询相机。

**保存头文件就完成了。** `GetTargetActor()` 已经有大括号和返回语句，写完了。`FindCameraComponent(...)` 末尾只有分号，下一课在 `LyraCameraComponent.cpp` 里补上查找过程。今天不用创建相机、打开蓝图或编译。

<details>
<summary>想对照原版 Lyra、S01 和 UE 源码，点这里</summary>

- **谁创建相机？** [S01 的 LyraCharacter.cpp 第 52 行](../../../../../Source/LyraGame/Character/LyraCharacter.cpp#L52) 和 [原版 LyraCharacter.cpp 第 72 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L72) 都在角色构造函数中创建相机组件。
- **谁传入角色？** 原版 [LyraHeroComponent.cpp 第 149 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L149) 取得 `Pawn`，[第 178 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L178) 用它查找相机。上面的示例只摘取了查找部分。S01 暂未接入原版选择相机模式的逻辑。
- **为什么文件看起来不完全一样？** [原版头文件第 37～41 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Camera/LyraCameraComponent.h#L37) 把两个方法都实现在头文件里。[S01 头文件](../../../../../Source/LyraGame/Camera/LyraCameraComponent.h) 将查找方法的实现放到了 [同名 .cpp](../../../../../Source/LyraGame/Camera/LyraCameraComponent.cpp#L7)。本课按 S01 的文件拆分来写。
- **UE 提供了什么？** 第 03 课的 [Engine 依赖](../../../../学习仿照lyra项目/Source/LyraGame/LyraGame.Build.cs#L19) 提供 [UCameraComponent](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/Camera/CameraComponent.h#L32)。[Pawn.h 第 42 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/GameFramework/Pawn.h#L42) 可以看到继承关系，[ActorComponent.h 第 491 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/Components/ActorComponent.h#L491) 可以看到组件的 `GetOwner()` 声明。

</details>

[下一课 · 传入角色后，怎么找到相机？](15_传入角色后怎么找到相机_LyraCameraComponent.cpp.md)
