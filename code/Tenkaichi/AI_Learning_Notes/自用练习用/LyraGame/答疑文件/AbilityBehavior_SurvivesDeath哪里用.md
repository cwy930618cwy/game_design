# 逐个讲 `Ability_Behavior_SurvivesDeath`：哪里用

> 从第 8 个开始，性质变了——前 7 个 `Ability_ActivateFail_*` 是**失败原因标签**，这个是**行为标签**（Ability.Behavior.*）。
> 一句话：**带这个标签的技能，在"死亡/重置清空技能"时不会被取消**。它是技能身上的一张"免死金牌"。

---

## 一、它是谁（声明 + 定义）

还原工程 `LyraGameplayTags.h:34-35`（声明）：

```cpp
// 行为标签：带这个标签的技能，角色死亡时**不会**被取消
LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Behavior_SurvivesDeath);
```

还原工程 `LyraGameplayTags.cpp:29`（定义）：

```cpp
UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Behavior_SurvivesDeath, "Ability.Behavior.SurvivesDeath", "An ability with this type tag should not be canceled due to death.");
```

注意命名空间路径是 `Ability.Behavior.*`，不是 `Ability.ActivateFail.*`——**它不表示失败，表示一种行为约定**。用法上也完全不同：前 7 个是"塞进失败原因容器"，这个是"作为过滤条件传给 `CancelAbilities`"。

---

## 二、哪里用（3 处，都是"清空技能时放过它"）

### ① 死亡技能（最典型）

权威源 `LyraGameplayAbility_Death.cpp:32-42`：

```cpp
void ULyraGameplayAbility_Death::ActivateAbility(...) override
{
    ULyraAbilitySystemComponent* LyraASC = CastChecked<ULyraAbilitySystemComponent>(...);

    FGameplayTagContainer AbilityTypesToIgnore;
    AbilityTypesToIgnore.AddTag(LyraGameplayTags::Ability_Behavior_SurvivesDeath);

    // Cancel all abilities and block others from starting.
    LyraASC->CancelAbilities(nullptr, &AbilityTypesToIgnore, this);
    ...
}
```

**人死的时候，取消所有正在跑的技能，但放过带 `SurvivesDeath` 的那些**。这就是标签名字的由来——"在死亡中存活下来的技能"。

### ② 重置技能

权威源 `LyraGameplayAbility_Reset.cpp:32-38`：

```cpp
FGameplayTagContainer AbilityTypesToIgnore;
AbilityTypesToIgnore.AddTag(LyraGameplayTags::Ability_Behavior_SurvivesDeath);
LyraASC->CancelAbilities(nullptr, &AbilityTypesToIgnore, this);
```

复活/重置时也要清空技能，同样放过带这个标签的。

### ③ Pawn 反初始化（角色销毁/unpossess）

权威源 `LyraPawnExtensionComponent.cpp:160-168`：

```cpp
if (AbilitySystemComponent->GetAvatarActor() == GetOwner())
{
    FGameplayTagContainer AbilityTypesToIgnore;
    AbilityTypesToIgnore.AddTag(LyraGameplayTags::Ability_Behavior_SurvivesDeath);

    AbilitySystemComponent->CancelAbilities(nullptr, &AbilityTypesToIgnore);
    AbilitySystemComponent->ClearAbilityInput();
    AbilitySystemComponent->RemoveAllGameplayCues();
}
```

角色卸载时清技能，也放过它。

**三处套路完全一样**：构造一个 `AbilityTypesToIgnore` 容器，塞进 `SurvivesDeath`，传给 `CancelAbilities` 的第二个参数。

---

## 三、底层机制：`CancelAbilities` 的 `WithoutTags` 参数

引擎 `AbilitySystemComponent_Abilities.cpp:1305-1324`：

```cpp
void UAbilitySystemComponent::CancelAbilities(const FGameplayTagContainer* WithTags, const FGameplayTagContainer* WithoutTags, UGameplayAbility* Ignore)
{
    for (FGameplayAbilitySpec& Spec : ActivatableAbilities.Items)
    {
        if (!Spec.IsActive() || Spec.Ability == nullptr)
            continue;

        const FGameplayTagContainer& AbilityTags = Spec.Ability->GetAssetTags();
        bool WithTagPass = (!WithTags || AbilityTags.HasAny(*WithTags));           // 有 WithTags 里任意一个才取消
        bool WithoutTagPass = (!WithoutTags || !AbilityTags.HasAny(*WithoutTags)); // 有 WithoutTags 里任意一个就不取消

        if (WithTagPass && WithoutTagPass)
        {
            CancelAbilitySpec(Spec, Ignore);
        }
    }
}
```

