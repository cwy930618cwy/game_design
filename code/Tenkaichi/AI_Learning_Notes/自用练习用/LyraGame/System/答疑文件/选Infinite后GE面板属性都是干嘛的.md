# 选了 `Infinite` 后，GE 面板那些属性都是干嘛的

> 先纠正一个错觉：**选 Infinite 后，Duration 分类下的属性其实变少了，不是变多了**——引擎会自动隐藏一堆（`GameplayEffectDetails.cpp:44-60`）。
> 你看到的"好多属性"，多半是**整个 Details 面板的所有分类**（Duration / GameplayEffect / Stacking / GameplayCues / Components）加起来的。
> 这份按面板顺序，一个一个讲清楚：是什么、要不要填、什么时候用。

---

## 先说结论：选 Infinite 到底隐藏了什么

引擎 `GameplayEffectDetails.cpp:48-60` 的逻辑：

| 你选了 | 被隐藏的字段 | 原因 |
|---|---|---|
| 任何非 `HasDuration`（包括 Infinite） | `Duration Magnitude` | 不用填时间，藏起来 |
| `Instant` 或 `Period <= 0` | `Periodic Inhibition Policy`、`Execute Periodic Effect On Application` | 没有周期，藏起来 |

**所以选 Infinite + Period 保持默认 0 时，`Duration` 分类下其实只剩 2 个字段**：

```
Duration
  ├─ Duration Policy = Infinite     ← 你选的
  └─ Period = 0                     ← 默认，不用动
```

就这些。剩下的"好多属性"是别的分类的，往下看。

---

## 分类 1：`Duration`（持续时间）

只有两个：

| 属性 | 你现在的值 | 干嘛的 | 要动吗 |
|---|---|---|---|
| `Duration Policy` | `Infinite` | 决定 GE 活多久（你已选） | 不动 |
| `Period` | `0` | 每隔几秒触发一次；0 = 不周期 | **一般不动** |

**Period 什么时候要动**：只有你想做"每 2 秒掉一次血"这种**周期效果**时才填。普通常驻 buff / 状态标记保持 0。

> ⚠️ 一旦你把 `Period` 填成 > 0，下面会**冒出两个新字段**：`Execute Periodic Effect On Application`（挂上时是否立刻触发一次）和 `Periodic Inhibition Policy`（周期被抑制后怎么恢复）。这就是"好多属性"的一部分来源——**别慌，Period 填 0 它们就不出现**。

---

## 分类 2：`GameplayEffect`（核心效果）

这是 GE 真正干活的地方，两个字段：

### `Modifiers`（属性修改）—— 最常用

改角色的属性。每一项填三样：

| 子字段 | 干嘛的 | 例子 |
|---|---|---|
| `Attribute` | 改哪个属性 | 移速、护甲、攻击力 |
| `Modifier Op` | 怎么改 | `Additive`（加）、`Multiply`（乘）、`Override`（覆盖） |
| `Magnitude` | 改多少 | 固定值 / 属性计算 |

**Infinite 时的典型用法**：常驻 buff——"移动速度 +50%""攻击力 +20"，挂上就一直生效。

### `Executions`（执行计算）—— 复杂计算才用

挂一个 C++ 计算类做复杂公式。**普通 Infinite buff 用不到**，只有像伤害那种多因素计算才挂。

> 简单说：**改个属性用 Modifiers，算复杂公式才用 Executions**。二选一即可。

---

## 分类 3：`Stacking`（堆叠）

常驻 buff 经常要管"能不能叠、叠几层"。字段：

| 属性 | 干嘛的 | 要动吗 |
|---|---|---|
| `Stacking Type` | 堆叠方式：`None`（不叠）/ `ByAggregate`（同 GE 叠）/ `BySource`（按来源分别叠） | 默认 None，要叠才改 |
| `Stack Limit Count` | 最多叠几层 | 选了非 None 才显示 |
| `Stack Duration Refresh Policy` | 再叠一次是否刷新持续时间 | Infinite 用不到（没有时间） |
| `Stack Period Reset Policy` | 再叠一次是否重置周期 | 有 Period 才用 |
| `Stack Expiration Policy` | 一层到期怎么处理 | Infinite 用不到（不会到期） |
| `bClearStackOnOverflow` 等 | 叠满后怎么处理 | 边界情况 |

