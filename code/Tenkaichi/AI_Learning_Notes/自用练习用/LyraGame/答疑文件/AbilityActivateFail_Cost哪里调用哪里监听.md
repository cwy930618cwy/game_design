# 逐个讲 `Ability_ActivateFail_Cost`：哪里调用、哪里监听

> 7 个 `Ability.ActivateFail.*` 里的第三个。和 `Cooldown` 一样是"配置 + 引擎/Lyra 加标签"，但**Cost 特殊在它有两条独立路径**：
> ① 引擎的 CostGE（属性消耗，蓝量/耐力）② Lyra 自定义的 `ULyraAbilityCost` 对象（弹药/层数）。
> 一句话：**"付不起"时往失败原因里塞 `Ability.ActivateFail.Cost`，走同一条广播链路给 UI 弹提示。**

---

## 一、它是谁（声明 + 定义）

还原工程 `LyraGameplayTags.h:23-24`（声明）：

```cpp
// 技能没放出来，因为花费（蓝量/耐力）检查没过
LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_ActivateFail_Cost);
```

还原工程 `LyraGameplayTags.cpp:23`（定义）：

```cpp
UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_ActivateFail_Cost, "Ability.ActivateFail.Cost", "Ability failed to activate because it did not pass the cost checks.");
```

⚠️ **注意有个"重复定义"**：Lyra 还有一个 native tag 定义在 `LyraAbilityCost_ItemTagStack.cpp:11`：

```cpp
UE_DEFINE_GAMEPLAY_TAG(TAG_ABILITY_FAIL_COST, "Ability.ActivateFail.Cost");
```

它们指向**同一个字符串** `"Ability.ActivateFail.Cost"`，在引擎的 GameplayTag 系统里是同一个标签。所以不算冲突——一个是通用标签变量，一个是 ItemTagStack 专用的变量，值相同。

---

## 二、路径①：引擎的 CostGE（属性消耗）

### 配置：技能蓝图 → `Cost Gameplay Effect`（Class Defaults → Costs）

和冷却 GE 一模一样的套路：

- 技能蓝图上 `CostGameplayEffectClass` 指向一个 GE 资产（引擎 `GameplayAbility.h:372-373` 附近）
- 那个 GE 里写"扣什么属性、扣多少"（如扣 20 点 Mana）

### 检查：引擎 `UGameplayAbility::CheckCost()`（`GameplayAbility.cpp:1092-1113`）

```cpp
UGameplayEffect* CostGE = GetCostGameplayEffect();
if (CostGE)
{
    if (!AbilitySystemComponent->CanApplyAttributeModifiers(CostGE, GetAbilityLevel(Handle, ActorInfo), MakeEffectContext(Handle, ActorInfo)))
    {
        const FGameplayTag& CostTag = UAbilitySystemGlobals::Get().ActivateFailCostTag;
        if (OptionalRelevantTags && CostTag.IsValid())
        {
            OptionalRelevantTags->AddTag(CostTag);   // ← 加标签
        }
        return false;
    }
}
```

逻辑：`CanApplyAttributeModifiers` 问 ASC"这个扣属性的 GE 能不能应用"（蓝量够不够）→ 不够就塞 `ActivateFailCostTag`（来自 `DefaultGame.ini:26`）→ `return false`。

`ActivateFailCostTag` 怎么来的，和 Cooldown 完全一样：`DefaultGame.ini:26` 配 → `AbilitySystemGlobals.cpp:346,364` 同步 → `UAbilitySystemGlobals::Get().ActivateFailCostTag`。

---

## 三、路径②：Lyra 自定义 `ULyraAbilityCost` 对象（弹药/层数）

这是 Lyra 相对引擎多出来的一套，专管"弹药、充能次数、物品堆叠"这类消耗。

### 基类（`LyraAbilityCost.h:17-60`）

```cpp
UCLASS(MinimalAPI, DefaultToInstanced, EditInlineNew, Abstract)
class ULyraAbilityCost : public UObject
{
    virtual bool CheckCost(...) const { return true; }          // 检查够不够
    virtual void ApplyCost(...) {}                              // 真正扣
    bool ShouldOnlyApplyCostOnHit() const { return bOnlyApplyCostOnHit; }  // 命中才扣
};
```

`DefaultToInstanced + EditInlineNew` = 这些 Cost 对象可以直接在技能蓝图里内联创建、配参数。

### 技能基类里怎么串起来（`LyraGameplayAbility.cpp:202-276`）

```cpp
// CheckCost：先查引擎 CostGE，再遍历自定义 Cost
bool ULyraGameplayAbility::CheckCost(...) const
{
    if (!Super::CheckCost(Handle, ActorInfo, OptionalRelevantTags) || !ActorInfo)  // ① 引擎的
        return false;

    for (const TObjectPtr<ULyraAbilityCost>& AdditionalCost : AdditionalCosts)      // ② 自定义的
    {
        if (AdditionalCost && !AdditionalCost->CheckCost(this, Handle, ActorInfo, OptionalRelevantTags))
            return false;
    }
    return true;
}
```

`AdditionalCosts` 是 `LyraGameplayAbility.h:201-203` 的属性，在技能蓝图的 Costs 分类里配。所以 **Cost 检查是两条路径串联**：引擎 CostGE 先过，再逐个过自定义 Cost，任何一个不够就失败。

`ApplyCost`（`:224-276`）同理，扣的时候也遍历所有 `AdditionalCosts`，并支持 `bOnlyApplyCostOnHit`（命中才扣，比如子弹打中了才消耗）。

### 三个具体 Cost 子类

