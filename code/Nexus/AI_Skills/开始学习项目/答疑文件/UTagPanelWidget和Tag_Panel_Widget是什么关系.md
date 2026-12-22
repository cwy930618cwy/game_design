# UTagPanelWidget 和 Tag_Panel_Widget 是什么关系

> 记录时间：2026-12-22
> 你的情况：看到两个名字 `Tag_Panel_Widget` 和 `UTagPanelWidget`，且新建的控件蓝图是 `Content/self/UTagPanelWidget.uasset`。

## 一、先讲 `U` 前缀是什么

UE 有一套命名规范，**`U` 前缀表示"继承自 UObject 的类"**：

```cpp
class UTagPanelWidget : public UUserWidget
//    ↑
//    U 前缀 = 这是 UObject 家族的类
```

- `UTagPanelWidget` 是**完整的 C++ 类名**
- `TagPanelWidget` 是**去掉 U 前缀后的类本名**
- 编辑器里显示 C++ 类时，通常会**自动去掉 U 前缀**，所以你看到的是 `TagPanelWidget`（某些界面/文件名里会写成 `Tag_Panel_Widget`）

**`U` 不是名字的一部分，是个"类型标记"。** 就像 `A` 前缀表示 Actor（`ANexusCharacterBase`）、`F` 前缀表示结构体（`FGameplayTag`）。

## 二、你现在其实有三个东西（容易混）

| 东西 | 名字 | 在哪 |
| --- | --- | --- |
| ① C++ 类 | `UTagPanelWidget`（显示成 `TagPanelWidget`） | `Source/.../TagPanelWidget.h` |
| ② 你的蓝图资产 | `WBP_TagPanel.uasset`（已改名，原 `UTagPanelWidget.uasset`） | `Content/self/` |
| ③ 蓝图运行时生成的类 | `WBP_TagPanel_C`（资产名 + `_C`） | 内存里，选 Class 时用 |

**曾经的问题**：蓝图最初命名为 `UTagPanelWidget`，跟 C++ 类撞名了，还带了 `U` 前缀。**现已改名为 `WBP_TagPanel`**，三者不再混淆。

## 三、为什么"有两个"

你看到的 `Tag_Panel_Widget` 和 `UTagPanelWidget`，本质是：

- **`UTagPanelWidget`**：C++ 类名（也是你蓝图资产的名字，撞名了）
- **`Tag_Panel_Widget` / `TagPanelWidget`**：同一个 C++ 类去掉 `U` 前缀的显示形式

它们**指向的是同一个 C++ 类**，不是两个不同的类。只是"带 U 前缀"和"不带 U 前缀"两种写法。

而你在下拉里可能还会看到带 `_C` 的 `UTagPanelWidget_C`——那是**蓝图资产生成的类**，跟 C++ 类不是一回事。

## 四、撞名会有什么麻烦

把蓝图命名成和 C++ 类一样（`UTagPanelWidget`），会导致：

1. 选父类 / 选 Class 时，分不清哪个是 C++ 类、哪个是蓝图
2. 代码里写 `UTagPanelWidget` 时，不知道指的是哪个
3. 报错信息里名字一样，难排查

**建议给蓝图换个名字**，用 UE 通用约定 `WBP_` 前缀（Widget Blueprint）：

```text
WBP_TagPanel
```

这样一眼分清：

| 东西 | 名字 |
| --- | --- |
| C++ 类 | `UTagPanelWidget` |
| 蓝图资产 | `WBP_TagPanel` |
| 蓝图生成类 | `WBP_TagPanel_C` |

## 五、改名已完成

蓝图已从 `UTagPanelWidget` 改名为 `WBP_TagPanel`（`Content/self/WBP_TagPanel.uasset`）。C++ 文件里的 `UTagPanelWidget` 类名保持不变。

## 六、Create Widget 的 Class 该选哪个

关卡蓝图 `Create Widget` 节点的 **Class** 下拉里：

- 选 **`WBP_TagPanel`**（你的蓝图）—— ✅ 这个才带按钮和连线
- 不要选 `TagPanelWidget`（纯 C++ 类，没按钮） —— ❌
- 下拉里名字可能显示成 `WBP Tag Panel`（下划线变空格），认准 `WBP_TagPanel` 即可

**记住**：你要显示的是**蓝图**（带界面和按钮），不是 C++ 基类。C++ 类只是提供三个方法给蓝图调用。

## 七、三者关系图

```text
C++ 类 UTagPanelWidget（提供三个 BlueprintCallable 方法）
        ↑ 继承
蓝图资产 WBP_TagPanel（放三个按钮 + 在蓝图里连 OnClicked）
        ↓ 编译生成
运行时类 WBP_TagPanel_C（Create Widget 时实际创建的就是它）
```

- C++ 类 = 基类，写逻辑
- 蓝图 = 子类，做界面 + 连线
- `_C` = 蓝图编译后的类，运行时用

## 八、一句话总结

- `U` 前缀是 UE 的命名规范，表示 UObject 类，不是名字本身
- `UTagPanelWidget` 和 `Tag_Panel_Widget` / `TagPanelWidget` 是**同一个 C++ 类**（带 U / 不带 U 两种写法）
- 你把蓝图也命名成 `UTagPanelWidget`，**和 C++ 类撞名了**，建议改成 `WBP_TagPanel`
- `Create Widget` 的 Class 选**蓝图**（`WBP_TagPanel`），不是 C++ 基类
- 蓝图编译后生成 `WBP_TagPanel_C`，运行时创建的就是它

---

*本文件记录的是 2026-12-22 的概念答疑。*
