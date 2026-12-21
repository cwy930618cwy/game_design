# 逐个讲 `Ability_ActivateFail_TagsMissing`：哪里调用、哪里监听

> 7 个 `Ability.ActivateFail.*` 里的第五个。和 `TagsBlocked` 是**同一个函数的兄弟分支**——一个管"被挡"，一个管"缺标签"。
> 一句话：**技能要求的标签角色没有 → 塞 `TagsMissing` → 走同一条广播链路弹提示。**

---

## 一、它是谁（声明 + 定义）

还原工程 `LyraGameplayTags.h:27-28`（声明）：

```cpp
// 技能没放出来，因为缺少必需的 Tags
LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_ActivateFail_TagsMissing);
```

还原工程 `LyraGameplayTags.cpp:26`（定义）：

```cpp
UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_ActivateFail_TagsMissing, "Ability.ActivateFail.TagsMissing", "Ability failed to activate because tags are missing.");
```

配置：`DefaultGame.ini:29` → `ActivateFailTagsMissingTag=(TagName="Ability.ActivateFail.TagsMissing")`，启动时同步进 `UAbilitySystemGlobals::ActivateFailTagsMissingTag`（`AbilitySystemGlobals.cpp:349,367`）。套路和 Cooldown/Cost/TagsBlocked 一样。

---

## 二、哪里调用（和 TagsBlocked 同一个函数）

权威源 `LyraGameplayAbility.cpp:316-421` 的 `DoesAbilitySatisfyTagRequirements()`。上次讲 `TagsBlocked` 时读过，这次看**另一半**——`bMissing` 分支。

### 函数开头取标签（`:323-325`）

```cpp
const FGameplayTag& BlockedTag = AbilitySystemGlobals.ActivateFailTagsBlockedTag;   // :324
const FGameplayTag& MissingTag = AbilitySystemGlobals.ActivateFailTagsMissingTag;   // :325
```

`MissingTag` 就是 `Ability.ActivateFail.TagsMissing`（ini 配的）。

### 3 种"缺标签"的判定（都会让 `bMissing = true`）

| # | 判定 | 代码位置 | 意思 |
|---|---|---|---|
| 1 | `!HasAll(AllRequiredTags)` | `:365-368` | 角色身上的标签没有覆盖技能要求的所有标签 |
| 2 | `!SourceTags->HasAll(SourceRequiredTags)` | `:380-383` | 来源标签缺 |
| 3 | `!TargetTags->HasAll(TargetRequiredTags)` | `:396-399` | 目标标签缺 |

第 1 条的 `AllRequiredTags` 和 `AllBlockedTags` 是"一对"——同样由两步拼出来（`AllBlockedTags从哪来.md` 讲过）：

```cpp
AllRequiredTags = ActivationRequiredTags;                      // :337 技能蓝图配的
LyraASC->GetAdditionalActivationTagRequirements(GetAssetTags(), AllRequiredTags, AllBlockedTags);  // :343 PawnData 标签关系表追加
```

判定第 1 条前先拿角色身上的标签：

```cpp
AbilitySystemComponent.GetOwnedGameplayTags(AbilitySystemComponentTags);   // :352

if (!AbilitySystemComponentTags.HasAll(AllRequiredTags))                   // :365
{
    bMissing = true;
}
```

`HasAll` = "要求的标签我全都有"，取反就是"缺了至少一个"。

### 统一加标签（`:411-417`）

```cpp
if (bMissing)
{
    if (OptionalRelevantTags && MissingTag.IsValid())
    {
        OptionalRelevantTags->AddTag(MissingTag);   // :415 ← TagsMissing 在这里加
    }
    return false;
}
```

和 `TagsBlocked` 的 `:403-410` 是**并列的 if 块**。

---

## 三、和 TagsBlocked 的关键区别：互斥且有优先级

```
if (bBlocked) { AddTag(TagsBlocked); return false; }   // :403-410 先判
if (bMissing) { AddTag(TagsMissing); return false; }   // :411-417 后判
```

**两个 if 是顺序执行的**：`bBlocked` 命中就直接 `return false`，后面的 `bMissing` 块根本走不到。

所以：

- 一个技能如果**既被挡又缺标签**，失败原因里**只有 `TagsBlocked`**，不会有 `TagsMissing`。
- 想看到 `TagsMissing`，必须 `bBlocked == false` 且 `bMissing == true`。

> 这和 `IsDead` 不同——`IsDead` 是伴生标签（塞它的分支必然也塞 `TagsBlocked`）；`TagsMissing` 是**互斥**的，被挡了就轮不到它。

---

