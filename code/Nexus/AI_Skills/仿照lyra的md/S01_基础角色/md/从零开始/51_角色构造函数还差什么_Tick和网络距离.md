# 第 51 课 · 关掉角色 Tick，移动为什么还能工作？

[上一课 · 50](./50_两个同名方法_SetupPlayerInputComponent.md) · [学习目录](../../../00_学习目录.md) · [下一课 · 52](./52_两个碰撞名在哪配_DefaultEngine.ini.md)

**打开手写文件**　[LyraCharacter.cpp](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.cpp)

回到第 18 课设置胶囊大小的位置。你在这里直接写了 `GetCapsuleComponent()`。和主工程对照，构造函数开头还差三行。

## 1. 找到插入位置

在 `ALyraCharacter::ALyraCharacter(...)` 的左大括号内，放在 `UCapsuleComponent* CapsuleComp = GetCapsuleComponent();` 之前。上面的 `Super(ObjectInitializer...)` 保持原样。

```cpp
// 角色自身不注册主 Tick。各组件保留各自的更新方式。
PrimaryActorTick.bCanEverTick = false;
// 角色主 Tick 初始也不启用。
PrimaryActorTick.bStartWithTickEnabled = false;
// 传入网络距离阈值的平方，单位是平方厘米。无出参和返回值。
SetNetCullDistanceSquared(900000000.0f);
```

## 2. 两个 false 会把人物定住吗

| 写在哪 | 管的是谁 | 例子 |
| --- | --- | --- |
| 角色的 `PrimaryActorTick` | 角色对象自己的逐帧更新 | 这里不需要每帧问一次初始化好了没有 |
| 扩展组件的 `PrimaryComponentTick` | 扩展组件自己的逐帧更新 | 控制器、数据或输入发生变化时再检查 |
| 移动组件自己的更新 | 移动模拟 | 处理角色收到的移动输入 |

第一个开关已经禁止角色主 Tick，第二个也把初始状态写明。它们都没改移动组件的 Tick。你第 48～50 课写的几个方法也仍然能由 UE 调用。

## 3. 最后一行的数字怎么读

```text
300 米 = 30 000 厘米
30 000 × 30 000 = 900 000 000 平方厘米
```

这里给引擎的网络相关性判断提供一个距离参数，实际复制还受其他规则影响。它不会限制行走距离，也不会决定相机能看多远。数字来自原版角色构造函数第 37 行。

**对照源码**　[Nexus · LyraCharacter.cpp 第 20 行](../../../../../Source/LyraGame/Character/LyraCharacter.cpp#L20) · [Lyra 原版第 34 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L34) · [按文件查说明](../Source/LyraGame/Character/LyraCharacter.cpp.md)

---

[下一课 · 52　胶囊和模型的碰撞名在哪里配？](./52_两个碰撞名在哪配_DefaultEngine.ini.md)
