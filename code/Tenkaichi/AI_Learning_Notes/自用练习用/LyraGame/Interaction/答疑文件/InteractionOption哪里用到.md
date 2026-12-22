# `InteractionOption.h` 哪里用到

> 对应源码：`E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\`
> 这个文件定义一个**结构体 `FInteractionOption`**——「一个交互选项」：交互谁（`InteractableTarget`）、显示什么文字（`Text`/`SubText`）、怎么交互（两种方式二选一）、用什么图标控件（`InteractionWidgetClass`），外加 `==` / `!=` / `<` 三个运算符。
> 一句话：**它是整个交互系统的「数据载体」**——可交互物把选项塞进 `FInteractionOptionBuilder` → `AbilityTask_WaitForInteractableTargets` 收集成 `TArray<FInteractionOption>` → 广播给 `ULyraGameplayAbility_Interact`，拿它生成屏幕指示器、激活交互能力。

---

## 一、全景图：谁用到谁

```text
  可交互物（实现 IInteractableTarget::GatherInteractionOptions）
    │  如 ALyraWorldCollectable（成员 FInteractionOption Option）
    │  把选项塞进 builder
    ▼
  FInteractionOptionBuilder（IInteractableTarget.h:13-31）
    │  AddInteractionOption → Options.Add_GetRef(Option)
    │  回填 OptionEntry.InteractableTarget = Scope
    ▼
  AbilityTask_WaitForInteractableTargets（Task）
    │  收集所有选项 → 两条路解析技能 Spec → CanActivateAbility 过滤
    │  Sort()（用 <）、!= 比较（用 ==）→ 广播 InteractableObjectsChanged
    ▼
  ULyraGameplayAbility_Interact（技能）
    ├─ UpdateInteractions：InteractableTarget → 指示器 Actor
    │                       InteractionWidgetClass → 图标控件
    └─ TriggerInteraction：TargetAbilitySystem + TargetInteractionAbilityHandle
                            → 激活交互能力
```

---

## 二、用到它的地方就 5 处

| # | 文件 | 行 | 干什么 |
|---|---|---|---|
| 1 | `Interaction\InteractionOption.h` | `:13-82` | 结构体定义 + 3 个运算符 |
| 2 | `Interaction\IInteractableTarget.h` | `:13-31` / `:47` | `FInteractionOptionBuilder`（收集器）、`GatherInteractionOptions` 形参 |
| 3 | `Interaction\Tasks\AbilityTask_WaitForInteractableTargets.cpp` | `:109-178` | 收集、解析、过滤、排序、比较、广播 |
| 4 | `Interaction\Tasks\AbilityTask_GrantNearbyInteraction.cpp` | `:70-89` | 给玩家授予 `InteractionAbilityToGrant` |
| 5 | `Interaction\Abilities\LyraGameplayAbility_Interact.cpp` | `:41-76` / `:88-120` | 生成指示器 + 激活能力 |

另：`Interaction\IInteractionInstigator.h:30`（`ChooseBestInteractionOption` 返回 `FInteractionOption`）、插件 `LyraWorldCollectable.h:32`（成员 `FInteractionOption Option`）。

---

## 三、第 1 处：结构体长什么样（`InteractionOption.h:13-57`）

```cpp
USTRUCT(BlueprintType)
struct FInteractionOption
{
	TScriptInterface<IInteractableTarget> InteractableTarget;
	FText Text;
	FText SubText;
	TSubclassOf<UGameplayAbility> InteractionAbilityToGrant;
	TObjectPtr<UAbilitySystemComponent> TargetAbilitySystem = nullptr;
	FGameplayAbilitySpecHandle TargetInteractionAbilityHandle;
	TSoftClassPtr<UUserWidget> InteractionWidgetClass;
};
```

- `InteractableTarget`：谁可以被交互（`TScriptInterface` 同时存接口和对象指针）。
- `Text` / `SubText`：交互提示主文本 / 副文本。
- **两种交互方式二选一**（文件里注释的 `1) ... - OR - 2) ...`）：
  - 方式 1 `InteractionAbilityToGrant`：把技能授予到**玩家身上**，靠近就拿，玩家执行时激活。
  - 方式 2 `TargetAbilitySystem` + `TargetInteractionAbilityHandle`：**目标自己**有技能系统，直接激活它身上那个技能。
- `InteractionWidgetClass`：这类交互在屏幕上用的图标控件类。

三个运算符（`.h:62-81` 节选）：

```cpp
FORCEINLINE bool operator<(const FInteractionOption& Other) const
{
	return InteractableTarget.GetInterface() < Other.InteractableTarget.GetInterface();
}
```

- `operator==` 逐个字段比（`FText` 用 `IdenticalTo`），`operator!=` 是取反。
- `operator<` 只比接口指针地址——给 `TArray::Sort()` 用，让每次收集完顺序一致。

---

## 四、第 2 处：谁往里塞选项 —— `FInteractionOptionBuilder`

`Interaction\IInteractableTarget.h:16-30`（节选）：

```cpp
	FInteractionOptionBuilder(TScriptInterface<IInteractableTarget> InterfaceTargetScope, TArray<FInteractionOption>& InteractOptions)
		: Scope(InterfaceTargetScope)
		, Options(InteractOptions)
	{
	}

	void AddInteractionOption(const FInteractionOption& Option)
	{
		FInteractionOption& OptionEntry = Options.Add_GetRef(Option);
		OptionEntry.InteractableTarget = Scope;
	}
