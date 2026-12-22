# `LyraInteractionDurationMessage.h` 干嘛的、在哪里用到

> 对应源码：`E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\`
> 这个文件声明一个频道标签 `TAG_INTERACTION_DURATION_MESSAGE`（`"Ability.Interaction.Duration.Message"`）+ 一个结构体 `FLyraInteractionDurationMessage`（`Instigator` 谁在按、`Duration` 要按多久）。
> 一句话：**它用于把「长按交互或技能进度」的消息发给 HUD 进度条：蓝图技能（如 `GA_Interaction_Sit`）先造出该结构体，再通过 `K2_BroadcastMessage` 在指定频道上广播；HUD 控件 `W_AbilityProgress` 用 `AsyncAction_ListenForGameplayMessage` 监听这个频道，收到 `Duration` 后更新进度条。C++ 里没有任何代码用到这个结构体。**

---

## 一、全景图：谁用到谁

```text
  频道标签：Ability.Interaction.Duration.Message（本文件声明，Interact.cpp:19 定义）
      │
  广播方（蓝图，都在 Shooter* 插件里）
    ├─ GA_Interaction_Sit（ShooterExplorer）  ← 「坐下」长按交互
    │    MakeStruct FLyraInteractionDurationMessage { Instigator, Duration }
    │    K2_BroadcastMessage(频道 = Ability.Interaction.Duration.Message, Message)
    ├─ GA_Hero_Dash（ShooterCore）   同款结构体，频道换成 Ability.Dash.Duration.Message
    ├─ GA_AutoRespawn / GA_Grenade   同款结构体，别的频道
      │
      ▼  UGameplayMessageSubsystem（GameInstance 级总线）
      │
  监听方（蓝图，HUD）
    └─ W_AbilityProgress（ShooterCore\UserInterface\HUD\）
         AsyncAction_ListenForGameplayMessage(频道 = Ability.Interaction.Duration.Message)
         → OnMessageReceived(Payload: FLyraInteractionDurationMessage)
            ├─ Payload_Duration     → 更新进度条（ProgressBorder / ProgressText）
            └─ Payload_Instigator   → 判断是谁在按
         W_AbilityProgress 又被嵌在 W_ShooterHUDLayout 里显示在 HUD 上
```

---

## 二、用到它的地方就 4 处

| # | 文件 | 行 | 干什么 |
|---|---|---|---|
| 1 | `Interaction\LyraInteractionDurationMessage.h` | `:11` / `:13-24` | 标签声明 + 结构体定义 |
| 2 | `Interaction\Abilities\LyraGameplayAbility_Interact.cpp` | `:19` | 标签真正定义（`UE_DEFINE_GAMEPLAY_TAG`） |
| 3 | `Plugins\GameFeatures\ShooterExplorer\Content\Interact\GA_Interaction_Sit.uasset` | 蓝图 | **广播方**：造结构体 + `K2_BroadcastMessage` |
| 4 | `Plugins\GameFeatures\ShooterCore\Content\UserInterface\HUD\W_AbilityProgress.uasset` | 蓝图 | **监听方**：异步监听频道，更新进度条 |

C++ 里**没有任何代码** include 它或使用 `FLyraInteractionDurationMessage`（全项目只搜到上面第 1、2 处）。

---

## 三、第 1 处：结构体本体（`LyraInteractionDurationMessage.h:11-24`）

```cpp
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_INTERACTION_DURATION_MESSAGE);

