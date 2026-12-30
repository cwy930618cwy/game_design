# 第 28 课 · 怎么用 InputTag.Move 找到 IA_Move？

[上一课 · 配置的两列](./27_按W移动时IA_Move和InputTag.Move怎么连起来_LyraInputConfig.h.md) · [回看编辑器怎么填](../答疑/27补充_在UE里一步步配置移动输入_LyraInputConfig.md) · [学习目录](../../../00_学习目录.md)

[原版源码答疑 · 谁在什么时候调用 FindNativeInputActionForTag？](../答疑/28_谁在什么时候调用FindNativeInputActionForTag.md)

上次在编辑器里，一行填了两个格子。今天用代码**对照第二格，取出第一格**。

    Native Input Actions
    └── 第 0 项
        ├── Input Action   [ IA_Move       ]   ← 找到后，返回这个动作
        └── Input Tag      [ InputTag.Move ]   ← 先看这个标签是否和传入的一样

## 1. 在 Rider 里新建一个文件

打开手写项目的 [Source/LyraGame/Input](../../../../学习仿照lyra项目/Source/LyraGame/Input/)。右键 `Input` → 新建文件 → 输入 `LyraInputConfig.cpp`。

    Input/
    ├── LyraInputConfig.h      上次写好的，保持原样
    └── LyraInputConfig.cpp    今天写这里

你在 [头文件第 45 行](../../../../学习仿照lyra项目/Source/LyraGame/Input/LyraInputConfig.h#L45) 已经声明了 `FindNativeInputActionForTag`。现在给它写函数体。下面是 **`.cpp` 的全部内容**。

    // 版权归 Epic Games 所有，保留所有权利。

    // 引入上次写的配置类 ULyraInputConfig 和每一行的类型 FLyraInputAction。
    #include "LyraInputConfig.h"

    // 引入增强输入系统的动作类型 UInputAction。
    #include "InputAction.h"

    // 输入组件绑定动作时调用。入参 InputTag 是要找的标签，无出参。
    // 返回首个匹配行中的动作指针。找不到就返回 nullptr。
    const UInputAction* ULyraInputConfig::FindNativeInputActionForTag(const FGameplayTag& InputTag) const
    {
        // 逐行查看这份配置。Action 代表当前这一整行。
        for (const FLyraInputAction& Action : NativeInputActions)
        {
            // 第一格已选动作，并且第二格的标签和传进来的标签完全相同。
            if (Action.InputAction && Action.InputTag == InputTag)
            {
                // 取出第一格的动作，立即结束查找。
                return Action.InputAction;
            }
        }

        // 所有行都看完了，仍然没有找到可用的动作。
        return nullptr;
    }

保存，今天的代码就写完了。函数名前的 `ULyraInputConfig::` 表示这是上次那个类的方法，所以能直接读到它在 [第 49 行](../../../../学习仿照lyra项目/Source/LyraGame/Input/LyraInputConfig.h#L49) 声明的 `NativeInputActions`。

## 2. 两个 InputTag 分别从哪来？

看刚写的判断，把移动这一行的值代进去。

    Action.InputTag    ==    InputTag
           ↑                    ↑
    编辑器这一行填的标签     调用者想找的标签
       InputTag.Move   ==    InputTag.Move     → 相同

`Action` 代表**当前这一整行**。点号右边写哪个字段，就读这一行的哪个格子。

| 代码 | 本次读到什么 |
| --- | --- |
| `Action.InputAction` | 第一格选了 `IA_Move`，所以有动作 |
| `Action.InputTag` | 第二格填的是 `InputTag.Move` |
| `InputTag` | 调用者传来的 `InputTag.Move` |

`&&` 表示两个条件都要满足。这一行选了动作，标签也相同，所以执行 `return Action.InputAction;`，把 `IA_Move` 交回去。

**为什么还有 `return nullptr;`？** 假设练习配置只有上面这一行，这次要查 `InputTag.Look.Mouse`。移动标签跟它不同，循环也没有下一行了，所以返回空指针。这个返回写在 `for` 外面，才能让有多行的配置继续往下找。

## 3. 看一眼别人怎么调用它

假设 `InputConfig` 已经指向包含移动这一行的配置。下面只演示调用，**不用写进今天的文件**。

    // 传入第 9 课登记的移动标签。返回的 IA 指向编辑器中选好的 IA_Move。
    const UInputAction* IA = InputConfig->FindNativeInputActionForTag(LyraGameplayTags::InputTag_Move);

[你写的 LyraGameplayTags.cpp 第 22 行](../../../../学习仿照lyra项目/Source/LyraGame/LyraGameplayTags.cpp#L22) 把 `InputTag_Move` 和 `InputTag.Move` 对应起来了。查找方法每次拿到的标签由调用者决定，同一个方法也能查视角动作。

<details>
<summary>对照原版 Lyra，谁调用了这个方法？</summary>

- [LyraHeroComponent.cpp 第 285 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L285) 在初始化输入时把 `InputTag_Move` 交给输入组件。
- [LyraInputComponent.h 第 46～48 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Input/LyraInputComponent.h#L46) 调用查找方法，拿到动作后才绑定响应函数。
- [原版 LyraInputConfig.cpp 第 14～30 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Input/LyraInputConfig.cpp#L14) 的循环和返回逻辑与本课一致。原版另有一个 `bLogNotFound` 参数控制查找失败时是否打印日志。本课按[项目 S01 版本](../../../../../Source/LyraGame/Input/LyraInputConfig.cpp#L7)保留一个标签参数，和你写的头文件对应。

</details>

下一课看 `LyraInputComponent.h`，把查到的 `IA_Move` 绑到英雄的 `Input_Move` 方法上。

[下一课 · 怎么把 IA_Move 绑定到 Input_Move？](29_怎么把IA_Move绑定到Input_Move_LyraInputComponent.h.md)
