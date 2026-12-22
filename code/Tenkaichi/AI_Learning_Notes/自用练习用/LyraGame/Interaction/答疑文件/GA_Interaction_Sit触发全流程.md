# `GA_Interaction_Sit` 看到 `Ability.Interaction.Activate` 之后触发它，然后呢？

> 承接 `LyraInteractionDurationMessage哪里用到.md`：那份只讲了 `GA_Interaction_Sit` 会广播进度消息。
> 一句话：**`GA_Interaction_Sit` 的触发方式是「GameplayEvent」——它自己挂了一条 `AbilityTriggers`（Trigger Tag = `Ability.Interaction.Activate`），谁发这个事件给它，它就激活。发事件的人是玩家身上那套「交互技能」`ULyraGameplayAbility_Interact`（蓝图子类 `GA_Interact`）：它探测到可交互物 → 玩家按下交互键 → `TriggerInteraction()` 用 `TriggerAbilityFromGameplayEvent` 往目标 ASC 发 `Ability.Interaction.Activate` → `GA_Interaction_Sit` 激活。**
> 激活之后：`GA_Interaction_Sit` 就是它自己蓝图里的那套逻辑（播蒙太奇 + 广播进度条消息），最后 `K2_EndAbility` 结束。

---

## 一、全景图：从按键到坐下

```text
  玩家站在椅子（B_InteractableChair，LyraWorldCollectable 子类）前面
    │  椅子 Details 里配了 Option.InteractionAbilityToGrant = GA_Interaction_Sit
    ▼
  ① 探测：GA_Interact（ULyraGameplayAbility_Interact 的蓝图子类）
       WaitForInteractableTargets_SingleLineTrace（每 0.1 秒从镜头打一条射线）
         → 命中椅子 → AppendInteractableTargetsFromHitResult → 得到 IInteractableTarget
         → GatherInteractionOptions → builder 塞 Option（带 InteractionAbilityToGrant）
         → AbilityTask_WaitForInteractableTargets 解析：自己 ASC 里 FindAbilitySpecFromClass
             → 把 TargetAbilitySystem / TargetInteractionAbilityHandle 补上
         → 广播 InteractableObjectsChanged
         → GA_Interact 的 UpdateInteractions → 生成屏幕上的交互提示（W_InteractionPrompt）
    ▼
  ② 靠近授予：ULyraGameplayAbility_Interact::ActivateAbility（C++）
       GrantNearbyInteraction 任务（服务端）周期性扫描附近
       → 对 InteractionAbilityToGrant 调 AbilitySystemComponent->GiveAbility(Spec)
       → GA_Interaction_Sit 被授予到玩家 ASC（这时还没有「激活」）
    ▼
  ③ 玩家按下交互键：GA_Interact 收到 InputPress → 调 TriggerInteraction()
       CurrentOptions[0].TargetAbilitySystem->TriggerAbilityFromGameplayEvent(
           TargetInteractionAbilityHandle,          ← GA_Interaction_Sit 的 Spec
           &ActorInfo,
           "Ability.Interaction.Activate",          ← 事件标签
           &Payload,
           *TargetAbilitySystem)
    ▼
  ④ GA_Interaction_Sit 激活（它自己挂了 AbilityTriggers：Trigger Tag = Ability.Interaction.Activate）
       ActivateAbilityFromEvent(Payload)
         ├─ 播蒙太奇（AbilityTask_PlayMontageAndWait）
         ├─ 广播进度条消息：K2Node_MakeStruct_LyraInteractionDurationMessage + K2_BroadcastMessage
         │    → 频道 Ability.Interaction.Duration.Message → W_AbilityProgress 收到画进度
         └─ K2_EndAbility 结束
```

---

## 二、用到它的地方就 4 处

