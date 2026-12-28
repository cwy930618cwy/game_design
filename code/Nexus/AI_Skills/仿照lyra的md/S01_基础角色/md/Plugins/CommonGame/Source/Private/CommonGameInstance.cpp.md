# CommonGameInstance.cpp · 构造通用游戏实例

[S01 操作首页](../../../../00_从蓝图新建角色.md)

项目文件为 [Plugins/CommonGame/Source/Private/CommonGameInstance.cpp](../../../../../../../../Plugins/CommonGame/Source/Private/CommonGameInstance.cpp)。Lyra 对照路径为 `Plugins/CommonGame/Source/Private/CommonGameInstance.cpp`。

## 它在角色中负责什么

每次游戏会话创建游戏实例时，父类的构造器也会执行。

## 数据从哪里来

Super(ObjectInitializer) 将相同的对象初始化器交给引擎，构造器本身不返回对象指针。

## 从这里接着看

这里只保留构造链。S01 未引入 CommonUser 的账号和会话逻辑。

[CommonGameInstance.h](../Public/CommonGameInstance.h.md) · [LyraGameInstance.cpp](../../../../Source/LyraGame/System/LyraGameInstance.cpp.md)

