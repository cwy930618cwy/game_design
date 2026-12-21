# `GE_Damage_Basic_SetByCaller.uasset` 是干嘛的

> 资产路径：`Content\GameplayEffects\Damage\GE_Damage_Basic_SetByCaller.uasset`
> 这就是 `LyraGameData.DamageGameplayEffect_SetByCaller` 指向的那个**伤害 GE**。
> 一句话：**它是"造成伤害"的 GE 模板——本身不写死伤害数值，数值由调用方通过 SetByCaller 传入；它内部挂一个 Execution（伤害计算），把伤害转成目标扣血。**

---

## 一、strings 提取到的配置（实测）

从 uasset 里提取到的关键字符串：

| 字符串 | 说明 |
|---|---|
| `GE_Damage_Basic_SetByCaller_C` | 这个 GE 蓝图生成的类 |
| `GameplayEffectParent_Damage_Basic_C` | **父类**：另一个伤害 GE 蓝图 |
| `NativeParentClass = /Script/GameplayAbilities.GameplayEffect` | 最底层是引擎的 GameplayEffect |
| `EGameplayEffectMagnitudeCalculation::SetByCaller` | **核心**：伤害数值用 SetByCaller 传入 |
| `SetByCaller.Damage` | SetByCaller 用的标签（= `SetByCaller_Damage`） |
| `LyraDamageExecution` | **伤害计算类**（Execution） |
| `LyraCombatSet` + `AttributeName = BaseDamage` | 从 CombatSet 捕获 `BaseDamage` 属性 |
| `GameplayEffect.DamageTrait.Instant` / `GameplayEffect.DamageType.Basic` | 伤害标签（Traits） |
| `EGameplayModOp::Additive` | 伤害以"加法"方式施加 |
| `IsDataOnly = True` | 纯数据蓝图（无逻辑图） |

**结论**：这个 GE 是一个"空壳模板"——它不写死伤害数值，而是声明"我的伤害值从 `SetByCaller.Damage` 拿"，然后把计算交给 `LyraDamageExecution`。

---

## 二、什么是 SetByCaller（为什么数值不写死）

普通 GE 的伤害数值写在 GE 资产里（固定 20 点）。但游戏里伤害千变万化（不同武器、不同距离、爆头倍率），不可能为每个数值做一个 GE。

**SetByCaller** = 调用方在施加 GE 时，临时把数值塞进 spec：

```cpp
Spec->SetSetByCallerMagnitude(LyraGameplayTags::SetByCaller_Damage, DamageAmount);
```

GE 里写"伤害值去读 `SetByCaller.Damage` 这个标签对应的数值"，调用方填多少就是多少。**一个 GE 通吃所有伤害数值**。

标签定义在 `LyraGameplayTags.cpp:36`：

```cpp
UE_DEFINE_GAMEPLAY_TAG_COMMENT(SetByCaller_Damage, "SetByCaller.Damage", "SetByCaller tag used by damage gameplay effects.");
```

---

## 三、谁施加这个 GE（两个调用点）

### ① 自爆/掉出世界（`LyraHealthComponent.cpp:279-311`）

```cpp
void ULyraHealthComponent::DamageSelfDestruct(bool bFellOutOfWorld)
{
    if ((DeathState == ELyraDeathState::NotDead) && AbilitySystemComponent)
    {
        const TSubclassOf<UGameplayEffect> DamageGE = ULyraAssetManager::GetSubclass(ULyraGameData::Get().DamageGameplayEffect_SetByCaller);  // ← 拿这个 GE
        ...
        FGameplayEffectSpecHandle SpecHandle = AbilitySystemComponent->MakeOutgoingSpec(DamageGE, 1.0f, ...);
        ...
        Spec->AddDynamicAssetTag(TAG_Gameplay_DamageSelfDestruct);      // 打"自爆"标签
        if (bFellOutOfWorld) Spec->AddDynamicAssetTag(TAG_Gameplay_FellOutOfWorld);  // 打"掉出世界"标签

        const float DamageAmount = GetMaxHealth();                       // 伤害 = 满血（必死）
        Spec->SetSetByCallerMagnitude(SetByCaller_Damage, DamageAmount); // ← 传数值
        AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*Spec);   // 施加
    }
}
```

**逐行解释**：

| 行 | 代码 | 解释 |
|---|---|---|
| `:283` | `GetSubclass(ULyraGameData::Get().DamageGameplayEffect_SetByCaller)` | 从全局 GameData 拿到这个 GE（上一份文档讲的套路） |
| `:290` | `MakeOutgoingSpec` | 创建 GE 的 spec（规格对象，还没施加） |
| `:299/303` | `AddDynamicAssetTag` | 给 spec 打标签，标记"这是自爆"/"掉出世界"，Execution 里可能用到 |
| `:306` | `DamageAmount = GetMaxHealth()` | 伤害 = 最大生命值 → 一击必死 |
| `:308` | `SetSetByCallerMagnitude(SetByCaller_Damage, ...)` | **把数值塞进 SetByCaller** |
| `:309` | `ApplyGameplayEffectSpecToSelf` | 施加到自己身上 → 扣血 → 触发死亡 |

### ② 作弊伤害命令 `DamageSelf`（`LyraCheatManager.cpp:306-313`）

```cpp
SpecHandle.Data->SetSetByCallerMagnitude(LyraGameplayTags::SetByCaller_Damage, DamageAmount);
LyraASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
```

