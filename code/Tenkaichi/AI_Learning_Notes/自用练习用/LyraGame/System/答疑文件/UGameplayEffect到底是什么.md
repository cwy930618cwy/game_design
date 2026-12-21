# `UGameplayEffect` 到底是什么（概念澄清）

> 用户的问题：**"UGameplayEffect 是不是一个存着标签 + 调用方法的表单？"**
> 答：**方向对了一半，但要修正两个词**——它不是"方法"，是"**规则/配方**"；不只是"标签"，核心是"**对属性做什么修改**"。
> 最贴切的类比：**GE 是一张"效果配方单"**——写着"对谁、改什么属性、改多少、持续多久、顺带打什么标签"，交给 ASC 去执行。

---

## 一、先纠正用户的说法

| 用户的说法 | 准确说法 | 为什么 |
|---|---|---|
| "存着标签" | 存着"标签 + 属性修改 + 持续时间 + 触发条件"等一堆规则 | 标签只是其中一部分，不是全部 |
| "调用方法" | 存着"**配方**"（数据），不是方法本身 | GE 是**资产（uasset）**，运行时不可改；执行逻辑（Execution）是可选的另一类东西 |
| "表单" | ✅ 这个比喻很准——它就是一张配置表单/配方单 | 你在编辑器里填字段，运行时 GAS 照着执行 |

引擎源码注释（`GameplayEffect.h:31`）：

> "Gameplay Effects are assets, and thus immutable at runtime."
> （GE 是资产，运行时不可变。）

**所以 GE 的本质 = 一份配置好的、运行时只读的"效果规则数据"。** 它不是活的代码对象，是一张被 GAS 读取执行的单子。

---

## 二、一张 GE 表单里到底有哪些"栏位"

把 GE 想成一张表，你能填这些栏（引擎 `GameplayEffect.h` 的核心字段）：

| 栏位 | 填什么 | 例子（伤害 GE） |
|---|---|---|
| **Duration Policy**（持续时间策略） | Instant / Infinite / HasDuration | 伤害 GE 是 `Instant`（瞬间生效） |
| **Modifiers**（属性修改） | 改哪个属性 + 加法/乘法 + 数值从哪来 | 给 `Damage` 属性加值 |
| **Executions**（执行计算） | 复杂的自定义计算（C++ 类） | `LyraDamageExecution`（算弱点/距离衰减） |
| **Granted Tags**（授予标签） | GE 生效期间给目标打的标签 | 动态标签 GE 用这个 |
| **Require/Ignore Tags**（标签条件） | 什么标签下才生效、什么标签下忽略 | 伤害 GE 的 `DamageType.Basic` |
| **SetByCaller 数值** | 数值不写死，运行时由调用方传 | `SetByCaller.Damage` |
| **Stacking**（堆叠） | 同类型 GE 能不能叠加、叠几层 | 增益 GE 常用 |
| **Period**（周期） | 每隔多久触发一次 | 持续掉血 DOT 用 |
| **GameplayCue** | 播放特效/声音的标签 | 受击特效 |

引擎 5.3 之后（`GameplayEffect.h:40-42`），这些栏位被拆成了一个个 **GameplayEffectComponent**——说白了就是把"大表单"拆成"可插拔的小卡片"，想要哪些功能就挂哪些组件。但概念不变：**GE 是一张配置单**。

---

## 三、GE 和 GA 的分工（最容易混的地方）

这是理解 GE 的关键——它和 GameplayAbility（技能）不一样：

| | `UGameplayAbility`（技能） | `UGameplayEffect`（效果） |
|---|---|---|
| 是什么 | **动作**："我要做什么"（跳跃、开火、施法） | **效果**："造成了什么改变"（扣血、加 buff、授予标签） |
| 有没有逻辑 | 有 C++/蓝图逻辑（ActivateAbility 等） | 基本是数据；复杂计算才挂 Execution |
| 生命周期 | 激活 → 运行 → 结束 | Instant 立即消失 / Duration 挂一段时间 |
| 类比 | **"按下扳机"这个动作** | **"子弹造成的伤害"这个结果** |
| 谁施加谁 | GA 施加 GE | GE 被 GA 施加 |

**一句话**：**GA 是"行为"，GE 是"行为产生的结果"**。开火（GA）→ 造成伤害（GE）。

---

