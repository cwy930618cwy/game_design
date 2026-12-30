# CommonGame.Build.cs · 公开依赖是什么

[S02 目录](../../../00_从体验到角色出生.md) · [第 02 课 · 为什么写游戏模式之前，要先补两个插件？](../../../从零开始/02_补齐模块化父类_Plugins.md)

[Nexus 项目文件](../../../../../../../Plugins/CommonGame/Source/CommonGame.Build.cs) · [Lyra 5.6 同路径对照](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/CommonGame/Source/CommonGame.Build.cs#L12)

相对路径为 `Plugins/CommonGame/Source/CommonGame.Build.cs`。

## 打开后先看哪里

CommonPlayerController.h 公开继承了另一个模块的类型，因此加入 ModularGameplayActors。

Target 来自构建工具。把依赖写进 PublicDependencyModuleNames，使用公共头文件的模块才能取得父类定义。

## 接着看

[CommonGame.uplugin](../../../Plugins/CommonGame/CommonGame.uplugin.md) · [CommonPlayerController.h](../../../Plugins/CommonGame/Source/Public/CommonPlayerController.h.md)
