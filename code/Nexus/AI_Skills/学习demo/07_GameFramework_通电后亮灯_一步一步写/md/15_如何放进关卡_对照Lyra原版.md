# 15 · 怎样在关卡里看效果，怎样对照 Lyra？

[学习目录](./学习目录.md) · [上一步 14](./14_从开局到亮灯_完整调用图与返回值.md)

这篇只讲操作和对照，不再添加代码。`07` 是独立学习目录，只有想在 UE 中看到灯亮时才需要把手写文件接入工程。

## 1. 先分清三个位置

| 文件夹 | 放什么 |
|---|---|
| [07 的手写目录](../Source/LyraGame/Tests/) | 你写的 `InitStateLamp.h` 和 `InitStateLamp.cpp`。 |
| [06 的完整示例](../../06_GameFramework_通电后亮灯/Source/LyraGame/Tests/InitStateLamp.cpp) | 对照方法名和顺序。与 07 使用同名的类，接入时只选一份。 |
| [Nexus 主模块](../../../../Source/LyraGame/) | 主工程会编译的目录。手写的两个文件最终放在这里的 `Tests` 子目录。 |

## 2. 想看到效果时，按这个顺序操作

1. 写完第 13 步，把 **07 里自己写的两个文件**一起复制到主工程 `Source/LyraGame/Tests/`。没有 `Tests` 就新建该目录。如果那里已有同名文件，先对照内容，避免覆盖自己的改动。
2. 用主工程编译 `LyraEditor`。这两个类写在 `InitStateLamp.h` 里，`InitStateLamp.generated.h` 会由 UE 生成。
3. 打开工程，在内容浏览器的设置里启用“显示 C++ 类”，进入 `LyraGame → Tests`，搜索 `InitStateLamp`，把这个 Actor 拖进关卡。电源和点光源在构造函数里一起创建，无需另挂组件或连蓝图。
4. 把灯放在较暗的墙边，离墙大约一米。观察墙面。示例使用点光源，场景里没有额外的灯泡模型。
5. 点击运行。预期开局这盏灯不提供照明，两秒游戏时间后墙面被照亮。停止运行后离场逻辑会清理计时、监听和记录。

## 3. 为什么没有再创建标签和管理器？

这是沿用当前 Nexus 底座的示例。下面都已存在，阅读时不用另写。

- [LyraGame.Build.cs](../../../../Source/LyraGame/LyraGame.Build.cs#L20) 已引入 `GameplayTags` 和 `ModularGameplay`。
- [LyraGameplayTags.cpp](../../../../Source/LyraGame/LyraGameplayTags.cpp#L9) 已定义 `InitState_Spawned` 和 `InitState_DataAvailable`。
- [DefaultEngine.ini](../../../../Config/DefaultEngine.ini#L5) 指向 `LyraGameInstance`。[LyraGameInstance.cpp](../../../../Source/LyraGame/System/LyraGameInstance.cpp#L16) 在游戏实例初始化时登记各阶段的先后顺序。
- [UGameFrameworkComponentManager](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/GameFrameworkComponentManager.h#L90) 是游戏实例子系统。[GetForActor](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L136) 根据灯找到相应的管理器。每盏灯只需要创建自己的电源和光源。

## 4. 把灯和电源换回 Lyra 的角色

| 亮灯示例 | Lyra 同一个思路用在哪里 |
|---|---|
| 电源登记 `LampPower` | [PawnExtension 在 OnRegister 登记自身](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L53)，功能名叫 [PawnExtension](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L20)。 |
| 没电就先停在 `Spawned` | [没有 PawnData 时不能进入 DataAvailable](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L237)。原版还会按角色条件检查控制器。 |
| 两秒后模拟有电，主动重试 | [客户端收到 PawnData 后重新检查](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L100)。原版等数据真正到达，没有这个两秒计时器。 |
| 灯订阅电源，等它到 `DataAvailable` | [Hero 监听 PawnExtension](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L211)，在 [DataInitialized 时再检查自己的进度](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L186)。 |
| 通知到达后打开点光源 | [Hero 自身条件满足后初始化玩家输入](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L145)，例如 [把移动动作绑定到 Input_Move](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L285)。 |

`LampPower`、计时器和点光源都是帮助理解的例子。回到 Lyra 时，先找**谁在等数据、谁更新阶段、谁关心这个阶段**。

---

[返回学习目录](./学习目录.md)
