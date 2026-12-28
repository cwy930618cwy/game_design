# B_Hero_Default.uasset · 新建角色就选这个父类

[S01 操作首页](../../../00_从蓝图新建角色.md)

项目文件为 `Content/Characters/Heroes/B_Hero_Default.uasset`。Lyra 对照路径为 `Content/Characters/Heroes/B_Hero_Default.uasset`。

## 它在角色中负责什么

B_Hero_Default 继承 Character_Default，并在蓝图组件树添加 LyraHeroComponent。外观、移动和默认输入都能被新蓝图继承。

## 数据从哪里来

PawnExtensionComponent 引用 SimplePawnData。HeroComponent 的默认映射为项目现有的 IMC_Default 和 IMC_MouseLook，优先级都是 0。

## 从这里接着看

右键 B_Hero_Default，选择创建子蓝图类。放入关卡并把实例的 Auto Possess Player 设为 Player 0，点击运行。

[Character_Default.uasset](../Character_Default.uasset.md) · [LyraHeroComponent.h](../../../Source/LyraGame/Character/LyraHeroComponent.h.md) · [SimplePawnData.uasset](SimplePawnData/SimplePawnData.uasset.md) · [InputData_Hero.uasset](../../Input/InputData_Hero.uasset.md)

