# 第 5 步逐行解释：`GameFeatureAction_AddWidgets` 是怎么把 HUD 布局挂到玩家身上的

> 承接 `技能失败提示涉及的文件和代码清单.md` 的第 5 步。
> 一句话：**不是某一句代码直接造控件；而是一条四段的链——① 动作启动时先「登记」要监听 `ALyraHUD` 出生（`AddToWorld`）→ ② HUD 出生发 `NAME_GameActorReady` 事件 → ③ 动作收到事件调 `AddWidgets` → ④ 拿着 `LayoutClass` 调 `PushContentToLayer_ForPlayer`，最终 `Layer->AddWidget(WidgetClass)` 把布局实例化挂到指定层。** 布局里嵌着的 `W_AbilityFailureFeedback` 就跟着一起被构造出来。

---

## 全景：四段链

```
① 体验加载 → ActionSet 的 Action 被激活
     UGameFeatureAction_AddWidgets::AddToWorld
       → 对 ALyraHUD 登记一个「出生以后叫我」的回调（HandleActorExtension）
② 玩家的 ALyraHUD 出生
     ALyraHUD::BeginPlay → SendGameFrameworkComponentExtensionEvent(this, NAME_GameActorReady)
       → 触发上面登记的回调 → HandleActorExtension(Actor, NAME_GameActorReady)
③ HandleActorExtension 看事件名 → 调 AddWidgets(Actor, ActiveData)
     └ 取出 HUD 所属的 LocalPlayer
     └ 遍历 Layout 数组：
          Entry.LayoutClass.Get()  → W_ShooterHUDLayout_C
          Entry.LayerID            → "UI.Layer.Game"
④ PushContentToLayer_ForPlayer(LocalPlayer, LayerID, LayoutClass)
     → RootLayout->PushWidgetToLayerStack(LayerName, WidgetClass)
          → Layer = GetLayerWidget(LayerName)       // 从 Layers 表里按标签拿层容器
          → Layer->AddWidget(WidgetClass)           // 真正实例化并放进层
```

---

## ① `AddToWorld`：先登记「等 HUD 出生叫我」

**文件**：`Source\LyraGame\GameFeatures\GameFeatureAction_AddWidget.cpp:91-109`

```cpp
void UGameFeatureAction_AddWidgets::AddToWorld(const FWorldContext& WorldContext, const FGameFeatureStateChangeContext& ChangeContext)
{
	UWorld* World = WorldContext.World();
	UGameInstance* GameInstance = WorldContext.OwningGameInstance;
	FPerContextData& ActiveData = ContextData.FindOrAdd(ChangeContext);

	if ((GameInstance != nullptr) && (World != nullptr) && World->IsGameWorld())
	{
		if (UGameFrameworkComponentManager* ComponentManager = UGameInstance::GetSubsystem<UGameFrameworkComponentManager>(GameInstance))
		{
			TSoftClassPtr<AActor> HUDActorClass = ALyraHUD::StaticClass();

			TSharedPtr<FComponentRequestHandle> ExtensionRequestHandle = ComponentManager->AddExtensionHandler(
				HUDActorClass,
				UGameFrameworkComponentManager::FExtensionHandlerDelegate::CreateUObject(this, &ThisClass::HandleActorExtension, ChangeContext));
			ActiveData.ComponentRequests.Add(ExtensionRequestHandle);
		}
	}
}
```

**逐行解释**：

| 行 | 在这干嘛 |
|---|---|
| `UWorld* World = WorldContext.World();` | 拿到这个动作所在的世界 |
| `UGameInstance* GameInstance = WorldContext.OwningGameInstance;` | 拿 GameInstance（拿它的子系统用） |
| `FPerContextData& ActiveData = ContextData.FindOrAdd(ChangeContext);` | 按「激活上下文」取该动作自己的运行时数据容器（每个上下文一份，避免客户端/服务端混） |
| `if (... World->IsGameWorld())` | 只在游戏世界（不是编辑器预览世界）里做 |
| `UGameInstance::GetSubsystem<UGameFrameworkComponentManager>(GameInstance)` | 拿「组件/扩展管理器」——它负责对「某类 Actor 出生」这件事发通知 |
| `TSoftClassPtr<AActor> HUDActorClass = ALyraHUD::StaticClass();` | 关心的是 `ALyraHUD` 这一类 Actor（玩家的 HUD） |
| `ComponentManager->AddExtensionHandler(HUDActorClass, FExtensionHandlerDelegate::CreateUObject(this, &ThisClass::HandleActorExtension, ChangeContext))` | **关键**：向管理器登记一个回调——以后每个 `ALyraHUD` 出生/就绪/销毁，都会以 `Actor + EventName` 形式回调 `this->HandleActorExtension`。此刻 HUD 可能还没生，所以这里只是「先挂号」 |
| `ActiveData.ComponentRequests.Add(ExtensionRequestHandle);` | 存下句柄，将来动作停用时好取消登记 |

