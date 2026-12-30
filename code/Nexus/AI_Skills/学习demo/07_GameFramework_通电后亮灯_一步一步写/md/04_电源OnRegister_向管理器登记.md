# 04 · 谁把电源登记到管理器里？

[学习目录](./学习目录.md) · [上一步 03](./03_让电源接入初始化接口_取名LampPower.md)

[源码拆解 · RegisterInitStateFeature 里面写了什么？](./06_源码拆解_RegisterInitStateFeature和TryToChangeInitState.md)

你已经能回答“功能叫什么”。这一步要让管理器知道，**灯 A 身上有一个叫 LampPower 的功能，具体由电源 A 实现**。

## 1. 声明电源的 OnRegister

在 `InitStateLamp.h` 的 `ULampPowerComponent` 里，找到上一课的 `GetFeatureName()`。在它下面、`private:` 上面新增一个 `protected:` 区域。

```cpp
protected:
    // UE 注册组件时调用。无参数，无返回值。
    virtual void OnRegister() override;
```

`OnRegister` 是组件原本就有的方法。注册组件时 UE 会调用它。这里的 `protected` 允许类本身及子类使用它。你不用在灯的构造函数里再手动调一次。

## 2. 在注册时登记功能

在 `InitStateLamp.cpp` 中，找到 `FName ULampPowerComponent::GetFeatureName() const`，在它**上方的注释之前**加下面这个完整方法。两个方法各有自己的大括号。

```cpp
// UE 注册电源组件时调用。无参数，无返回值。
void ULampPowerComponent::OnRegister()
{
    Super::OnRegister();

    // 向管理器登记「这盏灯、LampPower、这个电源组件」。
    RegisterInitStateFeature();
}
```

- `Super::OnRegister()` 先让父类处理组件注册。
- `RegisterInitStateFeature()` 来自上一步接入的接口。无入参、无出参、无返回值。它根据当前组件自己找灯、找管理器、问功能名。

## 3. 我什么参数都没传，管理器怎么知道是灯 A？

跟进 [UE 的 RegisterInitStateFeature 第 172～183 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L172)。假设现在注册的是灯 A 的电源组件。

```text
电源 A 调用 RegisterInitStateFeature()
    ├── GetOwningActor()   → 灯 A
    ├── GetFeatureName()   → LampPower，来自第 03 步
    └── 当前对象 this      → 电源 A
                  ↓
管理器调用 RegisterFeatureImplementer，保存这三个值
```

| 所属 Actor | 功能名 | 谁来实现 | 当前阶段 |
|---|---|---|---|
| 灯 A | LampPower | 电源 A | 空 |
| 灯 B | LampPower | 电源 B | 空 |

这里假设在游戏世界里放了两盏灯。两条记录的功能名一样，所属 Actor 不同，进度可以分开保存。编辑器里单纯预览时可能没有游戏管理器，接口会跳过登记。

**现在为什么还是空的？** [管理器登记时](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L817) 记录的是实现对象。下一步先写切换规则，第 06 步才发起切换。

对照 [06 的 OnRegister](../../06_GameFramework_通电后亮灯/Source/LyraGame/Tests/InitStateLamp.cpp#L23) 和 [Lyra 中 PawnExtension 的登记](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L53)。

---

[下一步 05 · 电源能进入 Spawned 吗？](./05_第一次写CanChangeInitState_能进入Spawned吗.md)
