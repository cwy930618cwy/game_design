# 逐个讲 `Ability_ActivateFail_Networking`：哪里调用、哪里监听

> 7 个 `Ability.ActivateFail.*` 里的第六个。前几个都是"技能能不能放"的业务检查，这个不一样——它是**网络/预测规则检查**，由引擎 ASC 在 `InternalTryActivateAbility()` 里加，而且**加完直接调 `NotifyAbilityFailed`，不走 `CheckCooldown` 那套**。
> 一句话：**技能的网络执行策略（Local/Server）和当前机器角色不匹配 → 塞 `Networking` → 广播弹提示。**

---

## 一、它是谁（声明 + 定义）

还原工程 `LyraGameplayTags.h:29-30`（声明）：

```cpp
// 技能没放出来，因为网络检查没过
LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_ActivateFail_Networking);
```

还原工程 `LyraGameplayTags.cpp:27`（定义）：

```cpp
UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_ActivateFail_Networking, "Ability.ActivateFail.Networking", "Ability failed to activate because it did not pass the network checks.");
```

配置：`DefaultGame.ini:27` → `ActivateFailNetworkingTag=(TagName="Ability.ActivateFail.Networking")`，同步进 `UAbilitySystemGlobals::ActivateFailNetworkingTag`（`AbilitySystemGlobals.cpp:347,366`）。套路和 Cooldown/Cost/TagsBlocked 一样。

---

## 二、背景：GAS 的 Net Execution Policy

要理解这个标签，先得懂每个技能都有个"**在哪台机器上执行**"的策略（`NetExecutionPolicy`），引擎 `GameplayAbility.h` 里的枚举：

| 策略 | 意思 |
|---|---|
| `LocalOnly` | 只在本地跑，服务器不管 |
| `LocalPredicted` | 本地先预测跑，再让服务器确认 |
| `ServerOnly` | 只在服务器跑 |
| `ServerInitiated` | 服务器发起 |

**网络检查失败 = 技能的执行策略和当前机器身份对不上**。比如你在客户端想放一个 `ServerOnly` 技能，或者在服务器想放一个 `LocalOnly` 技能——就该拒绝。

---

## 三、哪里调用（引擎 ASC，不是技能）

权威源里搜不到 `AddTag(Ability_ActivateFail_Networking)`——它也是**引擎加的**，在 `AbilitySystemComponent_Abilities.cpp:1683` 的 `InternalTryActivateAbility()` 里。

### 开头取标签（`:1685`）

```cpp
const FGameplayTag& NetworkFailTag = UAbilitySystemGlobals::Get().ActivateFailNetworkingTag;
InternalTryActivateAbilityFailureTags.Reset();
```

### 判定 1：非本地机器想跑本地技能（`:1742-1759`）

```cpp
bool bIsLocal = AbilityActorInfo->IsLocallyControlled();

if (!bIsLocal)
{
    if (Ability->GetNetExecutionPolicy() == EGameplayAbilityNetExecutionPolicy::LocalOnly ||
        (Ability->GetNetExecutionPolicy() == EGameplayAbilityNetExecutionPolicy::LocalPredicted && !InPredictionKey.IsValidKey()))
    {
        // 打日志：Can't activate LocalOnly/LocalPredicted ability when not local
        if (NetworkFailTag.IsValid())
        {
            InternalTryActivateAbilityFailureTags.AddTag(NetworkFailTag);   // :1753
            NotifyAbilityFailed(Handle, Ability, InternalTryActivateAbilityFailureTags);  // :1754
        }
        return false;
    }
}
```

意思：当前不是本地控制（比如服务器上的模拟代理），但技能要求 `LocalOnly` 或 `LocalPredicted`（且没有有效预测 key）→ 加 `Networking` 标签。

### 判定 2：非服务器想跑服务器技能（`:1761-1773`）

```cpp
if (NetMode != ROLE_Authority &&
    (Ability->GetNetExecutionPolicy() == EGameplayAbilityNetExecutionPolicy::ServerOnly ||
     Ability->GetNetExecutionPolicy() == EGameplayAbilityNetExecutionPolicy::ServerInitiated))
{
    // 打日志：Can't activate ServerOnly/ServerInitiated ability when not the server
    if (NetworkFailTag.IsValid())
    {
        InternalTryActivateAbilityFailureTags.AddTag(NetworkFailTag);   // :1768
        NotifyAbilityFailed(Handle, Ability, InternalTryActivateAbilityFailureTags);  // :1769
    }
    return false;
}
```

