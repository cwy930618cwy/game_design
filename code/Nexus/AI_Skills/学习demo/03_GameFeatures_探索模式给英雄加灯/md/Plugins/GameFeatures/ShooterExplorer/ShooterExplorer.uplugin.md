# ShooterExplorer.uplugin · 谁负责打开探索模式？

[打开本课插件描述文件](../../../../Plugins/GameFeatures/ShooterExplorer/ShooterExplorer.uplugin) · [回到操作步骤](../../../00_先看这里_开启探索模式.md)

这个文件让 UE 识别一个名叫 `ShooterExplorer` 的功能插件。文件名去掉 `.uplugin`，就是命令里要输入的名字。

| 字段 | 本课取值 | 怎么理解 |
| --- | --- | --- |
| `CanContainContent` | `true` | 插件自己的 Content 目录可以放蓝图和数据资产。 |
| `EnabledByDefault` | `false` | 不按普通插件的默认启用流程启动。 |
| `ExplicitlyLoaded` | `true` | 由功能插件的加载流程安排挂载和加载。 |
| `BuiltInInitialFeatureState` | `Registered` | 启动时先注册，灯还没装。 |

```text
Registered（已注册，没灯）
    ↓  LoadGameFeaturePlugin ShooterExplorer
Active（已激活，有灯）
    ↓  DeactivateGameFeaturePlugin ShooterExplorer
Loaded（仍已加载，灯已撤掉）
```

图中只画操作完成时的状态。停用后资源可以留在内存里，灯已经被收回。具体动作写在[同名 GameFeatureData](Content/ShooterExplorer.uasset.md) 里。

## 实际游戏里总不能让玩家输命令吧？

正式 Lyra 会在加载一局玩法时读取 `GameFeaturesToEnable`，里面存放要启用的插件名。当前 S01 还没有接入这套 Experience 流程，所以本课先由你输入命令。

| 谁调用 | 调什么 | 值从哪来 |
| --- | --- | --- |
| Lyra 的玩法管理组件 | `GetPluginURLByName(PluginName, PluginURL)` | 输入插件名，输出插件地址。返回值表示能否找到它。 |
| 同一个组件 | `LoadAndActivateGameFeaturePlugin(PluginURL, CompleteDelegate)` | 传入上一步得到的地址，以及加载完成后要通知的函数。这个重载没有返回值。 |
| 同一个组件 | `DeactivateGameFeaturePlugin(PluginURL)` | 玩法结束并确认可以停用时，传入之前保存的地址。没有返回值。 |

**对照本机源文件**

- [Lyra 的 ShooterExplorer.uplugin](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/GameFeatures/ShooterExplorer/ShooterExplorer.uplugin) 还依赖 `ShooterCore` 和 `LyraExampleContent`。本课只用现有英雄和 UE 内置动作，省去了这两项依赖。不要把这份同名教学插件覆盖进 Lyra。
- [LyraExperienceManagerComponent.cpp 第 231 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp#L231) 按名字查地址，第 269 行发出激活请求，第 390 行请求停用。
- [UE 5.6 的 GameFeaturesSubsystem.cpp 第 392 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/GameFeatures/Source/GameFeatures/Private/GameFeaturesSubsystem.cpp#L392) 注册了本课使用的两条命令。第一条名字里只有 `Load`，内部实际调用了加载并激活。
