# SimplePawnData.uasset · 把角色和输入配置连起来

[S01 操作首页](../../../../00_从蓝图新建角色.md)

项目文件为 `Content/Characters/Heroes/SimplePawnData/SimplePawnData.uasset`。Lyra 对照路径为 `Content/Characters/Heroes/SimplePawnData/SimplePawnData.uasset`。

## 它在角色中负责什么

这份数据资产的类型是 ULyraPawnData。角色扩展组件保存引用，英雄组件在初始化时读取它。

## 数据从哪里来

PawnClass 指向基础角色 Character_Default。InputConfig 指向 InputData_Hero。S01 由放入场景的英雄蓝图决定实际角色类型。

## 从这里接着看

打开 B_Hero_Default，选中 PawnExtensionComponent，沿 Pawn Data 旁的放大镜定位此文件。

[LyraPawnData.h](../../../../Source/LyraGame/Character/LyraPawnData.h.md) · [B_Hero_Default.uasset](../B_Hero_Default.uasset.md) · [InputData_Hero.uasset](../../../Input/InputData_Hero.uasset.md)

