# 第 08 课 · 角色代码怎么认出移动输入？

[接第 06 课 · LyraEditor.cpp](06_UE怎么启动编辑器模块_LyraEditor.cpp.md) · [学习目录](../../../00_学习目录.md) · [本文件速查](../Source/LyraGame/LyraGameplayTags.h.md)

[答疑 · 打开 UE 5.6 源码，看声明宏如何展开成 extern](../答疑/09_拆开UE_DECLARE_GAMEPLAY_TAG_EXTERN和UE_DEFINE_GAMEPLAY_TAG_COMMENT.md)

假设你把前进键从 **W** 改成了 **↑**，角色代码里的“移动”也要改名吗？

**不用。** 按键在输入映射里改。角色代码用一个固定的标签 `InputTag.Move` 找到移动动作。今天给这个标签声明一个 C++ 变量，叫 `InputTag_Move`。

## 1. 先认清这几个名字

看完整 S01 里两件先后发生的事。

```text
角色准备好输入时
    ① 英雄组件拿着 InputTag_Move（代表标签 InputTag.Move）
    ② 去 InputData_Hero 里查，找到移动动作 IA_Move
    ③ 把 IA_Move 绑定到处理移动的函数 Input_Move()

你按下 W 时
    W  →  IMC_Default 里的按键映射  →  IA_Move 触发  →  Input_Move()
```

注意第 ① 步。**标签在绑定输入时用来找动作。** 绑定好以后，按键触发动作，UE 就能调用已经绑定的函数。

| 你看到的写法 | 它是什么 | 在哪能找到 |
| --- | --- | --- |
| `InputTag_Move` | C++ 变量名，用下划线 | 今天写的头文件 |
| `InputTag.Move` | UE 里实际登记的标签名，用点号 | [LyraGameplayTags.cpp 第 17 行](../../../../../Source/LyraGame/LyraGameplayTags.cpp#L17)，下一课再写 |
| `IA_Move` | 输入动作资产 | [InputData_Hero 的输入对照表](../Content/Input/InputData_Hero.uasset.md) |
| `Input_Move()` | 英雄组件处理移动的函数 | [LyraHeroComponent.cpp 第 176 行](../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp#L176) |

## 2. 手写一个头文件

1. 在代码编辑器里打开手写项目的 [Source/LyraGame](../../../../学习仿照lyra项目/Source/LyraGame/)。
2. 右键 **LyraGame** → 新建文件 → 输入 `LyraGameplayTags.h`。
3. 让它和第 04 课的 `LyraGameModule.cpp` 放在一起。

```text
学习仿照lyra项目/Source/LyraGame/
├── LyraGame.Build.cs
├── LyraGameModule.cpp
└── LyraGameplayTags.h     今天只写这个
```

下面是完整的 S01 头文件。前四个名字表示组件准备到了哪一步，后三个表示玩家想做什么。**七行写法一样，先看懂平面移动那一行就够了。**

```cpp
// 版权归 Epic Games 所有，保留所有权利。

// 同一次编译中，避免重复包含这个头文件。
#pragma once

// 引入 UE 声明原生标签所用的宏。第 03 课已经添加了 GameplayTags 依赖。
#include "NativeGameplayTags.h"

// 把项目共用的标签放在 LyraGameplayTags 命名空间里。
namespace LyraGameplayTags
{
    // 组件已创建，可以接收扩展。
    LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InitState_Spawned);

    // 初始化需要的数据已经齐备。
    LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InitState_DataAvailable);

    // 组件已经用这些数据完成初始化。
    LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InitState_DataInitialized);

    // 组件已准备好参与游戏。
    LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InitState_GameplayReady);

    // 平面移动。英雄组件用这个标签查找移动动作。
    LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Move);

    // 使用鼠标控制视角。
    LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Look_Mouse);

    // 使用手柄摇杆控制视角。
    LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Look_Stick);
}
```

## 3. 把平面移动这一行拆开

```cpp
// 声明一个变量，名字叫 InputTag_Move，具体定义在对应的 .cpp 里。
LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Move);
```

| 从右往左读 | 这一段做什么 |
| --- | --- |
| `InputTag_Move` | 宏接收的唯一参数，填 C++ 变量名，不加引号。沿用 Lyra 原版的名字。 |
| `UE_DECLARE_GAMEPLAY_TAG_EXTERN` | 让编译器知道有这个变量，类型是 `FNativeGameplayTag`。这是声明宏，没有出参或返回值。 |
| `LYRAGAME_API` | 构建工具根据模块名 `LyraGame` 提供的宏，让其他模块也能引用这个变量。 |

外面还包着一层 `namespace LyraGameplayTags`。所以 [英雄组件第 166 行](../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp#L166) 用这个变量时，写的是它的完整名字。

```text
LyraGameplayTags::InputTag_Move
└─ 去哪个命名空间找   └─ 找哪个变量
```

**为什么今天写完还没看到字符串 `"InputTag.Move"`？** 头文件先声明变量。下一课在 `.cpp` 里定义它，才把变量名和标签字符串配到一起。下划线不会自动变成点号。

保存 `LyraGameplayTags.h` 就停。今天不用改按键、打开 UE 或编译。

<details>
<summary>想看实际是谁查表、谁绑定函数？点这里，不用抄</summary>

1. [LyraHeroComponent.cpp 第 166 行](../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp#L166) 调用 `BindNativeAction`，传入输入配置、移动标签、触发时机、接收对象和移动函数。
2. [LyraInputComponent.h 第 22 行](../../../../../Source/LyraGame/Input/LyraInputComponent.h#L22) 调用 `FindNativeInputActionForTag`。[LyraInputConfig.cpp 第 10～14 行](../../../../../Source/LyraGame/Input/LyraInputConfig.cpp#L10) 在配置表里找到相同的标签，返回对应的动作。
3. [LyraInputComponent.h 第 24 行](../../../../../Source/LyraGame/Input/LyraInputComponent.h#L24) 调用 `BindAction`，把查到的动作和英雄组件的移动函数绑定起来。

另外四个初始化标签在 [LyraGameInstance.cpp 第 16～19 行](../../../../../Source/LyraGame/System/LyraGameInstance.cpp#L16) 排好先后顺序。等学到那个文件再看。

</details>

<details>
<summary>对照第 03 课、本机 Lyra 和 UE 5.6</summary>

- 你在 [LyraGame.Build.cs 第 20 行](../../../../学习仿照lyra项目/Source/LyraGame/LyraGame.Build.cs#L20) 已经写了 `"GameplayTags"`。今天使用的声明宏就在这个模块的 [NativeGameplayTags.h 第 31 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/GameplayTags/Public/NativeGameplayTags.h#L31)。
- [S01 的 LyraGameplayTags.h](../../../../../Source/LyraGame/LyraGameplayTags.h) 选取了 [原版第 22～24 行和第 28～31 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/LyraGameplayTags.h#L22) 的七个声明。原版还有蹲下、自动奔跑等标签，今天沿用 S01 的范围和顺序。

</details>

[下一课 · InputTag_Move 怎么对应到 InputTag.Move？](09_InputTag_Move怎么对应到InputTag.Move_LyraGameplayTags.cpp.md)