| 子类 | 检查什么 | 加 Cost 标签？ |
|---|---|---|
| `LyraAbilityCost_ItemTagStack` | 装备物品上的 stat tag 层数（如弹药） | ✅ 会加（见下） |
| `LyraAbilityCost_PlayerTagStack` | PlayerState 上的 stat tag 层数 | ❌ 不加 |
| `LyraAbilityCost_InventoryItem` | 背包物品数量 | ❌ 代码被 `#if 0` 注释掉了，不生效 |

**唯一会加 `Ability.ActivateFail.Cost` 的自定义 Cost** 是 `LyraAbilityCost_ItemTagStack.cpp:19-40`：

```cpp
bool ULyraAbilityCost_ItemTagStack::CheckCost(...) const
{
    if (const ULyraGameplayAbility_FromEquipment* EquipmentAbility = Cast<...>(Ability))
    {
        if (ULyraInventoryItemInstance* ItemInstance = EquipmentAbility->GetAssociatedItem())
        {
            const int32 NumStacks = FMath::TruncToInt(Quantity.GetValueAtLevel(AbilityLevel));
            const bool bCanApplyCost = ItemInstance->GetStatTagStackCount(Tag) >= NumStacks;

            if (!bCanApplyCost && OptionalRelevantTags && FailureTag.IsValid())
            {
                OptionalRelevantTags->AddTag(FailureTag);   // FailureTag = TAG_ABILITY_FAIL_COST
            }
            return bCanApplyCost;
        }
    }
    return false;
}
```

构造函数（`:13-17`）里 `FailureTag = TAG_ABILITY_FAIL_COST`（就是那个 `"Ability.ActivateFail.Cost"`）。逻辑：装备物品上的弹药层数够不够 → 不够就塞 Cost 失败标签。这就是"枪没子弹了"的提示来源。

> `PlayerTagStack` 虽然也扣层数，但没写 `AddTag(FailureTag)`，所以它失败时**不会**产生 `Ability.ActivateFail.Cost` 标签，只有 ItemTagStack 会。

---

## 四、下半段：和 IsDead / Cooldown 完全一样

不管哪条路径加了 Cost 标签，后面都走同一条：

```
不够 → OptionalRelevantTags.AddTag(Ability.ActivateFail.Cost)
  → return false → 激活失败
  → ASC.OnAbilityFailed(FailureReason)
  → LyraGameplayAbility::NativeOnAbilityFailedToActivate()  [.cpp:102]
  → 查 FailureTagToUserFacingMessages 拿提示文字  [:109]
  → BroadcastMessage(TAG_ABILITY_SIMPLE_FAILURE_MESSAGE)    [:117]
  → 蓝图 UI 监听 "Ability.UserFacingSimpleActivateFail.Message" → 弹提示
```

---

## 五、三种失败标签来源对比（前三个总结）

| 标签 | 谁加的 | 位置 | 配置在哪 |
|---|---|---|---|
| `IsDead` | Lyra C++ 显式 `AddTag` | `LyraGameplayAbility.cpp:359` | 无需配置（硬编码判断） |
| `Cooldown` | GAS 引擎 | `GameplayAbility.cpp:1069` | `DefaultGame.ini:25` + 冷却 GE |
| `Cost` | 引擎 **或** Lyra 自定义 Cost | 引擎 `GameplayAbility.cpp:1106` / Lyra `LyraAbilityCost_ItemTagStack.cpp:34` | `DefaultGame.ini:26` + CostGE / 技能蓝图的 AdditionalCosts |

---

## 六、一句话记住

> `Ability_ActivateFail_Cost` = **"付不起"这张小纸条**，有两条来路：
> ① 引擎 CostGE（蓝量不够）→ 引擎 `CheckCost` 加标签；
> ② Lyra 的 `AdditionalCosts`（弹药/层数）→ `ULyraAbilityCost::CheckCost` 加标签，**只有 `ItemTagStack` 这个子类会加**。
> 加完之后，和 `IsDead`/`Cooldown` 走同一条广播链路弹提示。

---

## 依据清单

- 还原工程 `LyraGameplayTags.h:23-24` / `.cpp:23` —— 声明 + 定义
- 权威源 5.6 `AbilitySystem\Abilities\LyraAbilityCost_ItemTagStack.cpp:11,13-17,19-40` —— 重复定义 + 构造函数 + CheckCost 加标签
- 权威源 5.6 `AbilitySystem\Abilities\LyraAbilityCost.h:17-60` —— Cost 基类
- 权威源 5.6 `AbilitySystem\Abilities\LyraGameplayAbility.cpp:202-276` —— CheckCost / ApplyCost 串联两条路径
- 权威源 5.6 `AbilitySystem\Abilities\LyraAbilityCost_PlayerTagStack.cpp:16-31` —— 玩家层数（不加标签）
- 权威源 5.6 `AbilitySystem\Abilities\LyraAbilityCost_InventoryItem.cpp:14-31` —— 背包物品（`#if 0` 不生效）
- 引擎 5.6 `GameplayAbility.cpp:1092-1113` —— 引擎 `CheckCost` 加标签
- 权威源 5.6 `Config\DefaultGame.ini:26` —— `ActivateFailCostTag` 配置
- 权威源 5.6 `LyraGameplayTags.h:201-203`（技能基类）—— `AdditionalCosts` 属性

**相关**：`AbilityActivateFail_Cooldown哪里调用哪里监听.md`（引擎配置套路）、`技能凭什么进入冷却_冷却GE详解.md`（GE 套路，CostGE 同理）、`AbilityActivateFail_IsDead哪里调用哪里监听.md`（广播链路）
