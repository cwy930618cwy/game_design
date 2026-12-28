# LyraPawnExtensionComponent.h · 角色扩展组件的声明

[S01 操作首页](../../../00_从蓝图新建角色.md)

项目文件为 [Source/LyraGame/Character/LyraPawnExtensionComponent.h](../../../../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.h)。Lyra 对照路径为 `Source/LyraGame/Character/LyraPawnExtensionComponent.h`。

## 它在角色中负责什么

ULyraPawnExtensionComponent 负责协调组件初始化。它继承 UPawnComponent，并实现 IGameFrameworkInitStateInterface。

## 数据从哪里来

FindPawnExtensionComponent 传入 Actor，返回它的扩展组件。GetPawnData 按指定类型读取配置。SetPawnData 接收配置指针。CanChangeInitState 接收管理器、当前状态、目标状态并返回能否继续。

## 从这里接着看

同一个角色只需一个扩展组件。S01 允许蓝图默认值携带 PawnData，方便子类直接继承。

[LyraCharacter.h](LyraCharacter.h.md) · [LyraPawnData.h](LyraPawnData.h.md) · [LyraPawnExtensionComponent.cpp](LyraPawnExtensionComponent.cpp.md)