| # | 文件 / 资产 | 位置 | 干什么 |
|---|---|---|---|
| 1 | `Source\LyraGame\Interaction\Abilities\LyraGameplayAbility_Interact.cpp` | `:78-120` | `TriggerInteraction()`：**发 `Ability.Interaction.Activate` 事件** |
| 2 | `Plugins\GameFeatures\ShooterExplorer\Content\Input\Abilities\GA_Interact.uasset` | 蓝图 | 交互技能（继承 `ULyraGameplayAbility_Interact`）：探测 + 输入 + 调 `TriggerInteraction` |
| 3 | `Plugins\GameFeatures\ShooterExplorer\Content\Items\B_InteractableChair.uasset` | 蓝图 | 椅子：`LyraWorldCollectable` 子类，`Option.InteractionAbilityToGrant = GA_Interaction_Sit` |
| 4 | `Plugins\GameFeatures\ShooterExplorer\Content\Interact\GA_Interaction_Sit.uasset` | 蓝图 | 坐下技能：`AbilityTriggers` 监听 `Ability.Interaction.Activate`，收到就激活 |

---

## 三、第 1 处：事件是谁发的 —— `TriggerInteraction()`

`LyraGameplayAbility_Interact.cpp:88-120`（节选）：

```cpp
		const FInteractionOption& InteractionOption = CurrentOptions[0];

		AActor* Instigator = GetAvatarActorFromActorInfo();
		AActor* InteractableTargetActor = UInteractionStatics::GetActorFromInteractableTarget(InteractionOption.InteractableTarget);

		FGameplayEventData Payload;
		Payload.EventTag = TAG_Ability_Interaction_Activate;
		Payload.Instigator = Instigator;
		Payload.Target = InteractableTargetActor;

		InteractionOption.InteractableTarget->CustomizeInteractionEventData(TAG_Ability_Interaction_Activate, Payload);

		AActor* TargetActor = const_cast<AActor*>(ToRawPtr(Payload.Target));

		FGameplayAbilityActorInfo ActorInfo;
		ActorInfo.InitFromActor(InteractableTargetActor, TargetActor, InteractionOption.TargetAbilitySystem);

		const bool bSuccess = InteractionOption.TargetAbilitySystem->TriggerAbilityFromGameplayEvent(
			InteractionOption.TargetInteractionAbilityHandle,
			&ActorInfo,
			TAG_Ability_Interaction_Activate,
			&Payload,
			*InteractionOption.TargetAbilitySystem
		);
```

- `CurrentOptions[0]`：当前选中的第一个交互选项（探测阶段收集、过滤完留下的）。
- 造 `FGameplayEventData`：`EventTag` = `Ability.Interaction.Activate`（`cpp:18` 定义的 `TAG_Ability_Interaction_Activate`），`Instigator` = 玩家角色，`Target` = 被交互的 Actor。
- `CustomizeInteractionEventData`：让**目标**有机会改事件数据（比如按钮把 Target 改成门）。
- `ActorInfo.InitFromActor(InteractableTargetActor, TargetActor, TargetAbilitySystem)`：用目标 ASC 组装一份 ActorInfo。
- **`TriggerAbilityFromGameplayEvent(Handle, &ActorInfo, TAG_Ability_Interaction_Activate, &Payload, *TargetAbilitySystem)`**：引擎 GAS 的函数——给指定的技能 Spec 发一个 GameplayEvent，事件标签就是这个 tag。**这一句就是「触发它」。**

---

## 四、第 2 处：`GA_Interaction_Sit` 为什么能收到这个事件

资产 `Plugins\GameFeatures\ShooterExplorer\Content\Interact\GA_Interaction_Sit.uasset`（父类 `LyraGameplayAbility`）。

从资产里读到的字段：

| 资产里的字符串 | 含义 |
|---|---|
| `AbilityTriggerData` / `AbilityTriggers` / `TriggerTag` | 技能配置了触发器：`AbilityTriggers` 数组里填了 `TriggerTag = Ability.Interaction.Activate` |
| `EGameplayAbilityTriggerSource::GameplayEvent` | 触发来源 = GameplayEvent |
| `EventTag` / `ActivateAbilityFromEvent` / `K2_ActivateAbilityFromEvent` | 蓝图里的激活入口是「收到事件激活」 |
| `AbilityTask_PlayMontageAndWait` | 激活后播一段蒙太奇 |
| `K2Node_MakeStruct_LyraInteractionDurationMessage` / `K2_BroadcastMessage` | 广播进度消息给 `W_AbilityProgress` |
| `GameplayCue.ShooterGame.Interact` | 播放交互音效/特效的 Cue |
| `K2_EndAbility` | 结束时调 EndAbility |

