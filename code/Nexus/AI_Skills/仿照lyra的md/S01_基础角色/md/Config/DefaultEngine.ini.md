# DefaultEngine.ini · 游戏实例和角色碰撞配置

> **S02 更新**　下文记录 S01 的初始配置。S02 已改用 B_LyraGameMode，保留原有游戏实例和角色碰撞。 [查看 S02](../../../S02_游戏模式与Experience/md/00_从体验到角色出生.md)

[S01 操作首页](../00_从蓝图新建角色.md)

项目文件为 [Config/DefaultEngine.ini](../../../../../Config/DefaultEngine.ini)。Lyra 对照路径为 `Config/DefaultEngine.ini`。

## 它在角色中负责什么

GameMapsSettings 指定 ULyraGameInstance。CollisionProfile 里登记角色胶囊、网格和相关检测通道。

## 数据从哪里来

LyraPawnCapsule 和 LyraPawnMesh 对应角色构造函数中的两个配置名。GameInstanceClass 指向 /Script/LyraGame.LyraGameInstance。

## 从这里接着看

保留现有 MainMap 和第三人称游戏模式。按运行默认生成的角色由原游戏模式决定，试用时给新角色指定玩家 0。

[LyraGameInstance.cpp](../Source/LyraGame/System/LyraGameInstance.cpp.md) · [LyraCharacter.cpp](../Source/LyraGame/Character/LyraCharacter.cpp.md) · [MainMap.umap](../Content/self/maps/MainMap.umap.md)

