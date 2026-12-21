# 逐个讲 `Ability_ActivateFail_TagsBlocked`：哪里调用、哪里监听

> 7 个 `Ability.ActivateFail.*` 里的第四个。这个标签的**特殊之处**：它和 `IsDead` 在**同一个函数**里加——`DoesAbilitySatisfyTagRequirements()`。
> 一句话：**技能被"禁止标签"挡住 → Lyra 重写版统一塞 `TagsBlocked`（如果原因是死亡，还会额外塞 `IsDead`）→ 走同一条广播链路弹提示。**

---

## 一、它是谁（声明 + 定义）

还原工程 `LyraGameplayTags.h:25-26`（声明）：

```cpp
// 技能没放出来，因为有 BlockTags 挡住了
LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_ActivateFail_TagsBlocked);
```

还原工程 `LyraGameplayTags.cpp:25`（定义）：

```cpp
UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_ActivateFail_TagsBlocked, "Ability.ActivateFail.TagsBlocked", "Ability failed to activate because tags are blocking it.");
```

配置：`DefaultGame.ini:28` → `ActivateFailTagsBlockedTag=(TagName="Ability.ActivateFail.TagsBlocked")`，启动时同步进 `UAbilitySystemGlobals::ActivateFailTagsBlockedTag`（`AbilitySystemGlobals.cpp:348,367`）。套路和 Cooldown/Cost 一样。

---

## 二、哪里调用（Lyra 重写版，重点）

权威源 `LyraGameplayAbility.cpp:316-421` 的 `DoesAbilitySatisfyTagRequirements()`——**完整读一遍这个函数**，因为 `IsDead` 和 `TagsBlocked` 都在这里产生。

### 函数结构

```cpp
bool ULyraGameplayAbility::DoesAbilitySatisfyTagRequirements(...) const
{
    // Specialized version to handle death exclusion and AbilityTags expansion via ASC
    bool bBlocked = false;
    bool bMissing = false;

    const FGameplayTag& BlockedTag = AbilitySystemGlobals.ActivateFailTagsBlockedTag;   // :324
    const FGameplayTag& MissingTag = AbilitySystemGlobals.ActivateFailTagsMissingTag;   // :325
    ...
```

### 4 种"被挡住"的判定（都会让 `bBlocked = true`）

| # | 判定 | 代码位置 | 意思 |
|---|---|---|---|
| 1 | `AreAbilityTagsBlocked(GetAssetTags())` | `:328-331` | ASC 全局 blocked 列表挡住了技能的 AssetTags |
| 2 | `HasAny(AllBlockedTags)` | `:354-363` | 角色身上的标签命中了技能的禁止标签（含死亡特判） |
| 3 | `SourceTags->HasAny(SourceBlockedTags)` | `:371-385` | 来源标签被挡 |
| 4 | `TargetTags->HasAny(TargetBlockedTags)` | `:387-401` | 目标标签被挡 |

其中第 2 条的 `AllBlockedTags` 就是之前 `AllBlockedTags从哪来.md` 讲的那套（技能自己的 `ActivationBlockedTags` + PawnData 标签关系表追加）。

### 死亡特判（和 IsDead 的交汇点）

```cpp
if (AbilitySystemComponentTags.HasAny(AllBlockedTags))
{
    if (OptionalRelevantTags && AbilitySystemComponentTags.HasTag(LyraGameplayTags::Status_Death))
    {
        // If player is dead and was rejected due to blocking tags, give that feedback
        OptionalRelevantTags->AddTag(LyraGameplayTags::Ability_ActivateFail_IsDead);   // :359
    }
    bBlocked = true;
}
```

**角色死了且被挡 → 先塞 `IsDead`，然后 `bBlocked = true`**。

### 统一加标签（`:403-410`）

```cpp
if (bBlocked)
{
    if (OptionalRelevantTags && BlockedTag.IsValid())
    {
        OptionalRelevantTags->AddTag(BlockedTag);   // :407 ← TagsBlocked 在这里加
    }
    return false;
}
```

**关键**：不管上面 4 种挡法的哪一种让 `bBlocked = true`，最后都汇到这一句统一塞 `TagsBlocked`。所以：

