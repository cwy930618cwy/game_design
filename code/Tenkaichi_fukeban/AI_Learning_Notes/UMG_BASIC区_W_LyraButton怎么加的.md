# UMG 设计器 BASIC 区：W_LyraButton / W_LyraMenuButton 怎么加上去的

## 一句话结论

那两个控件是**蓝图 Widget**，在它们的 Class Settings 里把 **Palette Category** 从默认的 `User Created` 改成了 `Basic`，所以它们出现在 UMG 设计器左侧控件面板的 **Basic** 分类下，能像原生 Button 一样直接拖进画布。

---

## BASIC 区是什么

打开任意 Widget Blueprint → Designer 模式，左侧有个 **Palette（控件面板）**，按分类折叠：

- Common
- **Basic** ← 原生按钮、文本、图片，以及被归到 Basic 的自定义控件
- Containers
- User Created ← 没改 Palette Category 的自定义控件默认在这里

Lyra 把常用的自定义控件放进 Basic，是为了做界面时随手就能拖，不用每次去 User Created 里翻。

---

## 怎么加进去（3 步）

1. 内容浏览器双击打开 `W_LyraButton`（或 `W_LyraMenuButton`）。
2. 工具栏点 **Class Settings**，在 Details 面板找到 **Palette Category**。
3. 把值从 `User Created` 改成 `Basic` → 编译 → 保存。

之后再打开任何 Widget 的 Designer，左侧 **Basic** 分类下就有它了，直接拖进画布用。

> 想让它出现在别的分类（比如 `Common` 或自己起的名字）也是改这一个字段，填什么名字就新建什么分类。

---

## 证据（查了 uasset）

```
Content/UI/Foundation/Buttons/W_LyraButton.uasset
    FOUND PaletteCategory
    FOUND Basic
    NO     User Created

Content/UI/Menu/W_LyraMenuButton.uasset
    FOUND PaletteCategory
    FOUND Basic
    NO     User Created
```

两个文件里都是 `PaletteCategory = Basic`，没有 `User Created` —— 说明是**主动改过**的，不是引擎默认行为。

---

## 常见疑问

**Q：拖进画布时，它会被当成原生 Button 吗？**
不会，本质还是 User Widget 引用，只是出现在 Basic 分类里方便你找到。

**Q：改了 Palette Category 要重新编译整个项目吗？**
不用，Widget Blueprint 改完点 Compile + Save 就行，不动 C++。

**Q：我自己的控件怎么才能出现在 Basic？**
一样的操作：打开自己的 Widget BP → Class Settings → Palette Category 填 `Basic`。

**Q：为什么我打开蓝图看不到 Class Settings？**
在 Widget Blueprint 编辑器的工具栏上；确认你打开的是 Widget Blueprint（不是 Data Asset 或普通 Blueprint）。

---

## 一句话总结

**BASIC 区就是 UMG 控件面板的分类；`W_LyraButton`、`W_LyraMenuButton` 是通过 Widget Blueprint → Class Settings → Palette Category 设成 `Basic` 放进去的，目的是做界面时能像原生控件一样直接拖。**