**所以第 3 处那句 `TriggerAbilityFromGameplayEvent(..., TAG_Ability_Interaction_Activate, ...)` 和这个蓝图的 `AbilityTriggers` 正好对上**：事件标签 == TriggerTag → 这个技能被激活。

> 另一个交互技能 `GA_Interaction_Collect`（同目录）也是同款配置：`AbilityTriggers` Trigger Tag = `Ability.Interaction.Activate`，只是蒙太奇 / Cue 不同。

---

## 五、第 3 处：`GA_Interact` 谁来调 `TriggerInteraction`

资产 `Plugins\GameFeatures\ShooterExplorer\Content\Input\Abilities\GA_Interact.uasset`（父类 `/Script/LyraGame.LyraGameplayAbility_Interact`）。

从资产里读到的节点：

| 资产里的字符串 | 对应蓝图节点 |
|---|---|
| `WaitForInteractableTargets_SingleLineTrace` / `CallFunc_WaitForInteractableTargets_SingleLineTrace_ReturnValue` | 探测任务：每 `InteractionScanRate`（0.1s）打一条射线 |
| `InteractableObjectsChanged` / `InteractableObjectsChangedEvent__DelegateSignature` / `K2Node_CustomEvent_InteractableOptions` | 探测结果变化的事件回调 |
| `UpdateInteractions` / `InteractiveOptions` | 把选项交给 C++ 生成指示器 |
| `WaitInputPress` / `WaitInputRelease` / `InputTag.Ability.Interact` | 等玩家按交互键（`Interaction Input Press/Release`） |
| `TriggerInteraction` | 按下后调 C++ 的 `TriggerInteraction()` |
| `DefaultInteractionWidgetClass` / `/ShooterExplorer/UserInterface/W_InteractionPrompt` | 交互提示控件 |
| `TraceProfile` / `InteractionScanRange` / `InteractionScanRate` | 射线碰撞配置 / 范围 / 频率 |

蓝图里的流程（按节点还原）：

```text
ActivateAbility：
  WaitForInteractableTargets_SingleLineTrace → 绑定 InteractableObjectsChanged → UpdateInteractions(InteractiveOptions)
  WaitInputPress(InputTag = AI_Interact) → 按下时 TriggerInteraction()
  WaitInputRelease → 松开时 ……（结束 / 重置）
```

- `GA_Interact` 是在**玩家身上**的交互技能（继承 `ULyraGameplayAbility_Interact`，所以有 C++ 的 `UpdateInteractions` / `TriggerInteraction` 可调）。
- 它探测到可交互物、显示提示、等按键；按下 → `TriggerInteraction()` → 第 1 处那句 `TriggerAbilityFromGameplayEvent`。

---

## 六、第 4 处：椅子怎么把选项配进来

资产 `B_InteractableChair.uasset`（父类 `LyraWorldCollectable`，ShooterCore 插件的 C++ 类）：

| 资产里的字符串 | 含义 |
|---|---|
| `/Script/ShooterCoreRuntime.LyraWorldCollectable` | 父类 |
| `InteractionOption` / `Option` / `InteractionAbilityToGrant` | 成员 `Option` 里的 `InteractionAbilityToGrant` |
| `/ShooterExplorer/Interact/GA_Interaction_Sit` | 配的技能类 = `GA_Interaction_Sit_C` |

**所以是椅子「点名」要授予哪个技能**：椅子的 `Option.InteractionAbilityToGrant = GA_Interaction_Sit`。`LyraWorldCollectable::GatherInteractionOptions` 直接 `InteractionBuilder.AddInteractionOption(Option)`，把这份 Option 交出去（见 `InteractionOption哪里用到.md`）。

---

## 七、把链串起来（对应你看到的 `Ability.Interaction.Activate`）