USTRUCT(BlueprintType)
struct FLyraInteractionDurationMessage
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite)
	TObjectPtr<AActor> Instigator = nullptr;

	UPROPERTY(BlueprintReadWrite)
	float Duration = 0;
};
```

- `UE_DECLARE_GAMEPLAY_TAG_EXTERN` 只是**声明**变量，真正的定义（`UE_DEFINE_GAMEPLAY_TAG`）在 `LyraGameplayAbility_Interact.cpp:19`。
- `USTRUCT(BlueprintType)` + 两个字段都是 `BlueprintReadWrite` —— 蓝图里能造这个结构、能拆字段（广播方和监听方都是蓝图）。
- `Instigator`：**谁在按**（`AActor` 不是 `APlayerController`）—— 监听方用它判断「这条进度是不是给自己的」。
- `Duration`：**要按多久**（秒），`float` 类型，默认 0。

---

## 四、第 2 处：标签真正定义（`LyraGameplayAbility_Interact.cpp:19`）

```cpp
UE_DEFINE_GAMEPLAY_TAG_STATIC(TAG_Ability_Interaction_Activate, "Ability.Interaction.Activate");
UE_DEFINE_GAMEPLAY_TAG(TAG_INTERACTION_DURATION_MESSAGE, "Ability.Interaction.Duration.Message");
```

- 头文件里只有 `EXTERN` 声明，变量必须有一个定义处——就在这里。
- 字符串 `"Ability.Interaction.Duration.Message"` 就是消息总线上的**频道名**。
- 注意对比上一行：`Activate` 用的是 `_STATIC`（本文件私有），`Duration.Message` 用的是普通 `UE_DEFINE_GAMEPLAY_TAG`（对外可见，因为蓝图要按这个名字广播/监听）。

---

## 五、第 3 处：谁广播它 —— `GA_Interaction_Sit`（蓝图）

资产：`Plugins\GameFeatures\ShooterExplorer\Content\Interact\GA_Interaction_Sit.uasset`（ShooterExplorer 插件里的「坐下」交互技能蓝图）。

从资产里能读到的节点名 / 字符串：

| 资产里的字符串 | 对应蓝图里的东西 |
|---|---|
| `Ability.Interaction.Duration.Message` / `(TagName="Ability.Interaction.Duration.Message")` | 广播频道 |
| `K2Node_MakeStruct_LyraInteractionDurationMessage` / `LyraInteractionDurationMessage` | **Make Struct** 节点：造一个 `FLyraInteractionDurationMessage` |
| `Instigator` / `Duration` | 结构体的两个字段 |
| `GameplayMessageSubsystem` / `K2_BroadcastMessage` | `Broadcast Message` 节点：把结构体发到频道上 |
| `Ability.Interaction.Activate` | 技能触发事件标签（交互动作本身） |
| `Stop when Ability Ends` / `bStopWhenAbilityEnds` | 技能结束时的处理（停止进度显示） |

蓝图里的逻辑（按节点还原）：

```text
技能激活（收到 Ability.Interaction.Activate 事件）
  → Make Struct LyraInteractionDurationMessage
       Instigator = 自己（Avatar） / 按下的人
       Duration   = 配置好的长按秒数
  → GameplayMessageSubsystem.BroadcastMessage(Channel = Ability.Interaction.Duration.Message, Message)
```

- **为什么广播**：技能是「长按 N 秒才坐下」——要让玩家在屏幕上看到「按住进度条」，就得把「要按几秒、谁在按」发出去。
- 技能自己不画 UI，只管发消息；画进度条的是 HUD 控件（第 4 处）。

> 同一个结构体也被**别的进度类技能复用**：`GA_Hero_Dash`（`ShooterCore\Content\Game\Dash\`）同样 `MakeStruct LyraInteractionDurationMessage` + `K2_BroadcastMessage`，只是频道换成 `"Ability.Dash.Duration.Message"`。`GA_AutoRespawn` / `GA_Grenade` 也是同款。**结构体名字叫 Interaction，但实际是通用的「进度条消息」**。

---

## 六、第 4 处：谁接收它 —— `W_AbilityProgress`（蓝图 HUD 控件）

资产：`Plugins\GameFeatures\ShooterCore\Content\UserInterface\HUD\W_AbilityProgress.uasset`。

从资产里能读到的节点名 / 字符串：

| 资产里的字符串 | 对应蓝图里的东西 |
|---|---|
| `Ability.Interaction.Duration.Message` | 监听的频道 |
| `LyraInteractionDurationMessage` | 消息结构类型（`ListenForGameplayMessages` 的 Message Type） |
| `AsyncAction_ListenForGameplayMessage` / `K2Node_AsyncAction_ListenForGameplayMessages` | 异步监听节点（名字 `Listen For Duration Messages`） |
| `OnMessageReceived` / `On Message Received` | 收到消息的回调引脚 |
| `Payload_Duration` / `Payload_Instigator` | 从 Payload 拆出的两个字段 |
| `ProgressBorder` / `ProgressText` | 进度条控件 / 进度文字 |
| `M_UI_RadialProgress_Ability` | 环形进度条材质（进度填充用） |
| `SetVisibility` / `InVisibility` | 显隐切换（有进度显示，没进度隐藏） |

蓝图里的逻辑（按节点还原）：

```text
控件构造（Construct）
  → Async Action Listen For Gameplay Message
       Channel = Ability.Interaction.Duration.Message
       Message Type = LyraInteractionDurationMessage
  → OnMessageReceived(Payload)
       ├─ 看 Payload_Instigator 是不是自己（比对 GetOwningPlayerPawn）
       ├─ 用 Payload_Duration 设进度（ProgressBorder 的环形填充 / ProgressText）
       └─ SetVisibility(Visible)，技能结束后隐藏
