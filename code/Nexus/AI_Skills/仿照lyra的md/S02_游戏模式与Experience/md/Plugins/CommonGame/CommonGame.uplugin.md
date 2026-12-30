# CommonGame.uplugin · 声明插件之间的依赖

[S02 目录](../../00_从体验到角色出生.md) · [第 02 课 · 为什么写游戏模式之前，要先补两个插件？](../../从零开始/02_补齐模块化父类_Plugins.md)

[Nexus 项目文件](../../../../../../Plugins/CommonGame/CommonGame.uplugin) · [Lyra 5.6 同路径对照](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/CommonGame/CommonGame.uplugin#L1)

相对路径为 `Plugins/CommonGame/CommonGame.uplugin`。

## 打开后先看哪里

CommonGame 的 Plugins 数组启用 ModularGameplayActors。

Modules 说明这个插件本身提供什么模块，Plugins 说明要先具备哪些插件。两处名字不要填反。

## 接着看

[CommonGame.Build.cs](../../Plugins/CommonGame/Source/CommonGame.Build.cs.md) · [ModularGameMode.h](../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularGameMode.h.md)
