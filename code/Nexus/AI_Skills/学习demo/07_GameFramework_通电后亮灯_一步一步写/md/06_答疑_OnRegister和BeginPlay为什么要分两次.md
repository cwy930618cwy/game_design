# 06 答疑 · OnRegister 和 BeginPlay，为什么要分两次？

[第 04 步 · 登记电源](./04_电源OnRegister_向管理器登记.md) · [第 06 步 · 第一次检查](./06_电源BeginPlay_谁发起第一次检查.md) · [学习目录](./学习目录.md)

**`OnRegister()` 里登记“谁负责”，`BeginPlay()` 里申请“进到哪一步”。** 两个方法都属于同一个电源组件，都由 UE 调用。`OnRegister()` 执行完就返回给 UE，没有在里面调用 `BeginPlay()`。

## 先看灯 A 的同一条记录

假设灯 A 在游戏世界里第一次注册，组件管理器可用。把管理器里保存的内容想成一张表，盯住最后一列就行。

| 你把程序停在哪里 | 哪盏灯 | 什么功能 | 谁负责 | 当前阶段 |
|---|---|---|---|---|
| [第 26 行](../Source/LyraGame/Tests/InitStateLamp.cpp#L26) 刚创建电源 | 还没有这条记录 | — | — | — |
| [第 43 行](../Source/LyraGame/Tests/InitStateLamp.cpp#L43) 登记完成 | 灯 A | LampPower | 电源 A | **空** |
| [第 66 行](../Source/LyraGame/Tests/InitStateLamp.cpp#L66) 请求成功 | 灯 A | LampPower | 电源 A | **Spawned** |

假如你站在第 43 行刚执行完的位置问管理器两句话，它已经能回答“谁负责灯 A 的电源”，但还不能说“电源已经进入 `Spawned`”。

## 谁先调用谁？

```text
UE 把电源组件注册到游戏世界
  └─ 调用你写的 ULampPowerComponent::OnRegister()
       ├─ 第 40 行  Super::OnRegister()         UE 记住组件已注册
       └─ 第 43 行  RegisterInitStateFeature()  管理器记住谁负责 LampPower
  方法结束，回到 UE。此时阶段仍为空。

UE 让灯 A 开始游戏
  └─ 灯 A 找到自己身上已经注册、还没开始游戏的组件
       └─ 调用你写的 ULampPowerComponent::BeginPlay()
            ├─ 第 63 行  Super::BeginPlay()       UE 记住组件已开始游戏
            └─ 第 66 行  TryToChangeInitState(Spawned)
                 └─ UE 调用你第 47 行的 CanChangeInitState()
                      └─ 返回 true → 管理器把阶段从空改为 Spawned
```

所以，哪怕把 `BeginPlay()` 的定义挪到 `OnRegister()` 上面，运行顺序也不会对调。**决定调用时机的是 UE。**

## 两句代码都带 Register，为什么要写两遍？

打开 [你的 OnRegister 第 38～44 行](../Source/LyraGame/Tests/InitStateLamp.cpp#L38)。这里其实有两件事要分别记住。

```cpp
// 让父类 UActorComponent 处理这个组件自身的注册。
Super::OnRegister();

// 让组件管理器知道，灯 A 的 LampPower 功能由当前电源组件负责。
RegisterInitStateFeature();
```

`Super` 在这里指 [你继承的父类 UActorComponent](../Source/LyraGame/Tests/InitStateLamp.h#L24)。父类知道自己是一个组件，却不知道你给电源起了什么功能名。第二句会调用你写的 [GetFeatureName()](../Source/LyraGame/Tests/InitStateLamp.cpp#L30)，拿到 `LampPower`，再把灯 A、功能名和电源 A 一起交给管理器。

## 两句代码都和开始游戏有关，为什么还要申请 Spawned？

打开 [你的 BeginPlay 第 61～67 行](../Source/LyraGame/Tests/InitStateLamp.cpp#L61)。

```cpp
// 让父类完成组件开始游戏时的处理。
Super::BeginPlay();

// 请求把管理器里 LampPower 的阶段改为 Spawned。
TryToChangeInitState(LyraGameplayTags::InitState_Spawned);
```

想象你只执行完第一句，停在第二句前面。这时 UE 已经把这个组件标为“开始游戏”，但管理器里的 `LampPower` 阶段依然是空的。执行第二句并通过检查以后，管理器才写入 `Spawned`。

**为什么要分开？** 组件可以先注册，等所属的灯开始游戏时再启动游戏逻辑。比如在编辑器里还没点运行时，组件也可能因为重新注册而执行 `OnRegister()`。普通编辑器预览里可能拿不到游戏管理器，登记方法会跳过。只看到 `OnRegister()` 被调用，不能据此判断这一局已经开始。

## 现在只记住这一点

如果保留登记，暂时拿掉第 66 行的请求，在这个例子里，灯 A 仍会开始游戏，管理器也知道它有电源，但没有人请求把阶段改成 `Spawned`。这就是第 66 行单独做的事。**即使请求成功，电源仍然没电，灯也仍然关着。**

<details>
<summary>想看 UE 到底从哪里调进来，展开这里</summary>

| 想查什么 | 直接打开本机源码 |
|---|---|
| 谁调用电源的 `OnRegister` | [ActorComponent.cpp 第 2374 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/ActorComponent.cpp#L2374) 在注册组件时调用 `OnRegister()`。 |
| 两句 `Super` 分别改了什么 | [第 1488 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/ActorComponent.cpp#L1488) 写入 `bRegistered = true`。[第 1554 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/ActorComponent.cpp#L1554) 写入 `bHasBegunPlay = true`。它们都属于 UE 组件自身。 |
| 谁调用电源的 `BeginPlay` | [Actor.cpp 第 4751～4754 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Actor.cpp#L4751) 检查组件已注册且还没开始游戏，再调用 `Component->BeginPlay()`。 |
| 登记功能和更新阶段分别写到哪里 | [登记接口第 182 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L182) 交给管理器，[第 842 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L842) 保存实现对象。[第 809 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L809) 才是写入新阶段的位置。 |
| 为什么普通预览时可能不登记 | [GetForActor 第 142～145 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L142) 对非游戏世界或预览世界返回空指针。 |
| 原版 Lyra 怎么分工 | [PawnExtension 第 53 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L53) 登记功能，[第 64 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L64) 请求进入 `Spawned`。 |

</details>

[再看第 06 步的调用图](./06_图解_从电源BeginPlay到写入Spawned.md)

[继续读源码 · 拆开看 RegisterInitStateFeature 和 TryToChangeInitState](./06_源码拆解_RegisterInitStateFeature和TryToChangeInitState.md)
