# LyraWorldSettings.h · 关卡的体验选择框

[S02 目录](../../../00_从体验到角色出生.md) · [第 06 课 · 地图有自己的玩法时，怎样读到它？](../../../从零开始/06_每张地图选什么_LyraWorldSettings.md)

[Nexus 项目文件](../../../../../../../Source/LyraGame/GameModes/LyraWorldSettings.h) · [Lyra 5.6 同路径对照](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraWorldSettings.h#L16)

相对路径为 `Source/LyraGame/GameModes/LyraWorldSettings.h`。

## 打开后先看哪里

声明 DefaultGameplayExperience，使用软类引用保存选择。

可填体验蓝图类，也可留空。已有地图的 WorldSettings 类型取决于该地图保存的对象。

## 对照文件里的声明与实现

| 位置 | 找这个名字 | 读这一行时记住什么 |
| --- | --- | --- |
| [第 8 行](../../../../../../../Source/LyraGame/GameModes/LyraWorldSettings.h#L8) | `ULyraExperienceDefinition` | 关卡只保存体验蓝图的类路径。 |
| [第 12 行](../../../../../../../Source/LyraGame/GameModes/LyraWorldSettings.h#L12) | `ALyraWorldSettings` | 让使用这个世界设置类的关卡单独指定本局体验。 |
| [第 18 行](../../../../../../../Source/LyraGame/GameModes/LyraWorldSettings.h#L18) | `GetDefaultGameplayExperience` | 游戏模式选体验时调用。无入参，未指定或未扫描时返回无效标识。 |
| [第 23 行](../../../../../../../Source/LyraGame/GameModes/LyraWorldSettings.h#L23) | `DefaultGameplayExperience` | 世界设置面板里选择的体验蓝图类，允许留空。 |

## 接着看

[LyraWorldSettings.cpp](../../../Source/LyraGame/GameModes/LyraWorldSettings.cpp.md) · [DefaultEngine.ini](../../../Config/DefaultEngine.ini.md)
