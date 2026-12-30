# 05 答疑 · 为什么当前阶段是空的，反而能进入 Spawned？

[第 05 步原文](./05_第一次写CanChangeInitState_能进入Spawned吗.md) · [打开你写的判断](../Source/LyraGame/Tests/InitStateLamp.cpp#L47) · [学习目录](./学习目录.md)

先把方法名读成一句问话。**灯 A 的电源还没有初始化阶段，现在想把第一步记成 `Spawned`，允许吗？**

你写的 `CanChangeInitState` 只负责回答“允许”或“不允许”。这一步甚至没读过 `bHasPower`，所以**没电也可以通过，灯依然关着**。

## 1. 明明电源已经创建了，为什么 CurrentState 还是空的？

看你自己写的三行。假设现在刚执行到第三行，正在等判断结果。

| 你的代码 | 已经发生了什么 |
|---|---|
| [第 26 行](../Source/LyraGame/Tests/InitStateLamp.cpp#L26) `Power = CreateDefaultSubobject…` | 灯 A 已经有了一个电源组件。 |
| [第 43 行](../Source/LyraGame/Tests/InitStateLamp.cpp#L43) `RegisterInitStateFeature()` | 管理器知道灯 A 的 `LampPower` 由这个电源负责，阶段那一栏还没填。 |
| [第 66 行](../Source/LyraGame/Tests/InitStateLamp.cpp#L66) `TryToChangeInitState(…Spawned)` | 电源提出申请，想把 `Spawned` 填进去。UE 先来问你允不允许。 |

这时把管理器里的记录和本次申请分开放，你就能看到两个值为什么不同。

```text
灯 A 的电源组件     已经存在，挂在灯 A 身上
管理器当前的记录    CurrentState  = 空          现在在哪儿
这次请求传来的目标  DesiredState  = Spawned     想去哪儿
```

**空的是“当前阶段”这一栏。** 灯 A 和电源组件都好好地存在着。

## 2. 把第 51 行的 if 从中间拆开

```cpp
// 左边看起点，右边看目标。两边都满足，才进入大括号。
if (!CurrentState.IsValid() && DesiredState == LyraGameplayTags::InitState_Spawned)
```

### 左边 · `!CurrentState.IsValid()`

先用手挡住最前面的感叹号。

- `CurrentState.IsValid()` 问“当前标签有名字吗？” 这次是空标签，答案是 `false`。
- 再看前面的 `!`，它会把答案反过来。`!false` 就是 `true`。

所以整段左边问的是**“目前还没有阶段吗？”** 第一次申请，恰好满足这个条件。

[UE 5.6 的 IsValid() 第 150 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/GameplayTags/Classes/GameplayTagContainer.h#L150) 检查的是标签名 `TagName`。它看不到灯是否存在，也不检查电源有没有电。

### 右边 · `DesiredState == LyraGameplayTags::InitState_Spawned`

`==` 表示比较两个值是否相等。你在第 66 行传进来的目标正是 `InitState_Spawned`，所以右边也得到 `true`。

### 中间 · `&&`

`&&` 表示两个条件都要满足。把这次的值代进去，一步一步读。

```text
if ( !CurrentState.IsValid()  &&  目标是 Spawned )
if ( !false                   &&  true           )
if (  true                    &&  true           )
if (  true                                       )
      ↓
进入大括号，执行第 53 行
```

为什么要同时看两边？只看起点，就分不清第一次想进哪个阶段。只看目标，就分不清是第一次进入，还是从后面的阶段退回来。**这条规则只处理「空 → Spawned」这一种变化。**

## 3. 第 53 行没有写 true，怎么就返回 true 了？

```cpp
// 先做比较，再把比较得到的布尔值返回给调用者。
return GetOwner() != nullptr;
```

| 读到哪里 | 灯 A 这次的情况 |
|---|---|
| `GetOwner()` | 当前在电源组件里，问“我挂在谁身上？”拿到指向灯 A 的指针。 |
| `nullptr` | 空指针，表示没有指向任何对象。 |
| `!=` | “不等于”。指向灯 A 的指针和空指针不相等，所以结果是 `true`。 |
| `return` | 把这个 `true` 交给调用者，立刻结束整个方法。 |

如果你更习惯看明确的 `return true;`，第 53 行展开后等价于下面这段。**只用来对照，不用再抄进文件。**

```cpp
// 找到了所属 Actor，允许切换。
if (GetOwner() != nullptr)
{
    return true;
}

// 没找到所属 Actor，拒绝切换。
return false;
```

## 4. 最后还有一个 return false，会把刚才的 true 覆盖掉吗？

**不会。执行到第一个 `return`，整个函数就结束了。** 把手指放在第 51 行，沿着符合条件的那一条线往下走。

```text
第 51 行    这次请求是「空 → Spawned」吗？
               │
               ├── 否 → 跳过大括号 → 第 57 行 return false，结束
               │
               └── 是 → 第 53 行，能找到所属 Actor 吗？
                              ├── 能   → 返回 true，结束  ← 灯 A 走这里
                              └── 不能 → 返回 false，结束
```

第 53 行和第 57 行是两条不同的出口。对比下面两次独立的假设，两次都有灯 A。

| 当前阶段 | 想进入的阶段 | 走哪一行 | 原因 |
|---|---|---|---|
| 空 | `Spawned` | 第 53 行，返回 `true` | 起点和目标都符合，电源也挂在灯 A 上。 |
| 空 | `DataAvailable` | 第 57 行，返回 `false` | 想跳过第一步，右边的比较失败，根本没有执行 `GetOwner()`。 |

## 5. 返回 true 以后，谁把空白填上？

[UE 的 TryToChangeInitState 第 84 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L84) 拿到这个 `true`，就会继续处理切换。最后由[管理器第 809 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L809) 把 `Spawned` 写进记录。

```text
                       判断前              切换成功后
管理器记的当前阶段       空                  Spawned       ← 只有这里变了
电源有没有电             false               false
灯亮了吗                 没亮                没亮
```

再回头看这段方法，你只需要把它读成一句话。**如果这是从空阶段进入 Spawned 的申请，就看电源挂没挂在 Actor 上。其他申请，这一版都拒绝。**

[继续看谁调用这个方法、三个参数从哪来](./05_答疑_谁调用CanChangeInitState_怎么用.md) · [第 06 步调用图](./06_图解_从电源BeginPlay到写入Spawned.md)
