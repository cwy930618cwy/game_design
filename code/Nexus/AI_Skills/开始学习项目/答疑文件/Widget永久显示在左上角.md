# Widget 怎么永久显示在左上角

> 记录时间：2026-12-22
> 你的疑问："我能生成 TagPanelWidget 的蓝图，那怎么让它永久显示在左上角？"

## 一、先拆成两个问题

| 问题 | 靠什么解决 |
| --- | --- |
| **显示出来**（永久） | 创建 Widget + `Add to Viewport` |
| **定位左上角** | 锚点（Anchor）设为左上角 |

"永久"不用额外做——`Add to Viewport` 之后它一直在屏幕上，直到你手动移除。

## 二、第一步：让 Widget 显示出来

关键：**谁来创建这个 Widget**。用关卡蓝图最省事（不用改 C++）。

1. 打开关卡 `Lvl_ThirdPerson`，工具栏 **蓝图 → Open Level Blueprint**
2. 右键搜 **Event BeginPlay** 加进来
3. 从 BeginPlay 连：

```text
Event BeginPlay
   ↓
Create Widget
  - Class: 选你的 Widget 蓝图（基于 TagPanelWidget 建的那个）
   ↓ (Return Value)
Add to Viewport
   ↓
Set Anchors In Viewport      ← 锚点设左上角
  - Minimum: (0, 0)
  - Maximum: (0, 0)
   ↓
Set Position In Viewport
  - Position: (20, 20)       ← 离屏幕左上角的距离
```

4. 点 **Compile**、**Save**
5. Play

**为什么"永久"**：BeginPlay 在游戏开始时执行一次，Widget 被加进视口后就一直在，不会自动消失。你不用每帧管它。

## 三、第二步：定位到左上角（锚点）

锚点（Anchor）决定 Widget 贴在屏幕哪个位置。UE 里锚点用 0~1 表示：

```text
(0, 0) ──────── (1, 0)   屏幕上边
  │                │
  │                │
(0, 1) ──────── (1, 1)   屏幕下边
 屏幕左边        屏幕右边
```

| 想要的位置 | Anchor（Minimum / Maximum） |
| --- | --- |
| 左上角 | (0, 0) / (0, 0) |
| 右上角 | (1, 0) / (1, 0) |
| 居中 | (0.5, 0.5) / (0.5, 0.5) |
| 全屏拉伸 | (0, 0) / (1, 1) |

**左上角就用 (0, 0)**，再用 `Set Position In Viewport` 给个边距（比如 20,20），免得贴边太死。

## 四、另一种做法：在 Widget 蓝图内部设锚点

如果不想在关卡蓝图里连锚点节点，可以在 Widget 蓝图设计器里做：

1. 打开基于 `TagPanelWidget` 的 Widget 蓝图
2. 选中根控件（Canvas Panel）里的那个容器
3. 右上角 Details → **Anchors** → 选左上角的锚点预设
4. 设置 Position（比如 X=20, Y=20）

这样关卡蓝图里只要 Create Widget + Add to Viewport 两步，位置由 Widget 自己决定。

## 五、三种"创建 Widget"的地方（按需求选）

| 在哪创建 | 效果 | 适合 |
| --- | --- | --- |
| **关卡蓝图 BeginPlay** | 只在这个关卡显示 | 单个关卡测试（你现在） |
| **PlayerController 蓝图** | 这个玩家一直显示 | 玩家需要常驻 UI |
| **GameMode 蓝图** | 这个游戏模式一直显示 | 全局 UI |

你现在用关卡蓝图就够了。以后想让面板在所有关卡都显示，再挪到 PlayerController 或 GameMode。

## 六、常见坑

| 现象 | 原因 | 解决 |
| --- | --- | --- |
| 看不到面板 | 忘了 Add to Viewport | 检查关卡蓝图节点连全 |
| 面板在屏幕中间 | 没设锚点，默认居中 | 按第三节设 Anchor (0,0) |
| 按钮点不到 | 没设 Is Focusable，或鼠标模式不对 | PlayerController 里设 `Show Mouse Cursor = true` + `Input Mode = Game and UI` |
| 面板闪一下就没了 | Widget 被局部变量 GC 了 | Add to Viewport 会持有引用，一般没事；如果还出现，把它存成变量 |
| 每次进关卡都多一个面板 | 重复 Add to Viewport | 检查 BeginPlay 是不是被调多次 |

## 七、一句话总结

- 显示 = 关卡蓝图 BeginPlay → `Create Widget` → `Add to Viewport`
- 永久 = Add to Viewport 后它就在，不用管
- 左上角 = `Set Anchors In Viewport` 设 (0,0)，再用 `Set Position In Viewport` 给边距
- 单关卡用关卡蓝图；想全关卡显示用 PlayerController / GameMode

---

*本文件记录的是 2026-12-22 的操作说明。*
