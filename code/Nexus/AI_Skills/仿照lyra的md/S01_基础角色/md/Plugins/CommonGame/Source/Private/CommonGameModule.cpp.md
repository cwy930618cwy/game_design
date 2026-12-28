# CommonGameModule.cpp · 通用游戏模块入口

[S01 操作首页](../../../../00_从蓝图新建角色.md)

项目文件为 [Plugins/CommonGame/Source/Private/CommonGameModule.cpp](../../../../../../../../Plugins/CommonGame/Source/Private/CommonGameModule.cpp)。Lyra 对照路径为 `Plugins/CommonGame/Source/Private/CommonGameModule.cpp`。

## 它在角色中负责什么

插件管理器加载 CommonGame 时使用这个模块实现。

## 数据从哪里来

FCommonGameModule 继承 IModuleInterface，注册宏把它与插件模块名关联。

## 从这里接着看

加载后可以使用 UCommonGameInstance。具体状态顺序在 LyraGameInstance.cpp。

[CommonGame.uplugin](../../CommonGame.uplugin.md) · [CommonGameInstance.h](../Public/CommonGameInstance.h.md) · [LyraGameInstance.cpp](../../../../Source/LyraGame/System/LyraGameInstance.cpp.md)

