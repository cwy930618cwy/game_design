# B_SimpleHeroPawn.uasset · 游戏模式生成的简易英雄

[S02 目录](../../../00_从体验到角色出生.md) · [第 30 课 · 在 UE 里哪一层选角色，哪一层填按键？](../../../从零开始/30_新角色与角色数据_B_SimpleHeroPawn.md)

[Nexus 项目文件](../../../../../../../Content/Characters/Heroes/B_SimpleHeroPawn.uasset) · [Lyra 5.6 同路径对照](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Content/Characters/Heroes/B_SimpleHeroPawn.uasset)

相对路径为 `Content/Characters/Heroes/B_SimpleHeroPawn.uasset`。

## 打开后先看哪里

以 Character_Default 为父类，给这个蓝图添加 LyraHeroComponent。

继承已有的模型和相机。Hero 配置 IMC_Default 与 IMC_MouseLook，PawnExtension 的 Pawn Data 留空给游戏模式传入。

## 接着看

[SimplePawnData.uasset](../../../Content/Characters/Heroes/SimplePawnData/SimplePawnData.uasset.md) · [LyraGameMode.cpp](../../../Source/LyraGame/GameModes/LyraGameMode.cpp.md) · [B_LyraDefaultExperience.uasset](../../../Content/System/Experiences/B_LyraDefaultExperience.uasset.md)
