# 逐个讲 `Ability_ActivateFail_Cooldown`：哪里调用、哪里监听

> 7 个 `Ability.ActivateFail.*` 里的第二个。和上一个 `IsDead` 是**两种来源**：
> `IsDead` 是 Lyra 自己在 C++ 里 `AddTag`；`Cooldown` 是 **GAS 引擎层加的，Lyra 只负责在 ini 里配标签**。
> 一句话：**技能还在冷却 → 引擎往失败原因里塞 `Ability.ActivateFail.Cooldown` → 走同一条广播链路给 UI 弹提示。**

---

## 一、它是谁（声明 + 定义）

还原工程 `LyraGameplayTags.h:21-22`（声明）：

```cpp
// 技能没放出来，因为还在冷却中
LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_ActivateFail_Cooldown);
```

还原工程 `LyraGameplayTags.cpp:22`（定义）：

```cpp
// Ability.ActivateFail.Cooldown 技能没放出来，因为还在冷却中
UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_ActivateFail_Cooldown, "Ability.ActivateFail.Cooldown", "Ability failed to activate because it is on cool down.");
```

---

## 二、关键区别：这个标签是"配出来的"，不是"写出来的"

`IsDead` 在 Lyra 的 `LyraGameplayAbility.cpp:359` 里有明确的 `AddTag` 代码。但 `Cooldown` 在**整个 Lyra 源码里搜不到一行 `AddTag(Ability_ActivateFail_Cooldown)`**——它的添加方在 GAS 引擎里。

### 第一步：Lyra 在 ini 里告诉引擎"用哪个标签表示冷却失败"

权威源 `Config\DefaultGame.ini:25`：

```ini
ActivateFailCooldownTag=(TagName="Ability.ActivateFail.Cooldown")
```

这是 GAS 的 Project Settings（`UGameplayAbilitiesDeveloperSettings`，引擎 `GameplayAbilitiesDeveloperSettings.h:83-84` 的 `ActivateFailCooldownTag` 字段）。

### 第二步：启动时同步进 `UAbilitySystemGlobals`

引擎 `AbilitySystemGlobals.cpp:342-367`：

```cpp
UGameplayAbilitiesDeveloperSettings* DeveloperSettings = GetMutableDefault<UGameplayAbilitiesDeveloperSettings>();

bUpgraded |= SyncTag(DeveloperSettings->ActivateFailCooldownTag, ActivateFailCooldownTag);
// ...
// 把 DeveloperSettings 的值同步回 Globals，这样 UAbilitySystemGlobals::Get().ActivateFailCooldownTag 就能用
SyncTag(ActivateFailCooldownTag, DeveloperSettings->ActivateFailCooldownTag);
```

所以 `UAbilitySystemGlobals::Get().ActivateFailCooldownTag` 就等于 ini 配的那个 tag。

---

## 三、哪里调用（引擎加标签的地方）

引擎 `Abilities\GameplayAbility.cpp:1050-1081`，`UGameplayAbility::CheckCooldown()`：

```cpp
bool UGameplayAbility::CheckCooldown(...) const
{
    const FGameplayTagContainer* CooldownTags = GetCooldownTags();
    if (CooldownTags && !CooldownTags->IsEmpty())
    {
        if (UAbilitySystemComponent* AbilitySystemComponent = ActorInfo->AbilitySystemComponent.Get())
        {
            if (AbilitySystemComponent->HasAnyMatchingGameplayTags(*CooldownTags))
            {
                if (OptionalRelevantTags)
                {
                    const FGameplayTag& FailCooldownTag = UAbilitySystemGlobals::Get().ActivateFailCooldownTag;
                    if (FailCooldownTag.IsValid())
                    {
                        OptionalRelevantTags->AddTag(FailCooldownTag);   // ← 就是这里加的
                    }

                    // Let the caller know which tags were blocking
                    OptionalRelevantTags->AppendMatchingTags(AbilitySystemComponent->GetOwnedGameplayTags(), *CooldownTags);
                }
                return false;
            }
        }
    }
    return true;
}
```

逻辑：

1. 技能配了 `CooldownTags`（一般来自冷却 GE 授予的 tag）
2. 角色身上有其中任意一个（`HasAnyMatchingGameplayTags`）→ 说明还在冷却
3. 往 `OptionalRelevantTags` 塞 `ActivateFailCooldownTag`（= ini 配的 `Ability.ActivateFail.Cooldown`）
4. 顺便把具体是哪几个冷却 tag 挡住的一并塞进去
5. `return false` → 技能激活失败

