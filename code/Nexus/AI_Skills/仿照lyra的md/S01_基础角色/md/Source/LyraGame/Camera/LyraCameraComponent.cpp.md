# LyraCameraComponent.cpp · 从角色找到相机

[S01 操作首页](../../../00_从蓝图新建角色.md)

项目文件为 [Source/LyraGame/Camera/LyraCameraComponent.cpp](../../../../../../../Source/LyraGame/Camera/LyraCameraComponent.cpp)。Lyra 对照路径为 `Source/LyraGame/Camera/LyraCameraComponent.cpp`。

## 它在角色中负责什么

外部代码只知道 Actor 时，也能查到角色拥有的 Lyra 相机。

## 数据从哪里来

Actor 为空时直接返回空。FindComponentByClass 查询已有组件，不会创建新对象。

## 从这里接着看

在蓝图中从角色引用查找 Find Camera Component，返回值就是这个角色的相机。

[LyraCameraComponent.h](LyraCameraComponent.h.md) · [LyraCharacter.cpp](../Character/LyraCharacter.cpp.md)

