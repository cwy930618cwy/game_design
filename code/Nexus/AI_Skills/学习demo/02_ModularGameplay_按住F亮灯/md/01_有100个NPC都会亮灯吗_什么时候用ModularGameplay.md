# 有 100 个 NPC 会全亮吗？什么时候用 ModularGameplay？

**会。** 假设单机关卡里有你控制的 A 和 100 个 NPC，全部继承了 `AModularCharacter`，都已登记，身上也没有这种灯。按住 F，就会新增 **101 个点光源组件**。

这个 Demo 故意让你看见“一次请求影响一类角色”的效果。真要给玩家做手电筒，只需要给玩家装一盏灯。

## 1. 我只按了一次 F，为什么能装 101 盏灯？

看[开关代码](../Source/LyraGame/Tests/HeroLightDemoComponent.cpp)的第一个参数。

```cpp
// 一次请求，给每个符合条件的角色各加一个组件。
LightRequest = Manager->AddComponentRequest(
    AModularCharacter::StaticClass(),        // [入] 哪一类角色有资格收到灯？
    UDemoPointLightComponent::StaticClass()  // [入] 每个角色收到什么组件？
);
```

**谁按 F** 由蓝图接线决定。**谁得到灯** 由第一个参数决定。

```text
AModularCharacter             ← 请求选中了这一层
└── ALyraCharacter
    ├── 玩家 A                 ← 加 1 盏
    └── 100 个 NPC             ← 每个都加 1 盏

普通 ACharacter 的其他分支      ← 这次请求不涉及
```

管理器按类型匹配。它不会替你判断谁是玩家、谁是敌人、谁离你近。按住 F 期间再生成一个符合条件的 NPC，它登记时也会得到一盏灯。松开 F，这次请求加的灯一起收回。

如果这 100 个 NPC 都直接继承普通 `ACharacter`，没有经过 `AModularCharacter` 这一层，那么这 100 个 NPC 都不会被装灯。站得近的 NPC 仍可能被你的灯照亮。

## 2. 真做个人手电筒，应该怎么写？

**把灯装在玩家自己身上，F 只控制这盏灯的可见性。** 用玩家蓝图就能做。

1. 打开玩家子蓝图，添加一个「聚光灯 / Spot Light」组件，起名 `Flashlight`。把它挂到相机下，让光束跟着视角转。
2. 选中 `Flashlight`，在详情里取消勾选 `Visible`，让它开局熄灭。
3. 在事件图表中，把 `Flashlight` 从组件树拖出来，选「获取」。从它的蓝色引脚拖出两个 `Set Visibility` 节点。
4. 如果接过 Demo 02，先断开 F 到 `Turn Light On` 和 `Turn Light Off` 的旧执行线，再按下图接线。

```text
玩家 A 的键盘事件                 两个节点的 Target 都接 A 的 Flashlight

F 按下 Pressed   ───────────→  Set Visibility  勾选 New Visibility
F 松开 Released  ───────────→  Set Visibility  取消勾选 New Visibility
```

假设关卡中只有 A 挂了这盏手电筒，旁边就算站着 100 个 NPC，按 F 也只会改变 A 的这一盏灯。灯一直在 A 身上，每次按键只改变它是否发光。

## 3. 那什么时候值得用 AddComponentRequest？

想象一个**限时护送模式**。平时运输车只负责移动。护送玩法开启后，每辆运输车都要记录护送进度，中途刷出来的车也要有这个功能。玩法结束后，所有车都不再需要这份进度。

| 时间 | 运输车 A、B | 运输车 C | 普通 NPC |
| --- | --- | --- | --- |
| 平时 | 没有进度组件 | 尚未生成 | 不变 |
| 开启护送模式 | 各获得一个进度组件 | 尚未生成 | 不变 |
| 中途刷出 C | 保留各自的进度 | 生成时自动获得进度组件 | 不变 |
| 结束护送模式 | 两辆车的组件都被收回 | 组件被收回 | 不变 |

这是一个假设场景。假设运输车都已接入组件管理器，那么申请时就选**运输车专用的类**。每辆车有自己的进度，玩法只要保留一份添加请求。以后增加新的运输车子类，也能沿用这条规则。

同样的思路也可以用于限时玩法里的参赛者计分组件、仅训练模式下需要的假人伤害统计组件。

## 4. 为什么把参数换成玩家蓝图类，也不一定只影响我？

| 你真正想影响谁 | 用什么方式 | 结果 |
| --- | --- | --- |
| 只有按 F 的玩家 A | 拿到 A 自己的灯，调用 `Set Visibility` | 只有 A 的灯变化 |
| 只有鼠标点中的 NPC | 拿到这一个 NPC 的引用，操作它的组件 | 同类的其他 NPC 不受影响 |
| 所有使用同一种玩家蓝图的角色 | 对这个玩家蓝图类发组件请求 | 该类及子类的角色都能收到 |
| 护送模式下所有运输车，包括以后新刷的 | 对运输车专用类发组件请求，模式结束时释放 | 整类运输车按玩法需要获得、移除功能 |

**类和实例要分开想。** 即使选的是玩家类，场上有三个玩家都用这个类，三个人仍可能一起收到组件。要精确到你控制的那一个，就用那个角色实例的引用。

## 5. Lyra 实际在哪里这么用？

本机打开 `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\GameFeatures\GameFeatureAction_AddAbilities.cpp`，搜索 `AddComponentRequest`。

Lyra 在给角色添加技能的流程中，需要由组件管理器提供组件时，会用配置里的 `AbilitiesEntry.ActorClass` 指定接收者类型，用 `ComponentType` 指定要添加的组件类型，再把返回的句柄存进 `ActiveData.ComponentRequests`。功能重置时，`Reset` 会清空这批句柄。

回头看 Demo 02，最值得改的是**谁触发请求、请求选中了哪一类对象**。给一类对象临时加功能，通常由玩法的开启和结束来触发。个人操作就直接找玩家自己的组件。

[返回 Demo 02 的接线图](00_按住F亮灯_松开灭灯.md)
