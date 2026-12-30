# 第 15 课 · 传入角色后，怎么找到相机？

[上一课 · 相机头文件](14_知道角色怎么找到它的相机_LyraCameraComponent.h.md) · [学习目录](../../../00_学习目录.md) · [本文件速查](../Source/LyraGame/Camera/LyraCameraComponent.cpp.md)

接着上节课，英雄站在桥上，相机装在英雄身上。**把英雄传进去，就查英雄的组件。把桥传进去，就只查桥的组件。** 镜头对着谁，不影响查找结果。

    英雄
    ├── 胶囊体
    ├── 移动组件
    └── Lyra 相机组件   ← 传入英雄，找到这里

    桥
    └── 桥的模型组件    ← 假设桥上没有 Lyra 相机，返回 nullptr

今天就写负责这次查找的方法。`nullptr` 表示没有可以交回去的相机指针。

## 1. 打开昨天的头文件，只补第 23 行对应的实现

在 Rider 里按 `Ctrl+P` 搜 `LyraCameraComponent.h`。有同名文件时，选路径里带 `AI_Skills/学习仿照lyra项目` 的那份。

- [第 23 行](../../../../学习仿照lyra项目/Source/LyraGame/Camera/LyraCameraComponent.h#L23) 的 `FindCameraComponent(...)` 以分号结尾，今天补它的大括号和方法体。
- [第 27 行](../../../../学习仿照lyra项目/Source/LyraGame/Camera/LyraCameraComponent.h#L27) 的 `GetTargetActor()` 已经写了 `{ return GetOwner(); }`，留在头文件里就行。

右键手写项目的 [Source/LyraGame/Camera 文件夹](../../../../学习仿照lyra项目/Source/LyraGame/Camera/) → 新建文件 → 输入 `LyraCameraComponent.cpp`。

    Source/LyraGame/Camera/
    ├── LyraCameraComponent.h      第 14 课，已经写好
    └── LyraCameraComponent.cpp    第 15 课，今天只写它

## 2. 新文件的完整内容

从版权注释开始，写到最后一个 `}`。

    // 版权归 Epic Games 所有，保留所有权利。

    // 引入上一课写的相机类和方法声明。
    #include "LyraCameraComponent.h"

    // 引入 AActor 的定义，下面要调用它的 FindComponentByClass。
    #include "GameFramework/Actor.h"

    // 调用者传入要查找的 Actor，无出参。
    // 返回它身上找到的第一个 Lyra 相机组件指针。没传对象或没找到时返回 nullptr。
    ULyraCameraComponent* ULyraCameraComponent::FindCameraComponent(const AActor* Actor)
    {
        // 有对象就在它身上查找。没有对象就直接返回空指针。
        return Actor ? Actor->FindComponentByClass<ULyraCameraComponent>() : nullptr;
    }

为什么函数名之前有两个 `ULyraCameraComponent`？

    ULyraCameraComponent*   ULyraCameraComponent::FindCameraComponent(const AActor* Actor)
    └── 返回什么             └── 这个方法属于哪个类                     └── 传谁进来

第一个名字后面的 `*` 表示返回相机组件的指针。第二个名字后面的 `::` 表示给这个类写方法。头文件里已经声明过 `static`，在类外写实现时不用再写。

## 3. 先把问号和冒号拆开

`条件 ? A : B` 叫条件运算符。条件成立只执行 A，条件不成立只执行 B。把今天的 `return` 分成三段看。

    Actor                                    传进来的指针有值吗？
        ? Actor->FindComponentByClass<...>()  有，去这个对象身上找
        : nullptr                            没有，直接给空指针

如果问号看着晕，可以把它读成下面的 `if`。**这是同一行的另一种写法，只用来对照，不用抄第二遍。**

    // Actor 不是空指针时，返回查找结果。
    if (Actor)
    {
        return Actor->FindComponentByClass<ULyraCameraComponent>();
    }

    // 调用者没有传入对象，直接返回空指针。
    return nullptr;

最重要的是分清两次判断。**`if (Actor)` 只检查传进来的指针有没有值。有没有相机，要查完这个对象的组件才知道。**

| 传进来的值 | 会执行查找吗 | 最终返回什么 |
| --- | --- | --- |
| 桥上的英雄 | 会 | 英雄已有的 Lyra 相机组件指针 |
| 那座桥 | 会 | 这座桥没有匹配的组件，查找结果为 `nullptr` |
| `nullptr` | 不会 | 直接返回 `nullptr` |

## 4. 谁把英雄传进来的？最后交给谁？

看原版 Lyra 的英雄组件。下面摘出两处相关代码，省略中间步骤，方便跟踪同一个英雄。

    // 原版第 149 行。英雄组件取得自己所属的 Pawn，本例就是桥上的英雄。
    APawn* Pawn = GetPawn<APawn>();

    // 原版第 178 行的查找部分。传入这个英雄，把结果存到局部变量 CameraComponent。
    ULyraCameraComponent* CameraComponent = ULyraCameraComponent::FindCameraComponent(Pawn);

    调用方的 Pawn                         指向桥上的英雄
          ↓ 传进 FindCameraComponent
    你的形参 Actor                        仍然指向同一个英雄
          ↓ Actor->FindComponentByClass<ULyraCameraComponent>()
    UE 只查看这个英雄拥有的组件            找到第一个类型匹配的相机
          ↓ return
    调用方的 CameraComponent              指向英雄身上已有的相机

尖括号里的 `ULyraCameraComponent` 指定**找哪种组件**。即使桥上装了普通的 `UCameraComponent`，只要它不属于 Lyra 相机这个类型或其子类，这次查找依然会返回空。

**今天保存 `LyraCameraComponent.cpp` 就完成了。** 创建相机这件事会在后面的角色构造函数里写。想对照两个文件时，在 Rider 里按 `Alt+O` 切换同名的 `.h` 和 `.cpp`。不用打开蓝图或编译。

<details>
<summary>想追到 UE 源码，看引擎究竟怎么找，点这里</summary>

1. [原版 LyraHeroComponent.cpp 第 149 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L149) 取到 `Pawn`，[第 178～180 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L178) 查相机，找到后才绑定相机模式选择方法。S01 暂时只保留查找接口。
2. [UE 的 Actor.h 第 3782～3786 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/GameFramework/Actor.h#L3782) 把尖括号里的类型转成 UE 能查询的类信息。对角色来说，[Character.cpp 第 266～275 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L266) 先看角色网格是否匹配。这里要找相机，于是继续交给父类。
3. [Actor.cpp 第 3973～3989 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Actor.cpp#L3973) 在这个 Actor 的 `OwnedComponents` 里逐个检查。找到第一个匹配项就停，没找到时结果仍是 `nullptr`。
4. [原版 LyraCameraComponent.h 第 38 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Camera/LyraCameraComponent.h#L38) 把查找过程直接写在头文件里。[本课 S01 的 LyraCameraComponent.cpp 第 7～10 行](../../../../../Source/LyraGame/Camera/LyraCameraComponent.cpp#L7) 单独放在实现文件里，判断逻辑相同。相机由 [S01 的 LyraCharacter.cpp 第 52 行](../../../../../Source/LyraGame/Character/LyraCharacter.cpp#L52) 创建。

</details>

[下一课 · 角色为什么要声明相机，却不用再声明移动组件？](16_角色为什么只声明相机不用再声明移动组件_LyraCharacter.h.md)