三个参数：

| 参数 | 作用 |
|---|---|
| `WithTags` | 只取消**带**这些标签的技能（nullptr = 不筛选，全部候选） |
| `WithoutTags` | **排除**带这些标签的技能（有就不取消） |
| `Ignore` | 额外排除某个具体技能实例（防止取消自己） |

Lyra 三处调用都是 `CancelAbilities(nullptr, &AbilityTypesToIgnore, ...)`——第一个传 `nullptr`（不限定要取消谁），第二个传 `SurvivesDeath`（排除带这个标签的）。

**关键**：过滤用的是技能的 **`GetAssetTags()`**（技能蓝图上配的 AbilityTags）。所以想让一个技能"刀枪不入"，就在它的蓝图 AbilityTags 里加上 `Ability.Behavior.SurvivesDeath`。

---

## 四、和"免死金牌"配套的两个细节

### 1. 标签本身不会自动生效

引擎不会因为你给技能打上 `SurvivesDeath` 就自动保护它——**必须有代码主动把它传给 `CancelAbilities` 的 `WithoutTags`**。Lyra 在死亡/重置/反初始化三处写了，所以生效。你自己的项目如果写了新的"清空技能"逻辑，也得照这个套路传，否则标签白打。

### 2. 和 `bAutoStartDeath` 配合

死亡技能自己调 `CancelAbilities` 时第三个参数传了 `this`（`:42`），确保不取消自己。而它自己带的是 `Ability.Type.StatusChange.Death`（见 `GA_Hero_Death资产分析.md`），不是 `SurvivesDeath`——所以保护机制对死亡技能本身没影响，靠 `Ignore` 参数排除。

---

## 五、和前 7 个失败标签对比（性质不同）

| | `Ability_ActivateFail_*`（7 个） | `Ability_Behavior_SurvivesDeath` |
|---|---|---|
| 命名空间 | `Ability.ActivateFail.*` | `Ability.Behavior.*` |
| 语义 | 技能**为什么没放出来** | 技能**一种行为约定** |
| 用在哪 | 塞进 `OptionalRelevantTags`（失败原因） | 塞进 `AbilityTypesToIgnore`（过滤条件） |
| 谁消费 | `NativeOnAbilityFailedToActivate` → 广播 UI | `CancelAbilities` 的 `WithoutTags` 参数 |
| 打在谁身上 | 打在**失败原因容器**上（临时） | 打在**技能蓝图的 AbilityTags**上（持久配置） |

---

## 六、一句话记住

> `Ability_Behavior_SurvivesDeath` = **技能身上的"免死金牌"**。
> 在技能蓝图的 AbilityTags 里打上它 → 死亡/重置/角色销毁时 `CancelAbilities` 会放过这个技能。
> 机制是 `CancelAbilities` 的 `WithoutTags` 参数过滤 `GetAssetTags()`，Lyra 在三处（Death/Reset/PawnExtension）主动传了它。

---

## 依据清单

- 还原工程 `LyraGameplayTags.h:34-35` / `.cpp:29` —— 声明 + 定义
- 权威源 5.6 `AbilitySystem\Abilities\LyraGameplayAbility_Death.cpp:32-42` —— 死亡技能里的使用
- 权威源 5.6 `AbilitySystem\Abilities\LyraGameplayAbility_Reset.cpp:32-38` —— 重置技能里的使用
- 权威源 5.6 `Character\LyraPawnExtensionComponent.cpp:160-168` —— Pawn 反初始化里的使用
- 引擎 5.6 `AbilitySystemComponent_Abilities.cpp:1305-1324` —— `CancelAbilities` 的 `WithTags`/`WithoutTags`/`Ignore` 过滤逻辑

**相关**：`GA_Hero_Death资产分析.md`（死亡技能如何取消其他技能）、`AbilityActivateFail_IsDead哪里调用哪里监听.md`（前 7 个失败标签的对比）、`怎么查谁配置了属性.md`（怎么给技能蓝图打 AbilityTags）
