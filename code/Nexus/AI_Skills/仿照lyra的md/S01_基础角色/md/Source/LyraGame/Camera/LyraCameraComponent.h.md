# LyraCameraComponent.h · 相机组件的入口

[S01 操作首页](../../../00_从蓝图新建角色.md)

[原版 Lyra 使用例子 · 英雄怎么找到相机，相机又怎么找到英雄？](LyraCameraComponent_原版使用例子_英雄和相机怎么互相找到.md)

[原版 Lyra 代码跟读 · 步枪瞄准和蹲伏镜头怎样用这两个方法？](LyraCameraComponent_原版使用例子_步枪瞄准和蹲伏镜头.md)

项目文件为 [Source/LyraGame/Camera/LyraCameraComponent.h](../../../../../../../Source/LyraGame/Camera/LyraCameraComponent.h)。Lyra 对照路径为 `Source/LyraGame/Camera/LyraCameraComponent.h`。

## 它在角色中负责什么

ULyraCameraComponent 挂在角色上，继承 UCameraComponent 的基础视图。

## 数据从哪里来

FindCameraComponent 输入 Actor，返回相机指针或空。GetTargetActor 返回拥有这个组件的对象。

## 从这里接着看

选中角色的 CameraComponent 可查看位置。S01 尚未引入相机模式栈。

[LyraCameraComponent.cpp](LyraCameraComponent.cpp.md) · [LyraCharacter.cpp](../Character/LyraCharacter.cpp.md)

