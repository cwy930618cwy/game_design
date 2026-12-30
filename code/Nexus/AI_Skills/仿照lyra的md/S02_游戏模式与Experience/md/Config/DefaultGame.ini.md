# DefaultGame.ini · 告诉资产管理器去哪里找体验

[S02 目录](../00_从体验到角色出生.md) · [第 29 课 · 资产管理、扫描规则、地图和默认模式怎么配置？](../从零开始/29_项目识别新类型_Config.md)

[Nexus 项目文件](../../../../../Config/DefaultGame.ini) · [Lyra 5.6 同路径对照](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Config/DefaultGame.ini#L65)

相对路径为 `Config/DefaultGame.ini`。

## 打开后先看哪里

扫描 /Game/System/Experiences 下的 LyraExperienceDefinition 蓝图类，保留原有 GameFeatureData 扫描。

项目后备配置选择 SimplePawnData。扫描表决定能否从体验 ID 查到类路径。

## 接着看

[DefaultEngine.ini](../Config/DefaultEngine.ini.md) · [B_LyraDefaultExperience.uasset](../Content/System/Experiences/B_LyraDefaultExperience.uasset.md) · [LyraAssetManager.cpp](../Source/LyraGame/System/LyraAssetManager.cpp.md)
