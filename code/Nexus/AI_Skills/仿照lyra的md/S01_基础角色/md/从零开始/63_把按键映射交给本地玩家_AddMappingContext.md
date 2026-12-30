# 第 63 课 · 如何启用蓝图里选的两份映射？

[上一课 · 62](./62_从玩家找到输入配置_InitializePlayerInput.md) · [学习目录](../../../00_学习目录.md) · [下一课 · 64](./64_按W往哪里走_Input_Move.md)

**打开手写文件**　`Character/LyraHeroComponent.cpp`　（相对手写项目的 [Source/LyraGame](../../../../学习仿照lyra项目/Source/LyraGame/)）

假设蓝图里已经有两份映射，`IMC_Default` 和 `IMC_MouseLook`。**把它们选进数组只表示保存了选择。让当前玩家使用这些按键的是循环里的 `AddMappingContext`。**

## 1. 在 .cpp 顶部增加两个定义

```cpp
// 提供按键映射资产的完整类型。
#include "InputMappingContext.h"
// 提供玩家设置对象及映射登记方法。
#include "UserSettings/EnhancedInputUserSettings.h"
```

## 2. 回到上一课的 InitializePlayerInput

找到最后那个 `if (...) { return; }`。在它后面、整个方法的结束大括号之前加这段。保留方法自己的右大括号。

```cpp
// 依次添加英雄蓝图指定的输入映射，保留已有控制器的其他映射。
for (const FInputMappingContextAndPriority& Mapping : DefaultInputMappings)
{
    // IMC 将具体按键映射为输入动作。
    if (UInputMappingContext* IMC = Mapping.InputMapping.LoadSynchronous())
    {
        if (Mapping.bRegisterWithSettings)
        {
            // 启用玩家设置时登记可重映射的按键。
            if (UEnhancedInputUserSettings* Settings = Subsystem->GetUserSettings())
            {
                Settings->RegisterInputMappingContext(IMC);
            }
        }
        Subsystem->AddMappingContext(IMC, Mapping.Priority);
    }
}
```

## 3. 第一轮循环拿到什么

```text
DefaultInputMappings[0]  → Mapping 是这一行的只读引用
  ├─ InputMapping         → LoadSynchronous() 取到 IMC_Default
  ├─ bRegisterWithSettings
  │    └─ 勾选且有设置对象 → RegisterInputMappingContext(IMC)
  └─ Priority             → AddMappingContext(IMC_Default, 0)

DefaultInputMappings[1]  → 再处理 IMC_MouseLook
```

| 调用 | 传入什么 | 结果怎么用 |
| --- | --- | --- |
| `LoadSynchronous()` | 没有显式参数，读当前行的软引用 | 返回映射对象。失败则跳过该行 |
| `GetUserSettings()` | 无参数 | 返回可选的用户设置对象 |
| `RegisterInputMappingContext` | 这份 IMC | 向用户设置登记映射，本例不使用登记结果 |
| `AddMappingContext` | IMC 和整数优先级，其他选项用默认值 | 给该本地玩家添加映射，无返回值 |

**用手指沿着右大括号看。** S01 的 `AddMappingContext` 在 `if (Mapping.bRegisterWithSettings)` 外面。即使没勾登记设置，只要读到 IMC，也会添加映射。原版第 252～267 行把这句放在勾选分支内，还显式传入选项，两份代码的条件有差异。

到这里已经有“W 对应 `IA_Move`”这条关系。下一步先写动作触发后要执行的方法，第 67 课再统一绑定。

**对照源码**　[Nexus · LyraHeroComponent.cpp 第 147 行](../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp#L147) · [Lyra 原版第 252 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L252) · [按文件查说明](../Source/LyraGame/Character/LyraHeroComponent.cpp.md)

---

[下一课 · 64　按 W 后，朝哪个方向走？](./64_按W往哪里走_Input_Move.md)
