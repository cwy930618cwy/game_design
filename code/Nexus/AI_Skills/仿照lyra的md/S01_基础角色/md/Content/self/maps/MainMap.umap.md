# MainMap.umap · 清除旧控件的开局调用

> **S02 更新**　下文保留 S01 阶段记录。S02 已清除本地图的第三人称模式覆盖，现在由项目游戏模式自动安排出生。 [查看 S02](../../../../../S02_游戏模式与Experience/md/00_从体验到角色出生.md)

[S01 操作首页](../../../00_从蓝图新建角色.md)

项目文件为 `Content/self/maps/MainMap.umap`。这是原项目保留的关卡，Lyra 中没有同名文件。

## 它在角色中负责什么

这是原项目的主地图。旧关卡蓝图曾在开始游戏时创建 WBP_KeyInput 并显示它。

## 数据从哪里来

此次仅移除创建旧控件和 Add to Viewport 这两个节点，保留地图的场景对象和游戏模式。

## 从这里接着看

打开 MainMap 的关卡蓝图确认不再调用旧控件。测试自己的角色时只需拖进场景并指定玩家 0。

[B_Hero_Default.uasset](../../Characters/Heroes/B_Hero_Default.uasset.md) · [DefaultEngine.ini](../../../Config/DefaultEngine.ini.md)

