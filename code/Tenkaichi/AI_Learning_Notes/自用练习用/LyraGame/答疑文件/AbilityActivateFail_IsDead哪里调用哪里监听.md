# 逐个讲 `Ability_ActivateFail_IsDead`：哪里调用、哪里监听

> 7 个 `Ability.ActivateFail.*` 里的第一个。先把它彻底捋清，剩下 6 个照这个套路查。
> 一句话：**这是"技能没放出来"的原因标签，判失败时塞进失败原因容器，最后广播给 UI 弹提示。**

---

## 一、它是谁（声明 + 定义）

还原工程 `Source\LyraGame\LyraGameplayTags.h:19-20`（声明）：

```cpp
// 技能没放出来，因为拥有者已经死了
LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_ActivateFail_IsDead);
```

还原工程 `Source\LyraGame\LyraGameplayTags.cpp:20-21`（定义，注册字符串路径）：

```cpp
// Ability.ActivateFail.IsDead 技能没放出来，因为拥有者已经死了
UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_ActivateFail_IsDead, "Ability.ActivateFail.IsDead", "Ability failed to activate because its owner is dead.");
```

老规矩：`.h` 声明"有这个标签"，`.cpp` 定义"它叫 `Ability.ActivateFail.IsDead`"。用的时候写 `LyraGameplayTags::Ability_ActivateFail_IsDead`。

权威源 5.6 对应 `LyraGameplayTags.h:12` / `.cpp:11`，内容一样（只是注释是英文）。

---

## 二、哪里调用（谁把它塞进失败原因）

**全权威源只有 1 处**：`AbilitySystem\Abilities\LyraGameplayAbility.cpp:359`，在 `DoesAbilitySatisfyTagRequirements()` 里。

```cpp
if (AbilitySystemComponentTags.HasAny(AllBlockedTags))
{
    if (OptionalRelevantTags && AbilitySystemComponentTags.HasTag(LyraGameplayTags::Status_Death))
    {
        // If player is dead and was rejected due to blocking tags, give that feedback
        OptionalRelevantTags->AddTag(LyraGameplayTags::Ability_ActivateFail_IsDead);
    }

    bBlocked = true;
}
```

触发条件要**两个同时成立**：

| 条件 | 代码 | 意思 |
|---|---|---|
| 技能被 BlockTags 挡了 | `HasAny(AllBlockedTags)` | 技能身上配的"禁止条件"命中了 |
| 拥有者已经死了 | `HasTag(Status_Death)` | 角色身上挂着死亡状态标签 |

**为什么要特判**：GAS 原生只给一个通用的 `TagsBlocked`（被挡住）。Lyra 重写了这个函数，发现"被挡住的原因是人死了"，就额外塞一个更精确的 `IsDead`，这样 UI 能弹"你死了"，而不是干巴巴的"无法释放"。

`OptionalRelevantTags` 就是 GAS 的**失败原因容器**——技能放不出来时，所有失败标签都往这里塞。

> ⚠️ 还原工程目前**没有** `LyraGameplayAbility.cpp`（技能系统还没复刻到这一轮），所以这个调用点只在权威源 5.6 里存在。

---

## 三、失败原因往哪走（调用 → 广播）

标签塞进 `OptionalRelevantTags` 后，GAS 把它当"失败原因"往下传：

```
玩家按技能键
  → ASC.TryActivateAbility()
  → GA.CanActivateAbility()                       [LyraGameplayAbility.cpp:136]
  → DoesAbilitySatisfyTagRequirements()            [:316]
        → 死了 + 被挡 → AddTag(Ability_ActivateFail_IsDead)  [:359]
  → ASC.OnAbilityFailed(FailureReason)             [LyraAbilitySystemComponent.cpp:403]
  → GA.OnAbilityFailedToActivate()                 [LyraGameplayAbility.h:146]
  → NativeOnAbilityFailedToActivate()              [:102]
        → 查提示文字 → BroadcastMessage()           [:117]
  → UI 监听消息 → 弹提示
```

中转站是 `NativeOnAbilityFailedToActivate()`（`:102-134`）：

