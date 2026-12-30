# LyraPawnData.h · 一份角色数据包含什么

[S01 操作首页](../../../00_从蓝图新建角色.md)

[第 31 课 · 角色用哪份输入配置？](../../../从零开始/31_角色用哪份输入配置_LyraPawnData.h.md)

项目文件为 [Source/LyraGame/Character/LyraPawnData.h](../../../../../../../Source/LyraGame/Character/LyraPawnData.h)。Lyra 对照路径为 `Source/LyraGame/Character/LyraPawnData.h`。

## 它在角色中负责什么

ULyraPawnData 是只读数据资产的类型。S01 先保留角色类型和输入设置。

## 数据从哪里来

PawnClass 保存可生成的 Pawn 类。InputConfig 指向动作表。玩家操作时，扩展组件提供数据，英雄组件按表绑定输入。

## 从这里接着看

打开 SimplePawnData，沿 Input Config 打开 InputData_Hero。当前用角色蓝图指定外观和实际生成类。

[LyraInputConfig.h](../Input/LyraInputConfig.h.md) · [LyraPawnExtensionComponent.h](LyraPawnExtensionComponent.h.md) · [SimplePawnData.uasset](../../../Content/Characters/Heroes/SimplePawnData/SimplePawnData.uasset.md)

