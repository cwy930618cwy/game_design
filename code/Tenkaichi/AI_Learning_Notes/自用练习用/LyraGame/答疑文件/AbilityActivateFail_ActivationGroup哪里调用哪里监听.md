# 逐个讲 `Ability_ActivateFail_ActivationGroup`：哪里调用、哪里监听

> 7 个 `Ability.ActivateFail.*` 的最后一个。这个标签是 **Lyra 自己加的**（不是引擎），而且是 7 个里唯一在 `CanActivateAbility()` 里直接塞的——因为它查的是 Lyra 独有的"激活组"机制。
> 一句话：**有 `Exclusive_Blocking` 技能正在跑，其他独占技能就放不出来 → 塞 `ActivationGroup` → 广播弹提示。**

---

## 一、它是谁（声明 + 定义）

还原工程 `LyraGameplayTags.h:31-32`（声明）：

```cpp
// 技能没放出来，因为它的激活组（ActivationGroup）冲突
LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_ActivateFail_ActivationGroup);
```

还原工程 `LyraGameplayTags.cpp:28`（定义）：

```cpp
UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_ActivateFail_ActivationGroup, "Ability.ActivateFail.ActivationGroup", "Ability failed to activate because of its activation group.");
```

⚠️ **这个标签不需要 ini 配置**：前几个（Cooldown/Cost/TagsBlocked/TagsMissing/Networking）都是 `DefaultGame.ini` 配 → `UAbilitySystemGlobals` 读；但 `ActivationGroup` 是 Lyra 直接用自己的标签变量 `LyraGameplayTags::Ability_ActivateFail_ActivationGroup` 加的，`DefaultGame.ini` 里没有对应项。

---

## 二、背景：Lyra 的"激活组"机制

`LyraGameplayAbility.h:57-70` 定义的枚举（三档）：

| 组 | 行为 |
|---|---|
| `Independent` | 独立，谁也不影响（默认） |
| `Exclusive_Replaceable` | 独占，但会被别的独占技能**顶掉** |
| `Exclusive_Blocking` | 独占，**挡住所有其他独占技能**（如死亡技能） |

ASC 里用 `ActivationGroupCounts` 数组记着每组当前有几个在跑（`LyraAbilitySystemComponent.cpp:437,469`），技能激活时 `AddAbilityToActivationGroup`（`:326`），结束时 `RemoveAbilityFromActivationGroup`（`:352`）。

---

## 三、哪里调用（Lyra 的 `CanActivateAbility`）

权威源 `LyraGameplayAbility.cpp:136-160`：

```cpp
bool ULyraGameplayAbility::CanActivateAbility(...) const
{
    if (!ActorInfo || !ActorInfo->AbilitySystemComponent.IsValid())
        return false;

    if (!Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags))
        return false;                                    // 先过引擎的检查（含冷却/消耗/标签）

    //@TODO Possibly remove after setting up tag relationships
    ULyraAbilitySystemComponent* LyraASC = CastChecked<ULyraAbilitySystemComponent>(ActorInfo->AbilitySystemComponent.Get());
    if (LyraASC->IsActivationGroupBlocked(ActivationGroup))
    {
        if (OptionalRelevantTags)
        {
            OptionalRelevantTags->AddTag(LyraGameplayTags::Ability_ActivateFail_ActivationGroup);   // :154
        }
        return false;
    }

    return true;
}
```

顺序：**先 `Super::CanActivateAbility()`**（这里面会走冷却、消耗、标签检查），**再查激活组**。所以如果一个技能既有冷却又被组挡住，塞的是冷却失败标签（Super 就返回 false 了），到不了组检查。

### `IsActivationGroupBlocked()` 怎么判（`LyraAbilitySystemComponent.cpp:407-430`）

```cpp
switch (Group)
{
case Independent:
    bBlocked = false;                    // 独立技能永远不会被挡
    break;

case Exclusive_Replaceable:
case Exclusive_Blocking:
    // 只要有任意一个 Exclusive_Blocking 技能在跑，这两种就被挡
    bBlocked = (ActivationGroupCounts[(uint8)ELyraAbilityActivationGroup::Exclusive_Blocking] > 0);
    break;
}
```

规则很简单：

- `Independent` → 永远放行
- `Exclusive_*` → 只要 ASC 上 `Exclusive_Blocking` 组的计数 > 0（有这种技能在跑）→ 挡住

### 经典场景：死亡技能

之前 `GA_Hero_Death资产分析.md` 讲过，死亡技能激活时会 `ChangeActivationGroup(Exclusive_Blocking)`（`.cpp:46`）。这一句一执行，ASC 上的 `Exclusive_Blocking` 计数就 > 0，于是**其他所有独占技能全部放不出来**，都塞 `ActivationGroup` 失败标签。这就是"人死了不能放技能"在激活组层面的实现。

