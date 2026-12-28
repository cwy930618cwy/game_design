# DefaultGame.ini · 工程显示名称

[S01 操作首页](../00_从蓝图新建角色.md)

项目文件为 [Config/DefaultGame.ini](../../../../../Config/DefaultGame.ini)。Lyra 对照路径为 `Config/DefaultGame.ini`。

## 它在角色中负责什么

项目的显示名称与描述文件保持一致。

## 数据从哪里来

GeneralProjectSettings 中 ProjectName 为 Nexus，原项目 ID 保持不变。AssetManagerSettings 沿用 Lyra 的 GameFeatureData 扫描规则。它声明功能插件使用的资产类型，具体内容目录由插件注册时提供。

## 从这里接着看

在项目设置的说明页检查 Project Name。源码模块仍使用 LyraGame。

[Nexus.uproject](../Nexus.uproject.md) · [LyraGameModule.cpp](../Source/LyraGame/LyraGameModule.cpp.md)

