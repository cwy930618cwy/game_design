# CommonGameInstance.h · 通用游戏实例父类

[S01 操作首页](../../../../00_从蓝图新建角色.md)

项目文件为 [Plugins/CommonGame/Source/Public/CommonGameInstance.h](../../../../../../../../Plugins/CommonGame/Source/Public/CommonGameInstance.h)。Lyra 对照路径为 `Plugins/CommonGame/Source/Public/CommonGameInstance.h`。

## 它在角色中负责什么

UCommonGameInstance 是抽象父类，继承 UE 的 UGameInstance。

## 数据从哪里来

构造器接收引擎提供的 FObjectInitializer，由派生类沿继承链向上传递。

## 从这里接着看

项目设置中选的是它的子类 LyraGameInstance。

[CommonGameInstance.cpp](../Private/CommonGameInstance.cpp.md) · [LyraGameInstance.h](../../../../Source/LyraGame/System/LyraGameInstance.h.md) · [DefaultEngine.ini](../../../../Config/DefaultEngine.ini.md)

