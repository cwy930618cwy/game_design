# 第 09 课 · InputTag_Move 怎么对应到 InputTag.Move？

[上一课 · LyraGameplayTags.h](08_角色代码怎么认出移动输入_LyraGameplayTags.h.md) · [学习目录](../../../00_学习目录.md) · [本文件速查](../Source/LyraGame/LyraGameplayTags.cpp.md)

[答疑 · 拆开两个宏，看看三个参数怎样变成构造函数的五个入参](../答疑/09_拆开UE_DECLARE_GAMEPLAY_TAG_EXTERN和UE_DEFINE_GAMEPLAY_TAG_COMMENT.md)

**这两个名字靠你在 `.cpp` 里写的同一行代码连起来。** UE 不会自动把下划线换成点号。

## 1. 先把你写过的那一行放在旁边看

打开你手写的 [LyraGameplayTags.h 第 25 行](../../../../学习仿照lyra项目/Source/LyraGame/LyraGameplayTags.h#L25)。下面两行分属两个文件，只看对应关系，先不用抄。

```cpp
// 上一课的 .h 声明了一个变量，其他文件可以用这个名字。
LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Move);

// 今天的 .cpp 定义同一个变量，让它代表 UE 里的移动标签。
UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Move, "InputTag.Move", "平面移动");
```

把第二行读成一句话就行。**以后 C++ 代码用到 `InputTag_Move`，拿到的就是代表 `InputTag.Move` 这个标签的变量。**

| 宏的入参 | 填什么 | 从哪里来 |
| --- | --- | --- |
| 第 1 个，变量名 | `InputTag_Move` | 照着你头文件第 25 行写。保留下划线，不加引号。 |
| 第 2 个，标签名 | `"InputTag.Move"` | 沿用 Lyra 的标签名。S01 的输入配置也用这个名字找移动动作。 |
| 第 3 个，开发说明 | `"平面移动"` | 写给人看的中文说明，方便在编辑器里认出标签。 |

`UE_DEFINE_GAMEPLAY_TAG_COMMENT` 是定义变量的宏。它接收这三个参数，没有出参或返回值。写在命名空间里就好，不用去角色的 `BeginPlay()` 里调用。

## 2. 动手写一个文件

1. 打开手写项目的 [Source/LyraGame 文件夹](../../../../学习仿照lyra项目/Source/LyraGame/)。
2. 右键 **LyraGame** → 新建文件 → 输入 `LyraGameplayTags.cpp`，和上节课的 `.h` 放在一起。
3. 在新文件里写下面这段。移动标签已经包含在内，只写一次。

```cpp
// 版权归 Epic Games 所有，保留所有权利。

// 引入上一课写的七个变量声明。
#include "LyraGameplayTags.h"

// 和头文件使用同一个命名空间，让下面的定义对应到上一课的声明。
namespace LyraGameplayTags
{
    // 对应头文件第 13 行。组件已创建，可以接收扩展。
    UE_DEFINE_GAMEPLAY_TAG_COMMENT(InitState_Spawned, "InitState.Spawned", "组件已创建，可以接收扩展");

    // 对应头文件第 16 行。初始化需要的数据已经齐备。
    UE_DEFINE_GAMEPLAY_TAG_COMMENT(InitState_DataAvailable, "InitState.DataAvailable", "组件初始化所需的数据已齐备");

    // 对应头文件第 19 行。组件已经用这些数据完成初始化。
    UE_DEFINE_GAMEPLAY_TAG_COMMENT(InitState_DataInitialized, "InitState.DataInitialized", "组件已使用数据完成初始化");

    // 对应头文件第 22 行。组件可以参与游戏。
    UE_DEFINE_GAMEPLAY_TAG_COMMENT(InitState_GameplayReady, "InitState.GameplayReady", "可以开始游戏");

    // 对应头文件第 25 行。英雄组件用这个标签查找移动动作。
    UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Move, "InputTag.Move", "平面移动");

    // 对应头文件第 28 行。用鼠标控制视角。
    UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Look_Mouse, "InputTag.Look.Mouse", "鼠标控制视角");

    // 对应头文件第 31 行。用手柄摇杆控制视角。
    UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Look_Stick, "InputTag.Look.Stick", "手柄摇杆控制视角");
}
```

## 3. 谁来读第二个参数？看移动这一条

在完整 S01 中，英雄组件准备绑定输入时，会拿代码中的标签去和配置表里的标签比较。

```text
代码这边                                     配置这边
LyraGameplayTags::InputTag_Move             InputData_Hero
        │                                        │
        │ 今天写的第 2 个参数                     │ 移动动作这一行
        ▼                                        ▼
   InputTag.Move       ──── 标签相同 ────     InputTag.Move → IA_Move
                              │
                              ▼
                 找到 IA_Move，把它绑定到 Input_Move()
```

假设只改今天这行代码，其他文件都保持原样。下面两个例子只用来理解，不需要真的改。

| 假设这样改 | 会发生什么 |
| --- | --- |
| 把第 3 个参数从 `"平面移动"` 改成 `"角色移动"` | 仍能找到 `IA_Move`。查表时只比较标签，中文说明不参与匹配。 |
| 把第 2 个参数误写成 `"InputTag_Move"` | 配置里仍是 `InputTag.Move`，两边名字对不上。这次绑定找不到 `IA_Move`，按 W 就无法通过这条路径调用 `Input_Move()`。 |

实际代码只看三处就能串起来。[英雄组件第 166 行](../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp#L166) 传入移动标签，[输入配置第 12～14 行](../../../../../Source/LyraGame/Input/LyraInputConfig.cpp#L12) 比较标签并返回动作，[输入组件第 22～24 行](../../../../../Source/LyraGame/Input/LyraInputComponent.h#L22) 把找到的动作和函数绑在一起。

**保存 `LyraGameplayTags.cpp` 就停。** 这一步完成了七个标签的定义。手写项目的输入绑定逻辑留到后面，今天不用打开 UE 或编译。

<details>
<summary>文件里没写函数，UE 什么时候登记标签？</summary>

拿移动标签举例。加载 `LyraGame` 模块时，C++ 会初始化这里定义的 `FNativeGameplayTag` 变量。这个变量的构造函数负责登记标签，所以你不用在第 04 课的空模块类里补一段调用。

```text
LyraGame 模块加载
    ↓
初始化 InputTag_Move 变量
    ↓
FNativeGameplayTag 的构造函数把它加入原生标签集合
    ↓
UE 的标签管理器收录 InputTag.Move
```

- [UE 5.6 的 NativeGameplayTags.h 第 31、36 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/GameplayTags/Public/NativeGameplayTags.h#L31) 展示了两个宏。上节课的宏生成带 `extern` 的声明，今天的宏定义变量，并把标签名和说明传给构造函数。
- [NativeGameplayTags.cpp 第 66～76 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/GameplayTags/Private/NativeGameplayTags.cpp#L66) 把变量加入集合。标签管理器已经创建时会立即收到它，否则管理器稍后会在 [GameplayTagsManager.cpp 第 550 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/GameplayTags/Private/GameplayTagsManager.cpp#L550) 遍历集合。
- 对照 [S01 的完整文件](../../../../../Source/LyraGame/LyraGameplayTags.cpp) 和 [本机 Lyra 原版第 21～30 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/LyraGameplayTags.cpp#L21)。本课沿用 S01 的七个变量、标签名和中文说明，按你的头文件顺序排列。

</details>

[下一课 · 点「运行」后，谁来调用 Init()？](10_点运行后谁来调用Init_LyraGameInstance.h.md)
