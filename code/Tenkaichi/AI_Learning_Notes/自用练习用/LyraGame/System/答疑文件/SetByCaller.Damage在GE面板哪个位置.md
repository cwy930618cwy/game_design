# `SetByCaller.Damage` 在 GE 蓝图的哪个位置（一步一步点进去）

> 对应资产：`Content\GameplayEffects\Damage\GE_Damage_Basic_SetByCaller.uasset`
> 结论：它在 GE 蓝图 Details 面板的 **`GameplayEffect` 分类 → `Modifiers` 数组 → 某一项的 `Modifier Magnitude` 展开里**，不在 `Duration` 分类下。

---

## 一、点开顺序（跟着点）

```text
double-click  Content\GameplayEffects\Damage\GE_Damage_Basic_SetByCaller
        │
        ▼
GE 蓝图编辑器 → 右边 Details 面板
        │
        ├─ Duration            分类（只放 Duration Policy / Period）
        │
        ├─ GameplayEffect      分类   ← ★ 从这里进
        │    ├─ Modifiers      ← ★ 数组，点开有一项
        │    │    └─ [0]
        │    │         ├─ Attribute                    : BaseDamage（LyraCombatSet 上的属性）
        │    │         ├─ Modifier Op                  : Additive
        │    │         ├─ Modifier Magnitude           ← ★ 展开它
        │    │         │    ├─ Magnitude Calculation Type : Set By Caller
        │    │         │    └─ Set By Caller Magnitude
        │    │         │         └─ Data Tag           : SetByCaller.Damage   ← ★★ 就是这个
        │    │         ├─ Evaluation Channel Settings
        │    │         ├─ Source Tags
        │    │         └─ Target Tags
        │    │
        │    └─ Executions     ← 另一项：LyraDamageExecution（后面算伤害用）
        │
        └─ GameplayCues / Stacking / ... 其它分类
```

---

## 二、三个容易点错的地方

### 错点 1：以为在 `Duration` 分类

`Duration` 分类里只有一个 `Duration Magnitude`（挂多久）。
它和 `Modifiers` 里的 `Modifier Magnitude` **是两个不同的字段**，只是名字都带 Magnitude：

| 字段 | 属于 | 回答什么 |
|---|---|---|
| `Duration Magnitude` | `Duration` 分类 | 这个 GE **挂多久** |
| `Modifier Magnitude` | `Modifiers` 数组某一项 | 这一项修改 **加多少** |

`SetByCaller.Damage` 在 `Modifier Magnitude` 里（伤害数值），不在 `Duration Magnitude` 里。

### 错点 2：以为一进面板就能看到 `SetByCaller.Damage`

默认 `Modifier Magnitude` 收起来，且 `Magnitude Calculation Type` 默认是 `Scalable Float`。
**必须先把它改成 `Set By Caller`**，下面的子结构才会换成 `Set By Caller Magnitude`，里面才有 `Data Tag` 一栏可以选 `SetByCaller.Damage`。

（面板只显示选中那一种子结构：`GameplayEffectModifierMagnitudeDetails.cpp:79-83`）

### 错点 3：以为 `Executions` 里也有它

`Executions` 里挂的是 `LyraDamageExecution`，它**不读 SetByCaller**。
它读的是 `LyraCombatSet::BaseDamage`（`LyraDamageExecution.cpp:14-22` 捕获），
而 `BaseDamage` 就是被 `Modifiers` 里那条 `SetByCaller.Damage` 填进去的值。

---

## 三、这一个数字怎么走完全程

```text
【编辑器】GE_Damage_Basic_SetByCaller
   Modifiers[0]
     Attribute                    = BaseDamage
     Modifier Op                  = Additive
     Modifier Magnitude
       Magnitude Calculation Type = Set By Caller
       Data Tag                   = SetByCaller.Damage      ← 面板里就是这个字符串
   Executions[0] = LyraDamageExecution

【运行时代码】LyraCheatManager.cpp:306-312
   DamageGE = GetSubclass(ULyraGameData::Get().DamageGameplayEffect_SetByCaller)
   Spec     = ASC->MakeOutgoingSpec(DamageGE, 1.0f, ...)
   Spec.Data->SetSetByCallerMagnitude(LyraGameplayTags::SetByCaller_Damage, 50)   ← C++ 变量名
   ASC->ApplyGameplayEffectSpecToSelf(*Spec.Data)

【引擎】执行 Modifiers[0]
   去 Spec 的 SetByCaller 表里找 "SetByCaller.Damage" → 拿到 50
   BaseDamage += 50

【引擎】执行 Executions[0] = LyraDamageExecution
   捕获 BaseDamage = 50（LyraDamageExecution.cpp:50-51）
   乘距离/材质/队伍倍率（:117-131）
   Damage += 结果（:136）

【引擎】LyraHealthSet::PostGameplayEffectExecute
   Health -= Damage，Damage 清零
```

---

## 四、一句话记住

> **`SetByCaller.Damage` 在：GE 蓝图 Details → `GameplayEffect` 分类 → `Modifiers` → 那一项的 `Modifier Magnitude` → `Magnitude Calculation Type = Set By Caller` → `Data Tag`。**
> 代码里写的 `SetByCaller_Damage` 和这个下拉框是同一个标签。

---

## 依据清单

- 引擎 5.6 `GameplayEffect.h:274-393` —— `FGameplayEffectModifierMagnitude` 及 `SetByCallerMagnitude` 子结构
- 引擎 5.6 `GameplayEffect.h:253-267` —— `FSetByCallerFloat`：`DataName` / `DataTag`（`meta=(Categories="SetByCaller")`）
- 引擎 5.6 `GameplayEffect.h:541-574` —— `FGameplayModifierInfo`：`Attribute` / `ModifierOp` / `ModifierMagnitude`
- 引擎 5.6 `GameplayEffectModifierMagnitudeDetails.cpp:64-69, 79-83` —— 只显示选中的子结构
- 引擎 5.6 `GameplayEffect.h:2225-2247` —— Duration 分类字段（`DurationMagnitude` 是另一回事）
- 资产 `Content\GameplayEffects\Damage\GE_Damage_Basic_SetByCaller.uasset` —— 内含字符串 `SetByCaller.Damage` / `SetByCallerFloat` / `SetByCallerMagnitude` / `LyraCombatSet` / `BaseDamage` / `LyraDamageExecution`
- `Source\LyraGame\AbilitySystem\Executions\LyraDamageExecution.cpp:14-22, 50-51, 131, 136` —— Execution 捕获 `BaseDamage`，不读 SetByCaller
- `Source\LyraGame\Player\LyraCheatManager.cpp:306-312` —— 代码填 `SetByCaller_Damage`
- `Source\LyraGame\Character\LyraHealthComponent.cpp:283-309` —— 另一处填 `SetByCaller_Damage`

**相关**：`SetByCaller.Damage和SetByCaller_Damage是同一个.md`、`GE_Damage_Basic_SetByCaller是干嘛的.md`、`HasDuration和DurationMagnitude讲清楚.md`