1. **靠近** —— `ULyraGameplayAbility_Interact::ActivateAbility` 起 `GrantNearbyInteraction`（仅服务端）→ 对 `InteractionAbilityToGrant = GA_Interaction_Sit` 调 `GiveAbility`，**把坐下技能授予玩家 ASC**。
2. **对准椅子** —— `GA_Interact` 的 `WaitForInteractableTargets_SingleLineTrace` 打线 → 命中椅子 → `GatherInteractionOptions` 返回 Option → 任务里 `FindAbilitySpecFromClass(GA_Interaction_Sit)` 找到刚授予的 Spec → 把 `TargetAbilitySystem` / `TargetInteractionAbilityHandle` 填好 → 广播 `InteractableObjectsChanged` → 屏幕出现交互提示。
3. **按键** —— `GA_Interact` 的 `WaitInputPress` → `TriggerInteraction()`。
4. **发事件** —— `TriggerInteraction()` 造 `Payload.EventTag = Ability.Interaction.Activate`，调 `TriggerAbilityFromGameplayEvent(SpecHandle, ActorInfo, TAG_Ability_Interaction_Activate, &Payload, *ASC)`。
5. **激活** —— `GA_Interaction_Sit` 的 `AbilityTriggers` 里 TriggerTag 就是 `Ability.Interaction.Activate` → 技能被激活（`ActivateAbilityFromEvent`）。
6. **然后** —— 它自己蓝图：播蒙太奇（`PlayMontageAndWait`）、广播进度消息（`LyraInteractionDurationMessage` → `Ability.Interaction.Duration.Message` → `W_AbilityProgress` 显示进度条）、`K2_EndAbility` 结束。

---

## 八、一句话记住

> 你看到 `GA_Interaction_Sit` 配了 `Ability.Interaction.Activate`，意思是「**谁给我发这个 GameplayEvent 我就激活**」。
> 发它的是玩家交互技能 `GA_Interact`（父类 `ULyraGameplayAbility_Interact`）：探测到可交互物、玩家按下键 → `TriggerInteraction()` → `TargetAbilitySystem->TriggerAbilityFromGameplayEvent(TargetInteractionAbilityHandle, ..., TAG_Ability_Interaction_Activate, ...)`。
> 激活之后 `GA_Interaction_Sit` 自己播蒙太奇 + 广播进度条消息 + 结束技能；椅子 `B_InteractableChair` 只是在 Option 里指定了 `InteractionAbilityToGrant = GA_Interaction_Sit`。

---

## 依据清单

- `Source\LyraGame\Interaction\Abilities\LyraGameplayAbility_Interact.h:31-55`、`.cpp:18,29-39,78-120` —— 交互技能：授予/更新/触发
- `Source\LyraGame\Interaction\Tasks\AbilityTask_WaitForInteractableTargets.cpp:109-178` —— 收集、解析 Spec、过滤、排序、广播
- `Source\LyraGame\Interaction\Tasks\AbilityTask_WaitForInteractableTargets_SingleLineTrace.cpp:29-74` —— 每 0.1 秒射线探测
- `Source\LyraGame\Interaction\Tasks\AbilityTask_GrantNearbyInteraction.cpp:70-91` —— 靠近授予 `InteractionAbilityToGrant`
- `Source\LyraGame\Interaction\InteractionStatics.cpp` —— `AppendInteractableTargetsFromHitResult` / `GetActorFromInteractableTarget`
- 资产 `Plugins\GameFeatures\ShooterExplorer\Content\Interact\GA_Interaction_Sit.uasset` —— `AbilityTriggers`（TriggerTag = `Ability.Interaction.Activate`）、`PlayMontageAndWait`、`MakeStruct LyraInteractionDurationMessage`、`K2_BroadcastMessage`
- 资产 `Plugins\GameFeatures\ShooterExplorer\Content\Interact\GA_Interaction_Collect.uasset` —— 同款触发配置
- 资产 `Plugins\GameFeatures\ShooterExplorer\Content\Input\Abilities\GA_Interact.uasset` —— 继承 `LyraGameplayAbility_Interact`；`WaitForInteractableTargets_SingleLineTrace`、`InteractableObjectsChanged`、`WaitInputPress`、`TriggerInteraction`、`UpdateInteractions`
- 资产 `Plugins\GameFeatures\ShooterExplorer\Content\Items\B_InteractableChair.uasset` —— `LyraWorldCollectable` 子类，`Option.InteractionAbilityToGrant = GA_Interaction_Sit_C`

**相关**：`LyraInteractionDurationMessage哪里用到.md`、`InteractionOption哪里用到.md`