**这一步在干嘛**：**先蹲着**。动作激活比玩家 HUD 出生早，所以不能直接拿 HUD，只能先登记一个监听。

---

## ② HUD 出生 → 发 `NAME_GameActorReady` → 回调 `HandleActorExtension`

**发事件的地方**：`Source\LyraGame\UI\LyraHUD.cpp:32-37`

```cpp
void ALyraHUD::BeginPlay()
{
	UGameFrameworkComponentManager::SendGameFrameworkComponentExtensionEvent(this, UGameFrameworkComponentManager::NAME_GameActorReady);

	Super::BeginPlay();
}
```

| 行 | 在这干嘛 |
|---|---|
| `SendGameFrameworkComponentExtensionEvent(this, NAME_GameActorReady)` | 玩家 HUD 一出生就在扩展管理器上喊一声「我准备好了」——上一步登记的所有回调都会收到 |
| `Super::BeginPlay();` | 然后走引擎 HUD 自己的初始化 |

**回调入口**：`GameFeatureAction_AddWidget.cpp:125-136`

```cpp
void UGameFeatureAction_AddWidgets::HandleActorExtension(AActor* Actor, FName EventName, FGameFeatureStateChangeContext ChangeContext)
{
	FPerContextData& ActiveData = ContextData.FindOrAdd(ChangeContext);
	if ((EventName == UGameFrameworkComponentManager::NAME_ExtensionRemoved) || (EventName == UGameFrameworkComponentManager::NAME_ReceiverRemoved))
	{
		RemoveWidgets(Actor, ActiveData);
	}
	else if ((EventName == UGameFrameworkComponentManager::NAME_ExtensionAdded) || (EventName == UGameFrameworkComponentManager::NAME_GameActorReady))
	{
		AddWidgets(Actor, ActiveData);
	}
}
```

| 行 | 在这干嘛 |
|---|---|
| `EventName` 判断 | 管理器会发多种事件；**移除**类事件（`ExtensionRemoved` / `ReceiverRemoved`）→ `RemoveWidgets` 把控件收回；**添加/就绪**类事件（`ExtensionAdded` / `GameActorReady`）→ `AddWidgets` 把控件挂上 |
| `Actor` 实参 | 就是那个刚出生或刚就绪的 `ALyraHUD` |

**这一步在干嘛**：HUD 一就绪就被「叫醒」，进到真正的挂载函数 `AddWidgets`。

---

## ③ `AddWidgets`：拿到 HUD 和它的 LocalPlayer，遍历配置

**文件**：`GameFeatureAction_AddWidget.cpp:138-165`

```cpp
void UGameFeatureAction_AddWidgets::AddWidgets(AActor* Actor, FPerContextData& ActiveData)
{
	ALyraHUD* HUD = CastChecked<ALyraHUD>(Actor);

	if (!HUD->GetOwningPlayerController())
	{
		return;
	}

	if (ULocalPlayer* LocalPlayer = Cast<ULocalPlayer>(HUD->GetOwningPlayerController()->Player))
	{
		FPerActorData& ActorData = ActiveData.ActorData.FindOrAdd(HUD);

		for (const FLyraHUDLayoutRequest& Entry : Layout)
		{
			if (TSubclassOf<UCommonActivatableWidget> ConcreteWidgetClass = Entry.LayoutClass.Get())
			{
				ActorData.LayoutsAdded.Add(UCommonUIExtensions::PushContentToLayer_ForPlayer(LocalPlayer, Entry.LayerID, ConcreteWidgetClass));
			}
		}

		UUIExtensionSubsystem* ExtensionSubsystem = HUD->GetWorld()->GetSubsystem<UUIExtensionSubsystem>();
		for (const FLyraHUDElementEntry& Entry : Widgets)
		{
			ActorData.ExtensionHandles.Add(ExtensionSubsystem->RegisterExtensionAsWidgetForContext(Entry.SlotID, LocalPlayer, Entry.WidgetClass.Get(), -1));
		}
	}
}
```