意思：当前不是服务器（是客户端），但技能要求 `ServerOnly` 或 `ServerInitiated` → 加 `Networking` 标签。

> 还有一种情况：`:1727-1730` 如果 `NetMode == ROLE_SimulatedProxy`（纯模拟代理），直接 `return false`，但**不加** Networking 标签——因为模拟代理本来就不该主动放技能，不算"配置错误"。

---

## 四、这个标签的传递方式不一样（重点）

前几个失败标签（IsDead/Cooldown/Cost/TagsBlocked/TagsMissing）都是这么走的：

```
技能内检查 → OptionalRelevantTags.AddTag → CanActivateAbility 返回 false
  → ASC 调 NotifyAbilityFailed → GA.OnAbilityFailedToActivate → 广播
```

Networking 是**在 ASC 层就拦下来了**，根本没进到技能内部：

```
ASC.InternalTryActivateAbility
  → 网络判定失败
  → InternalTryActivateAbilityFailureTags.AddTag(NetworkFailTag)   [:1753/:1768]
  → 直接 NotifyAbilityFailed(...)                                  [:1754/:1769]
  → GA.OnAbilityFailedToActivate → 广播（同下）
```

**区别**：

| | 前 5 个标签 | Networking |
|---|---|---|
| 加标签的地方 | 技能内 `CanActivateAbility` 链 | ASC 的 `InternalTryActivateAbility` |
| 用的容器 | `OptionalRelevantTags`（函数参数） | `InternalTryActivateAbilityFailureTags`（ASC 成员） |
| 何时拦下 | 技能业务检查阶段 | 还在网络检查阶段，技能还没开始检查 |

但**下半段完全一样**：`NotifyAbilityFailed` → `OnAbilityFailedToActivate` → `NativeOnAbilityFailedToActivate` → 查 `FailureTagToUserFacingMessages` → 广播 → UI 弹提示。

---

## 五、一句话记住

> `Ability_ActivateFail_Networking` = **"技能的执行策略和网络身份对不上"这张小纸条**。
> 由引擎 ASC 在 `InternalTryActivateAbility()` 里加（不是技能内），两种触发：本地技能在非本地跑、服务器技能在非服务器跑。
> 加完直接 `NotifyAbilityFailed`，后半段和前几个标签共用广播链路。

---

## 六、前六个标签来源对比（更新版）

| 标签 | 谁加的 | 位置 | 触发条件 |
|---|---|---|---|
| `IsDead` | Lyra C++ | `.cpp:359` | 被挡 + 角色有 `Status_Death` |
| `Cooldown` | GAS 引擎 | `GameplayAbility.cpp:1069` | 冷却 GE 的标签还在身上 |
| `Cost` | 引擎 / Lyra Cost | 引擎 `:1106` / `ItemTagStack.cpp:34` | 蓝量/弹药不够 |
| `TagsBlocked` | Lyra C++ | `.cpp:407` | 4 种 blocked 判定任一命中 |
| `TagsMissing` | Lyra C++ | `.cpp:415` | 3 种 missing 命中且没被挡 |
| `Networking` | 引擎 ASC | `AbilitySystemComponent_Abilities.cpp:1753/1768` | 网络执行策略和机器身份不匹配 |

---

## 依据清单

- 还原工程 `LyraGameplayTags.h:29-30` / `.cpp:27` —— 声明 + 定义
- 权威源 5.6 `Config\DefaultGame.ini:27` —— `ActivateFailNetworkingTag` 配置
- 引擎 5.6 `AbilitySystemComponent_Abilities.cpp:1683-1773` —— `InternalTryActivateAbility()` 取标签 + 两种网络判定 + 加标签 + 直接 Notify
- 引擎 5.6 `AbilitySystemGlobals.cpp:347,366` —— 配置同步
- 权威源 5.6 `LyraGameplayAbility.cpp:102-134` —— 共用的广播中转（后半段）

**相关**：`AbilityActivateFail_IsDead哪里调用哪里监听.md`（前 5 个的传递方式）、`AbilityActivateFail_Cooldown哪里调用哪里监听.md`（引擎配置套路）、`LyraGameplayAbility_h这个文件干嘛的.md`（`NetExecutionPolicy` 在构造函数里设过）
