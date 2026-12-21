# GE 怎么配：每个属性干嘛、哪些有用

> 承接 `UGameplayEffect到底是什么.md`：那份讲概念，这份讲**实操**——打开一个 GE 蓝图，Details 面板里那些栏位分别是什么、该填什么、哪些常用哪些可以无视。
> 依据引擎 `GameplayEffect.h:2070-2333` 的 `UGameplayEffect` 类字段 + 5.3 后的 Component 机制。

---

## 〇、先说一个重要的时代背景

引擎 5.3 之后，GE 配置分成了**两代**：

- **老字段**（直接在 GE 上）：很多标了 `UE_DEPRECATED(5.3)`，界面上灰掉或移到 `Deprecated` 分类——**新手别用**
- **新方式**（GameplayEffectComponent）：5.3 起把这些功能拆成可插拔组件，加组件来配

但**核心三个东西没变、一直有用**：`Duration`（持续）、`Modifiers`（属性修改）、`Executions`（执行计算）。这三个是 GE 的骨架。

打开 GE 蓝图，Details 面板顶部的分类（引擎 `GameplayEffect.h:2070` 的 `PrioritizeCategories="Status Duration GameplayEffect GameplayCues Stacking"`）：**Status / Duration / GameplayEffect / GameplayCues / Stacking**。

---

## 一、Duration 分类（决定 GE 怎么活）

### 1. `Duration Policy`（持续时间策略）—— ★★★ 必配，第一个要定

`GameplayEffect.h:2225-2227`：

```cpp
UPROPERTY(EditDefaultsOnly, Category=Duration)
EGameplayEffectDurationType DurationPolicy;
```

三个选项（枚举在 `:663-671`）：

| 选项 | 意思 | 用在什么 GE | Lyra 例子 |
|---|---|---|---|
| `Instant` | 立即执行，改完属性就走，**不留在身上** | 伤害、治疗、一次性扣蓝 | `GE_Damage_Basic_SetByCaller` |
| `Infinite` | 永久挂着，直到手动移除 | 常驻 buff、状态标记 | 某些 Status GE |
| `HasDuration` | 挂一段时间，到期自动移除 | 冷却、临时 buff、动态标签 | 冷却 GE、动态标签 GE |

**怎么选**：

- 一次性的影响（扣血、加血）→ `Instant`
- 要"持续一段时间"或"当标记用"→ `HasDuration` 或 `Infinite`

### 2. `Duration Magnitude`（持续时间数值）—— ★★ 选 HasDuration 时才填

`GameplayEffect.h:2229-2231`：

```cpp
UPROPERTY(EditDefaultsOnly, Category=Duration, meta=(EditCondition="DurationPolicy == EGameplayEffectDurationType::HasDuration", EditConditionHides))
FGameplayEffectModifierMagnitude DurationMagnitude;
```

选了 `HasDuration` 才显示（`EditCondition` 控制）。填多久，比如 5 秒。这个 Magnitude 可以填固定值、属性计算、SetByCaller 等（见第三节）。

> 之前讲的冷却 GE 就是这里配时长，配合 Granted Tags 当"我在冷却"的标记。

### 3. `Period`（周期）—— ★ 只做 DOT 时用

`GameplayEffect.h:2233-2235`：

```cpp
UPROPERTY(..., Category="Duration|Period", meta=(EditCondition="DurationPolicy != Instant", EditConditionHides))
FScalableFloat Period;
```

每隔多少秒执行一次。0 = 不周期。

**用在哪**：持续掉血（DOT）、每秒回血——这种"每 X 秒重复触发"的效果。非 Instant 才显示。

### 4. `Execute Periodic Effect On Application` —— 边界选项

`GameplayEffect.h:2237-2239`：GE 刚挂上时是否立刻触发一次周期（还是等第一个周期结束）。一般默认即可。

### 5. `Periodic Inhibition Policy` —— 边界选项

`GameplayEffect.h:2241-2243`：周期性 GE 被抑制后恢复时怎么处理（重置周期/立即执行）。**极少用**。

---

## 二、GameplayEffect 分类（GE 的核心：改什么）

### 1. `Modifiers`（属性修改）—— ★★★ 最核心

`GameplayEffect.h:2245-2247`：

```cpp
UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=GameplayEffect, meta=(TitleProperty=Attribute))
TArray<FGameplayModifierInfo> Modifiers;
```

每一项 `FGameplayModifierInfo` 填三样：

| 子字段 | 填什么 | 例子 |
|---|---|---|
| **Attribute** | 改哪个属性 | `Health`、`Mana`、`MoveSpeed` |
| **Modifier Op** | 怎么改 | `Additive`（加）、`Multiply`（乘）、`Override`（覆盖） |
| **Magnitude** | 改多少 | 固定值 / 属性计算 / SetByCaller / 曲线 |

运算公式（引擎 `GameplayEffect.h:552-553`）：