---

## 四、加标签和换组是两回事（别混）

| 场景 | 函数 | 结果 |
|---|---|---|
| 想**激活**一个新技能，但组被挡 | `CanActivateAbility()`（`.cpp:150-156`） | 塞 `ActivationGroup` 失败标签，返回 false |
| 技能**运行中**想换组 | `CanChangeActivationGroup()` / `ChangeActivationGroup()`（`.cpp:467-518`） | 检查目标组是否被挡，不算"激活失败"，不塞失败标签 |

前者是"放不出来"，后者是"运行中改身份"。只有前者产生这个失败标签。

---

## 五、下半段：和前 6 个完全一样

```
组被挡 → OptionalRelevantTags.AddTag(ActivationGroup)  [.cpp:154]
  → return false → 激活失败
  → ASC.NotifyAbilityFailed → OnAbilityFailedToActivate
  → NativeOnAbilityFailedToActivate()                     [.cpp:102]
  → 查 FailureTagToUserFacingMessages 拿提示文字          [:109]
  → BroadcastMessage(TAG_ABILITY_SIMPLE_FAILURE_MESSAGE)  [:117]
  → 蓝图 UI 监听 "Ability.UserFacingSimpleActivateFail.Message" → 弹提示
```

---

## 六、7 个标签来源总表（全部集齐）

| 标签 | 谁加的 | 位置 | 触发条件 |
|---|---|---|---|
| `IsDead` | Lyra C++ | `.cpp:359` | 被挡 + 角色有 `Status_Death` |
| `Cooldown` | GAS 引擎 | `GameplayAbility.cpp:1069` | 冷却 GE 的标签还在身上 |
| `Cost` | 引擎 / Lyra Cost | 引擎 `:1106` / `ItemTagStack.cpp:34` | 蓝量/弹药不够 |
| `TagsBlocked` | Lyra C++ | `.cpp:407` | 4 种 blocked 判定任一命中 |
| `TagsMissing` | Lyra C++ | `.cpp:415` | 3 种 missing 命中且没被挡 |
| `Networking` | 引擎 ASC | `AbilitySystemComponent_Abilities.cpp:1753/1768` | 执行策略和机器身份不匹配 |
| `ActivationGroup` | Lyra C++ | `.cpp:154` | 有 `Exclusive_Blocking` 技能在跑 |

**记忆法**：
- **引擎加的**（3 个）：Cooldown、Cost（引擎那条）、Networking → 都是配置/网络规则
- **Lyra 加的**（4 个）：IsDead、TagsBlocked、TagsMissing、ActivationGroup → 都是 Lyra 自己的业务规则
- **7 个的下半段全部一样**：失败原因 → 广播 → 蓝图 UI 弹提示

---

## 七、一句话记住

> `Ability_ActivateFail_ActivationGroup` = **"有独占技能占着坑，你放不了"这张小纸条**。
> Lyra 在 `CanActivateAbility()` 里查 `IsActivationGroupBlocked`，有 `Exclusive_Blocking` 在跑就塞这个标签。
> 死亡技能切到 `Exclusive_Blocking` 后，其他独占技能全是这个失败原因——**7 个标签到此集齐**。

---

## 依据清单

- 还原工程 `LyraGameplayTags.h:31-32` / `.cpp:28` —— 声明 + 定义
- 权威源 5.6 `AbilitySystem\Abilities\LyraGameplayAbility.cpp:136-160` —— `CanActivateAbility()`，`:154` 加标签
- 权威源 5.6 `AbilitySystem\LyraAbilitySystemComponent.cpp:407-430` —— `IsActivationGroupBlocked()`
- 同上 `:432-480` —— `AddAbilityToActivationGroup` / `Remove` / `CancelActivationGroupAbilities`
- 权威源 5.6 `AbilitySystem\Abilities\LyraGameplayAbility.h:57-70` —— 三个组枚举定义
- 权威源 5.6 `AbilitySystem\Abilities\LyraGameplayAbility.cpp:467-518` —— `CanChangeActivationGroup` / `ChangeActivationGroup`
- 权威源 5.6 `AbilitySystem\Abilities\LyraGameplayAbility.cpp:102-134` —— 共用的广播中转

**相关**：`AbilityActivateFail_IsDead哪里调用哪里监听.md`（第一个标签）、`GA_Hero_Death资产分析.md`（死亡技能切 Exclusive_Blocking 的场景）、`LyraGameplayAbility_h这个文件干嘛的.md`（激活组枚举出处）
