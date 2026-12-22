# `LyraAbilitySimpleFailureMessage.h` 哪里用到

> 对应源码：`E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\`
> 这个文件只干两件事：声明频道标签 `TAG_ABILITY_SIMPLE_FAILURE_MESSAGE`（`"Ability.UserFacingSimpleActivateFail.Message"`）+ 定义消息结构体 `FLyraAbilitySimpleFailureMessage`（哪个玩家 / 失败标签 / 提示文字）。
> 一句话：**C++ 里只有 `LyraGameplayAbility.cpp` 用它**——`:14` include，`:111-117` 造消息并广播；**没有任何 C++ 监听者**，接消息的是 ShooterCore 的蓝图控件 `W_AbilityFailureFeedback`。

---

## 一、全景图：谁用到谁

```text
  技能激活失败（服务端判定）
    ULyraAbilitySystemComponent::NotifyAbilityFailed
      │  客户端没控制 + 支持网络 → ClientNotifyAbilityFailed（RPC）
      ▼
  ULyraGameplayAbility::NativeOnAbilityFailedToActivate
      │  ① 造 FLyraAbilitySimpleFailureMessage（本文件的结构体）
      │  ② BroadcastMessage(TAG_ABILITY_SIMPLE_FAILURE_MESSAGE, Message)
      ▼
  UGameplayMessageSubsystem（GameInstance 级消息总线）
      │  ③ 频道精确匹配
      ▼
  蓝图控件 W_AbilityFailureFeedback（ShooterCore 插件）
      ├─ 比对 Payload.PlayerController 是不是自己
      ├─ SetText(Payload.UserFacingReason)
      └─ 播 Intro 动画 → 屏幕上出现失败提示
```

---

## 二、用到它的地方就 3 处

| # | 文件 | 行 | 干什么 |
|---|---|---|---|
| 1 | `AbilitySystem\Abilities\LyraAbilitySimpleFailureMessage.h` | `:11` / `:13-27` | 标签声明 + 结构体定义 |
| 2 | `AbilitySystem\Abilities\LyraGameplayAbility.cpp` | `:33` | 标签真正定义（`UE_DEFINE_GAMEPLAY_TAG`） |
| 3 | `AbilitySystem\Abilities\LyraGameplayAbility.cpp` | `:111-117` | 造消息 + 广播（唯一使用处） |

触发它的上游 2 处：`LyraAbilitySystemComponent.cpp:338-343`（`NotifyAbilityFailed`）、`:405-413`（`HandleAbilityFailed` → `OnAbilityFailedToActivate`）。

---

## 三、第 1 处：结构体本体（`LyraAbilitySimpleFailureMessage.h`）

`:11` 标签声明 + `:13-27` 结构体：

```cpp
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_ABILITY_SIMPLE_FAILURE_MESSAGE);