```
((BaseValue + AddBase) * MultiplyAdditive / DivideAdditive * MultiplyCompound) + AddFinal
```

**用在哪**：绝大多数属性变化——扣血、加蓝、改移速、加攻击力。

### 2. `Executions`（执行计算）—— ★★★ 复杂计算才用

`GameplayEffect.h:2249-2251`：

```cpp
UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = GameplayEffect)
TArray<FGameplayEffectExecutionDefinition> Executions;
```

挂一个 C++ 的 `UGameplayEffectExecutionCalculation` 类，做 Modifiers 搞不定的复杂计算。

**什么时候用**：伤害要算弱点倍率、距离衰减、队伍判定——这种多因素计算。**Lyra 的伤害 GE 就挂了 `LyraDamageExecution`**（`GE_Damage_Basic_SetByCaller` 实测）。

**Modifiers vs Executions 怎么选**：

| 场景 | 用哪个 |
|---|---|
| 简单的"扣 20 血""加 10 蓝" | Modifiers |
| 多因素计算（伤害=基础×距离×弱点） | Executions |
| 两者可以共存 | 简单 GE 只用 Modifiers，复杂 GE 挂 Execution |

---

## 三、Magnitude（数值从哪来）—— 填 Modifiers/Duration 的数值时遇到

`FGameplayEffectModifierMagnitude`（`GameplayEffect.h:461-462`）提供几种算法：

| 算法 | 意思 | 用在哪 |
|---|---|---|
| **Scalable Float** | 固定数值（可配曲线按等级缩放） | 固定伤害、固定时长 |
| **Attribute Based** | 从某个属性取值（如"按攻击力的 2 倍"） | 攻击力加成 |
| **Set By Caller** | 调用方运行时传入 | **伤害 GE**（数值每次不同） |
| **Custom Calculation Class** | 自定义 C++ 计算 | 特殊公式 |

**Lyra 伤害 GE 用的是 `SetByCaller`**——因为伤害值由武器/作弊方临时决定，写死不行。

---

## 四、GameplayCues 分类（表现层）

### `GameplayCues` —— ★★ 要播特效/声音时填

`GameplayEffect.h:2297-2299`：

```cpp
UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GameplayCues")
TArray<FGameplayEffectCue> GameplayCues;
```

填 GameplayCue 标签，GE 生效时触发对应的特效/声音（受击火花、治疗光效）。

**`bRequireModifierSuccessToTriggerCues`**（`:2289-2291`）：只有属性修改成功才触发 Cue。默认即可。
**`bSuppressStackingCues`**（`:2293-2295`）：堆叠时只第一个触发 Cue，避免特效叠一片。

---

## 五、Stacking 分类（堆叠）—— 增益/减益 buff 才用

| 字段 | 作用 | 用在哪 |
|---|---|---|
| `Stacking Type` | 堆叠方式（None / ByAggregate / BySource） | 可叠加的 buff |
| `Stack Limit Count` | 最多叠几层 | 护盾叠 5 层 |
| `Stack Duration Refresh Policy` | 再叠一次是否刷新时长 | 常见 |
| `Stack Expiration Policy` | 一层到期怎么处理 | 逐层消失 or 全清 |
| `Overflow Effects`（`:2267-2269`） | 叠满后再施加触发什么 GE | 溢出反噬 |

**什么时候用**：有"层数"概念的 buff/debuff。**伤害 GE 不用**（Instant 一次性）。

---

## 六、GameplayEffectComponent（5.3 新方式，重要的在这里）

5.3 后这些功能改成"加组件"配置——在 GE 蓝图的 **Components** 面板点加号添加：

| 组件 | 替代的老字段 | 干嘛的 |
|---|---|---|
| `AssetTags` | `GameplayEffectAssetTag`（`:2311-2313`） | GE **自身**的标签（给 GE 分类，不给角色） |
| `TargetTags` | `GrantedTags`（`:2315-2318`） | GE 生效时**授予目标角色**的标签 |
| `TargetTagRequirements` | `Application/Ongoing Tag Requirements`（`:2325-2333`） | 目标有/无某些标签才生效 |
| `BlockAbilityTags` | `GrantedBlockedAbilityTags`（`:2320-2323`） | 授予"禁止某些技能"的标签 |
| `Abilities` | `GrantedAbilitySpecs` | GE 授予角色技能 |
| `AdditionalEffects` | `ConditionalGameplayEffects` | GE 生效时再施加别的 GE |
| `ChanceToApply` | `ChanceToApplyToTarget` | 概率触发 |
| `UIData` | `UIData` | UI 图标/文字 |

**重点理解三个标签组件的区别**（最容易混）：

| 组件 | 标签给谁 | 类比 |
|---|---|---|
| `AssetTags` | 给 GE 自己（不传给角色） | GE 的"身份证" |
| `TargetTags` | 给目标角色 | GE 贴到角色身上的"标记" |
| `TargetTagRequirements` | 不给标签，是**条件** | GE 生效的"门槛" |

