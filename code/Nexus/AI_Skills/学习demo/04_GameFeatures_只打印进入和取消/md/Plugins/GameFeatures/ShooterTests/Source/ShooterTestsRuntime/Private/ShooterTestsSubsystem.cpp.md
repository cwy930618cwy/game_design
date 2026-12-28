# ShooterTestsSubsystem.cpp · 收到通知才打印

打开 [实现文件](../../../../../../../Plugins/GameFeatures/ShooterTests/Source/ShooterTestsRuntime/Private/ShooterTestsSubsystem.cpp)。插件通过 `AddObserver(this)` 登记自己，游戏实例结束时通过 `RemoveObserver(this)` 退出监听。

| UE 调用的方法 | 传来的值 | 做什么 |
| --- | --- | --- |
| `OnGameFeatureActivated` | 功能数据、插件地址 | 地址匹配且激活完成时打印「进入了」 |
| `OnGameFeatureDeactivating` | 功能数据、停用上下文、插件地址 | 地址匹配且开始停用时打印「取消了」 |

两个方法都没有返回值。看 [游戏端的开关](../../../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp.md)，就知道谁触发了这两个通知。
