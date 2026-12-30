# LyraPlayerState.h · 按玩家保存角色选择

[S02 目录](../../../00_从体验到角色出生.md) · [第 15 课 · 同一局里，怎么给每名玩家单独记住一份配置？](../../../从零开始/15_玩家自己的配置_LyraPlayerState.md)

[Nexus 项目文件](../../../../../../../Source/LyraGame/Player/LyraPlayerState.h) · [Lyra 5.6 同路径对照](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Player/LyraPlayerState.h#L66)

相对路径为 `Source/LyraGame/Player/LyraPlayerState.h`。

## 打开后先看哪里

声明玩家状态的专属 PawnData、模板读取方法和写入方法。

读取时通过 T 指定类型。写入时传入配置指针。成员随玩家状态复制，和角色身上的成员分开保存。

## 对照文件里的声明与实现

| 位置 | 找这个名字 | 读这一行时记住什么 |
| --- | --- | --- |
| [第 9 行](../../../../../../../Source/LyraGame/Player/LyraPlayerState.h#L9) | `ULyraExperienceDefinition` | 就绪通知携带的本局体验。 |
| [第 13 行](../../../../../../../Source/LyraGame/Player/LyraPlayerState.h#L13) | `ALyraPlayerState` | 保存这名玩家选定的配置。更换角色实例后仍能再次读取。 |
| [第 19 行](../../../../../../../Source/LyraGame/Player/LyraPlayerState.h#L19) | `PostInitializeComponents` | 引擎初始化完玩家状态的组件后注册就绪回调。无参数，无返回值。 |
| [第 23 行](../../../../../../../Source/LyraGame/Player/LyraPlayerState.h#L23) | `GetPawnData` | 调用者通过 T 指定数据类型。无入参，尚未设置或类型不匹配时返回空。 |
| [第 26 行](../../../../../../../Source/LyraGame/Player/LyraPlayerState.h#L26) | `SetPawnData` | 服务端传入这位玩家的配置 InPawnData，同一玩家只接受首次有效配置。无返回值。 |
| [第 30 行](../../../../../../../Source/LyraGame/Player/LyraPlayerState.h#L30) | `OnExperienceLoaded` | 体验组件传入已加载的 CurrentExperience，玩家向当前游戏模式查询自己的配置。无返回值。 |
| [第 34 行](../../../../../../../Source/LyraGame/Player/LyraPlayerState.h#L34) | `PawnData` | 服务端选择的角色配置，随玩家状态复制给客户端。 |

## 接着看

[LyraPlayerState.cpp](../../../Source/LyraGame/Player/LyraPlayerState.cpp.md) · [LyraGameMode.cpp](../../../Source/LyraGame/GameModes/LyraGameMode.cpp.md)
