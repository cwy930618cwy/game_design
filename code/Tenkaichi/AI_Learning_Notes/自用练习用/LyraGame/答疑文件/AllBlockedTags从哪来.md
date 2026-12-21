# `AllBlockedTags` 从哪来

> 承接 `AbilityActivateFail_IsDead哪里调用哪里监听.md` 里 `:354` 的 `HasAny(AllBlockedTags)`。
> 先纠正一个说法：**它不是"一个标签"，是一个 `FGameplayTagContainer`（一堆标签的容器）**，由两步拼出来。

---

## 一、两步组装（权威源 `LyraGameplayAbility.cpp:334-344`）

```cpp
static FGameplayTagContainer AllRequiredTags;
static FGameplayTagContainer AllBlockedTags;

AllRequiredTags = ActivationRequiredTags;
AllBlockedTags = ActivationBlockedTags;          // ① 技能自己配的

// Expand our ability tags to add additional required/blocked tags
if (LyraASC)
{
    LyraASC->GetAdditionalActivationTagRequirements(GetAssetTags(), AllRequiredTags, AllBlockedTags); // ② 再追加
}
```

| 步骤 | 代码 | 来源 |
|---|---|---|
| ① 基础 | `AllBlockedTags = ActivationBlockedTags` | 技能蓝图里配的属性 |
| ② 扩展 | `GetAdditionalActivationTagRequirements(...)` | PawnData 里的标签关系表 |

---

## 二、① 技能自己的 `ActivationBlockedTags`

这是 GAS 基类 `UGameplayAbility` 的属性，引擎 `GameplayAbility.h:773-775`：

```cpp
/** This ability is blocked if the activating actor/component has any of these tags */
UPROPERTY(EditDefaultsOnly, Category = Tags, meta=(Categories="OwnedTagsCategory"))
FGameplayTagContainer ActivationBlockedTags;
```

**在技能蓝图里配**，意思是：角色身上只要有这里任意一个标签，这个技能就不许放。

---

## 三、② 标签关系表追加

`LyraAbilitySystemComponent.cpp:379-385` 转给 `TagRelationshipMapping`：

```cpp
void ULyraAbilitySystemComponent::GetAdditionalActivationTagRequirements(const FGameplayTagContainer& AbilityTags, FGameplayTagContainer& OutActivationRequired, FGameplayTagContainer& OutActivationBlocked) const
{
    if (TagRelationshipMapping)
    {
        TagRelationshipMapping->GetRequiredAndBlockedActivationTags(AbilityTags, &OutActivationRequired, &OutActivationBlocked);
    }
}
```

再到 `LyraAbilityTagRelationshipMapping.cpp:28-46`：遍历表里每一行，如果技能的 `AssetTags` 命中该行的 `AbilityTag`，就把那行的 `ActivationBlockedTags` 追加进来。

```cpp
for (int32 i = 0; i < AbilityTagRelationships.Num(); i++)
{
    const FLyraAbilityTagRelationship& Tags = AbilityTagRelationships[i];
    if (AbilityTags.HasTag(Tags.AbilityTag))
    {
        if (OutActivationBlocked)
        {
            OutActivationBlocked->AppendTags(Tags.ActivationBlockedTags);
        }
    }
}
```

表里字段定义在 `LyraAbilityTagRelationshipMapping.h:30-36`（`ActivationRequiredTags` / `ActivationBlockedTags` 两个容器）。

**这张表从哪来**：`LyraPawnExtensionComponent.cpp:146`：

```cpp
InASC->SetTagRelationshipMapping(PawnData->TagRelationshipMapping);
```

即 `PawnData`（`LyraPawnData.h:44-45`）里配的一个 DataAsset 引用。

---

## 四、完整来源链

```
技能蓝图 → ActivationBlockedTags ─────────────┐
                                              ├→ AllBlockedTags
PawnData → TagRelationshipMapping(DataAsset)   │
  → 命中 AssetTags 那行的 ActivationBlockedTags ┘
```

之后 `AbilitySystemComponentTags.HasAny(AllBlockedTags)`（`:354`）就是拿"角色身上现有的标签"去比对这个合并结果。

所以 `Status_Death` 只要出现在①或②任一处，人一死技能就被挡，接着才走 `:356-359` 的特判，塞进 `Ability_ActivateFail_IsDead`：

```cpp
if (AbilitySystemComponentTags.HasAny(AllBlockedTags))
{
    if (OptionalRelevantTags && AbilitySystemComponentTags.HasTag(LyraGameplayTags::Status_Death))
    {
        OptionalRelevantTags->AddTag(LyraGameplayTags::Ability_ActivateFail_IsDead);
    }

    bBlocked = true;
}
```

> 补充：虽然写成 `static`，但每次进函数都会 `AllBlockedTags = ActivationBlockedTags` 重置，不会跨技能把标签越攒越多。

---

## 五、一句话记住

> `AllBlockedTags` = **技能自己配的禁止标签 + PawnData 标签关系表按 AssetTags 追加的禁止标签**。
> 前者在技能蓝图，后者在 DataAsset；合并后拿角色身上的标签做 `HasAny`，命中就是"被挡住"。

---

## 依据清单

- 权威源 5.6 `AbilitySystem\Abilities\LyraGameplayAbility.cpp:334-344` —— 两步组装
- 引擎 5.6 `Plugins\Runtime\GameplayAbilities\...\Public\Abilities\GameplayAbility.h:773-775` —— 基类属性 `ActivationBlockedTags`
- 权威源 5.6 `AbilitySystem\LyraAbilitySystemComponent.cpp:379-385` —— 转调标签关系表
- 权威源 5.6 `AbilitySystem\LyraAbilityTagRelationshipMapping.cpp:28-46` —— 按 `AssetTags` 命中追加
- 权威源 5.6 `AbilitySystem\LyraAbilityTagRelationshipMapping.h:30-36` —— 表字段定义
- 权威源 5.6 `Character\LyraPawnExtensionComponent.cpp:146` —— 从 PawnData 设置 Mapping
- 权威源 5.6 `Character\LyraPawnData.h:44-45` —— PawnData 里的 `TagRelationshipMapping` 属性

**相关**：`AbilityActivateFail_IsDead哪里调用哪里监听.md`（这个容器用在哪、失败标签怎么传到 UI）
