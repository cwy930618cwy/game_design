# 技能凭什么进入冷却：冷却 GE 详解

> 承接 `AbilityActivateFail_Cooldown哪里调用哪里监听.md`：那份讲"冷却失败标签怎么来的"，这份讲更前面的问题——**技能凭什么算"在冷却中"**。
> 一句话：**冷却 = 一个 GE 资产（Cooldown Gameplay Effect）在角色身上挂了一段时间标签；下次放技能时一查角色身上有没有这个标签，有就是还在冷却。**

---

## 一、先记住一个等式

```
冷却 GE 的 Granted Tags（标签）  ==  "我在冷却"的标记
GE 的 Duration（持续时间）       ==  "冷却多久"
```

GAS 里**没有独立的"冷却计时器"这种东西**。所谓冷却，就是给角色挂一个**有持续时间的 GE**，这个 GE 在身上期间会授予（Grant）一些标签；谁身上有这些标签，谁就在冷却。

---

## 二、两个字段，一个在技能上、一个在 GE 上

### 技能蓝图上：`Cooldown Gameplay Effect`（Class Defaults → Cooldowns）

引擎 `GameplayAbility.h:749-751`：

```cpp
/** This GameplayEffect represents the cooldown. It will be applied when the ability is committed and the ability cannot be used again until it is expired. */
UPROPERTY(EditDefaultsOnly, Category = Cooldowns)
TSubclassOf<class UGameplayEffect> CooldownGameplayEffectClass;
```

这是个**类引用**，指向一个 GE 资产。找不到这个字段？在技能蓝图 Class Defaults 的 Details 面板搜索框输 `Cooldown`。

### GE 资产上：`Granted Tags` + `Duration`

打开那个 GE 资产，配两样东西：

| GE 上的字段 | 作用 |
|---|---|
| **Duration Policy** = `Has Duration` | 决定 GE 挂多久（必须选这个，冷却才有时间概念） |
| **Duration Magnitude** | 具体时长，比如固定 5 秒 |
| **Granted Tags**（在 GE 的 Tags 相关分类里） | 冷却期间授予角色的标签，如 `Ability.Cooldown.Jump` |

`Granted Tags` 就是"冷却标记"。GE 挂身上的这段时间里，角色自动拥有这些标签；GE 到期移除，标签也跟着消失。

---

## 三、引擎怎么读这套配置（`GetCooldownTags` / `CheckCooldown`）

### `GetCooldownGameplayEffect()`（引擎 `GameplayAbility.cpp:1026-1036`）

```cpp
UGameplayEffect* UGameplayAbility::GetCooldownGameplayEffect() const
{
    if (CooldownGameplayEffectClass)
    {
        return CooldownGameplayEffectClass->GetDefaultObject<UGameplayEffect>();
    }
    return nullptr;
}
```

就是取技能上那个 GE 类引用的 CDO（类默认对象）。

### `GetCooldownTags()`（引擎 `GameplayAbility.cpp:1197-1201`）—— 关键

```cpp
const FGameplayTagContainer* UGameplayAbility::GetCooldownTags() const
{
    UGameplayEffect* CDGE = GetCooldownGameplayEffect();
    return CDGE ? &CDGE->GetGrantedTags() : nullptr;
}
```

**重点**：冷却 tag 就是冷却 GE 的 `Granted Tags`。所以你在 GE 上配的 Granted Tags，引擎直接拿来当"冷却标记"用。

### `CheckCooldown()`（引擎 `GameplayAbility.cpp:1050-1081`）—— 判断

```cpp
const FGameplayTagContainer* CooldownTags = GetCooldownTags();   // GE 的 Granted Tags
if (CooldownTags && !CooldownTags->IsEmpty())
{
    if (AbilitySystemComponent->HasAnyMatchingGameplayTags(*CooldownTags))
    {
        // 角色身上有其中任意一个 → 还在冷却
        OptionalRelevantTags->AddTag(UAbilitySystemGlobals::Get().ActivateFailCooldownTag);
        OptionalRelevantTags->AppendMatchingTags(AbilitySystemComponent->GetOwnedGameplayTags(), *CooldownTags);
        return false;   // 不放行
    }
}
return true;
```

