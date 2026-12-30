# 第 67 课 · 动作和三个回调到底在哪一行连上？

[上一课 · 66](./66_摇杆为什么要乘时间_Input_LookStick.md) · [学习目录](../../../00_学习目录.md) · [下一课 · 68](./68_绑定结束后谁会收到消息_BindInputsNow.md)

**打开手写文件**　`Character/LyraHeroComponent.cpp`　（相对手写项目的 [Source/LyraGame](../../../../学习仿照lyra项目/Source/LyraGame/)）

**把第 27～29 课和第 64～66 课连起来的，就是这三次 `BindNativeAction`。** 这一步发生在初始化期间。玩家以后按 W 时，才会执行 `Input_Move`。

## 1. 退回 InitializePlayerInput 找位置

这次不用在文件末尾新建方法。回到 `LyraHeroComponent.cpp` 的 `InitializePlayerInput`，找到第 63 课的 `for`，跳到整个循环的右大括号后，仍然留在函数里面。放进循环会让每行映射都重复绑定一次。

```cpp
// 从第 62 课已取到的角色数据里读取动作对照表。
const ULyraInputConfig* InputConfig = PawnData->InputConfig;

// 让移动动作触发时回调当前 Hero 的 Input_Move。
LyraIC->BindNativeAction(InputConfig, LyraGameplayTags::InputTag_Move, ETriggerEvent::Triggered, this, &ThisClass::Input_Move);

// 把鼠标视角动作交给本组件的鼠标回调。
LyraIC->BindNativeAction(InputConfig, LyraGameplayTags::InputTag_Look_Mouse, ETriggerEvent::Triggered, this, &ThisClass::Input_LookMouse);

// 把手柄视角动作交给本组件的摇杆回调。
LyraIC->BindNativeAction(InputConfig, LyraGameplayTags::InputTag_Look_Stick, ETriggerEvent::Triggered, this, &ThisClass::Input_LookStick);
```

## 2. 先只拆移动这一行

| 位置 | 传进去的值 | 谁提供、拿来做什么 |
| --- | --- | --- |
| 调用者 | `LyraIC` | 第 62 课取得的输入组件，负责保存绑定 |
| 第 1 个参数 | `InputConfig` | 从 `SimplePawnData` 读出 `InputData_Hero` |
| 第 2 个参数 | `InputTag_Move` | [原生标签](../../../../../Source/LyraGame/LyraGameplayTags.cpp#L16) 的值为 `InputTag.Move`，用来查动作 |
| 第 3 个参数 | `Triggered` | 让动作满足触发条件时调用，移动时可能连续多帧触发 |
| 第 4 个参数 | `this` | 当前角色 A 身上的这个 Hero 实例 |
| 第 5 个参数 | `&ThisClass::Input_Move` | 要保存的成员函数指针，后面没有调用括号 |

方法没有出参、无返回值。`ThisClass` 在这里指 `ULyraHeroComponent`。实例和成员函数指针合起来才能确定“让哪个角色身上的哪一个方法执行”。

## 3. 第六个值 InputActionValue 从哪儿来

```text
开局，保存绑定
Hero.InitializePlayerInput
  → LyraIC.BindNativeAction(表, 标签, 时机, 对象, 方法)
    → 表.FindNativeInputActionForTag(InputTag.Move) 得到 IA_Move
    → BindAction(IA_Move, Triggered, 当前 Hero, 移动方法)

后来，玩家按 W
IMC_Default 把按键转换为 IA_Move 的动作值
  → 增强输入按之前的绑定调用当前 Hero 的 Input_Move(InputActionValue)
  → 第 64 课计算朝向并提交移动输入
```

所以动作值没有作为第六个参数跟着注册。它是**触发那一刻**由增强输入提供的。沿[输入组件第 18～25 行](../../../../../Source/LyraGame/Input/LyraInputComponent.h#L18)和[查表函数第 7～18 行](../../../../../Source/LyraGame/Input/LyraInputConfig.cpp#L7)读一次。表里没找到时返回空，代码就会跳过这一条绑定。

原版还有蹲伏、自动奔跑和技能输入。当前 S01 只接移动、鼠标视角、摇杆视角这三条。

**对照源码**　[Nexus · LyraHeroComponent.cpp 第 165 行](../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp#L165) · [Lyra 原版第 285 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L285) · [按文件查说明](../Source/LyraGame/Character/LyraHeroComponent.cpp.md)

---

[下一课 · 68　绑定完成后为什么要发两次通知？](./68_绑定结束后谁会收到消息_BindInputsNow.md)
