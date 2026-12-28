# LyraExperienceManagerComponent.cpp · 真正的开关

打开 [实现文件](../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp)，只跟踪一个名字 `ShooterTests`。

| 方法 | 输入 | 结果 |
| --- | --- | --- |
| `GetPluginURLByName` | 来自玩法名单的名字 | 返回是否找到，找到时把地址写进 `PluginURL` |
| `AddUnique` | 刚查到的地址 | 同一地址只存一次，返回数组下标，本例无需用它 |
| `LoadAndActivateGameFeaturePlugin` | 地址和空的完成委托 | 发出激活请求，无直接返回值。插件自己监听通知 |
| `DeactivateGameFeaturePlugin` | 之前存下来的地址 | 发出停用请求，无直接返回值 |

先收集地址再激活，可以避免同一个名字填两次就发两次请求。[回到总图](../../../00_点运行进入_点停止取消.md)。