```cpp
for (FGameplayTag Reason : FailedReason)
{
    if (!bSimpleFailureFound)
    {
        if (const FText* pUserFacingMessage = FailureTagToUserFacingMessages.Find(Reason))
        {
            FLyraAbilitySimpleFailureMessage Message;
            Message.PlayerController = GetActorInfo().PlayerController.Get();
            Message.FailureTags = FailedReason;
            Message.UserFacingReason = *pUserFacingMessage;

            UGameplayMessageSubsystem& MessageSystem = UGameplayMessageSubsystem::Get(GetWorld());
            MessageSystem.BroadcastMessage(TAG_ABILITY_SIMPLE_FAILURE_MESSAGE, Message);
            bSimpleFailureFound = true;
        }
    }
}
```

两个细节：

1. **提示文字是蓝图配的**：`FailureTagToUserFacingMessages` 在 `LyraGameplayAbility.h:206-207`，是个 `TMap<FGameplayTag, FText>`、`EditDefaultsOnly`。也就是"死了弹什么字"不写在 C++ 里，是在具体技能蓝图里配的——没配就不会弹。
2. **`bSimpleFailureFound` 保证只弹一条**：失败原因容器里可能有好几个标签，只取第一个配了提示文字的。

---

## 四、哪里监听

**C++ 里没有监听方**——Lyra 的 C++ 只负责 `BroadcastMessage()`，监听在蓝图 UI 里。

广播用的消息标签定义在 `LyraGameplayAbility.cpp:33`：

```cpp
UE_DEFINE_GAMEPLAY_TAG(TAG_ABILITY_SIMPLE_FAILURE_MESSAGE, "Ability.UserFacingSimpleActivateFail.Message");
```

监听套路是 `UGameplayMessageSubsystem`：

- 广播：`MessageSystem.BroadcastMessage("Ability.UserFacingSimpleActivateFail.Message", Message)`
- 监听：蓝图里用 `Listen For Gameplay Message` 节点（或 C++ 里 `RegisterListener`）

消息内容（`LyraAbilitySimpleFailureMessage.h:14-27`）：

| 字段 | 内容 |
|---|---|
| `PlayerController` | 发给哪个玩家 |
| `FailureTags` | 全部失败原因（含 `Ability_ActivateFail_IsDead`） |
| `UserFacingReason` | 蓝图配的提示文字 |

想找监听方：内容浏览器搜 `Ability.UserFacingSimpleActivateFail.Message`，或在 HUD 蓝图里搜 `Listen For Gameplay Message`。Lyra 的 C++ 代码里只搜得到广播，搜不到监听，这是正常的。

---

## 五、一句话记住

> `Ability_ActivateFail_IsDead` = **"人死了，技能放不出来"这张小纸条**。
> 判失败时写好（`LyraGameplayAbility.cpp:359`）→ 塞进失败原因容器 → 中转站按蓝图配的文字广播消息（`:117`）→ UI 监听消息弹提示。
> **调用只有 1 处，监听不在 C++（在蓝图）。**

---

## 依据清单

- 还原工程 `Source\LyraGame\LyraGameplayTags.h:19-20` —— 声明
- 还原工程 `Source\LyraGame\LyraGameplayTags.cpp:20-21` —— 定义 + 字符串路径
- 权威源 5.6 `Source\LyraGame\LyraGameplayTags.h:12` / `.cpp:11` —— 对应声明/定义
- 权威源 5.6 `AbilitySystem\Abilities\LyraGameplayAbility.cpp:316-369` —— `DoesAbilitySatisfyTagRequirements()`，`:359` 是唯一 `AddTag` 点
- 权威源 5.6 `AbilitySystem\Abilities\LyraGameplayAbility.cpp:33,102-134` —— 消息标签定义 + 广播中转
- 权威源 5.6 `AbilitySystem\Abilities\LyraGameplayAbility.h:146,158-159,206-207` —— `OnAbilityFailedToActivate` 两个版本 + 提示文字映射表
- 权威源 5.6 `AbilitySystem\LyraAbilitySystemComponent.cpp:401-404` —— `OnAbilityFailed` 转调
- 权威源 5.6 `AbilitySystem\Abilities\LyraAbilitySimpleFailureMessage.h:14-27` —— 消息结构体