- 人死了被挡 → 会同时塞 `IsDead` + `TagsBlocked` 两个标签
- 其他原因被挡（比如某个状态 tag 在 `ActivationBlockedTags` 里）→ 只塞 `TagsBlocked`

---

## 三、和引擎原版的区别

引擎原版 `GameplayAbility.cpp:320-409` 用的是 `CheckForBlocked` lambda，在命中时就地塞 BlockedTag（`:334-335`），还会 `AppendMatchingTags` 把**具体是哪几个标签挡的**也塞进去（`:339`）。

Lyra 重写版（`:316-421`）简化了：

- 不加"具体挡住的标签"，只塞一个通用 `TagsBlocked`
- 但多加了死亡特判（塞 `IsDead`）和标签关系表扩展（`AllBlockedTags`）

所以想查 Lyra 里"具体哪个 tag 挡的"，`OptionalRelevantTags` 里没有——得自己看 `AllBlockedTags` 和角色身上的标签比对。

---

## 四、下半段：和前三个完全一样

```
被挡 → OptionalRelevantTags.AddTag(TagsBlocked) [+ 可能 AddTag(IsDead)]
  → return false → 激活失败
  → ASC.OnAbilityFailed(FailureReason)
  → LyraGameplayAbility::NativeOnAbilityFailedToActivate()  [.cpp:102]
  → 查 FailureTagToUserFacingMessages 拿提示文字  [:109]
  → BroadcastMessage(TAG_ABILITY_SIMPLE_FAILURE_MESSAGE)    [:117]
  → 蓝图 UI 监听 "Ability.UserFacingSimpleActivateFail.Message" → 弹提示
```

---

## 五、前四个标签来源对比（更新版）

| 标签 | 谁加的 | 位置 | 触发条件 |
|---|---|---|---|
| `IsDead` | Lyra C++ | `.cpp:359` | 被挡 + 角色有 `Status_Death` |
| `Cooldown` | GAS 引擎 | 引擎 `GameplayAbility.cpp:1069` | 角色身上有冷却 GE 的 Granted Tags |
| `Cost` | 引擎 / Lyra Cost | 引擎 `:1106` / `LyraAbilityCost_ItemTagStack.cpp:34` | 蓝量/弹药不够 |
| `TagsBlocked` | Lyra C++ | `.cpp:407` | 4 种 blocked 判定任一命中 |

**注意 `IsDead` 和 `TagsBlocked` 是"伴生"关系**：塞 `IsDead` 的那个分支必然也把 `bBlocked` 设为 true，紧接着就会塞 `TagsBlocked`。所以死亡失败时失败原因容器里两个标签都有。

---

## 六、一句话记住

> `Ability_ActivateFail_TagsBlocked` = **"被禁止标签挡住"这张小纸条**。
> 4 种挡法（ASC 全局 / 技能禁止标签 / 来源标签 / 目标标签）汇到 `DoesAbilitySatisfyTagRequirements()` 的 `bBlocked`，最后在 `:407` 统一塞 `TagsBlocked`。
> **死亡被挡时它和 `IsDead` 一起出现**；其他挡法只有它自己。

---

## 依据清单

- 还原工程 `LyraGameplayTags.h:25-26` / `.cpp:25` —— 声明 + 定义
- 权威源 5.6 `Config\DefaultGame.ini:28` —— `ActivateFailTagsBlockedTag` 配置
- 权威源 5.6 `AbilitySystem\Abilities\LyraGameplayAbility.cpp:316-421` —— `DoesAbilitySatisfyTagRequirements()` 全部逻辑（`:324` 取标签、`:328/354/371/387` 四种判定、`:359` IsDead、`:407` TagsBlocked）
- 引擎 5.6 `GameplayAbility.cpp:320-409` —— 引擎原版 `CheckForBlocked` lambda 对比
- 引擎 5.6 `AbilitySystemGlobals.cpp:348,367` —— 配置同步

**相关**：`AbilityActivateFail_IsDead哪里调用哪里监听.md`（同一个函数的伴生标签）、`AllBlockedTags从哪来.md`（判定 2 的标签容器来源）、`怎么查谁配置了属性.md`（去哪找配了禁止标签的技能/PawnData）
