# S02 第 29 课 · 资产管理、扫描规则、地图和默认模式怎么配置？

[上一课 · 28](./28_从出生点到接管_Possess.md) · [S02 目录](../00_从体验到角色出生.md) · [下一课 · 30](./30_新角色与角色数据_B_SimpleHeroPawn.md)

**这一步**　在手写目录原有的 `Config/DefaultEngine.ini` 里补字段，另建或合并 `Config/DefaultGame.ini`。主工程的配置已准备好。

先把两个文件放在一边对照。**DefaultEngine 选要创建的类，DefaultGame 告诉管理器去哪里找体验资产。** 下列片段只列 S02 变动，原来的游戏实例、输入和碰撞配置都要保留。

## 1. 让引擎创建自定义管理器和世界设置

在 [DefaultEngine.ini](../../../../../Config/DefaultEngine.ini#L82) 里找到 `[/Script/Engine.Engine]`。手写文件如果还没有这个节，就在最后新起一段。

```ini
[/Script/Engine.Engine]
AssetManagerClassName=/Script/LyraGame.LyraAssetManager
WorldSettingsClassName=/Script/LyraGame.LyraWorldSettings
```

`/Script/LyraGame` 来自模块名。原生类去掉前面的 U 或 A。现有地图仍可能保存原来的世界设置，新建地图才会使用新的默认类。默认体验分支不依赖地图必须填值。

## 2. 扫描体验蓝图并指定后备角色数据

打开 [DefaultGame.ini](../../../../../Config/DefaultGame.ini#L5)。有同名节时只合并条目，不要复制项目 ID，也不要删除已有的 `GameFeatureData` 扫描规则。下面的长行是同一个数组元素。

```ini
[/Script/Engine.AssetManagerSettings]
+PrimaryAssetTypesToScan=(PrimaryAssetType="LyraExperienceDefinition",AssetBaseClass="/Script/LyraGame.LyraExperienceDefinition",bHasBlueprintClasses=True,bIsEditorOnly=False,Directories=((Path="/Game/System/Experiences")),SpecificAssets=,Rules=(Priority=-1,ChunkId=-1,bApplyRecursively=True,CookRule=AlwaysCook))

[/Script/LyraGame.LyraAssetManager]
DefaultPawnData=/Game/Characters/Heroes/SimplePawnData/SimplePawnData.SimplePawnData
```

| 字段 | 本项目如何找到它 |
| --- | --- |
| PrimaryAssetType | 和第 20 课构造的 ID 类型名完全相同 |
| AssetBaseClass | 第 4 课的原生体验定义 |
| bHasBlueprintClasses | 这里查体验的蓝图生成类，所以填 True |
| Directories | `/Game/System/Experiences` 对应项目的 `Content/System/Experiences` |
| DefaultPawnData | 最后一层后备数据，引用已有的对象资产，不加 `_C` |

[原版的扫描规则](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Config/DefaultGame.ini#L65)还列了前端体验，[原版的后备数据](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Config/DefaultGame.ini#L56)选另一份空 Pawn 配置。本工程没有引入前端或空 Pawn，使用已有的 SimplePawnData。

## 3. 项目默认游戏模式

找到 S01 已有的 `[/Script/EngineSettings.GameMapsSettings]` 节。在该节下替换或新增这一行。

```ini
GlobalDefaultGameMode=/Game/B_LyraGameMode.B_LyraGameMode_C
```

蓝图生成类路径末尾有 `_C`。上面的模式和体验资产要由第 30、31 课配齐。如果你把手写代码转入一个全新可运行工程，先让新 C++ 类编译可见，再建蓝图，最后切换默认模式。单独的手写目录仍只用来练习，不需要复制整张地图。

**按文件查说明**　[DefaultEngine.ini](../Config/DefaultEngine.ini.md) · [DefaultGame.ini](../Config/DefaultGame.ini.md) · [LyraAssetManager.cpp](../Source/LyraGame/System/LyraAssetManager.cpp.md)

---

[下一课 · 30　在 UE 里哪一层选角色，哪一层填按键？](./30_新角色与角色数据_B_SimpleHeroPawn.md)
