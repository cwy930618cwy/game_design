# Character_Default.uasset · 角色外观的父蓝图

[S01 操作首页](../../00_从蓝图新建角色.md)

项目文件为 `Content/Characters/Character_Default.uasset`。Lyra 对照路径为 `Content/Characters/Character_Default.uasset`。

## 它在角色中负责什么

原生类 ALyraCharacter 提供组件，Character_Default 给网格指定项目已有的 SKM_Quinn_Simple 和 ABP_Unarmed。

## 数据从哪里来

网格向下移动 90 厘米，让脚底靠近胶囊底部。相机继承角色的位置，在蓝图默认值中启用跟随控制器旋转。

## 从这里接着看

打开角色蓝图，选中 Mesh 即可看模型和动画类。要改变所有子角色的公共外观，在这一层改。

[LyraCharacter.h](../../Source/LyraGame/Character/LyraCharacter.h.md) · [LyraCharacter.cpp](../../Source/LyraGame/Character/LyraCharacter.cpp.md) · [B_Hero_Default.uasset](Heroes/B_Hero_Default.uasset.md)

