# LyraCameraComponent 用在哪？英雄找相机，相机找英雄

[第 14 课](../../../从零开始/14_知道角色怎么找到它的相机_LyraCameraComponent.h.md) · [你的头文件第 23～27 行](../../../../../../学习仿照lyra项目/Source/LyraGame/Camera/LyraCameraComponent.h#L23) · [移动组件的例子](../Character/LyraCharacterMovementComponent_原版使用例子_蹲着按跳跃.md)

桥上站着英雄 A 和英雄 B。你控制 A，镜头正对着 B。原版 Lyra 5.6 在两个不同的时机会用到你写的两个方法。

| 什么时候 | 谁在用 | 传什么 | 拿到什么 |
| --- | --- | --- | --- |
| 英雄 A 初始化 | [英雄组件第 178 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L178) | `FindCameraComponent(Pawn)`，这里的 `Pawn` 是 A | A 身上的相机 |
| 计算 A 的第三人称视角 | [相机模式第 79 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Camera/LyraCameraMode.cpp#L79) | 在 A 的相机上调 `GetTargetActor()`，括号里留空 | 默认返回英雄 A，即使画面正对着 B |

## 1. A 的相机是谁创建的？

看 [LyraCharacter.cpp 第 72 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L72)，每个 `ALyraCharacter` 在构造时都会执行这一句。

    // 给当前正在创建的这个角色添加一个 Lyra 相机组件。
    CameraComponent = CreateDefaultSubobject<ULyraCameraComponent>(TEXT("CameraComponent"));

    英雄 A                          英雄 B
    ├── A 的英雄组件                 ├── B 的英雄组件
    └── A 的相机组件                 └── B 的相机组件

两边的组件都叫 `CameraComponent`，但它们各自属于一个角色。接下来只跟着 A 走。

## 2. 英雄组件为什么要找相机？

打开 [LyraHeroComponent.cpp 的 HandleChangeInitState](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L145)。下面摘出第 149、178、180 行。原版在取得角色数据 `PawnData` 后才进入查找相机的分支。

    // 第 149 行。A 的英雄组件先取得自己所在的角色，Pawn 就是 A。
    APawn* Pawn = GetPawn<APawn>();

    // 第 178 行。把 A 传进去，找到的相机指针存进 CameraComponent。
    if (ULyraCameraComponent* CameraComponent = ULyraCameraComponent::FindCameraComponent(Pawn))
    {
        // 第 180 行。告诉这台相机，以后需要选镜头模式时，来调用我的 DetermineCameraMode。
        CameraComponent->DetermineCameraModeDelegate.BindUObject(this, &ThisClass::DetermineCameraMode);
    }

这里的 `this` 是 **A 的英雄组件**。`BindUObject` 先记下“到时候调用谁的哪个方法”。这一步还没开始切换镜头。

[FindCameraComponent 的原版实现](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Camera/LyraCameraComponent.h#L38)只在传进来的 `Actor` 身上找。传 A 就查 A，传 B 就查 B。A 身上找不到时返回 `nullptr`，上面的 `if` 就跳过绑定。

等相机需要计算画面时，刚才的绑定才派上用场。

    A 的相机  GetCameraView()
       ↓ 调用 UpdateCameraModes()
       ↓ 相机模式栈已启用、回调已绑定，执行委托 Execute()
    A 的英雄组件  DetermineCameraMode()
       ↓ 假设没有技能临时指定镜头，并且角色数据里配了默认模式
       └── 返回 PawnData->DefaultCameraMode 给 A 的相机

对应源码依次是 [相机第 36 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Camera/LyraCameraComponent.cpp#L36) → [执行回调第 93 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Camera/LyraCameraComponent.cpp#L93) → [英雄组件第 471～488 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L471)。

## 3. 相机为什么又要找回 A？

假设刚才选用的是第三人称模式。现在 A 向前走一步，镜头得知道**以谁的位置为基准**。这时手里已经有相机，要从相机找回角色。

    第三人称模式  UpdateView()
       ↓ 调 GetPivotLocation()，计算镜头围绕的基准点
    相机模式      GetPivotLocation()
       ↓ 调相机模式自己的 GetTargetActor()
    相机模式      GetTargetActor()
       ↓ 调 LyraCameraComponent->GetTargetActor()
    你的相机组件  GetTargetActor()
       └── 默认返回 GetOwner()，也就是 A

注意这里有两个同名方法。打开 [LyraCameraMode.cpp 第 79 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Camera/LyraCameraMode.cpp#L79)，看箭头左边是谁。

    // 这行写在相机模式里。箭头左边是相机组件，所以调用的是组件上的方法。
    return LyraCameraComponent->GetTargetActor();

    // 这一行写在相机组件的头文件里。A 拥有这个组件，所以返回 A。
    virtual AActor* GetTargetActor() const { return GetOwner(); }

拿到 A 后，[相机模式第 105 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Camera/LyraCameraMode.cpp#L105)读取 A 的位置并加上高度修正。[第三人称模式第 40 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Camera/LyraCameraMode_ThirdPerson.cpp#L40)再加上蹲伏偏移，用这个点继续算镜头位置。B 只是出现在画面里。

## 4. 合起来看你的头文件

    初始化时，手里有 A         A ── FindCameraComponent(A) ──→ A 的相机
    算镜头时，手里有 A 的相机  A ←──── GetTargetActor() ───── A 的相机

这两个箭头发生在不同阶段。`FindCameraComponent` 找到相机就返回，后面由相机模式另行调用 `GetTargetActor()`。

你的手写版目前只练这两个查找方向。原版把查找逻辑直接写在 [LyraCameraComponent.h 第 38 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Camera/LyraCameraComponent.h#L38)，第 15 课把它放到 `.cpp` 里。上面的镜头模式和回调是原版调用它们的例子，当前练习不用补写。
