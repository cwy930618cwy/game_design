# GE 的 `Duration Policy`：就三个选项，一次讲清楚

> 这是打开 GE 蓝图后，Details 面板 `Duration` 分类下的**第一个属性**，也是**最重要**的一个。
> 它只问一件事：**"这个 GE 施加到角色身上之后，待多久？"**
> 就三个答案：`Instant` / `Infinite` / `HasDuration`。选哪个，后面所有配置都不一样。

---

## 先记住一句话

> `Duration Policy` = **GE 的"寿命"**。
> 打一下就走（Instant）？永远挂着（Infinite）？还是挂一段时间自己消失（HasDuration）？三选一。

---

## 选项 1：`Instant`（立即）

### 白话解释

**打一下，立刻生效，马上消失，不留痕迹。**

就像你打人一拳——拳头打出去、造成伤害、收回来。拳头不会留在对方身上。

### 发生了什么

```
施加 GE → 立刻算数值 → 改属性 → 结束（GE 不留在角色身上）
```

### 什么时候用

**一次性的影响**：扣血、加血、扣蓝、重置属性。

### Lyra 里的例子

`GE_Damage_Basic_SetByCaller`（伤害 GE）就是 `Instant`——打一下扣血，扣完 GE 就没了，不会留在角色身上。

### 关键特征

- 角色身上**找不到**这个 GE（因为执行完就走了）
- 不需要填时间
- 常配合 `Modifiers`（改属性）或 `Executions`（算伤害）

---

## 选项 2：`Infinite`（永久）

### 白话解释

**挂上去就一直待着，除非有人手动把它移除。**

就像给角色戴了个永久戒指——戴上就一直在，除非你亲手摘掉。

### 发生了什么

```
施加 GE → 加入角色的"活跃 GE 列表" → 一直生效 → 直到代码/别的 GE 手动移除
```

### 什么时候用

**常驻状态**：永久 buff、一直生效的状态标记。比如"这个角色是 VIP""这个角色永久免疫某伤害"。

### 关键特征

- 角色身上**一直有**这个 GE
- 不需要填时间
- 想去掉必须手动调 `RemoveActiveGameplayEffect`
- 常配合 `Granted Tags`（GE 挂着期间给角色打标签）

---

## 选项 3：`HasDuration`（有期限）

### 白话解释

**挂上去，待一段时间，时间到了自动消失。**

就像贴了个创可贴——贴上、过几小时自己脱落，不用手动撕。

### 发生了什么

```
施加 GE → 加入角色的"活跃 GE 列表" → 倒计时 → 时间到 → 自动移除
```

### 什么时候用

**临时效果**：冷却、临时 buff、持续几秒的状态。

### ⚠️ 这个选项要多填一个东西

选了 `HasDuration` 后，下面会**多显示一个栏位** `Duration Magnitude`（持续时间数值）——因为你要告诉它"到底待多久"。

填法：

```
Duration Policy  = HasDuration
Duration Magnitude = 5    ← 待 5 秒
```

### Lyra 里的例子

- **冷却 GE**：挂 5 秒，期间用 `Granted Tags` 给角色打"我在冷却"标签，5 秒后自动消失、标签跟着消失
- **动态标签 GE**：挂一段时间，期间给角色打某个标签

### 关键特征

- 角色身上**暂时有**，到点自动没
- **必须填时间**（`Duration Magnitude`）
- 这是唯一需要填时间的选项

---

## 三个选项对比表

| | `Instant` | `Infinite` | `HasDuration` |
|---|---|---|---|
| 白话 | 打一下就走 | 永远挂着 | 挂一阵子自动消失 |
| 留在角色身上？ | ❌ 不留 | ✅ 一直留 | ✅ 暂时留，到点走 |
| 要填时间吗？ | 不用 | 不用 | **要填** |
| 典型用途 | 伤害、治疗 | 常驻 buff、永久状态 | 冷却、临时 buff |
| Lyra 例子 | 伤害 GE | 常驻状态 GE | 冷却 GE |
| 生活类比 | 打一拳 | 戴戒指 | 贴创可贴 |

---

## 怎么选：三个问题

按顺序问自己：

```
问题 1：这个效果是一次性的吗？（扣血、加血、扣蓝）
  → 是 → 选 Instant
  → 不是 → 问题 2

问题 2：这个效果要永远生效吗？
  → 是 → 选 Infinite
  → 不是 → 问题 3

问题 3：这个效果要持续一段时间？
  → 是 → 选 HasDuration（记得填时间）
```

---

## 为什么这个属性最重要

因为它决定了**后面哪些栏位有意义**：

| 选了 | 后面的影响 |
|---|---|
| `Instant` | `Period`（周期）、`Stacking`（堆叠）大多没意义，直接灰掉 |
| `Infinite` / `HasDuration` | 才能用 `Granted Tags`（打标记）、`Period`（周期触发） |

引擎源码也体现了这点——`Period` 字段有个条件（`GameplayEffect.h:2234`）：

```cpp
meta=(EditCondition="DurationPolicy != EGameplayEffectDurationType::Instant", EditConditionHides)
```

意思是：**选了 Instant，`Period` 直接隐藏不让你填**。所以 Duration Policy 是第一个要定的，它决定了你能填什么。

---

## 一句话记住

> `Duration Policy` 三选一：
> **Instant** = 打一下就走（伤害/治疗）
> **Infinite** = 永远挂着（常驻 buff）
> **HasDuration** = 挂一阵子自动消失（冷却/临时 buff，要填时间）
> 第一个就要定，因为它决定后面哪些栏位能用。

---

## 依据清单

- 引擎 5.6 `GameplayEffect.h:2225-2227` —— `DurationPolicy` 字段
- 引擎 5.6 `GameplayEffect.h:661-671` —— `EGameplayEffectDurationType` 三个枚举值
- 引擎 5.6 `GameplayEffect.h:2229-2231` —— `DurationMagnitude`（HasDuration 时才显示）
- 引擎 5.6 `GameplayEffect.h:2233-2235` —— `Period` 的 `EditCondition`（Instant 时隐藏）
- 引擎 5.6 `GameplayEffect.h:33-38` —— Instant/持续两种生效方式的注释
- 资产 `GE_Damage_Basic_SetByCaller.uasset` —— Instant 例子
- 权威源 5.6 冷却 GE —— HasDuration 例子

**相关**：`GE怎么配每个属性干嘛哪些有用.md`（全部栏位总览）、`GE_Damage_Basic_SetByCaller是干嘛的.md`（Instant 实战）、`技能凭什么进入冷却_冷却GE详解.md`（HasDuration 实战）
