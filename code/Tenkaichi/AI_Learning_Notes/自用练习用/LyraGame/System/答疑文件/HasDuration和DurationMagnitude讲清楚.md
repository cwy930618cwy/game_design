# `HasDuration` 与 `Duration Magnitude`（UE5.6 面板对照版）

> 本文所有字段名均对照 UE5.6 引擎源码：`Engine\Plugins\Runtime\GameplayAbilities\Source\GameplayAbilities\Public\GameplayEffect.h`
> 面板隐藏/显示逻辑对照：`...\GameplayAbilitiesEditor\Private\GameplayEffectDetails.cpp`

---

## 一、它们在面板的哪一层

打开任意 GE 蓝图 → Details 面板 → **`Duration`** 分类：

```text
Duration
├─ Duration Policy          ← 三选一：Instant / Infinite / HasDuration
├─ Duration Magnitude       ← 只在 HasDuration 时才显示（源码 2230 行 EditCondition）
└─ Period                   ← 只在非 Instant 时才显示（源码 2234 行）
     （Period 填了 > 0 才会再出现下面两个）
     ├─ Execute Periodic Effect On Application
     └─ Periodic Inhibition Policy
```

> 引擎 `GameplayEffectDetails.cpp:48-60`：
> - `DurationPolicy != HasDuration` → 隐藏 `Duration Magnitude`
> - `DurationPolicy == Instant` 或 `Period <= 0` → 隐藏周期那两个字段

`Duration Policy` 三个值源码里的原话（`GameplayEffect.h:663-671`）：

| 枚举值 | 源码注释 | 人话 |
|---|---|---|
| `Instant` | This effect applies instantly | 立刻执行，不进活跃列表 |
| `Infinite` | This effect lasts forever | 永久挂着，只能手动移除 |
| `HasDuration` | The duration of this effect will be specified by a magnitude | **挂一段时间，时长由 Duration Magnitude 给出** |

---

## 二、`HasDuration` 是干嘛的

**就一件事：把"Infinite 一直挂着"改成"倒计时，到点引擎自动摘掉"。**

- 选 `Instant` → 不进活跃列表，不存在"时长"概念
- 选 `Infinite` → 进活跃列表，但没有倒计时，没人移除就永远在
- 选 `HasDuration` → 进活跃列表，**有一个 `float Duration` 计时器**，到期自动 Remove

引擎在 GE 挂到角色身上时会重算时长（`GameplayEffect.cpp:4198-4219`）：

```cpp
float DefCalcDuration = 0.f;
if (AppliedEffectSpec.AttemptCalculateDurationFromDef(DefCalcDuration))
{
    AppliedEffectSpec.SetDuration(DefCalcDuration, false);       // 用 Duration Magnitude 算出的秒数
}
...
if (DurationBaseValue > 0.f)
{
    float FinalDuration = AppliedEffectSpec.CalculateModifiedDuration();  // 还能再被 Duration 修正项改
    // 算出来 <= 0 会强制夹到 0.1 秒并报 Error
}
```

---

## 三、`Duration Magnitude` 是干嘛的

**它就是"这个 HasDuration 到底挂多少秒"的数值。**

字段声明（`GameplayEffect.h:2229-2231`）：

```cpp
/** Duration in seconds. 0.0 for instantaneous effects; -1.0 for infinite duration. */
UPROPERTY(EditDefaultsOnly, Category=Duration,
    meta=(EditCondition="DurationPolicy == EGameplayEffectDurationType::HasDuration", EditConditionHides))
FGameplayEffectModifierMagnitude DurationMagnitude;
```

类型是 **`FGameplayEffectModifierMagnitude`** —— 和 `Modifiers` 里填伤害值的那个类型**完全一样**，所以填法也一样：先选 `Magnitude Calculation Type`（四选一），再展开对应子字段。

### 展开后的结构（`GameplayEffect.h:370-389`）

```text
Duration Magnitude
└─ Magnitude Calculation Type   ← 四选一（枚举 EGameplayEffectMagnitudeCalculation）
   ├─ Scalable Float            → Scalable Float Magnitude（固定数字 / 曲线表行）
   ├─ Attribute Based           → Attribute Based Magnitude（绑定一个属性来算）
   ├─ Custom Calculation Class  → Custom Magnitude（挂一个 UGameplayModMagnitudeCalculation 类）
   └─ Set By Caller             → Set By Caller Magnitude（只显示 Data Tag 一栏，运行时由调用方传）
```

**面板只显示你选中的那一个子结构**（`GameplayEffectModifierMagnitudeDetails.cpp:79-83`）。
所以选 `Scalable Float` 就只看到 `Scalable Float Magnitude` 展开；选 `Set By Caller` 就只看到 `Set By Caller Magnitude`。

---

## 四、四种填法逐个说

### 1. `Scalable Float` —— 写死的数字（最常用）

面板：`Magnitude Calculation Type = Scalable Float` → 展开 `Scalable Float Magnitude` → 填 `Value`。

```text
Value = 5.0
→ 挂 5 秒后自动消失
```

### 2. `Attribute Based` —— 时长跟着角色属性算

面板展开 `Attribute Based Magnitude`，源码字段（`GameplayEffect.h:150-186`）：