```

- 构造时记下「当前可交互物接口 `Scope`」和「外部传进来的数组 `Options`（**引用**，往里塞）」。
- `AddInteractionOption`：抄一份 `Option` 追加进数组，**并回填 `InteractableTarget = Scope`**——策划配 Option 时不用填「我是谁」。

可交互物实现接口（`.h:47`）：

```cpp
virtual void GatherInteractionOptions(const FInteractionQuery& InteractQuery, FInteractionOptionBuilder& OptionBuilder) = 0;
```

插件 `LyraWorldCollectable.cpp:15-18`：

```cpp
void ALyraWorldCollectable::GatherInteractionOptions(const FInteractionQuery& InteractQuery, FInteractionOptionBuilder& InteractionBuilder)
{
	InteractionBuilder.AddInteractionOption(Option);
}
```

- 世界可拾取物：把成员 `Option` 塞进 builder 就完了。

---

## 五、第 3 处：收集 → 解析技能 → 过滤 → 排序 → 广播

`AbilityTask_WaitForInteractableTargets.cpp:111-115`：

```cpp
	for (const TScriptInterface<IInteractableTarget>& InteractiveTarget : InteractableTargets)
	{
		TArray<FInteractionOption> TempOptions;
		FInteractionOptionBuilder InteractionBuilder(InteractiveTarget, TempOptions);
		InteractiveTarget->GatherInteractionOptions(InteractQuery, InteractionBuilder);
```

- 每个可交互物单独一份 `TempOptions`，调 `GatherInteractionOptions` 让它填。

`:122-131`（解析出技能 Spec，两条路）：

```cpp
			if (Option.TargetAbilitySystem && Option.TargetInteractionAbilityHandle.IsValid())
			{
				InteractionAbilitySpec = Option.TargetAbilitySystem->FindAbilitySpecFromHandle(Option.TargetInteractionAbilityHandle);
			}
			else if (Option.InteractionAbilityToGrant)
			{
				InteractionAbilitySpec = AbilitySystemComponent->FindAbilitySpecFromClass(Option.InteractionAbilityToGrant);
```

- 方式 2：去目标 ASC 按 handle 找 Spec。
- 方式 1：去**自己 ASC** 按类找 Spec；找到后下面 `:136-137` 把 `Option.TargetAbilitySystem` / `Option.TargetInteractionAbilityHandle` **补上**——后面激活统一走这两个字段。

`:144-146` 过滤：

```cpp
				if (InteractionAbilitySpec->Ability->CanActivateAbility(InteractionAbilitySpec->Handle, AbilitySystemComponent->AbilityActorInfo.Get()))
				{
					NewOptions.Add(Option);
				}
```

- 当前放不出来的技能直接跳过，只留能用的进 `NewOptions`。

`:155-165` 排序 + 比较：

```cpp
		NewOptions.Sort();

			if (NewOption != CurrentOption)
			{
				bOptionsChanged = true;
				break;
			}
```

- `Sort()` 用 `operator<`（按接口指针）→ 顺序稳定。
- `!=` 用 `operator==` 逐个字段比 → 只有真变了才广播。

`:174-178`：变了就 `CurrentOptions = NewOptions; InteractableObjectsChanged.Broadcast(CurrentOptions);`。

---

## 六、第 4 处：授予技能（方式 1 的前置）

`AbilityTask_GrantNearbyInteraction.cpp:78-90`（节选）：

```cpp
			for (FInteractionOption& Option : Options)
			{
				if (Option.InteractionAbilityToGrant)
				{
					FObjectKey ObjectKey(Option.InteractionAbilityToGrant);
					if (!InteractionAbilityCache.Find(ObjectKey))
					{
						FGameplayAbilitySpec Spec(Option.InteractionAbilityToGrant, 1, INDEX_NONE, this);
						FGameplayAbilitySpecHandle Handle = AbilitySystemComponent->GiveAbility(Spec);
						InteractionAbilityCache.Add(ObjectKey, Handle);
					}
				}
			}
```

- 周期扫描附近可交互物 → 收集选项 → 对带 `InteractionAbilityToGrant` 的选项把技能**授予给玩家 ASC**（缓存避免重复授予）。
- 有了这次授予，第 5 处 `FindAbilitySpecFromClass` 才找得到 Spec。

---

## 七、第 5 处：技能里消费选项

`LyraGameplayAbility_Interact.cpp:53-63`（`UpdateInteractions`）：

```cpp
			for (const FInteractionOption& InteractionOption : InteractiveOptions)
			{
				AActor* InteractableTargetActor = UInteractionStatics::GetActorFromInteractableTarget(InteractionOption.InteractableTarget);

				TSoftClassPtr<UUserWidget> InteractionWidgetClass = 
					InteractionOption.InteractionWidgetClass.IsNull() ? DefaultInteractionWidgetClass : InteractionOption.InteractionWidgetClass;

				Indicator->SetIndicatorClass(InteractionWidgetClass);
```

- `InteractableTarget` 转出 Actor（`GetActorFromInteractableTarget`）。
- `InteractionWidgetClass`：选项没配就用技能上的 `DefaultInteractionWidgetClass`。
- 然后新建指示器挂到那个 Actor 上（屏幕上那个「按 E」图标）。

`:88-120`（`TriggerInteraction` 节选）：

```cpp
		const FInteractionOption& InteractionOption = CurrentOptions[0];
		...
		const bool bSuccess = InteractionOption.TargetAbilitySystem->TriggerAbilityFromGameplayEvent(
			InteractionOption.TargetInteractionAbilityHandle,
			&ActorInfo,
			TAG_Ability_Interaction_Activate,
			&Payload,
			*InteractionOption.TargetAbilitySystem
		);
```

- 玩家按下交互键：取 `CurrentOptions[0]`，用 `TargetAbilitySystem` + `TargetInteractionAbilityHandle` 发 `TAG_Ability_Interaction_Activate` 事件激活交互能力。
- 不管方式 1 还是方式 2，第 3 处解析时已统一把这两个字段填好。

---

## 八、多选项仲裁

`Interaction\IInteractionInstigator.h:30`：

```cpp
virtual FInteractionOption ChooseBestInteractionOption(const FInteractionQuery& InteractQuery, const TArray<FInteractionOption>& InteractOptions) = 0;
```

- 可选接口：附近有**多个**选项时由它仲裁选一个（比如弹菜单让玩家挑）。按值返回，只读传入。

---

## 九、一句话记住

> `FInteractionOption` = 一个交互选项：**交互谁 + 显示什么 + 怎么交互（授予玩家 或 激活目标身上的）+ 用什么控件**，带 `==`/`!=`/`<` 供排序比较。
> 流程：`GatherInteractionOptions` 往 `FInteractionOptionBuilder` 塞选项 → `AbilityTask_WaitForInteractableTargets` 收集/解析/过滤/排序/广播 → `ULyraGameplayAbility_Interact` 生成指示器并激活。

---

## 依据清单

- `Source\LyraGame\Interaction\InteractionOption.h:13-82` —— 结构体 + 三个运算符
- `Source\LyraGame\Interaction\IInteractableTarget.h:7,13-31,47` —— `FInteractionOptionBuilder` / `GatherInteractionOptions`
- `Source\LyraGame\Interaction\IInteractionInstigator.h:7,30` —— `ChooseBestInteractionOption`
- `Source\LyraGame\Interaction\Tasks\AbilityTask_WaitForInteractableTargets.cpp:109-178`、`.h:19,45` —— 收集 / 解析 / 过滤 / 排序 / 广播
- `Source\LyraGame\Interaction\Tasks\AbilityTask_GrantNearbyInteraction.cpp:70-89` —— 授予 `InteractionAbilityToGrant`
- `Source\LyraGame\Interaction\Abilities\LyraGameplayAbility_Interact.cpp:41-76,88-120`、`.h:34,41` —— 指示器 + 激活
- `Plugins\GameFeatures\ShooterCore\Source\ShooterCoreRuntime\Public\LyraWorldCollectable.h:7,32`、`Private\LyraWorldCollectable.cpp:15-18` —— 插件实现者

**相关**：`LyraTaggedActor哪里用到.md`、`LyraAbilitySourceInterface哪里用到.md`（同款写法）
