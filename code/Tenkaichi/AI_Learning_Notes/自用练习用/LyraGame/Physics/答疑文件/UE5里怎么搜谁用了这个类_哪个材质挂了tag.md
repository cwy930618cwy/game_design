# 怎么在 UE5 里自己搜出"谁用了这个类 / 哪个材质挂了 tag"

> 你的三个问题，UE 各有对应工具。先分清楚**"类"和"资产"**，不然搜不对。

---

## 先分清：你在搜的是"类"还是"资产"

| | 你圈的 `PhysicalMaterialWithTags.h` | 内容浏览器里的物理材质 `.uasset` |
|---|---|---|
| 是什么 | **类**（图纸） | **资产**（按图纸造出来的东西） |
| 能挂 tag 吗 | ❌ 不能 | ✅ 能（它的 `Tags` 字段填值） |
| 谁能"用它当基类" | 别的 C++ 类/蓝图 | 不涉及 |

**你要的三个答案对应三种搜法**：

| 你的问题 | 用什么工具 |
|---|---|
| ① 谁用了这个类 / 谁拿它当基类 | **类查看器**（Class Viewer） |
| ② 哪个材质资产是这个类的实例 | **内容浏览器按类筛选** |
| ③ 哪个材质挂了某个 tag | **内容浏览器搜索 / 引用查看器** |

---

## ① 搜"谁拿它当基类"——类查看器（菜单位置修正）

> ⚠️ **上一版写错了**：我写的是"工具→调试→类查看器"，UE5.6 里**没有这个菜单**。查了引擎源码 `ClassViewerModule.cpp:49-53`，它注册在 **Tools 工具分类下的独立标签页**，不在 Debug 子菜单里。

**正确的打开方式（UE5.6）**：

```
主菜单 工具(Tools) → 类查看器(Class Viewer)
```

如果 Tools 菜单里也没有，用最保险的通用方法：

```
菜单 窗口(Window) → 开发者工具(Developer Tools) → 类查看器(Class Viewer)
```

**还找不到就用标签页搜索**（UE5 万能招）：
- 主菜单 **窗口(Window)** → 把鼠标悬停在菜单上，直接**打字** `Class Viewer`——UE5 的菜单支持键盘搜索，会高亮匹配的命令
- 或者按 `Ctrl+` 打开命令面板（部分版本），输入 `Class Viewer`

> 源码证据：`ClassViewerModule.cpp:49-53` 把标签页注册到 `GetToolsCategory()`（Tools 分类），显示名 `Class Viewer`，说明它就在 Tools 菜单下。

操作：
1. 打开类查看器，左侧是类树
2. 搜索框输入 `PhysicalMaterialWithTags`
3. 找到它，**展开前面的箭头** → 显示所有子类（C++ 子类 + 蓝图子类都是）

**看不懂的名词**："子类" = 拿它当父类的类，也就是你说的"使用它作为基类"。

> ⚠️ 蓝图子类在这里也能看到——如果你基于它建了蓝图物理材质，会列在下面。

---

## ② 搜"哪个材质是这个类的实例"——内容浏览器

> ⚠️ UE5.6 的过滤器有两个可能的位置（取决于你是不是新版内容浏览器布局），两个都试。

### 你说的"看到过滤框但没有 Asset Type"——原因找到了

UE5.6 的**新版布局**里，资产类型分类**不在顶层菜单**，而是藏进了子菜单。查引擎源码 `SFilterList.cpp:397-593`（`PopulateAddFilterMenu`）：

- 新版菜单里只有 `Advanced`（高级）、`Manage`、`Filter Display` 几个区（`:416-471`）
- **所有资产类型分类被塞进 `Advanced → All Filters`**（`:565-567` 的 `AllFilters` 子菜单，标题就是 "All Filters"）
- 各分类（Basic、Materials 等）是 `All Filters` 下面的**二级子菜单**（`:573-585`）

### 你说得对：过滤菜单里根本没有 `PhysicalMaterialWithTags`

**我上一版写错了**。过滤菜单（Advanced → All Filters）里只有**引擎内置的大类**（Material、Texture、Physical Material…），**不会有你自己写的 C++ 子类** `PhysicalMaterialWithTags`。

原因：那个菜单是**按资产大类列的**，不会展开到大类下面的每个自定义子类。所以你在里面翻不到 `PhysicalMaterialWithTags` 是正常的。

