# LyraGameInstance.h · 游戏实例的生命周期入口

[S01 操作首页](../../../00_从蓝图新建角色.md)

项目文件为 [Source/LyraGame/System/LyraGameInstance.h](../../../../../../../Source/LyraGame/System/LyraGameInstance.h)。Lyra 对照路径为 `Source/LyraGame/System/LyraGameInstance.h`。

## 它在角色中负责什么

启动游戏时，UE 根据配置创建 ULyraGameInstance。它在不同关卡间共享。

## 数据从哪里来

Init 没有入参和返回值，由引擎调用一次，负责登记初始化阶段。

## 从这里接着看

从配置中的 GameInstanceClass 追到这里，再打开同名 cpp。

[CommonGameInstance.h](../../../Plugins/CommonGame/Source/Public/CommonGameInstance.h.md) · [LyraGameInstance.cpp](LyraGameInstance.cpp.md) · [DefaultEngine.ini](../../../Config/DefaultEngine.ini.md)

