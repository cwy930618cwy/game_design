# LyraWorldSettings.cpp · 从关卡类路径反查主资产标识

[S02 目录](../../../00_从体验到角色出生.md) · [第 06 课 · 地图有自己的玩法时，怎样读到它？](../../../从零开始/06_每张地图选什么_LyraWorldSettings.md)

[Nexus 项目文件](../../../../../../../Source/LyraGame/GameModes/LyraWorldSettings.cpp) · [Lyra 5.6 同路径对照](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraWorldSettings.cpp#L18)

相对路径为 `Source/LyraGame/GameModes/LyraWorldSettings.cpp`。

## 打开后先看哪里

GetDefaultGameplayExperience 使用资产管理器的扫描表反查体验 ID。

无参数，未选择或未登记时得到无效 ID。游戏模式有项目默认值可以继续处理。

## 对照文件里的声明与实现

| 位置 | 找这个名字 | 读这一行时记住什么 |
| --- | --- | --- |
| [第 7 行](../../../../../../../Source/LyraGame/GameModes/LyraWorldSettings.cpp#L7) | `GetDefaultGameplayExperience` | 只查扫描表，不在选择阶段提前加载整份体验。 |

## 接着看

[LyraWorldSettings.h](../../../Source/LyraGame/GameModes/LyraWorldSettings.h.md) · [LyraGameMode.cpp](../../../Source/LyraGame/GameModes/LyraGameMode.cpp.md)