**注意**：这是 `UGameplayAbility`（引擎基类）的函数，不是 Lyra 的 `ULyraGameplayAbility`。Lyra 的 `CanActivateAbility()` 会先调 `Super::CanActivateAbility()`（`.cpp:143`），父类内部就走了 `CheckCooldown`，所以冷却失败在 Lyra 技能里照样生效。

---

## 四、失败原因往哪走（和 IsDead 完全同一条路）

```
技能在冷却
  → UGameplayAbility::CheckCooldown()        [引擎 GameplayAbility.cpp:1050]
  → OptionalRelevantTags.AddTag(Cooldown)    [:1069]
  → 返回 false → 激活失败
  → ASC.OnAbilityFailed(FailureReason)
  → LyraGameplayAbility::NativeOnAbilityFailedToActivate()  [LyraGameplayAbility.cpp:102]
  → 查 FailureTagToUserFacingMessages 拿提示文字  [:109]
  → BroadcastMessage(TAG_ABILITY_SIMPLE_FAILURE_MESSAGE)    [:117]
  → 蓝图 UI 监听 "Ability.UserFacingSimpleActivateFail.Message" → 弹提示
```

中转站和监听方跟 `IsDead` 那份**完全一样**（`NativeOnAbilityFailedToActivate` → 广播 → 蓝图 UI 监听）。区别只在"标签是谁塞进失败原因的"：

| 标签 | 谁塞进失败原因 | 位置 |
|---|---|---|
| `IsDead` | Lyra 自己的 C++ | `LyraGameplayAbility.cpp:359` |
| `Cooldown` | GAS 引擎（配置驱动） | 引擎 `GameplayAbility.cpp:1069` |

---

## 五、一句话记住

> `Ability_ActivateFail_Cooldown` = **"技能还在冷却"这张小纸条**。
> 它和 `IsDead` 的**下半段完全一样**（失败原因 → 广播 → UI 弹提示），只有**上半段不同**：
> 这个标签是 `DefaultGame.ini` 配好 → `UAbilitySystemGlobals` 读取 → 引擎 `CheckCooldown()` 在冷却命中时自动加的，**Lyra 源码里搜不到 AddTag 这行**。

---

## 六、顺带：剩下 4 个也是同一套路

`Cost`、`TagsBlocked`、`TagsMissing`、`Networking` 和 `Cooldown` 一样，都是 **ini 配 + 引擎加**，Lyra 源码里没有 `AddTag`：

| 标签 | ini 配置 | 引擎添加位置 |
|---|---|---|
| `Cooldown` | `DefaultGame.ini:25` | `GameplayAbility.cpp:1050-1081` `CheckCooldown` |
| `Cost` | `:26` | `GameplayAbility.cpp:1099-1105` `CheckCost` |
| `Networking` | `:27` | `AbilitySystemComponent_Abilities.cpp:1685` `InternalTryActivateAbility` |
| `TagsBlocked` | `:28` | `GameplayAbility.cpp:334-335` `DoesAbilitySatisfyTagRequirements` |
| `TagsMissing` | `:29` | `GameplayAbility.cpp:360-362` 同上 |

> 例外：`Cost` 还有一个 Lyra 自定义类 `LyraAbilityCost_ItemTagStack.cpp:11` 自己 `UE_DEFINE_GAMEPLAY_TAG(TAG_ABILITY_FAIL_COST, "Ability.ActivateFail.Cost")` 并塞进 `FailureTag`，那是物品堆叠消耗的特殊路径，等讲到那个标签再细说。

---

## 依据清单

- 还原工程 `Source\LyraGame\LyraGameplayTags.h:21-22` / `.cpp:22` —— 声明 + 定义
- 权威源 5.6 `Config\DefaultGame.ini:25` —— `ActivateFailCooldownTag` 配置
- 引擎 5.6 `Plugins\Runtime\GameplayAbilities\...\Public\GameplayAbilitiesDeveloperSettings.h:82-84` —— 配置字段
- 引擎 5.6 `...\Private\AbilitySystemGlobals.cpp:342-367` —— 同步到 Globals
- 引擎 5.6 `...\Private\Abilities\GameplayAbility.cpp:1050-1081` —— `CheckCooldown()` 加标签
- 权威源 5.6 `AbilitySystem\Abilities\LyraGameplayAbility.cpp:102-134,143` —— 广播中转 + 调 Super

**相关**：`AbilityActivateFail_IsDead哪里调用哪里监听.md`（另一种来源 + 完整广播链路）、`LyraGameplayAbility_h这个文件干嘛的.md`（技能基类总览）
