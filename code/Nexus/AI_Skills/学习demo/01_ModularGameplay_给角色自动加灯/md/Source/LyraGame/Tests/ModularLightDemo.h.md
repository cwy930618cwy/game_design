# Demo 01 · 关卡放一个开关，两个角色各得一盏灯

[只看这一个代码文件 · ModularLightDemo.h](../../../../Source/LyraGame/Tests/ModularLightDemo.h)

## 先看效果

假设关卡里有两个 `B_Hero_Default`，再放一个 `ModularLightDemo`。角色蓝图里不用手动添加灯。

```text
                      ModularLightDemo
                      只提一次加灯请求
                             ↓
                 GameFrameworkComponentManager
                     ↙                ↘
              角色 A + 点光源       角色 B + 点光源
```

开关被销毁时，两个角色还在，这次加的两盏灯会一起被收回。

## 两个模块各用在哪一行？

```cpp
// ModularGameplay 提供管理器。this 是开关，管理器通过它找到当前游戏。
auto* Manager = UGameFrameworkComponentManager::GetForActor(this);

// 向管理器提出请求，返回的句柄保存在开关的成员变量中。
LightRequest = Manager->AddComponentRequest(
    AModularCharacter::StaticClass(),    // ModularGameplayActors 提供角色父类。
    UPointLightComponent::StaticClass() // Engine 提供点光源。
);
```

**为什么传进去的是角色类，没有传角色 A 和角色 B？** 因为它们的父类已经在出生时替它们登记了。管理器收到请求后，会给符合这个类型的角色分别加灯。

```text
AModularCharacter       来自 ModularGameplayActors，负责登记
└── ALyraCharacter
    └── Character_Default
        └── B_Hero_Default
```

想看登记的那一行，可以打开 [ModularCharacter.cpp](../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularCharacter.cpp)，找 `AddGameFrameworkComponentReceiver(this)`。这里的 `this` 是正在出生的角色。

## 如果以后想放进 UE 里看

这份示例独立放在学习目录里，UE 不会自动编译 `AI_Skills` 下的文件。它复用 S01 工程的模块和角色，`AModularLightDemo` 是本课新写的演示类。

1. 把示例的 `ModularLightDemo.h` 放入完整工程的 `Source/LyraGame/Tests/`，编译 `LyraEditor` 后打开工程。S01 的 `LyraGame.Build.cs` 已包含两个模块。
2. 从内容浏览器把两个 `Characters/Heroes/B_Hero_Default` 拖进关卡，摆在不同位置。普通第三人称模板角色没有继承 `AModularCharacter`，不参与这个例子。
3. 在「放置 Actor」里搜索 `Modular Light Demo`，拖进关卡，**只放一个**。
4. 点「模拟」，选中场景里的角色，查看组件列表中的 `PointLightComponent`。白天场景的光照变化可能不明显，直接看组件列表最清楚。
5. 想看自动撤灯，可以在运行前选中开关，把「初始生命周期 / Initial Life Span」设为 `10` 秒。模拟开始 10 秒后，开关离场，点光源也随请求撤销。

## 为什么多写一个 LightRequest？

`LightRequest` 保存的是管理器返回的请求句柄。把它存在开关对象上，请求就能持续到开关离场。如果只用 `BeginPlay` 里的局部变量保存，方法结束时最后一份引用就会释放，灯也会立即被收回。