> 之前讲的冷却 GE 用 `Granted Tags`（老字段）≈ 现在的 `TargetTags` 组件——给角色打"我在冷却"标记。

---

## 七、Deprecated 分类（★ 别用，可以无视）

`GameplayEffect.h:2310-2333` 一堆字段标了 `UE_DEPRECATED(5.3)`：

- `InheritableGameplayEffectTags` → 用 `AssetTags` 组件
- `InheritableOwnedTagsContainer` → 用 `TargetTags` 组件
- `InheritableBlockedAbilityTagsContainer` → 用 `BlockAbilityTags` 组件
- `OngoingTagRequirements` / `ApplicationTagRequirements` → 用 `TargetTagRequirements` 组件
- `ChanceToApplyToTarget` → 用 `ChanceToApply` 组件
- `ConditionalGameplayEffects` → 用 `AdditionalEffects` 组件

**新手直接跳过 `Deprecated` 分类**，用上面第六节的组件替代。

---

## 八、哪些有用、优先级排序（回答你的问题）

### 必配 / 常用（90% 的 GE 只用这些）

| 优先级 | 栏位 | 说明 |
|---|---|---|
| ★★★ | `Duration Policy` | 第一个定，决定 GE 活法 |
| ★★★ | `Modifiers` 或 `Executions` | GE 的核心效果（改属性/复杂计算） |
| ★★ | `Duration Magnitude` | HasDuration 时填时长 |
| ★★ | `TargetTags` 组件 | 要给角色打标记时 |
| ★★ | `GameplayCues` | 要播特效时 |
| ★ | `Period` | 只做 DOT 时 |

### 按需用（特定场景）

| 栏位 | 场景 |
|---|---|
| `Stacking` 系列 | 有层数概念的 buff |
| `AssetTags` 组件 | 要给 GE 分类/被查询 |
| `TargetTagRequirements` 组件 | 要设生效条件 |
| `Abilities` 组件 | GE 要授予技能 |

### 可以无视（新手阶段）

- 整个 `Deprecated` 分类（5.3 老字段）
- `Periodic Inhibition Policy`、`Overflow Effects` 等边界选项
- `UIData`（UI 相关，后期再说）

---

## 九、配一个新 GE 的流程（以"加 50 点护盾 5 秒"为例）

```
1. 内容浏览器右键 → Blueprint Class → 搜 GameplayEffect → 命名 GE_Shield
2. Details → Duration 分类：
     Duration Policy = HasDuration
     Duration Magnitude = 5（Scalable Float）
3. Details → GameplayEffect 分类 → Modifiers 加一项：
     Attribute = 你的护盾属性
     Modifier Op = Additive
     Magnitude = 50（Scalable Float）
4. Components 面板 → 加 TargetTags 组件 → 填 Status.Shielded（给角色打标记）
5. （可选）GameplayCues 填护盾特效标签
6. 保存，在技能/GameData 里引用它
```

对照伤害 GE：`Duration Policy=Instant` + `Executions=LyraDamageExecution` + `SetByCaller.Damage`——骨架一样，填的内容不同。

---

## 十、一句话记住

> GE 配置 = **先定 Duration（Instant/Infinite/HasDuration），再定效果（Modifiers 简单改属性 / Executions 复杂计算），按需加组件（TargetTags 打标记、GameplayCues 播特效、Stacking 堆叠）**。
> 90% 的 GE 只用这三样；**Deprecated 分类全无视**（用 5.3 的 Component 替代）。
> 数值来源有四种：固定值 / 属性 / SetByCaller / 自定义计算——伤害 GE 用 SetByCaller 就是因为数值每次不同。

---

## 依据清单

- 引擎 5.6 `GameplayEffect.h:2070` —— `UGameplayEffect` 类声明 + `PrioritizeCategories`
- 引擎 5.6 `GameplayEffect.h:2225-2251` —— Duration / Modifiers / Executions 核心字段
- 引擎 5.6 `GameplayEffect.h:2267-2299` —— Stacking / GameplayCues 字段
- 引擎 5.6 `GameplayEffect.h:2310-2333` —— Deprecated 标签字段（对应新 Component）
- 引擎 5.6 `GameplayEffect.h:661-671` —— Duration 枚举
- 引擎 5.6 `GameplayEffect.h:552-553` —— Modifier 运算公式
- 引擎 5.6 `GameplayEffect.h:40-44` —— 5.3 后 Component 机制说明
- 资产 `GE_Damage_Basic_SetByCaller.uasset` —— 实战例子（Instant + SetByCaller + LyraDamageExecution）

**相关**：`UGameplayEffect到底是什么.md`（概念）、`GE_Damage_Basic_SetByCaller是干嘛的.md`（实战例子）、`技能凭什么进入冷却_冷却GE详解.md`（HasDuration + Granted Tags 的例子）、`怎么查谁配置了属性.md`（编辑器查法）
