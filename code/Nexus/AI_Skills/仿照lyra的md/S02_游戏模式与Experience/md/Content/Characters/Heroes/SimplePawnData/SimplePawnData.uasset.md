# SimplePawnData.uasset · 把角色类和输入表配到一起

[S02 目录](../../../../00_从体验到角色出生.md) · [第 30 课 · 在 UE 里哪一层选角色，哪一层填按键？](../../../../从零开始/30_新角色与角色数据_B_SimpleHeroPawn.md)

[Nexus 项目文件](../../../../../../../../Content/Characters/Heroes/SimplePawnData/SimplePawnData.uasset) · [Lyra 5.6 同路径对照](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Content/Characters/Heroes/SimplePawnData/SimplePawnData.uasset)

相对路径为 `Content/Characters/Heroes/SimplePawnData/SimplePawnData.uasset`。

## 打开后先看哪里

本阶段把 Pawn Class 指向 B_SimpleHeroPawn，Input Config 继续选择 InputData_Hero。

这是一份 LyraPawnData 数据资产。S01 直接放入关卡的 B_Hero_Default 仍然能读这份输入表。原版 SimplePawnData 使用自己的简易输入资源，Nexus 复用 S01 的输入表。

## 接着看

[B_SimpleHeroPawn.uasset](../../../../Content/Characters/Heroes/B_SimpleHeroPawn.uasset.md) · [B_LyraDefaultExperience.uasset](../../../../Content/System/Experiences/B_LyraDefaultExperience.uasset.md) · [LyraGameMode.cpp](../../../../Source/LyraGame/GameModes/LyraGameMode.cpp.md)
