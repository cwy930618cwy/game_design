# UE5 的 UI 显示逻辑，以及跨关卡常驻方案

> 记录时间：2026-12-22
> 你的疑问："跳关卡了怎么办？如果有个元素要一直显示在右上角，有什么办法？UI 显示逻辑是什么？"

## 一、先讲最核心的一句话

**Widget 加进视口后，它归属当前"世界（World）"。换关卡 = 换世界 = 旧世界的 Widget 全部消失。**

想让 UI 跨关卡常驻，要么：

1. 每个新关卡重新创建一遍（关卡蓝图 / GameMode）
2. 把 UI 挂到**跨关卡存活的对象**上（PlayerController / GameInstance）

## 二、UI 显示的基本逻辑（三层）

### 2.1 第一层：创建（Create Widget）

Widget 是个对象，要先创建出来：

```text
Create Widget → 得到一个 Widget 实例（但还看不见）
```

### 2.2 第二层：加进视口（Add to Viewport）

创建后还得加进视口才看得见。引擎源码 `UserWidget.cpp:1295`：

```cpp
void UUserWidget::AddToViewport(int32 ZOrder)
{
    if (UGameViewportSubsystem* Subsystem = UGameViewportSubsystem::Get(GetWorld()))
    {
        ...
        Subsystem->AddWidget(this, ViewportSlot);   // ← 加到当前世界的视口子系统
    }
}
```

关键点：`AddToViewport` 把 Widget 加进 **`GetWorld()` 的视口子系统**。所以它跟当前世界绑定。

### 2.3 第三层：定位（锚点 / 布局）

Widget 加进视口后，用锚点决定它显示在屏幕哪：

- 右上角 = Anchor (1, 0)
- 左上角 = Anchor (0, 0)
- 居中 = Anchor (0.5, 0.5)

## 三、跳关卡时到底发生什么

用 `Open Level` 跳关卡（非 seamless travel）：

```text
当前关卡 A 的世界被销毁
   ├─ 关卡 A 里的所有 Actor 销毁
   ├─ 关卡 A 的视口子系统清空
   └─ 你 Add to Viewport 的 Widget → 消失 ✗

新建关卡 B 的世界
   ├─ 全新的 GameMode
   └─ 视口是空的，没有你的 Widget
```

**所以关卡蓝图 BeginPlay 里创建的 Widget，每次跳关都要重建**——因为关卡蓝图是每关独立的。

## 四、谁在跳关卡时存活（关键表）

| 对象 | 跳关卡时 | 能不能挂 UI |
| --- | --- | --- |
| `AActor`（关卡里的） | 销毁 | ✗ |
| 关卡蓝图 | 每关独立 | 只在本关显示 |
| `AGameModeBase` | 每关重建 | 每关都要重新创建 UI |
| `APlayerController` | **seamless travel 保留，普通 OpenLevel 重建** | 看情况 |
| `UGameInstance` | **一直存活，跨关卡不销毁** | ✓ 最稳 |
| `UGameInstanceSubsystem` | 跟 GameInstance 一样存活 | ✓ |

**结论**：想真正跨关卡常驻，用 `GameInstance` 或 `GameInstanceSubsystem`。

## 五、各种方案（按场景选）

### 方案 1：关卡蓝图（单关卡）

```text
关卡蓝图 BeginPlay → Create Widget → Add to Viewport
```

- 每个关卡都要连一遍
- 跳关就没了，新关卡重新连
- **适合**：只在某个关卡显示的 UI（比如关卡内教学提示）

### 方案 2：GameMode 蓝图（每关自动建）

```text
GameMode 蓝图 BeginPlay → Create Widget → Add to Viewport
```

- 只要所有关卡用同一个 GameMode，每关自动创建
- 跳关时旧 Widget 消失、新的自动建——**看起来像一直显示**
- **适合**：HUD、血条、分数——这些"每关都要有"的 UI

