# "使用 Curve Table""使用注册表"是什么东西

> 你在 GE 里填数值（Magnitude / Duration）时，展开那个数值会看到几个字段：`Value`、`Curve`、`Registry Type`，还有"用 Curve Table""用 Data Registry"之类的选项。
> 这些都属于一个结构：**`FScalableFloat`（可缩放浮点数）**。
> 一句话：**它是"能按等级变化的数值"——不填曲线就是固定值，填了曲线表就按等级去表里查值。**

---

## 一、先搞懂它要解决什么问题

假设一个数：技能等级 1 时伤害 10，等级 2 时 20，等级 3 时 35……

**不可能每个等级填一个数**，所以 UE 设计了 `FScalableFloat`——它的核心公式（`ScalableFloat.h:12`）：

```
最终值 = Value × Curve[Level]
```

- `Value`：一个基础系数（比如 10）
- `Curve[Level]`：按等级从表里查出的倍率（等级1=1.0，等级2=2.0，等级3=3.5）
- 相乘：10×1=10，10×2=20，10×3.5=35

**这就解决了"数值随等级变化"的问题。** 不填曲线时，`Curve[Level]` 相当于 1，最终值 = `Value` 固定值。

---

## 二、展开后看到的字段，逐个讲

`FScalableFloat` 结构定义在 `ScalableFloat.h:14-52`，展开后你在面板上看到三个字段：

### 1. `Value`（数值）—— 基础值

- **是什么**：一个固定的基础数值
- **不填曲线时**：最终值就是这个数（比如填 100 = 固定 100）
- **填了曲线时**：变成系数，最终值 = `Value × 曲线查到的值`
- **要动吗**：你大部分时候填这里就行

### 2. `Curve`（曲线）—— 按等级变化的曲线

- **是什么**：一个 `FCurveTableRowHandle`，指向"曲线表里的某一行"
- **展开它有两个子字段**：
  - `Curve Table`（曲线表资产）：一张表，里面存了很多条曲线
  - `Row Name`（行名）：告诉它用表里的哪一条曲线
- **不填时**：`Row Name` 是 None，表示"不用曲线"（`ScalableFloat.h:70-73` 的 `IsStatic()` 判断）
- **填了时**：会按等级 `Level` 去曲线里查值，乘到 `Value` 上

### 3. `Registry Type`（注册表类型）—— 曲线表的另一种来源

- **是什么**：`FDataRegistryType`（`ScalableFloat.h:50-52`）
- **干嘛的**：告诉引擎"曲线不在普通 Curve Table 资产里，而是从 **Data Registry（数据注册表）** 这个系统里取"
- **注释原话**："Name of Data Registry containing curve to use. If set the RowName inside Curve is used as the item name"（包含要用的曲线的数据注册表的名字；设置后，Curve 里的 RowName 就当作条目名）
- **要动吗**：**普通情况完全不用动，留空**。这是给大型项目做复杂数据管理用的（比如从服务器下发的数据表里查曲线）

---

## 三、"使用 Curve Table"和"使用注册表"的区别

它俩是**同一件事的两种数据来源**——都是"去一张表里按等级查曲线值"：

| | 用 Curve Table | 用 Data Registry（注册表） |
|---|---|---|
| 数据存在哪 | 一个 `CurveTable` 资产（编辑器里建的表格） | Data Registry 系统（可热更新、可来自外部数据） |
| 怎么指定 | 填 `Curve.CurveTable` + `Curve.RowName` | 填 `RegistryType`，`Curve.RowName` 当条目名 |
| 复杂度 | 简单，直接 | 复杂，要配 Data Registry 系统 |
| 用在哪 | 绝大多数项目 | 大型项目、需要运行时换数据 |
| **你要动吗** | 需要按等级变化时才用 | **不用，留空** |

**简单记**：

- **固定数值** → 只填 `Value`，其它留空
- **数值随等级变** → 填 `Curve`（选曲线表 + 行名）
- **注册表** → 高级功能，新手别碰，留空即可

---

## 四、实际截图对应的面板长啥样

展开一个 Magnitude（比如 Duration 或 Modifier 的 Magnitude），你会看到类似：

```
Magnitude Calculation Type:  [Scalable Float ▼]
  Value:        100
  Curve:
    Curve Table: [None ▼]
    Row Name:    [None ▼]
  Registry Type: [None ▼]      ← 这就是"使用注册表"
```

- 什么都不填 → 固定值 100
- 选了 Curve Table + Row Name → 按等级查曲线 × 100
- 选了 Registry Type → 从 Data Registry 查（高级）

---

## 五、什么时候该用哪个（速查）

| 你的需求 | 填什么 |
|---|---|
| 固定伤害 100 | `Value=100`，其它空 |
| 伤害随等级变（1级10、2级20…） | `Value=10` + `Curve` 选一张按等级递增的曲线 |
| 持续 5 秒 | Duration 的 `Value=5`，其它空 |
| 持续时间随等级变 | Duration 的 `Value` + `Curve` |
| 从外部数据表动态取值 | `RegistryType`（高级，一般不用） |

**Lyra 里**：伤害 GE 用的是 `SetByCaller`（数值运行时传入），不是 Curve Table——所以你在伤害 GE 上看不到这些；但很多按等级缩放的技能数值会用 Curve Table。

---

## 六、一句话记住

> `FScalableFloat` = **"能按等级变化的数值"，公式 `最终值 = Value × Curve[等级]`**。
> 面板上的三个字段：
> - `Value` = 基础值（最常用，固定值就填它）
> - `Curve` = 曲线表 + 行名（要按等级变化才填）
> - `Registry Type` = 从 Data Registry 取曲线（高级，**留空**）
>
> **固定数值只填 Value；要按等级变才用 Curve Table；注册表新手别碰。**

---

## 依据清单

- 引擎 5.6 `ScalableFloat.h:12` —— 核心公式 `Value * Curve[Level]`
- 引擎 5.6 `ScalableFloat.h:14-52` —— `FScalableFloat` 结构：`Value` / `Curve`(`FCurveTableRowHandle`) / `RegistryType`(`FDataRegistryType`)
- 引擎 5.6 `ScalableFloat.h:69-73` —— `IsStatic()`（RowName 为空 = 不用曲线）
- 引擎 5.6 `ScalableFloat.h:54-55` —— `GetValueAtLevel(Level)` 按等级取值
- 引擎 5.6 `AttributeDetails.h:116-143` —— 编辑器面板的 RegistryType / CurveTable / RowName 控件

**相关**：`选Infinite后GE面板属性都是干嘛的.md`（这些字段在哪出现）、`GE怎么配每个属性干嘛哪些有用.md`（Magnitude 四种来源）、`技能凭什么进入冷却_冷却GE详解.md`（Duration Magnitude 的例子）