```

- `Payload_Duration` = 这次要按的总时长 → 进度条按它走满。
- `Payload_Instigator` = 谁在按 → 只显示自己的进度，别人的不显示。
- 该控件在 `W_ShooterHUDLayout` 的 WidgetTree 里（之前查 HUD 布局时看到 `W_AbilityProgress_C` 与 `W_AbilityFailureFeedback` 并列），所以它跟着 HUD 一起出现在屏幕上。

---

## 七、一句话记住

> `LyraInteractionDurationMessage.h` 只是一个**频道标签 + 两个字段的消息结构**（`Instigator` 谁在按、`Duration` 要按多久）：
> 蓝图技能（`GA_Interaction_Sit` 等）造这个结构体、用 `K2_BroadcastMessage` 广播到 `"Ability.Interaction.Duration.Message"`；
> HUD 控件 `W_AbilityProgress` 用 `AsyncAction_ListenForGameplayMessage` 监听这个频道，按 `Duration` 刷进度条、按 `Instigator` 判断是不是自己。
> C++ 里除了定义标签，没有任何代码用它。

---

## 依据清单

- `Source\LyraGame\Interaction\LyraInteractionDurationMessage.h:11,13-24` —— 标签声明 + 结构体
- `Source\LyraGame\Interaction\Abilities\LyraGameplayAbility_Interact.cpp:19` —— 标签定义 `"Ability.Interaction.Duration.Message"`
- 全量扫描 C++：`Source\LyraGame`、`Source\LyraEditor`、`Plugins\*` 中除上述两处外 **0 命中**（无 include / 无结构体引用）
- 资产 `Plugins\GameFeatures\ShooterExplorer\Content\Interact\GA_Interaction_Sit.uasset` —— `K2Node_MakeStruct_LyraInteractionDurationMessage`、`K2_BroadcastMessage`、频道 `Ability.Interaction.Duration.Message`
- 资产 `Plugins\GameFeatures\ShooterCore\Content\UserInterface\HUD\W_AbilityProgress.uasset` —— `AsyncAction_ListenForGameplayMessage`、`Payload_Duration`、`Payload_Instigator`、`ProgressBorder`、`ProgressText`、`M_UI_RadialProgress_Ability`
- 资产 `Plugins\GameFeatures\ShooterCore\Content\Game\Dash\GA_Hero_Dash.uasset` —— 同款结构体 + `K2_BroadcastMessage`，频道 `Ability.Dash.Duration.Message`
- 还原工程 `Source\LyraGame\Interaction\LyraInteractionDurationMessage.h:19,24` —— 已复刻头文件；`LyraGameplayAbility_Interact.cpp` 还没复刻

**相关**：`InteractionOption哪里用到.md`（交互系统另一块）、`技能失败消息怎么弹给玩家看.md`（同款消息总线 + 蓝图控件接收）