**逐行解释**：

| 行 | 在这干嘛 |
|---|---|
| `ALyraHUD* HUD = CastChecked<ALyraHUD>(Actor);` | 这个 Actor 一定是 `ALyraHUD`（因为是按 `ALyraHUD` 这类别登记的），转成 HUD 指针 |
| `if (!HUD->GetOwningPlayerController()) return;` | **HUD 还没绑定到玩家控制器**（比如刚创建还没 Possess）就什么都不做，等下次事件 |
| `Cast<ULocalPlayer>(HUD->GetOwningPlayerController()->Player)` | 拿到这个 HUD 属于哪个**本地玩家**——HUD/UI 都是本地的，按玩家分开（分屏时每个玩家一份） |
| `FPerActorData& ActorData = ActiveData.ActorData.FindOrAdd(HUD);` | 按 HUD 这个 Actor 存一份「这个 HUD 加了哪些控件」的记录（`LayoutsAdded` / `ExtensionHandles`），以后移除时好收 |
| `for (const FLyraHUDLayoutRequest& Entry : Layout)` | 遍历资产里 `Layout` 数组（`LAS_ShooterGame_StandardHUD` 里配的是 1 条：`LayerID="UI.Layer.Game"`、`LayoutClass=W_ShooterHUDLayout`） |
| `TSubclassOf<UCommonActivatableWidget> ConcreteWidgetClass = Entry.LayoutClass.Get();` | 从软类引用里**加载并拿到类对象**（`W_ShooterHUDLayout_C`）。空的话 `if` 不成立就跳过 |
| `ActorData.LayoutsAdded.Add(UCommonUIExtensions::PushContentToLayer_ForPlayer(LocalPlayer, Entry.LayerID, ConcreteWidgetClass));` | **核心一行**：把布局推到该玩家的 `UI.Layer.Game` 层。`PushContentToLayer_ForPlayer` 返回压上去后实例化的布局对象，存进 `LayoutsAdded` 记录 |
| 下面的 `Widgets` 循环 | 跟布局无关的零散控件（`W_AccoladeHostWidget` 等）——走 **UI 扩展点**（`UUIExtensionSubsystem::RegisterExtensionAsWidgetForContext`），按 `SlotID` 注册到 HUD 布局里 `ExtensionPoint_*` 槽位，不是本步要看的 `W_ShooterHUDLayout` 那条路 |

**这一步在干嘛**：把「资产配置」翻译成「操作」——拿到 LocalPlayer 后，对每条 Layout 调一次压层函数。

> 注：`W_AbilityFailureFeedback` 不在这里的 `Widgets` 数组里，它是**嵌在 `W_ShooterHUDLayout` 的 WidgetTree 里**的；所以它不需要独立压层，布局一实例化它就跟着出来。

---

## ④ 压层函数 → `PushWidgetToLayerStack` → `Layer->AddWidget`（真正实例化）

### 4.1 `PushContentToLayer_ForPlayer`

**文件**：`Plugins\CommonGame\Source\Private\CommonUIExtensions.cpp:55-74`

```cpp
UCommonActivatableWidget* UCommonUIExtensions::PushContentToLayer_ForPlayer(const ULocalPlayer* LocalPlayer, FGameplayTag LayerName, TSubclassOf<UCommonActivatableWidget> WidgetClass)
{
	if (!ensure(LocalPlayer) || !ensure(WidgetClass != nullptr))
	{
		return nullptr;
	}

	if (UGameUIManagerSubsystem* UIManager = LocalPlayer->GetGameInstance()->GetSubsystem<UGameUIManagerSubsystem>())
	{
		if (UGameUIPolicy* Policy = UIManager->GetCurrentUIPolicy())
		{
			if (UPrimaryGameLayout* RootLayout = Policy->GetRootLayout(CastChecked<UCommonLocalPlayer>(LocalPlayer)))
			{
				return RootLayout->PushWidgetToLayerStack(LayerName, WidgetClass);
			}
		}
	}

	return nullptr;
}
```

