# LyraExperienceDefinition.h · 本局默认角色配置

[S02 目录](../../../00_从体验到角色出生.md) · [第 04 课 · 一个体验蓝图，怎么告诉游戏模式该用哪份数据？](../../../从零开始/04_配置放在哪_LyraExperienceDefinition.md)

[Nexus 项目文件](../../../../../../../Source/LyraGame/GameModes/LyraExperienceDefinition.h) · [Lyra 5.6 同路径对照](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraExperienceDefinition.h#L35)

相对路径为 `Source/LyraGame/GameModes/LyraExperienceDefinition.h`。

## 打开后先看哪里

体验定义继承 UPrimaryDataAsset，只声明 DefaultPawnData 属性。

从体验蓝图的类默认值选择 SimplePawnData。它保存的是一份配置对象，角色类在这份数据内部。

## 对照文件里的声明与实现

| 位置 | 找这个名字 | 读这一行时记住什么 |
| --- | --- | --- |
| [第 8 行](../../../../../../../Source/LyraGame/GameModes/LyraExperienceDefinition.h#L8) | `ULyraPawnData` | 复用 S01 中已经定义的角色数据。 |
| [第 12 行](../../../../../../../Source/LyraGame/GameModes/LyraExperienceDefinition.h#L12) | `ULyraExperienceDefinition` | 一局游戏的体验定义。每个子蓝图可以选择自己的默认角色配置。 |
| [第 19 行](../../../../../../../Source/LyraGame/GameModes/LyraExperienceDefinition.h#L19) | `DefaultPawnData` | 由体验蓝图的类默认值提供，游戏模式据此选择 PawnClass。 |

## 接着看

[B_LyraDefaultExperience.uasset](../../../Content/System/Experiences/B_LyraDefaultExperience.uasset.md) · [SimplePawnData.uasset](../../../Content/Characters/Heroes/SimplePawnData/SimplePawnData.uasset.md) · [LyraExperienceManagerComponent.cpp](../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp.md)
