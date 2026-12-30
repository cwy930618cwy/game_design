# 第 55 课 · Hero 怎样单独登记和注销？

[上一课 · 54](./54_创建英雄组件_LyraHeroComponent.md) · [学习目录](../../../00_学习目录.md) · [下一课 · 56](./56_英雄等谁通知_BeginPlay.md)

**打开手写文件**　`Character/LyraHeroComponent.h` · `Character/LyraHeroComponent.cpp`　（相对手写项目的 [Source/LyraGame](../../../../学习仿照lyra项目/Source/LyraGame/)）

第 54 课给 Hero 起好了名字，但管理器还不知道谁在用这个名字。**让它能查到角色 A 的 Hero，先要由这一个组件亲自登记。**

## 1. 在头文件加两个生命周期入口

打开 `LyraHeroComponent.h`。把下面两段写进 `protected:` 的最上方，放在 `DefaultInputMappings` 那组注释和宏之前。两个方法之间留一行，下一课再插入 `BeginPlay`。

```cpp
// 组件注册时向初始化系统登记。
virtual void OnRegister() override;
```

```cpp
// 离场时撤销登记，离场原因由引擎传入。
virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
```

## 2. 在 .cpp 构造函数之后写两个实现

```cpp
// 组件注册时登记功能，使其他组件能够等待它。
void ULyraHeroComponent::OnRegister()
{
    Super::OnRegister();
    RegisterInitStateFeature();
}
```

```cpp
// 先注销功能，再让父类处理引擎传来的离场原因。
void ULyraHeroComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    UnregisterInitStateFeature();
    Super::EndPlay(EndPlayReason);
}
```

`OnRegister()` 无入参，UE 注册这个组件时调用。`EndPlay(...)` 接收 UE 给的离场原因并转给父类。二者都无出参、无返回值。登记时先交给父类，结束时先撤登记。

## 3. 明明刚写过，为什么又登记一次

[UE 的 RegisterInitStateFeature](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L172)读取当前对象、拥有者和 `GetFeatureName()`。这两个调用点的 `this` 不同。

| 谁在执行 | 拥有者 | 返回的功能名 | 实际登记的对象 |
| --- | --- | --- | --- |
| 第 37 课的扩展组件 | 角色 A | PawnExtension | A 的扩展组件 |
| 本课的英雄组件 | 角色 A | Hero | A 的英雄组件 |

管理器记录了两个对象。**登记成功还没有进入 Spawned。** 到下一课组件开始游戏时才会发出第一次请求。角色 A 离场，Hero 执行自己的注销，不需要代替扩展组件注销。

原版 [EndPlay 第 218 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L218)也是这两个调用。S01 省去了原版注册时的编辑器诊断。

**对照源码**　[Nexus · LyraHeroComponent.cpp 第 41 行](../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp#L41) · [Lyra 原版第 47 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L47) · [按文件查说明](../Source/LyraGame/Character/LyraHeroComponent.cpp.md)

---

[下一课 · 56　为什么 Hero 只监听 PawnExtension？](./56_英雄等谁通知_BeginPlay.md)
