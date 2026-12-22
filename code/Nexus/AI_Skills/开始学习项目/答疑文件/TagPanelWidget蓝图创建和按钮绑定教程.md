# TagPanelWidget：怎么建蓝图、怎么绑定按钮

> 记录时间：2026-12-22（已更新为"蓝图连线"方案）
> 对应代码：`TagPanelWidget.h/.cpp`（C++ 类含三个 BlueprintCallable 方法）
> 目标：建一个 Widget 蓝图，放三个按钮，在蓝图里连 OnClicked 调用 C++ 方法。

## 一、前提（已就绪）

C++ 类 `UTagPanelWidget` 已经写好，里面有**三个暴露给蓝图的方法**（`BlueprintCallable`）：

```cpp
UFUNCTION(BlueprintCallable, Category="Tags")
void OnPrintAllClicked();   // 打印所有标签

UFUNCTION(BlueprintCallable, Category="Tags")
void OnAddTagClicked();     // 加标签

UFUNCTION(BlueprintCallable, Category="Tags")
void OnRemoveTagClicked();  // 减标签
```

**已经没有 BindWidget 按钮变量，也没有 NativeConstruct 绑定代码。**

**你要做的**：建一个蓝图继承它，放三个按钮，在蓝图里把每个按钮的 OnClicked 连到对应方法。按钮名字随便起。

## 二、第一步：编译项目

先编译，让编辑器认识 `TagPanelWidget` 这个类：

- VS 里 Build，或编辑器里 Live Coding（Ctrl+Alt+F11）
- 编译成功后，编辑器才找得到这个类

## 三、第二步：建 Widget 蓝图

1. 内容浏览器（Content Browser）→ 进到 `Content/ThirdPerson/`（或任意目录）
2. 右键 → **用户界面（User Interface）→ Widget Blueprint**
3. 弹出的窗口里，**别选 User Widget**，而是搜索并选择 **`TagPanelWidget`**（你写的 C++ 类）

   > 如果搜不到：说明没编译成功，或类名记错。回到第一步。

4. 命名：`WBP_TagPanel`，双击打开

这样蓝图就继承了你的 C++ 类，自动拥有那三个可调用方法。

## 四、第三步：放三个按钮（名字随便起）

在 Designer（设计器）视图：

1. 从左侧 Palette 拖一个 **Canvas Panel** 作为根（如果默认有就直接用）
2. 拖三个 **Button** 到 Canvas 上
3. **按钮名字随便起**——比如 `Button1`、`Button2`、`Button3`，不用和 C++ 一致
   
   > 这是和旧版（BindWidget）最大的区别：不再要求名字匹配。

4. 给按钮改文字（可选）：写成「打印所有标签」「加标签」「减标签」
5. 摆好位置，别叠在一起

## 五、第四步：在蓝图里连 OnClicked（关键）

切到 **Graph（图表）** 视图：

1. 在左侧 **My Blueprint → Variables** 里找到第一个按钮（比如 `Button1`），拖到图表里
2. 从按钮引脚拖出，搜 **OnClicked**，选 **Add OnClicked Event**
3. 从出现的红色 `OnClicked` 事件引脚拖出，搜 `On Print All Clicked`，选中——这就是 C++ 的 `OnPrintAllClicked()`

连出来的效果：

```text
Button1.OnClicked
   ↓
On Print All Clicked    ← C++ 方法
```

4. 同样地，给另外两个按钮连：

```text
Button2.OnClicked → On Add Tag Clicked
Button3.OnClicked → On Remove Tag Clicked
```

**说明**：C++ 方法在蓝图里显示成 `On Print All Clicked`（驼峰转空格），搜关键字 `Print` / `Add Tag` / `Remove Tag` 就能找到。

## 六、第五步：让面板显示出来

用关卡蓝图（最简单）：

1. 打开 `Lvl_ThirdPerson` 关卡 → 工具栏 **蓝图 → Open Level Blueprint**
2. 加 `Event BeginPlay` → 连 `Create Widget` → `Add to Viewport`

### 关键：Create Widget 的 Class 下拉选哪个

点 `Create Widget` 节点的 **Class** 下拉框，会列出好几个名字相似的选项：

| 下拉里看到的 | 选不选 | 是什么 |
| --- | --- | --- |
| **`WBP_TagPanel`** | ✅ **选这个** | 你的蓝图（`Content/self/WBP_TagPanel.uasset`），带按钮和连线 |
| `TagPanelWidget` | ❌ | 纯 C++ 基类，没有按钮、没有连线 |
| `WBP_TagPanel_C` | 一般不用手选 | 蓝图编译后的运行时类，选 `WBP_TagPanel` 即可 |

**一句话：选带 `WBP_` 前缀的那个 `WBP_TagPanel`。**

> 下拉里可能显示成 `WBP_TagPanel` 或 `WBP Tag Panel`（下划线变空格），认准 `WBP_TagPanel` 就对了。如果列表里没有，用下拉框顶部的搜索框输入 `WBP_TagPanel` 过滤。

连出来的效果：

```text
Event BeginPlay
   ↓
Create Widget
  - Class: WBP_TagPanel        ← 选蓝图，不是 C++ 类
   ↓ (Return Value)
Add to Viewport
```

3. 编译、保存

想放右上角，再加：

```text
Add to Viewport
   ↓
Set Anchors In Viewport  → (1,0)/(1,0)
Set Alignment In Viewport → (1,0)
Set Position In Viewport → (-20, 20)
```

## 七、第六步：测试

1. Play 运行
2. 屏幕上出现面板，三个按钮
3. 点「打印所有标签」→ Output Log 过滤 `LogTemp`，看到所有标签列表
4. 点「加标签」→ 看到 `【加标签】当前背包数量：1`
5. 点「减标签」→ 看到 `【减标签】当前背包数量：0`

**如果按钮点不到**：PlayerController 里要开鼠标——

```text
PlayerController 蓝图 BeginPlay:
  - Show Mouse Cursor = true
  - Set Input Mode (Game and UI)
```

## 八、常见问题

| 现象 | 原因 | 解决 |
| --- | --- | --- |
| 建蓝图时搜不到 TagPanelWidget | 没编译 | 先编译项目 |
| 蓝图里搜不到 `On Print All Clicked` | C++ 方法没加 `BlueprintCallable` | 检查 .h 里的 UFUNCTION 标记 |
| 按钮点了没反应 | 没连 OnClicked，或 Widget 没显示 | 检查第五步连线；确认 Add to Viewport |
| 看不到面板 | 关卡蓝图没连 Add to Viewport | 检查第六步 |
| 按钮点不到（鼠标没反应） | 没开鼠标光标和 UI 输入模式 | 按第七步设置 PlayerController |
| 编译报 `Widget xxx not found` | 旧版残留的 BindWidget 变量没删干净 | 检查 C++ .h 里没有 `meta=(BindWidget)` |

## 九、一句话总结

1. 编译项目（让编辑器认识 C++ 类）
2. 建 Widget 蓝图，**父类选 `TagPanelWidget`**
3. 放三个按钮，**名字随便起**
4. 在蓝图图表里，把每个按钮的 **OnClicked 连到对应 C++ 方法**（搜 `Print` / `Add Tag` / `Remove Tag`）
5. 关卡蓝图 `Create Widget` + `Add to Viewport` 显示
6. Play 测试

**和旧版（BindWidget）的区别**：旧版靠按钮名字匹配自动绑定；新版在蓝图里手动连线，名字随便起。

---

*本文件记录的是 2026-12-22 的操作教程（已更新为蓝图连线方案）。*