| 行 | 在这干嘛 |
|---|---|
| `ensure(LocalPlayer)` / `ensure(WidgetClass != nullptr)` | 前置空检查 |
| `LocalPlayer->GetGameInstance()->GetSubsystem<UGameUIManagerSubsystem>()` | 拿 UI 管理器子系统（GameInstance 级） |
| `UIManager->GetCurrentUIPolicy()` | 拿当前 UI 策略（决定不同界面用哪套布局策略） |
| `Policy->GetRootLayout(CastChecked<UCommonLocalPlayer>(LocalPlayer))` | 拿到这个玩家**唯一的根布局** `UPrimaryGameLayout`（每个玩家一份，所有层都挂在它上面） |
| `RootLayout->PushWidgetToLayerStack(LayerName, WidgetClass)` | 把布局推给根布局，按 `LayerName` 选层 |

### 4.2 `PushWidgetToLayerStack`

**文件**：`Plugins\CommonGame\Source\Public\PrimaryGameLayout.h:93-110`

```cpp
	template <typename ActivatableWidgetT = UCommonActivatableWidget>
	ActivatableWidgetT* PushWidgetToLayerStack(FGameplayTag LayerName, UClass* ActivatableWidgetClass)
	{
		return PushWidgetToLayerStack<ActivatableWidgetT>(LayerName, ActivatableWidgetClass, [](ActivatableWidgetT&) {});
	}

	template <typename ActivatableWidgetT = UCommonActivatableWidget>
	ActivatableWidgetT* PushWidgetToLayerStack(FGameplayTag LayerName, UClass* ActivatableWidgetClass, TFunctionRef<void(ActivatableWidgetT&)> InitInstanceFunc)
	{
		static_assert(TIsDerivedFrom<ActivatableWidgetT, UCommonActivatableWidget>::IsDerived, "Only CommonActivatableWidgets can be used here");

		if (UCommonActivatableWidgetContainerBase* Layer = GetLayerWidget(LayerName))
		{
			return Layer->AddWidget<ActivatableWidgetT>(ActivatableWidgetClass, InitInstanceFunc);
		}

		return nullptr;
	}
```

| 行 | 在这干嘛 |
|---|---|
| `PushWidgetToLayerStack(LayerName, WidgetClass)`（第一个重载） | 直接转调第二个重载，塞一个空的 `InitInstanceFunc`（不需要特殊初始化） |
| `static_assert(TIsDerivedFrom<...>)` | 编译期约束：只能推 `UCommonActivatableWidget` 的后代（`ULyraHUDLayout` → `ULyraActivatableWidget` → `UCommonActivatableWidget` 满足） |
| `GetLayerWidget(LayerName)` | 按标签从根布局的 `Layers` 表里拿**该层的容器**（`UCommonActivatableWidgetContainerBase`） |
| `Layer->AddWidget<ActivatableWidgetT>(ActivatableWidgetClass, InitInstanceFunc)` | **真正实例化**布局对象并加进层里。`UCommonActivatableWidgetContainer` 的 `AddWidget` 会 `CreateWidget`、激活、触发 `NativeConstruct`——`W_ShooterHUDLayout` 里的 `W_AbilityFailureFeedback` 这时被构造出来，它的 Construct 里就开始监听失败消息了 |
| `return nullptr;` | 该层没注册（没在 `W_ShooterHUDLayout`/根布局里配过这个标签）就返回空 |

### 4.3 `GetLayerWidget` 和层容器从哪来

**文件**：`Plugins\CommonGame\Source\Private\PrimaryGameLayout.cpp:129-132`

```cpp
UCommonActivatableWidgetContainerBase* UPrimaryGameLayout::GetLayerWidget(FGameplayTag LayerName)
{
	return Layers.FindRef(LayerName);
}
```

`Layers` 是根布局里的 `TMap<FGameplayTag, TObjectPtr<UCommonActivatableWidgetContainerBase>>`（`PrimaryGameLayout.h:135-136`）——它由 `UPrimaryGameLayout::RegisterLayer`（`PrimaryGameLayout.cpp:89-101`）填：

```cpp
void UPrimaryGameLayout::RegisterLayer(FGameplayTag LayerTag, UCommonActivatableWidgetContainerBase* LayerWidget)
{
	if (!IsDesignTime())
	{
		LayerWidget->OnTransitioningChanged.AddUObject(this, &UPrimaryGameLayout::OnWidgetStackTransitioning);
		LayerWidget->SetTransitionDuration(0.0);

		Layers.Add(LayerTag, LayerWidget);
	}
}
```

