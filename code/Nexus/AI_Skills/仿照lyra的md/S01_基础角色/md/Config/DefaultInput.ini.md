# DefaultInput.ini · 玩家默认输入组件

[S01 操作首页](../00_从蓝图新建角色.md)

[第 30 课 · UE 怎么知道要创建 LyraInputComponent？](../从零开始/30_UE怎么知道要创建LyraInputComponent_DefaultInput.ini.md)

项目文件为 [Config/DefaultInput.ini](../../../../../Config/DefaultInput.ini)。Lyra 对照路径为 `Config/DefaultInput.ini`。

## 它在角色中负责什么

在 UE 创建玩家输入组件时选择 ULyraInputComponent，保留增强输入玩家类。

## 数据从哪里来

DefaultInputComponentClass 的值是 /Script/LyraGame.LyraInputComponent。它继承 UEnhancedInputComponent，所以仍能响应现有输入资产。

## 从这里接着看

在项目设置中搜索 Default Input Component Class，确认默认组件类型。

[LyraInputComponent.h](../Source/LyraGame/Input/LyraInputComponent.h.md) · [LyraHeroComponent.cpp](../Source/LyraGame/Character/LyraHeroComponent.cpp.md)

