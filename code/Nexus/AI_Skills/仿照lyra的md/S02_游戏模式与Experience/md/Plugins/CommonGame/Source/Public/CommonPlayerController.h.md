# CommonPlayerController.h · 通用控制器的位置

[S02 目录](../../../../00_从体验到角色出生.md) · [第 02 课 · 为什么写游戏模式之前，要先补两个插件？](../../../../从零开始/02_补齐模块化父类_Plugins.md)

[Nexus 项目文件](../../../../../../../../Plugins/CommonGame/Source/Public/CommonPlayerController.h) · [Lyra 5.6 同路径对照](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/CommonGame/Source/Public/CommonPlayerController.h#L12)

相对路径为 `Plugins/CommonGame/Source/Public/CommonPlayerController.h`。

## 打开后先看哪里

在模块化控制器上保留 Lyra 使用的 CommonGame 父类层。

当前只声明接收 ObjectInitializer 的构造函数。原版联动 CommonLocalPlayer 的监听方法由后续需要时再引入。

## 对照文件里的声明与实现

| 位置 | 找这个名字 | 读这一行时记住什么 |
| --- | --- | --- |
| [第 9 行](../../../../../../../../Plugins/CommonGame/Source/Public/CommonPlayerController.h#L9) | `ACommonPlayerController` | 保留 Lyra 控制器的通用父类，S02 先使用模块化控制器的接管流程。 |
| [第 15 行](../../../../../../../../Plugins/CommonGame/Source/Public/CommonPlayerController.h#L15) | `ACommonPlayerController` | 由引擎传入初始化器，交给父类。 |

## 接着看

[CommonPlayerController.cpp](../../../../Plugins/CommonGame/Source/Private/CommonPlayerController.cpp.md) · [ModularPlayerController.h](../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularPlayerController.h.md) · [LyraPlayerController.h](../../../../Source/LyraGame/Player/LyraPlayerController.h.md)