### 方案 3：PlayerController 蓝图（玩家常驻）

```text
PlayerController 蓝图 BeginPlay → Create Widget → Add to Viewport
```

- seamless travel（无缝切换）时 PlayerController 保留，UI 不重建
- 普通 OpenLevel 时也会重建
- **适合**：跟玩家绑定的 UI（背包、技能栏）

### 方案 4：GameInstanceSubsystem（真正跨关卡）

```cpp
// 在 GameInstanceSubsystem 里创建 Widget
void UMySubsystem::Initialize(...)
{
    // 拿到当前 PlayerController
    // Create Widget + Add to Viewport
}
```

- GameInstance 整个游戏只建一次，跨关卡不销毁
- 但要注意：Widget 加进视口还是依赖当前世界的 GameViewportSubsystem，跳关后世界变了，Widget 可能失效——需要在世界切换时重新 Add
- **适合**：全局状态 UI、跨关卡的数据面板

### 方案 5：不用 UI，用 HUD / Slate

- `AHUD::DrawHUD()` 直接画（右上角画个文字/图标）
- 每帧绘制，天然跨关卡（只要 HUD 在）
- **适合**：极简的调试信息、准星

## 六、右上角常驻元素的具体做法

### 推荐：GameMode 里创建 + 锚点设右上角

1. 打开你的 GameMode 蓝图（项目默认的是 `BP_ThirdPersonGameMode`）
2. BeginPlay → Create Widget（你的 Widget 蓝图）→ Add to Viewport
3. 设锚点：

```text
Set Anchors In Viewport
  - Minimum: (1, 0)
  - Maximum: (1, 0)
Set Alignment In Viewport: (1, 0)    ← 右对齐
Set Position In Viewport: (-20, 20)  ← 离右上角 20 像素
```

4. 这样只要关卡用这个 GameMode，右上角元素每关自动出现

### 如果想真正"一次创建永不重建"

用 GameInstanceSubsystem，但要处理世界切换：监听关卡切换事件，在新世界创建后重新 Add Widget 到新视口。这个复杂些，一般项目用方案 2（GameMode）就够了。

## 七、锚点速查

```text
(0,0) 左上角     (0.5,0) 顶部居中     (1,0) 右上角
(0,0.5) 左中     (0.5,0.5) 正中        (1,0.5) 右中
(0,1) 左下角     (0.5,1) 底部居中     (1,1) 右下角
```

- Anchor 是"点"，Minimum = Maximum 表示固定在一个点
- Minimum ≠ Maximum 表示拉伸（比如 (0,0)~(1,0) 是顶部横条）
- `Set Alignment` 控制 Widget 的哪个角对准锚点（右上角用 (1,0)）

## 八、ZOrder：谁盖住谁

`Add to Viewport` 有个 `ZOrder` 参数（默认 0）：

- 数字越大越靠上（盖住小的）
- 比如血条 ZOrder=0，弹窗 ZOrder=10，弹窗盖住血条

## 九、怎么选（决策表）

| 你的需求 | 用哪个方案 |
| --- | --- |
| 只在某个关卡显示 | 关卡蓝图 |
| 每关都要有（HUD、右上角状态） | **GameMode** |
| 跟玩家绑定（背包、技能栏） | PlayerController |
| 全局状态、数据面板 | GameInstanceSubsystem |
| 极简调试信息 | HUD::DrawHUD |

## 十、一句话总结

- Widget 加进视口后归属当前世界，跳关卡 = 换世界 = Widget 消失
- 想每关都显示：用 GameMode 创建（每关自动重建，看起来常驻）
- 想真正跨关卡：用 GameInstance / PlayerController（但视口依赖世界，要注意重新 Add）
- 右上角 = Anchor (1,0) + Alignment (1,0)
- 一般"常驻 HUD"用 GameMode 就够了

---

*本文件记录的是 2026-12-22 的概念说明，基于 UE 5.6 引擎源码。*
