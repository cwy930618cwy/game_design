# 第 68 课 · 绑定完成后为什么要发两次通知？

[上一课 · 67](./67_把三个动作接到函数_BindNativeAction.md) · [学习目录](../../../00_学习目录.md) · [下一课 · 69](./69_在UE里找到三份输入动作_InputData_Hero.md)

**打开手写文件**　`Character/LyraHeroComponent.h` · `Character/LyraHeroComponent.cpp`　（相对手写项目的 [Source/LyraGame](../../../../学习仿照lyra项目/Source/LyraGame/)）

三条绑定都尝试完了。如果另一个功能想在这个时机加自己的输入，它需要知道两件事，**此刻是否准备过输入，以及准备完成时谁能收到消息**。

## 1. 先补三个头文件成员

在 `LyraHeroComponent.h` 的 `public:`，放在 `CheckDefaultInitialization` 后面、`HandleChangeInitState` 前面。

```cpp
// 本地按键绑定完成后发给控制器与角色的扩展事件名。
static const FName NAME_BindInputsNow;
```

在 `HandleChangeInitState` 声明后面加查询方法。无参数，返回当前组件的标记，没有出参。

```cpp
// 返回英雄组件是否已完成第一轮输入绑定。
bool IsReadyToBindInputs() const { return bReadyToBindInputs; }
```

在 `protected:` 的 `DefaultInputMappings` 后面加布尔成员。每一个 Hero 自己保存一份。

```cpp
// 输入绑定完成后置为真，供扩展功能查询。
bool bReadyToBindInputs = false;
```

## 2. 再定义事件名并发送

在 `LyraHeroComponent.cpp` 的 `namespace LyraHero` 结束之后、`NAME_ActorFeatureName` 定义之前写。

```cpp
// 与 Game Feature 的输入扩展约定使用同一个事件名。
const FName ULyraHeroComponent::NAME_BindInputsNow("BindInputsNow");
```

回到 `InitializePlayerInput`，在第 67 课的三条绑定之后、方法结束之前加下面三句。

```cpp
// 标记当前英雄已经执行完第一轮输入设置。
bReadyToBindInputs = true;
// 把 BindInputsNow 事件发给针对玩家控制器登记的扩展。
UGameFrameworkComponentManager::SendGameFrameworkComponentExtensionEvent(PC, NAME_BindInputsNow);
// 用同一个名字通知针对角色登记的扩展。
UGameFrameworkComponentManager::SendGameFrameworkComponentExtensionEvent(GetOwner(), NAME_BindInputsNow);
```

## 3. 为什么同一个名字发两次

| 接收目标 | 从哪来 | 哪些扩展可能收到 |
| --- | --- | --- |
| `PC` | 第 62 课的玩家控制器 | 监听对应控制器类型的扩展 |
| `GetOwner()` | 当前 Hero 所属的角色 A | 监听对应角色类型的扩展 |

[UE 的发送函数](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L591)使用接收目标与事件名，第三个可选参数沿用默认值，方法无返回值。发送两次对应两种目标。这里没有第二次调用 `BindNativeAction`，也没有把所有 NPC 的输入都绑一遍。

## 4. 原版谁在接收

打开原版 [GameFeatureAction_AddInputBinding.cpp 第 116 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameFeatures/GameFeatureAction_AddInputBinding.cpp#L116)。它认出这个事件名，再在[第 131 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameFeatures/GameFeatureAction_AddInputBinding.cpp#L131)查询英雄组件是否已经准备好。S01 保留发送点，没有把这个接收功能搬进主工程。

**手写源码部分到此结束。** `bReadyToBindInputs` 只能说明执行到了方法末尾。如果输入配置里漏掉了 `InputTag.Move`，第 67 课会跳过这一条，最后仍可能为真。后面三课只在完整项目中看资源和操作，最后一课看总图。

**对照源码**　[Nexus · LyraHeroComponent.cpp 第 170 行](../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp#L170) · [Lyra 原版第 295 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L295) · [按文件查说明](../Source/LyraGame/Character/LyraHeroComponent.cpp.md)

---

[下一课 · 69　在 UE 里怎么对上按键、动作和标签？](./69_在UE里找到三份输入动作_InputData_Hero.md)