## 四、用你刚看的伤害 GE 对号入座

`GE_Damage_Basic_SetByCaller` 这张表单填的是：

| 栏位 | 这张单子填的值 |
|---|---|
| Duration Policy | `Instant`（瞬间扣血，不留在身上） |
| SetByCaller | `SetByCaller.Damage`（数值由调用方填） |
| Execution | `LyraDamageExecution`（算弱点/距离/队伍） |
| Require Tags | `GameplayEffect.DamageType.Basic` 等 |
| 属性修改 | 输出 `Damage` 属性（加法） |

**它不含的部分**：没有 Granted Tags（不授予标签）、没有 Period（不是持续伤害）、没有 GameplayCue 在这里（特效走别的地方）。

所以它的角色很单纯：**"一张伤害计算 + 扣血的单子"**。调用方（自爆/作弊/武器）把数值填进 SetByCaller，执行时 LyraDamageExecution 算出最终伤害，输出成 Damage 属性，HealthSet 转成扣血。

---

## 五、GE 的两种"生效方式"（理解 Duration 很关键）

引擎注释（`GameplayEffect.h:33-38`）说得很清楚：

### 方式 1：Instant（立即执行）

```
施加 → 立刻算 → 改属性 → 结束，不留在身上
```

伤害 GE 就是这种——打一下扣血，GE 本身不留在角色身上。

### 方式 2：Infinite / HasDuration（持续挂在身上）

```
施加 → 加入"活跃 GE 容器"（ActiveGameplayEffectsContainer）→ 持续生效 → 到期/移除
```

冷却 GE、动态标签 GE 就是这种——挂一段时间，期间授予标签（`Granted Tags`），到期移除。

**这解释了之前冷却那几份文档**：冷却 GE 靠 `HasDuration` 挂在身上、用 `Granted Tags` 当"我在冷却"的标记；伤害 GE 靠 `Instant` 打完就走。**同一个 GE 类，Duration Policy 不同，行为完全不同**。

---

## 六、GE 和"标签"的关系（回到你的问题）

你说"存着标签"——准确说是 GE 和标签有三种关系：

| 关系 | 栏位 | 作用 |
|---|---|---|
| **授予**标签 | Granted Tags | GE 挂着期间给目标打标签（冷却 GE、动态标签 GE） |
| **要求**标签 | Require Tags | 目标/来源有这些标签才生效 |
| **忽略**标签 | Ignore Tags | 有这些标签就不生效 |

伤害 GE 主要用第三种（DamageType 标签做条件），冷却/动态标签 GE 用第一种（授予）。**标签是 GE 的"条件"和"副产品"，不是 GE 的全部**。

---

## 七、一句话记住

> `UGameplayEffect` = **一张"效果配方单"（数据资产，运行时不可改）**，写着"对谁、改什么属性、改多少、持续多久、带什么标签条件"。
> 它不是"调用方法"，是"被 GAS 读取执行的规则"；不是只有标签，核心是**属性修改**（复杂计算才挂 Execution）。
> 和 GA 的分工：**GA 是动作（开火），GE 是结果（扣血）**。伤害 GE = Instant + SetByCaller + LyraDamageExecution；冷却 GE = HasDuration + Granted Tags。

---

## 依据清单

- 引擎 5.6 `GameplayAbilities\Public\GameplayEffect.h:31-42` —— GE 是资产/运行时不可变、5.3 后改用 Component
- 引擎 5.6 `GameplayEffect.h:661-671` —— `EGameplayEffectDurationType`（Instant/Infinite/HasDuration）
- 引擎 5.6 `GameplayEffect.h:546-553` —— Modifier 的属性与运算（Add/Multiply 等）
- 引擎 5.6 `GameplayEffect.h:33-38` —— Instant/持续两种生效方式的注释
- 资产 `GE_Damage_Basic_SetByCaller.uasset` —— 伤害 GE 的实际配置（前面 strings 提取）
- 权威源 5.6 `AbilitySystem\Executions\LyraDamageExecution.cpp:36-139` —— Execution 计算示例

**相关**：`GE_Damage_Basic_SetByCaller是干嘛的.md`（这张单子的具体例子）、`技能凭什么进入冷却_冷却GE详解.md`（另一种 Duration 的 GE）、`LyraGameplayAbility_h这个文件干嘛的.md`（GA 和 GE 的分工）