### 正确做法：用搜索框的 `Class=` 语法（不是过滤器菜单）

引擎源码 `AssetTextFilter.cpp:18,585-598` 明确支持搜索关键字 **`Class`**，按资产的**真实类名**匹配——这才能查到自定义子类。

**一步步操作（这次是真的能用的）**：

```
1. 打开内容浏览器
2. 看窗口顶部的搜索框（放大镜图标那个输入框）
3. 直接输入：
   Class=PhysicalMaterialWithTags
4. 回车 / 等结果
5. 列出的就是所有这个类的材质资产
```

**如果搜出来是空的**，换这几个（从宽到严）：

```
Class=PhysicalMaterial        ← 先确认父类能搜到（验证语法对不对）
PhysicalMaterialWithTags      ← 直接搜名字（搜索框默认包含类名）
Class=/Script/LyraGame.PhysicalMaterialWithTags   ← 完整类路径
```

**为什么 `Class=` 比过滤器强**：过滤器只能选大类；`Class=` 直接比类名（`AssetTextFilter.cpp:594-597` 取 `NAME_Class` 属性比对），你的自定义类照样能筛出来。

### 找到材质之后，看它挂了什么 tag

```
双击打开那个材质资产 → 细节面板（Details）
→ 找到 Tags 字段（继承自 UPhysicalMaterialWithTags）
→ 里面列的就是这个材质挂的标签
```

**这就是你问的"哪个材质挂了这个 tag"的答案来源**——先 `Class=` 筛出材质，再逐个看 `Tags` 字段。

---

## ③ 搜"谁引用了这个资产"——引用查看器

前提：你得先有**一个具体的材质资产**（`.uasset`），不是 `.h`。

```
内容浏览器 → 右键某个资产 → Reference Viewer（引用查看器）
```

操作：
1. 右键那个材质资产 → **Reference Viewer**
2. 图中间是它，**左边的箭头**指向"谁引用了它"（哪些东西用了它）
3. 可以展开层级，一路看引用链

**另一个更快的**：右键资产 → **Find References（查找引用）** → 列出直接引用它的所有资产。

引擎源码里这两个功能：
- `ShowReferenceGraph`（`ObjectTools.cpp:2114`）→ 打开引用查看器
- `ShowReferencedObjs`（`:2124`）→ 列出引用它的对象

---

## ④ 搜"哪个材质挂了某个具体 tag"

内容浏览器搜索框支持按属性搜：

```
内容浏览器搜索框输入：
Tags=Gameplay.Damage.SelfDestruct
```

或者更直接：用 **Asset Registry 的按标签搜索**（项目设置里配了 AssetManager 扫描标签的话）。

**最朴素办法**：按②筛出所有 `PhysicalMaterialWithTags` 资产 → 逐个点开看 `Tags` 字段。资产少时够用。

---

## 你的三个问题一次性回答

| 问题 | 工具 | 一句话操作 |
|---|---|---|
| 谁拿它当基类 | 类查看器 | 工具(Tools)→类查看器→搜类名→展开子类 |
| 哪个材质是这个类的 | 内容浏览器 | 搜索框 `Class=PhysicalMaterialWithTags`（不是过滤器菜单） |
| 哪个材质挂了 tag | 内容浏览器/引用查看器 | 先筛出材质资产，看 Tags 字段；或用 Reference Viewer 看引用 |

---

## 一句话记住

> **搜"类"用类查看器，搜"资产"用内容浏览器，搜"谁引用"用引用查看器。** 你之前右键 `.h` 查不到，是因为 `.h` 是类不是资产——类要去类查看器看，资产才在内容浏览器。

---

## 依据清单

- `D:\ue5\Epic Games\UE_5.6\Engine\Source\Editor\UnrealEd\Private\ObjectTools.cpp:2114,2124` —— 引用查看器 / 查找引用的实现
- `D:\ue5\Epic Games\UE_5.6\Engine\Source\Editor\ClassViewer\Public\ClassViewerModule.h` —— 类查看器模块
- 你圈的文件 `Source\LyraGame\Physics\PhysicalMaterialWithTags.h:29` —— 类定义（图纸）
- 该文件 `:41` —— `Tags` 字段（挂在**资产实例**上，不是类上）
