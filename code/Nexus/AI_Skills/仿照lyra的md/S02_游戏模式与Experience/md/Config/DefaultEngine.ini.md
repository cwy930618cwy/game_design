# DefaultEngine.ini · 让 UE 使用正确的默认类

[S02 目录](../00_从体验到角色出生.md) · [第 29 课 · 资产管理、扫描规则、地图和默认模式怎么配置？](../从零开始/29_项目识别新类型_Config.md)

[Nexus 项目文件](../../../../../Config/DefaultEngine.ini) · [Lyra 5.6 同路径对照](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Config/DefaultEngine.ini#L26)

相对路径为 `Config/DefaultEngine.ini`。

## 打开后先看哪里

Engine.Engine 设置资产管理器和世界设置类。GameMapsSettings 指定默认游戏模式。

保留 LyraGameInstance 和 MainMap。关卡中显式选择的模式会覆盖全局模式。

## 接着看

[B_LyraGameMode.uasset](../Content/B_LyraGameMode.uasset.md) · [DefaultGame.ini](../Config/DefaultGame.ini.md) · [MainMap.umap](../Content/self/maps/MainMap.umap.md)
