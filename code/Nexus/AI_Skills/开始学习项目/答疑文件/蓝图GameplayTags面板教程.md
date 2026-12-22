# 蓝图教程：永久显示的标签面板（新增 / 删除标签）

> 记录时间：2026-12-22
> 目标：做一个一直显示在屏幕上的 UI 面板，上面两个按钮——「新增标签」和「删除标签」，点一下就往容器里加 / 删一个 GameplayTag，并在面板上实时显示当前标签数量。
> 方式：**纯蓝图**，不写一行 C++，不修改任何现有文件。

## 零、用代码注册标签（只用一个）

在任意 `.cpp` 顶部写一行：

```cpp
#include "NativeGameplayTags.h"

UE_DEFINE_GAMEPLAY_TAG_STATIC(TAG_State_Alive, "State.Alive");
```

不用放进任何函数，编译后自动生效。重开编辑器，蓝图下拉框里就能选到 `State.Alive`。

## 一、新建 Widget Blueprint

1. 内容浏览器（Content Browser）里，进到 `Content/ThirdPerson/` 目录（或任意目录）
2. 右键 → **用户界面（User Interface）→ Widget Blueprint**
3. 父类选 **User Widget**
4. 命名：`WBP_TagPanel`，双击打开

## 二、设计界面

在 Designer（设计器）视图里：

1. 从左侧 Palette 拖一个 **Canvas Panel** 到视图里作为根容器
2. 再拖两个 **Button** 到 Canvas 上：
   - 第一个选中后，右上角 Details 面板把名字改成 `Btn_AddTag`，里面的 Text 改成「新增标签」
   - 第二个改成 `Btn_RemoveTag`，Text 改成「删除标签」
3. 拖一个 **Text Block** 到 Canvas 上，名字改成 `Txt_Status`，Text 先填「当前标签数：0」
4. 调整三个控件的位置，别叠在一起

摆放示意：

```text
┌─────────────────────────┐
│  当前标签数：0           │  ← Txt_Status
│  [ 新增标签 ] [ 删除标签 ] │  ← Btn_AddTag / Btn_RemoveTag
└─────────────────────────┘
```

## 三、创建标签容器变量

切到 **Graph（图表）** 视图，在左侧 **My Blueprint → Variables** 点 **+**：

- 变量名：`OwnedTags`
- 类型：搜索 `Gameplay Tag Container`，选它
- 勾选 **Instance Editable**（可选，方便调试）

这个变量就是面板的「标签背包」，增删都作用在它上面。

## 四、做一个刷新显示的函数（让两个按钮共用）

为了避免重复连线，先做一个函数负责把标签数量写到 TextBlock：

1. My Blueprint → **Functions** 点 **+**，命名 `RefreshStatus`
2. 在函数图表里连：

```text
GetNumGameplayTagsInContainer (输入 OwnedTags)
        ↓ (Return Value)
Format Text  格式串："当前标签数：{0}"
        ↓
SetText (目标 Txt_Status)
```

节点说明：

| 节点 | 在哪找 | 作用 |
| --- | --- | --- |
| `GetNumGameplayTagsInContainer` | 搜 "GameplayTag"，分类 GameplayTags | 返回容器里标签个数 |
| `Format Text` | 搜 "Format Text" | 拼字符串，`{0}` 会替换成输入的整数 |
| `SetText` | 拖 `Txt_Status` 引用出来搜 "Set Text" | 设置文本显示 |

## 五、新增标签按钮

回到主图表（Event Graph）：

1. 左下角 My Blueprint → Variables 里找到 `Btn_AddTag`，拖到图表里 → 选 **Add OnClicked Event**
2. 连出事件后，接上：

```text
Event OnClicked (Btn_AddTag)
        ↓
AddGameplayTag
  - TagContainer: 连 OwnedTags 变量（拖出来选 Get）
  - Tag: 下拉选 State.Alive
        ↓
RefreshStatus (调用第四节做的函数)
```

`AddGameplayTag` 节点：搜 "AddGameplayTag"，在 GameplayTags 分类下，是蓝图可调用的。

## 六、删除标签按钮

同样地：

1. 把 `Btn_RemoveTag` 拖进图表 → **Add OnClicked Event**
2. 连：

```text
Event OnClicked (Btn_RemoveTag)
        ↓
RemoveGameplayTag
  - TagContainer: OwnedTags
  - Tag: State.Alive
        ↓
RefreshStatus
```

`RemoveGameplayTag` 会返回 bool（删没删掉），先不用管，留空即可。

## 七、让面板永久显示（Add to Viewport）

面板做好了，还得让它一进游戏就显示。用**关卡蓝图**最省事，不动任何现有类：

1. 关卡编辑器里，工具栏 **蓝图（Blueprint）→ Open Level Blueprint**
2. 在图表里右键，搜并添加 **Event BeginPlay**
3. 从 BeginPlay 的白线拖出，连：

```text
Event BeginPlay
        ↓
Create Widget
  - Class: 选 WBP_TagPanel
        ↓ (Return Value)
Add to Viewport
```

4. 点 **编译（Compile）**、**保存（Save）**

这样每次进这个关卡，面板就会自动显示，一直挂在屏幕上。

## 八、运行验证

1. 点 Play 运行游戏
2. 屏幕上应该出现面板，显示「当前标签数：0」
3. 点「新增标签」→ 变成「当前标签数：1」
4. 再点一次 → 还是 1（因为 `AddGameplayTag` 对同一个标签去重，这是正常现象）
5. 点「删除标签」→ 变回 0



## 九、常见问题

| 现象 | 原因 | 解决 |
| --- | --- | --- |
| 蓝图里 Tag 下拉框是空的 / 显示 None | 标签没注册，或没重新编译 | 回第零节加那行宏，编译后重开编辑器 |
| 编译报 `AddGameplayTag 找不到` | 搜错名字 | 搜 "AddGameplayTag"，注意在 GameplayTags 分类 |
| 点按钮数字不变 | 没调 `RefreshStatus`，或 TextBlock 变量名不对 | 检查按钮事件末尾是否调用了刷新函数 |
| 运行时看不到面板 | 关卡蓝图没连 Add to Viewport，或没编译关卡蓝图 | 检查第七节，编译保存后再运行 |
| 想让面板在别的关卡也显示 | 关卡蓝图是每关独立的 | 把那段逻辑挪到 GameMode 或 PlayerController 蓝图里 |

## 十、下一步可以试什么

- 把数字显示改成列出所有标签名：`BreakGameplayTagContainer` 拿到标签数组 → ForEachLoop → `GetTagName` → 拼字符串
- 用 `HasTag` 节点判断某个标签在不在，按钮文字跟着变
- 在 Widget 里加第三、第四个按钮，每次加不同标签
- 把 `OwnedTags` 从 Widget 挪到 PlayerState 上，做成真正的角色状态（结合 GAS）

---

*本文件记录的是 2026-12-22 的纯蓝图教程。*
