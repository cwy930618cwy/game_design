# 第 45 课 · 角色离场时，谁撤销登记？

[上一课 · 44](./44_等到通知后谁再试_OnActorInitStateChanged.md) · [学习目录](../../../00_学习目录.md) · [下一课 · 46](./46_谁给角色传入配置_SetPawnData.md)

**打开手写文件**　[LyraPawnExtensionComponent.h](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.h) · [LyraPawnExtensionComponent.cpp](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp)

你把角色 A 从游戏中移除，又生成了角色 B。两人的组件都叫 `PawnExtension`。A 离场时，哪些记录需要处理？

## 1. 在 .h 的 protected 里加声明

紧跟 `BeginPlay()`。`EndPlayReason` 是 UE 给出的离场原因，例如对象被销毁或结束编辑器运行。无出参、无返回值。

```cpp
// 离场时撤销登记，离场原因由引擎传入。
virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
```

## 2. 在 .cpp 的 BeginPlay 结束后加实现

```cpp
// 先注销功能，再让父类处理引擎传来的离场原因。
void ULyraPawnExtensionComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    UnregisterInitStateFeature();
    Super::EndPlay(EndPlayReason);
}
```

## 3. 把登记和注销配成对

| 发生时间 | 你写的入口 | 引擎做的事 |
| --- | --- | --- |
| 组件注册 | `OnRegister` | `RegisterInitStateFeature()` 登记 A 身上的功能 |
| 开始运行 | `BeginPlay` | `BindOnActorInitStateChanged(...)` 保存监听句柄 |
| 组件离场 | `EndPlay` | `UnregisterInitStateFeature()` 移除实现者，并在句柄有效时取消监听 |

[UE 第 194～207 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L194)先比较当前对象和拥有者。我们的对象是组件，走第 201 行的 `RemoveFeatureImplementer(MyActor, ThisObject)`，随后检查监听句柄。无须自己保存另一个句柄。

**为什么父类放在最后？** 这里先用当前组件和拥有者找到管理器，把本组件的登记清掉，再把引擎交来的原因原样传给父类。A 的离场不会按名字把 B 的记录一起清空。

到这里，登记、监听、推进和离场已经连在一起。下面回到第 40 课，看看一直在读的 `PawnData` 到底是谁填的。

**对照源码**　[Nexus · LyraPawnExtensionComponent.cpp 第 39 行](../../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L39) · [Lyra 原版第 68 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L68) · [按文件查说明](../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp.md)

---

[下一课 · 46　蓝图能选 Pawn Data，为什么还要 SetPawnData？](./46_谁给角色传入配置_SetPawnData.md)