| 字段 | 干嘛的 |
|---|---|
| `Backing Attribute` | 要抓哪个属性（定义在 `FGameplayEffectAttributeCaptureDefinition`） |
| `Coefficient` | 乘数 |
| `PreMultiplyAdditiveValue` / `PostMultiplyAdditiveValue` | 乘前 / 乘后加的修正 |
| `Attribute Calculation Type` | 用属性的最终值 / 基础值 / 加成值 |
| `Final Channel` | 算到哪个 Channel 为止 |
| `Source Tag Filter` / `Target Tag Filter` | 只让带某些标签的修正生效 |
| `Attribute Curve` | 可选：用属性值去查曲线 |

公式（`GameplayEffect.h:379` 注释原话）：
`Coefficient * (PreMultiplyAdditiveValue + 属性值) + PostMultiplyAdditiveValue`

### 3. `Custom Calculation Class` —— 挂自定义 C++ 计算类

面板展开 `Custom Magnitude`，最上面是 `Calculation Class`（`GameplayEffect.h:224` 有 `DisplayName="Calculation Class"`），
挂一个 `UGameplayModMagnitudeCalculation` 子类；其余 `Coefficient` / `PreMultiply...` / `Final Lookup Curve` 同 Attribute Based 的修正常规。

### 4. `Set By Caller` —— 运行时传进来

面板展开 `Set By Caller Magnitude`，里面只有 `Data Tag`（`FSetByCallerFloat`，`GameplayEffect.h:253-267`）：

```cpp
struct FSetByCallerFloat
{
    UPROPERTY(VisibleDefaultsOnly, Category=SetByCaller)
    FName DataName;
    UPROPERTY(EditDefaultsOnly, Category=SetByCaller, meta=(Categories="SetByCaller"))
    FGameplayTag DataTag;
};
```

编辑器里填 `Data Tag`（要带 `SetByCaller` 前缀），代码里用同一个标签设值：

```cpp
FGameplayEffectSpecHandle Spec = ASC->MakeOutgoingSpec(GE, 1.0f, ASC->MakeEffectContext());
Spec.Data->SetSetByCallerMagnitude(LyraGameplayTags::SetByCaller_Damage, 3.5f);   // 用哪个标签就填哪个
ASC->ApplyGameplayEffectSpecToSelf(*Spec.Data);
```

引擎专门给 SetByCaller 的时长留了分支（`GameplayEffect.cpp:4204-4207`）：

```cpp
else if (AppliedEffectSpec.Def->DurationMagnitude.GetMagnitudeCalculationType() == EGameplayEffectMagnitudeCalculation::SetByCaller)
{
    AppliedEffectSpec.Def->DurationMagnitude.AttemptCalculateMagnitude(AppliedEffectSpec, AppliedEffectSpec.Duration);
}
```

---

## 五、`Duration Magnitude` 和 `Period` 的区别

| | `Duration Magnitude` | `Period` |
|---|---|---|
| 类型 | `FGameplayEffectModifierMagnitude`（能四选一） | `FScalableFloat`（只是个可缩放浮点） |
| 回答什么 | **总共挂多久** | **每隔多久执行一次** |
| 默认值 | 无（只有 HasDuration 显示） | `0`（0 = 不周期） |
| 效果 | 到点自动移除 GE | 到点重复跑一次 Modifiers/Executions |
| 例子 | 中毒挂 10 秒 | 每 2 秒扣一次血 |

```text
Duration Magnitude = 10  →  中毒总共 10 秒
Period             = 2   →  每 2 秒触发一次 → 10 秒内扣 5 次
```

---

## 六、一句话记住

> **`HasDuration` = 开启倒计时**（到期引擎自动移除）。
> **`Duration Magnitude` = 倒计时多少秒**，类型 `FGameplayEffectModifierMagnitude`，四选一：`Scalable Float` / `Attribute Based` / `Custom Calculation Class` / `Set By Caller`。
> `Infinite` 和 `Instant` 都没有这一栏；只有 `HasDuration` 才显示。

---

## 依据清单

- 引擎 5.6 `GameplayEffect.h:663-671` —— `EGameplayEffectDurationType` 三个值
- 引擎 5.6 `GameplayEffect.h:2225-2247` —— `DurationPolicy` / `DurationMagnitude` / `Period` / 周期两字段 / `Modifiers`
- 引擎 5.6 `GameplayEffect.h:67-77` —— `EGameplayEffectMagnitudeCalculation` 四个值
- 引擎 5.6 `GameplayEffect.h:276-393` —— `FGameplayEffectModifierMagnitude` 及四个子结构字段
- 引擎 5.6 `GameplayEffect.h:150-186` —— `FAttributeBasedFloat` 字段
- 引擎 5.6 `GameplayEffect.h:253-267` —— `FSetByCallerFloat` 字段
- 引擎 5.6 `GameplayEffect.cpp:4198-4219` —— 挂上后重算时长 + SetByCaller 分支 + 修正时长 + 夹到 0.1s
- 引擎 5.6 `GameplayEffect.cpp:1797-1806` —— `AttemptCalculateDurationFromDef` 调 `DurationMagnitude.AttemptCalculateMagnitude`
- 引擎 5.6 `GameplayEffectDetails.cpp:48-60` —— 非 HasDuration 隐藏 Duration Magnitude；Instant/Period<=0 隐藏周期两字段
- 引擎 5.6 `GameplayEffectModifierMagnitudeDetails.cpp:79-83` —— 只显示选中的那个子结构

**相关**：`GE的DurationPolicy三个选项讲清楚.md`、`GE怎么配每个属性干嘛哪些有用.md`、`Infinite后出现的属性逐个讲.md`、`什么叫周期被抑制.md`