**Infinite 时你真正可能动的**：只有 `Stacking Type` 和 `Stack Limit Count`（比如"护盾最多叠 5 层"）。其余带"Duration/Expiration"的，Infinite 没有时间概念，**用不到**。

---

## 分类 4：`GameplayCues`（表现）

GE 生效时播的特效/声音：

| 属性 | 干嘛的 | 要动吗 |
|---|---|---|
| `Gameplay Cues` | 要播的 Cue 标签列表 | 要播特效才填 |
| `b Require Modifier Success To Trigger Cues` | 属性修改成功才播 Cue | 默认即可 |
| `b Suppress Stacking Cues` | 堆叠时只播第一个的 Cue | 堆叠时勾 |

**用不到就全空着**——不影响功能。

---

## 分类 5：`Components`（5.3 新方式，重点）

这是 5.3 后新增的面板，点 `+` 加组件。Infinite GE 最常用的几个：

| 组件 | 干嘛的 | 典型用途 |
|---|---|---|
| `Target Tags` | GE 挂着期间**给角色打标签** | 状态标记（如"中毒中""护盾中"） |
| `Asset Tags` | GE **自己**的标签（不给角色） | 给 GE 分类 |
| `Target Tag Requirements` | 设生效条件（角色有/无某标签才生效） | 条件 buff |
| `Abilities` | GE 授予角色技能 | 装备给技能 |
| `Immunity` | 授予免疫（免疫某些标签的 GE） | 无敌状态 |

**Infinite 状态标记 GE 的经典配置**：

```
Duration Policy = Infinite
Components → 加 Target Tags → 填 Status.Poisoned（角色一直带"中毒"标签）
Modifiers → 每秒扣血（或 Period + 周期）
```

---

## 分类 6：`Deprecated`（★ 全跳过）

引擎把 5.3 之前的老字段全塞这里了，标着 `Deprecated`、`BlueprintReadOnly`（灰的不能填）。**新手完全无视**——它们的功能上面 Components 里都有新版。

---

## 按"你要做什么"速查

| 你想做 | 该动哪些 |
|---|---|
| 常驻属性 buff（攻速+50%） | Duration=Infinite + `Modifiers` |
| 常驻状态标记（一直在"中毒"状态） | Duration=Infinite + `Target Tags` 组件 |
| 每 2 秒掉血（DOT） | Duration=Infinite + `Period`=2 + `Modifiers` |
| 可叠 5 层的护盾 | Duration=Infinite + `Modifiers` + `Stacking Type` + `Stack Limit Count`=5 |
| 播个常驻光效 | `Gameplay Cues` |

---

## 一句话记住

> 选 Infinite 后 **Duration 分类其实只剩 `Duration Policy` 和 `Period` 两个**（其余被引擎藏了）。
> 你看到的"好多属性"是别的分类：核心看 `GameplayEffect`（Modifiers 改属性）、`Stacking`（堆叠）、`GameplayCues`（特效）、`Components`（打标签/加条件）。
> **`Deprecated` 全跳过**；`Period` 填 0 就不会冒出周期相关的额外字段。

---

## 依据清单

- 引擎 5.6 `GameplayEffectDetails.cpp:44-60` —— 选 Infinite 时隐藏 `DurationMagnitude`、Period<=0 时隐藏周期字段
- 引擎 5.6 `GameplayEffect.h:2225-2251` —— Duration / Modifiers / Executions 字段
- 引擎 5.6 `GameplayEffect.h:2372-2392` —— Stacking 字段
- 引擎 5.6 `GameplayEffect.h:2297-2299` —— GameplayCues 字段
- 引擎 5.6 `GameplayEffect.h:2310-2366` —— Deprecated 老字段

**相关**：`GE的DurationPolicy三个选项讲清楚.md`（为什么选 Infinite）、`GE怎么配每个属性干嘛哪些有用.md`（全部栏位总览）、`技能凭什么进入冷却_冷却GE详解.md`（用 HasDuration 的对比）