## 四、和引擎原版的区别

引擎原版 `GameplayAbility.cpp:345-371` 的 `CheckForRequired` lambda：

```cpp
auto CheckForRequired = [&](const FGameplayTagContainer& TagsToCheck, const FGameplayTagContainer& RequiredTags)
{
    if (RequiredTags.IsEmpty() || TagsToCheck.HasAll(RequiredTags))
        return;                                              // 不缺 → 返回

    if (OptionalRelevantTags)
    {
        if (!bMissing)
        {
            const FGameplayTag& MissingTag = AbilitySystemGlobals.ActivateFailTagsMissingTag;
            OptionalRelevantTags->AddTag(MissingTag);        // :360-362 加通用标签
        }

        FGameplayTagContainer MissingTags = RequiredTags;
        MissingTags.RemoveTags(TagsToCheck.GetGameplayTagParents());
        OptionalRelevantTags->AppendTags(MissingTags);       // :365-367 把"具体缺哪些"也塞进去
    }
    bMissing = true;
};
```

调用点：`:386`（角色标签 vs `ActivationRequiredTags`）、`:389`（Source）、`:392`（Target）。

Lyra 重写版：

- **不塞具体缺的标签**，只塞一个通用 `TagsMissing`
- 但多了 `AllRequiredTags` 扩展（PawnData 标签关系表）

所以想查 Lyra 里"具体缺哪个 tag"，得自己看 `AllRequiredTags` 和角色身上的标签做差集。

---

## 五、下半段：和前四个完全一样

```
缺标签 → OptionalRelevantTags.AddTag(TagsMissing)
  → return false → 激活失败
  → ASC.OnAbilityFailed(FailureReason)
  → LyraGameplayAbility::NativeOnAbilityFailedToActivate()  [.cpp:102]
  → 查 FailureTagToUserFacingMessages 拿提示文字  [:109]
  → BroadcastMessage(TAG_ABILITY_SIMPLE_FAILURE_MESSAGE)    [:117]
  → 蓝图 UI 监听 "Ability.UserFacingSimpleActivateFail.Message" → 弹提示
```

---

## 六、前五个标签来源对比（更新版）

| 标签 | 谁加的 | 位置 | 触发条件 |
|---|---|---|---|
| `IsDead` | Lyra C++ | `.cpp:359` | 被挡 + 角色有 `Status_Death`（伴生 TagsBlocked） |
| `Cooldown` | GAS 引擎 | 引擎 `GameplayAbility.cpp:1069` | 角色身上有冷却 GE 的 Granted Tags |
| `Cost` | 引擎 / Lyra Cost | 引擎 `:1106` / `LyraAbilityCost_ItemTagStack.cpp:34` | 蓝量/弹药不够 |
| `TagsBlocked` | Lyra C++ | `.cpp:407` | 4 种 blocked 判定任一命中（优先级高） |
| `TagsMissing` | Lyra C++ | `.cpp:415` | 3 种 missing 判定任一命中，且**没有被挡** |

---

## 七、一句话记住

> `Ability_ActivateFail_TagsMissing` = **"缺技能要求的标签"这张小纸条**。
> 3 种缺法（角色标签 / 来源 / 目标）汇到 `DoesAbilitySatisfyTagRequirements()` 的 `bMissing`，在 `:415` 塞 `TagsMissing`。
> **它和 `TagsBlocked` 互斥且被挡优先**——既被挡又缺标签时只有 `TagsBlocked`，轮不到它。

---

## 依据清单

- 还原工程 `LyraGameplayTags.h:27-28` / `.cpp:26` —— 声明 + 定义
- 权威源 5.6 `Config\DefaultGame.ini:29` —— `ActivateFailTagsMissingTag` 配置
- 权威源 5.6 `AbilitySystem\Abilities\LyraGameplayAbility.cpp:316-421` —— `DoesAbilitySatisfyTagRequirements()`（`:325` 取标签、`:337/343` AllRequiredTags 来源、`:365/380/396` 三种判定、`:403-410` Blocked 优先、`:411-417` Missing 分支）
- 引擎 5.6 `GameplayAbility.cpp:345-371,386-393` —— 引擎原版 `CheckForRequired` lambda 对比
- 引擎 5.6 `AbilitySystemGlobals.cpp:349,367` —— 配置同步

**相关**：`AbilityActivateFail_TagsBlocked哪里调用哪里监听.md`（同一个函数的兄弟分支 + 优先级）、`AllBlockedTags从哪来.md`（AllRequiredTags 的同款来源）、`AbilityActivateFail_IsDead哪里调用哪里监听.md`（伴生标签对比）