USTRUCT(BlueprintType)
struct FLyraAbilitySimpleFailureMessage
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite)
	TObjectPtr<APlayerController> PlayerController = nullptr;

	UPROPERTY(BlueprintReadWrite)
	FGameplayTagContainer FailureTags;

	UPROPERTY(BlueprintReadWrite)
	FText UserFacingReason;
};
```

- `UE_DECLARE_GAMEPLAY_TAG_EXTERN` 只是**声明**变量，真正的定义（`UE_DEFINE_GAMEPLAY_TAG`）在 `LyraGameplayAbility.cpp:33`。
- 没有 `LYRAGAME_API` → 这个标签只在 `LyraGame` 模块内链接得到（对比 `LyraNotificationMessage.h` 带了导出宏）。
- `USTRUCT(BlueprintType)` 让蓝图能把它当变量类型、能拆结构。
- `PlayerController`：哪个玩家失败——提示只给这个玩家弹，靠监听方比对。
- `FailureTags`：失败原因标签（可多个，如 `Ability.ActivateFail.Cooldown`）。
- `UserFacingReason`：`FText` 给玩家看的文字（支持本地化）。

---

## 四、第 2 处：标签的真正定义（`LyraGameplayAbility.cpp:33`）

```cpp
UE_DEFINE_GAMEPLAY_TAG(TAG_ABILITY_SIMPLE_FAILURE_MESSAGE, "Ability.UserFacingSimpleActivateFail.Message");
```

- 头文件里只有 `EXTERN` 声明，变量必须有一个定义处——就在这里。
- 字符串 `"Ability.UserFacingSimpleActivateFail.Message"` 就是消息总线上的**频道名**。

---

## 五、第 3 处：造消息 + 广播（`LyraGameplayAbility.cpp:102-119`）

```cpp
void ULyraGameplayAbility::NativeOnAbilityFailedToActivate(const FGameplayTagContainer& FailedReason) const
{
	bool bSimpleFailureFound = false;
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
		...
```

- `FailedReason` 可能带多个标签，`for` 挨个看。
- `FailureTagToUserFacingMessages` 是技能蓝图里 `EditDefaultsOnly` 的 `TMap<FGameplayTag, FText>`（`LyraGameplayAbility.h:200-201`）——文案是策划配的，不在 C++ 里。
- `bSimpleFailureFound`：**只发第一条命中的**，不刷屏。
- `Message` 三个字段：`PlayerController`（触发者）、`FailureTags`（**全部**失败标签）、`UserFacingReason`（配好的文字）。
- `BroadcastMessage(频道, 消息)`：丢给消息总线，同频道的监听者都能收到。

**同一函数下面还有 `FailureTagToAnimMontage` 分支**（`:122-132`）：发的是 `FLyraAbilityMontageFailureMessage`（定义在 `LyraGameplayAbility.h:72`）、频道 `"Ability.PlayMontageOnActivateFail.Message"`，跟本文件无关。

---

## 六、谁触发它（上游 2 处）

`LyraAbilitySystemComponent.cpp:330-343`：

```cpp
void ULyraAbilitySystemComponent::NotifyAbilityFailed(const FGameplayAbilitySpecHandle Handle, UGameplayAbility* Ability, const FGameplayTagContainer& FailureReason)
{
	Super::NotifyAbilityFailed(Handle, Ability, FailureReason);

	if (APawn* Avatar = Cast<APawn>(GetAvatarActor()))
	{
		if (!Avatar->IsLocallyControlled() && Ability->IsSupportedForNetworking())
		{
			ClientNotifyAbilityFailed(Ability, FailureReason);
			return;
		}
	}

	HandleAbilityFailed(Ability, FailureReason);
}
```

- 引擎判定技能激活失败时调它，`FailureReason` 是失败原因。
- 如果 Avatar 不是本地控制（比如服务端判定失败）且技能支持网络 → 用 `ClientNotifyAbilityFailed` 这个 **Client RPC** 把原因发回玩家客户端。
- 否则（本地控制 / 单机）直接 `HandleAbilityFailed`。

`LyraAbilitySystemComponent.cpp:405-413`：

```cpp
void ULyraAbilitySystemComponent::HandleAbilityFailed(const UGameplayAbility* Ability, const FGameplayTagContainer& FailureReason)
{
	if (const ULyraGameplayAbility* LyraAbility = Cast<const ULyraGameplayAbility>(Ability))
	{
		LyraAbility->OnAbilityFailedToActivate(FailureReason);
	}
}
```

- `OnAbilityFailedToActivate`（`LyraGameplayAbility.h:140-144`）里先调 `NativeOnAbilityFailedToActivate`（上面第 3 处，广播），再调蓝图事件 `ScriptOnAbilityFailedToActivate`。
- 所以广播发生在**玩家客户端自己**——消息总线是 GameInstance 级的，客户端自己广播、自己的 HUD 控件自己收，不用再跨网络。

---

## 七、谁在收（C++ 没有，蓝图层有）

- **C++ 监听者：0**。全项目扫不到 `RegisterListener(TAG_ABILITY_SIMPLE_FAILURE_MESSAGE, ...)`，也没有别的 C++ 引用这个结构体。
- **蓝图层**：ShooterCore 插件的 `W_AbilityFailureFeedback`（`Plugins\GameFeatures\ShooterCore\Content\UserInterface\HUD\W_AbilityFailureFeedback.uasset`）用 `AsyncAction_ListenForGameplayMessage` 监听这个频道，收到后比对 `PlayerController`、`SetText(UserFacingReason)`、播 `Intro` 动画。详见 `技能失败消息怎么弹给玩家看.md`。

---

## 八、还原工程 `Tenkaichi` 当前状态

| 文件 | 状态 |
|---|---|
| `Source\LyraGame\AbilitySystem\Abilities\LyraAbilitySimpleFailureMessage.h` | 已复刻（`:14` / `:19` / `:24`） |
| `Source\LyraGame\AbilitySystem\Abilities\LyraGameplayAbility.cpp` | 还没复刻（所以现在只有头文件自身） |

---

## 九、一句话记住

> `LyraAbilitySimpleFailureMessage.h` = 频道标签 `TAG_ABILITY_SIMPLE_FAILURE_MESSAGE` + 结构体 `FLyraAbilitySimpleFailureMessage`。
> 唯一使用处是 `LyraGameplayAbility.cpp:111-117`：查蓝图配的 `FailureTagToUserFacingMessages` 表，只发第一条命中，广播到 `"Ability.UserFacingSimpleActivateFail.Message"`；
> C++ 没有监听者，接消息的是蓝图控件 `W_AbilityFailureFeedback`。

---

## 依据清单

- `Source\LyraGame\AbilitySystem\Abilities\LyraAbilitySimpleFailureMessage.h:11,13-27` —— 标签声明 + 结构体
- `Source\LyraGame\AbilitySystem\Abilities\LyraGameplayAbility.cpp:14,33,102-119` —— include / 标签定义 / 造消息 + 广播
- `Source\LyraGame\AbilitySystem\Abilities\LyraGameplayAbility.h:72-87,140-144,200-201` —— `FLyraAbilityMontageFailureMessage` / 失败回调 / 文案表
- `Source\LyraGame\AbilitySystem\LyraAbilitySystemComponent.cpp:330-343,400-413`、`.h:79,86,88` —— 失败通知 + Client RPC
- 全量扫描：`Source\LyraGame`、`Source\LyraEditor`、`Plugins\*` 除上述外 0 命中
- 资产 `Plugins\GameFeatures\ShooterCore\Content\UserInterface\HUD\W_AbilityFailureFeedback.uasset` —— 蓝图监听方

**相关**：`技能失败消息怎么弹给玩家看.md`（弹出显示全链路）、`LyraVerbMessage哪里用到.md`（同类消息结构体）