| 行 | 在这干嘛 |
|---|---|
| `Layers.Add(LayerTag, LayerWidget)` | 把「某个标签（如 `UI.Layer.Game`）→ 那个层容器控件」记进表里；层容器是根布局 UI 蓝图里摆好的 `UCommonActivatableWidgetStack`，靠蓝图里调用 `RegisterLayer` 注册进来 |

所以 `GetLayerWidget("UI.Layer.Game")` 能拿到层容器，`AddWidget` 才能往这个层的栈上压 `W_ShooterHUDLayout`。

### 4.4 移除时：`RemoveWidgets`

**文件**：`GameFeatureAction_AddWidget.cpp:167-190`

```cpp
void UGameFeatureAction_AddWidgets::RemoveWidgets(AActor* Actor, FPerContextData& ActiveData)
{
	ALyraHUD* HUD = CastChecked<ALyraHUD>(Actor);
	FPerActorData* ActorData = ActiveData.ActorData.Find(HUD);

	if (ActorData)
	{
		for (TWeakObjectPtr<UCommonActivatableWidget>& AddedLayout : ActorData->LayoutsAdded)
		{
			if (AddedLayout.IsValid())
			{
				AddedLayout->DeactivateWidget();
			}
		}
		...
```

| 行 | 在这干嘛 |
|---|---|
| `ActiveData.ActorData.Find(HUD)` | 找这个 HUD 挂过的那批记录 |
| `AddedLayout->DeactivateWidget()` | 把之前压上去的布局**关掉**（反激活，容器会把它从层里移除） |
| `ActiveData.ActorData.Remove(HUD)` | 清记录 |

（触发时机：HUD 销毁/控制器移除时，扩展管理器发 `NAME_ExtensionRemoved` / `NAME_ReceiverRemoved` → 走 `HandleActorExtension` 里的 `RemoveWidgets` 分支。）

---

## 总结：一句话把挂载说清

> `AddToWorld` 先对 `ALyraHUD` 登记回调 → HUD 出生 `BeginPlay` 喊 `NAME_GameActorReady` → `HandleActorExtension` 收到调 `AddWidgets` → 拿到 HUD 的 `ULocalPlayer`，遍历资产里的 `Layout`：`PushContentToLayer_ForPlayer(LocalPlayer, "UI.Layer.Game", W_ShooterHUDLayout_C)` → 拿到玩家根布局 `UPrimaryGameLayout` → `GetLayerWidget("UI.Layer.Game")` 找到层容器 → `Layer->AddWidget(W_ShooterHUDLayout_C)` 实例化并压进层 → 布局里的 `W_AbilityFailureFeedback` 跟着构造出来，开始监听频道。

---

## 依据清单

- `Source\LyraGame\GameFeatures\GameFeatureAction_AddWidget.cpp:91-109` —— `AddToWorld` 登记扩展处理器
- `Source\LyraGame\GameFeatures\GameFeatureAction_AddWidget.cpp:125-136` —— `HandleActorExtension` 按事件名分发
- `Source\LyraGame\GameFeatures\GameFeatureAction_AddWidget.cpp:138-165` —— `AddWidgets`（含 `PushContentToLayer_ForPlayer` 那行）
- `Source\LyraGame\GameFeatures\GameFeatureAction_AddWidget.cpp:167-190` —— `RemoveWidgets`
- `Source\LyraGame\UI\LyraHUD.cpp:32-37` —— `BeginPlay` 发 `NAME_GameActorReady`
- `Plugins\CommonGame\Source\Private\CommonUIExtensions.cpp:55-74` —— `PushContentToLayer_ForPlayer`
- `Plugins\CommonGame\Source\Public\PrimaryGameLayout.h:93-110,135-136` —— `PushWidgetToLayerStack` / `Layers`
- `Plugins\CommonGame\Source\Private\PrimaryGameLayout.cpp:89-101,129-132` —— `RegisterLayer` / `GetLayerWidget`
- 资产 `LAS_ShooterGame_StandardHUD.uasset`、`W_ShooterHUDLayout.uasset` —— `LayerID="UI.Layer.Game"`、`LayoutClass=W_ShooterHUDLayout`、`WidgetTree` 含 `W_AbilityFailureFeedback`

**相关**：`技能失败提示涉及的文件和代码清单.md`（六步总览）、`技能失败消息怎么弹给玩家看.md`