判断逻辑就一句：**角色身上的标签 ∩ 冷却 GE 的 Granted Tags ≠ 空 → 还在冷却**。

---

## 四、冷却是怎么"挂上去"的（`ApplyCooldown`）

放技能时（commit 阶段），引擎 `GameplayAbility.cpp:1083-1090`：

```cpp
void UGameplayAbility::ApplyCooldown(...) const
{
    UGameplayEffect* CooldownGE = GetCooldownGameplayEffect();
    if (CooldownGE)
    {
        ApplyGameplayEffectToOwner(Handle, ActorInfo, ActivationInfo, CooldownGE, GetAbilityLevel(Handle, ActorInfo));
    }
}
```

技能成功放出 → 把冷却 GE 应用到技能拥有者身上 → GE 开始倒计时 → 期间授予 Granted Tags → 下次 `CheckCooldown` 一查就命中。

---

## 五、完整闭环

```
【配置阶段】
技能蓝图 Cooldown Gameplay Effect = 某个 GE 资产
  → GE 资产：Duration Policy = Has Duration、Duration = 5s、Granted Tags = Ability.Cooldown.Jump

【第一次放技能】
CheckCooldown() → 角色身上没有 Ability.Cooldown.Jump → 放行
CommitExecute → ApplyCooldown()
  → 把冷却 GE 挂到角色身上（持续 5 秒）
  → GE 授予角色 Ability.Cooldown.Jump 标签

【冷却期内再按】
CheckCooldown() → GetCooldownTags() 拿到 GE 的 Granted Tags
  → HasAnyMatchingGameplayTags → 角色身上有 → 还在冷却 → return false
  → 塞 Ability.ActivateFail.Cooldown 失败标签 → 广播 → UI 提示

【5 秒后】
GE 到期移除 → 标签消失 → 又能放了
```

---

## 六、常见坑

| 坑 | 现象 | 原因 |
|---|---|---|
| GE 的 Duration Policy 用了 `Instant` | 冷却永远不生效 | Instant GE 不留标签，得用 `Has Duration` |
| 技能没配 `Cooldown Gameplay Effect` | 技能能无限连发 | `GetCooldownTags()` 返回 nullptr，`CheckCooldown` 直接放行 |
| GE 的 Granted Tags 留空 | 同上 | 没有"冷却标记"可查 |
| 两个技能共用同一个冷却 GE | 一个进冷却另一个也放不了 | 它们共享同一个标签，这是有意为之的"共享冷却"设计 |
| 想做共享冷却但配了不同 GE | 各冷各的 | 共享冷却的正确做法是让多个 GE 授予**同一个 tag** |

---

## 七、一句话记住

> **冷却 GE = 一个"带倒计时"的标签发射器**。
> 技能蓝图上挂这个 GE（`Cooldown Gameplay Effect`），GE 里配 `Duration`（多久）和 `Granted Tags`（什么标签）。
> 放技能 → 挂 GE → 角色身上有标签 → `CheckCooldown` 一查就知道在冷却。
> **冷却的本质 = 查标签，不是查计时器。**

---

## 依据清单

- 引擎 5.6 `GameplayAbilities\Public\Abilities\GameplayAbility.h:297-301,369-379,749-751` —— 冷却相关函数声明 + `CooldownGameplayEffectClass` 属性
- 引擎 5.6 `GameplayAbilities\Private\Abilities\GameplayAbility.cpp:1026-1036` —— `GetCooldownGameplayEffect()`
- 同上 `:1050-1081` —— `CheckCooldown()` 判断逻辑 + 塞失败标签
- 同上 `:1083-1090` —— `ApplyCooldown()` 挂 GE
- 同上 `:1197-1201` —— `GetCooldownTags()` 读 GE 的 Granted Tags
- 权威源 5.6 `Config\DefaultGame.ini:25` —— `ActivateFailCooldownTag` 配置（承接上份文档）

**相关**：`AbilityActivateFail_Cooldown哪里调用哪里监听.md`（失败标签的下半段链路）、`怎么查谁配置了属性.md`（怎么在蓝图/GE 里找这些字段）