**解释**：作弊命令用**同一个 GE**，只是 SetByCaller 填玩家输入的伤害值。这就是"全局配置中心"的意义——游戏逻辑和作弊共享一个伤害 GE。

---

## 四、伤害怎么算（`LyraDamageExecution.cpp`）

GE 里挂的 `LyraDamageExecution` 负责真正的伤害计算（`.cpp:36-139`）：

### 1. 捕获基础伤害（`:50-51`）

```cpp
float BaseDamage = 0.0f;
ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(DamageStatics().BaseDamageDef, EvaluateParameters, BaseDamage);
```

从 Source 的 `LyraCombatSet.BaseDamage` 捕获——**SetByCaller 的数值就是灌到这里**（GE 配置里 `SetByCaller.Damage → BaseDamage` 的映射）。

### 2. 各种衰减因子

Execution 依次算：

| 因子 | 代码 | 作用 |
|---|---|---|
| **队伍判定** | `:90-98` `TeamSubsystem->CanCauseDamage(...)` | 不能伤害队友/自己 → 乘数 0（伤害归零） |
| **距离衰减** | `:100-114,126` `AbilitySource->GetDistanceAttenuation(Distance, ...)` | 远距离伤害降低（武器射程） |
| **物理材质衰减** | `:117-124` `AbilitySource->GetPhysicalMaterialAttenuation(PhysMat, ...)` | **弱点/护甲倍率**（之前 `PhysicalMaterialWithTags` 的弱点链路在这生效） |

### 3. 最终伤害（`:131-137`）

```cpp
const float DamageDone = FMath::Max(BaseDamage * DistanceAttenuation * PhysicalMaterialAttenuation * DamageInteractionAllowedMultiplier, 0.0f);

if (DamageDone > 0.0f)
{
    OutExecutionOutput.AddOutputModifier(FGameplayModifierEvaluatedData(
        ULyraHealthSet::GetDamageAttribute(), EGameplayModOp::Additive, DamageDone));
}
```

**逐行解释**：
- `:131` 最终伤害 = 基础伤害 × 距离衰减 × 物理材质衰减 × 队伍允许乘数，并钳制到 ≥ 0
- `:136` 输出一个 `Damage` 属性修改（加法）——这个 Damage 会在 HealthSet 里被转成扣血

**公式**：

```
最终伤害 = BaseDamage × 距离衰减 × 弱点/护甲倍率 × 队伍允许(0或1)
```

---

## 五、串起之前讲过的弱点链路

这就是为什么之前 `PhysicalMaterialWithTags` 那么重要：

```
射线命中弱点 → 拿到带 Gameplay.Zone.WeakSpot 的物理材质
  → LyraRangedWeaponInstance 算出弱点倍率
  → 存进 EffectContext 的 AbilitySource / PhysicalMaterial
  → 伤害 GE 的 LyraDamageExecution 读出来
  → GetPhysicalMaterialAttenuation(PhysMat) 返回弱点倍率（>1）
  → 最终伤害放大
```

所以 `GE_Damage_Basic_SetByCaller` 不只是自爆用——**所有武器射击伤害都走它**（或它的兄弟 GE），弱点倍率、距离衰减都在这里生效。

---

## 六、完整链路图

```
调用方（自爆 / 作弊 / 武器射击）
  → 拿 GE：ULyraGameData::Get().DamageGameplayEffect_SetByCaller
  → MakeOutgoingSpec → SetSetByCallerMagnitude(SetByCaller.Damage, 数值)
  → ApplyGameplayEffectSpecToSelf / ToTarget
  → GE 执行 LyraDamageExecution：
      捕获 BaseDamage（= SetByCaller 的数值）
      × 距离衰减 × 物理材质衰减 × 队伍判定
      → 输出 Damage 属性
  → HealthSet 把 Damage 转成 -Health
  → 血量归零 → 触发死亡（Status.Death → GA_Hero_Death）
```

---

## 七、一句话记住

> `GE_Damage_Basic_SetByCaller` = **伤害 GE 模板**：不写死数值，数值由调用方用 `SetByCaller.Damage` 传进来；内部挂 `LyraDamageExecution`，把"基础伤害 × 距离衰减 × 弱点倍率 × 队伍判定"算成最终伤害，输出成目标扣血。
> 自爆（伤害=满血必死）、作弊伤害、武器射击（含弱点倍率）都走它。

---

## 依据清单

- 资产 `Content\GameplayEffects\Damage\GE_Damage_Basic_SetByCaller.uasset` —— strings 提取的 GE 配置（SetByCaller、Execution、父类、标签）
- 权威源 5.6 `Character\LyraHealthComponent.cpp:279-311` —— 自爆施加伤害
- 权威源 5.6 `Player\LyraCheatManager.cpp:306-313` —— 作弊伤害
- 权威源 5.6 `AbilitySystem\Executions\LyraDamageExecution.cpp:36-139` —— 伤害计算（捕获、衰减、输出）
- 权威源 5.6 `AbilitySystem\Attributes\LyraCombatSet.h:42-44` —— BaseDamage 属性
- 权威源 5.6 `LyraGameplayTags.cpp:36` —— `SetByCaller.Damage` 标签定义

**相关**：`LyraGameData哪里用到.md`（这个 GE 从哪取）、`LyraGameData在哪赋值.md`（GameData 资产配置）、`PhysicalMaterialWithTags总结_就是做弱点的.md`（弱点倍率链路）、`GA_Hero_Death资产分析.md`（扣血归零→死亡）
