# `GameplayMessageProcessor.h` / `.cpp` 哪里用到

> 这个文件是「消息处理器组件」的**基类**——继承 `UActorComponent`，带 `LYRAGAME_API` 导出 + `UCLASS(BlueprintType, Blueprintable, meta=(BlueprintSpawnableComponent))`，子类重写 `StartListening()` 注册订阅，基类的 `BeginPlay` / `EndPlay` 负责调起和统一退订。
> 一句话：**C++ 里只有 3 个派生类用到它，全在 ShooterCore 插件**——`UAssistProcessor`、`UElimChainProcessor`、`UElimStreakProcessor`（都在 `Plugins\GameFeatures\ShooterCore\Source\ShooterCoreRuntime\`）；`Source\LyraGame` 本体里只有它自己的 `.cpp` include。

---

## 一、这个文件是什么（快速过）

`Messages\GameplayMessageProcessor.h:14-43`（源项目原文）：

```cpp
/**
 * UGameplayMessageProcessor
 *
 * Base class for any message processor which observes other gameplay messages
 * and potentially re-emits updates (e.g., when a chain or combo is detected)
 *
 * Note that these processors are spawned on the server once (not per player)
 * and should do their own internal filtering if only relevant for some players.
 */
UCLASS(BlueprintType, Blueprintable, meta=(BlueprintSpawnableComponent))
class LYRAGAME_API UGameplayMessageProcessor : public UActorComponent
{
	GENERATED_BODY()

public:
	//~UActorComponent interface
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	//~End of UActorComponent interface

	virtual void StartListening();
	virtual void StopListening();

protected:
	void AddListenerHandle(FGameplayMessageListenerHandle&& Handle);
	double GetServerTime() const;

private:
	TArray<FGameplayMessageListenerHandle> ListenerHandles;
};
```

**逐行解释**：

| 符号 | 解释 |
|---|---|
| `UCLASS(BlueprintType, Blueprintable, meta=(BlueprintSpawnableComponent))` | 蓝图可用 + 可被蓝图继承 + 能作为组件加到 Actor 上 |
| `LYRAGAME_API` | 导出宏，所以 ShooterCore 插件能继承它 |
| `BeginPlay()` | 父类调完 `Super::BeginPlay()` 后调 `StartListening()`（`.cpp:10-15`） |
| `EndPlay()` | 先 `StopListening()`，再把 `ListenerHandles` 里所有句柄 `UnregisterListener` 并清空（`.cpp:17-30`） |
| `StartListening()` / `StopListening()` | 虚函数钩子；基类是空实现，派生类重写注册 / 清理订阅 |
| `AddListenerHandle(FGameplayMessageListenerHandle&&)` | 派生类注册监听时调用，把句柄存进数组等 `EndPlay` 统一退订（`.cpp:41-44`，`MoveTemp`） |
| `GetServerTime()` | 取 `GameState->GetServerWorldTimeSeconds()`；取不到返回 `0.0`（`.cpp:46-56`） |
| `ListenerHandles` | 已注册句柄数组（非 `UPROPERTY`，因为句柄不是 `UObject`） |

> 基类自身没有任何消息订阅逻辑——它只做「生命周期包管」：`BeginPlay` 调你、`EndPlay` 帮你把剩下的监听全退掉。

---

## 二、哪里用到（C++ 层）

在 `Source\LyraGame`、`Source\LyraEditor`、`Plugins\*` 的 `.h/.cpp/.cs` 里找 `GameplayMessageProcessor` / `StartListening` / `StopListening` / `AddListenerHandle` / `GetServerTime`，命中只有：

| 文件 | 位置 | 内容 |
|---|---|---|
| `Source\LyraGame\Messages\GameplayMessageProcessor.h` | `:24` / `:30-31,34-35,38-39,42` | 类 + 成员声明 |
| `Source\LyraGame\Messages\GameplayMessageProcessor.cpp` | `:3` / `:10-56` | include + 6 个函数实现 |
| `Plugins\...\ShooterCoreRuntime\Public\MessageProcessors\AssistProcessor.h` | `:5` / `:28` / `:33` | `#include "Messages/GameplayMessageProcessor.h"` / `class UAssistProcessor : public UGameplayMessageProcessor` / `StartListening() override` |
| `Plugins\...\ShooterCoreRuntime\Public\MessageProcessors\ElimChainProcessor.h` | `:5` / `:27` / `:32` | 同款（`class UElimChainProcessor : public UGameplayMessageProcessor`） |
| `Plugins\...\ShooterCoreRuntime\Public\MessageProcessors\ElimStreakProcessor.h` | `:5` / `:17` / `:22` | 同款（`class UElimStreakProcessor : public UGameplayMessageProcessor`） |
| `Plugins\...\Private\MessageProcessors\AssistProcessor.cpp` | `:16-20` | `StartListening()` 里两次 `AddListenerHandle(MessageSubsystem.RegisterListener(...))` |
| `Plugins\...\Private\MessageProcessors\ElimChainProcessor.cpp` | `:16-19` / `:29` | `StartListening()` 一次 `AddListenerHandle(...)`；`OnEliminationMessage` 里调 `GetServerTime()` |
| `Plugins\...\Private\MessageProcessors\ElimStreakProcessor.cpp` | `:16-19` | `StartListening()` 一次 `AddListenerHandle(...)` |

**别处 0 命中**：`Source\LyraGame` 其余文件、`Source\LyraEditor` 都没有引用它。

### 三个派生类

| 派生类 | 头 / 源 | 监听频道 | 重写/使用的基类成员 |
|---|---|---|---|
| `UAssistProcessor` | `AssistProcessor.h:28` / `.cpp` | `Lyra.Elimination.Message`、`Lyra.Damage.Message` | `StartListening()` override；`AddListenerHandle()` ×2 |
| `UElimChainProcessor` | `ElimChainProcessor.h:27` / `.cpp` | `Lyra.Elimination.Message` | `StartListening()` override；`AddListenerHandle()`；`GetServerTime()` |
| `UElimStreakProcessor` | `ElimStreakProcessor.h:17` / `.cpp` | `Lyra.Elimination.Message` | `StartListening()` override；`AddListenerHandle()` |

**三个派生类的共同写法**（`AssistProcessor.cpp:16-21`）：

```cpp
void UAssistProcessor::StartListening()
{
	UGameplayMessageSubsystem& MessageSubsystem = UGameplayMessageSubsystem::Get(this);
	AddListenerHandle(MessageSubsystem.RegisterListener(TAG_Lyra_Elimination_Message, this, &ThisClass::OnEliminationMessage));
	AddListenerHandle(MessageSubsystem.RegisterListener(TAG_Lyra_Damage_Message, this, &ThisClass::OnDamageMessage));
}
```

**逐行解释**：

| 行 | 解释 |
|---|---|
| `StartListening()` | 派生类重写基类的虚函数——`BeginPlay` 时基类会自动调它 |
| `UGameplayMessageSubsystem::Get(this)` | 从组件拿 World 上下文取消息子系统 |
| `RegisterListener(频道, this, &回调)` | 注册监听，返回 `FGameplayMessageListenerHandle` |
| `AddListenerHandle(...)` | 把句柄交给基类存进 `ListenerHandles`，等 `EndPlay` 统一退订 |

> 关键：派生类**不用写 `EndPlay` / 不用手动退订**——只要通过 `AddListenerHandle` 交上去，基类 `EndPlay` 会把 `ListenerHandles` 里的全部 `UnregisterListener` 掉。

---

## 三、完整使用版图

```
UGameplayMessageProcessor（抽象基类，UActorComponent 子类）
  │   BeginPlay() → StartListening()
  │   EndPlay()   → StopListening() → 遍历 ListenerHandles 逐个 UnregisterListener() + Empty()
  │
  ├─ UAssistProcessor          （ShooterCoreRuntime\MessageProcessors\AssistProcessor）
  │    ├─ override StartListening()        → AddListenerHandle ×2（淘汰 + 伤害频道）
  │    ├─ OnDamageMessage                  → 记伤害，给协助判定攒数据
  │    └─ OnEliminationMessage             → 给助攻者发 Lyra.Assist.Message
  │
  ├─ UElimChainProcessor       （ShooterCoreRuntime\MessageProcessors\ElimChainProcessor）
  │    ├─ override StartListening()        → AddListenerHandle ×1（淘汰频道）
  │    ├─ OnEliminationMessage             → GetServerTime() 判时间窗 → 计连杀链 → 发消息
  │    └─ 用 GetServerTime()
  │
  └─ UElimStreakProcessor      （ShooterCoreRuntime\MessageProcessors\ElimStreakProcessor）
       ├─ override StartListening()        → AddListenerHandle ×1（淘汰频道）
       └─ OnEliminationMessage             → 计击杀连击 → 发消息
```

---

## 四、派生类怎么被挂到世界上（看代码能说的）

`UCLASS` 上写了 `meta=(BlueprintSpawnableComponent)` 且 `Blueprintable`，三个派生类的 `UCLASS()` 都是普通标记（`AssistProcessor.h:27` 等）——**代码里没有任何 `CreateDefaultSubobject` / `NewObject` / `AddComponent` 去构造它们**。

也就是说，这三个处理器是**作为组件被蓝图 / 关卡里的 Actor 挂上去的**（可 spawn 组件 + 蓝图可继承），C++ 源码里只定义类、不负责实例化。

（注释也说得很直接：`these processors are spawned on the server once (not per player)`——服务端 spawn 一次。）

---

## 五、顺带看到的细节

1. **还原工程状态**：`Source\LyraGame\Messages\GameplayMessageProcessor.cpp` 已复刻（`.cpp:4` include + 6 个实现）；`Source` 里目前没有任何派生类引用它——三个 ShooterCore 处理器还没复刻进来。
2. **`GameplayMessageProcessor` 本身没有 `UFUNCTION`**：`StartListening` / `StopListening` 是普通虚函数（蓝图子类没法 override，只能 C++ 继承重写），所以它的派生类都是 C++ 类（`UAssistProcessor` 等）。
3. **`GetServerTime()` 返回 `0.0` 的兜底**：`GetWorld()->GetGameState()` 为空时返回 0，调用方（`ElimChainProcessor`）拿它做 `History.LastEliminationTime + ChainTimeLimit < CurrentTime` 比较。

---

## 六、一句话记住

> `UGameplayMessageProcessor` = **「消息处理器组件」的基类**：`BeginPlay` 自动调 `StartListening()`，`EndPlay` 自动把 `ListenerHandles` 里所有监听全部退订。
> 子类只要重写 `StartListening()`，在里头 `AddListenerHandle(MessageSubsystem.RegisterListener(...))` 就行，生命周期/退订由基类包管。
> C++ 里只有 ShooterCore 插件的 3 个派生类用它：`UAssistProcessor`、`UElimChainProcessor`、`UElimStreakProcessor`。

---

## 依据清单

- 权威源 `Source\LyraGame\Messages\GameplayMessageProcessor.h:23-43` —— 类声明 + 全部成员
- 权威源 `Source\LyraGame\Messages\GameplayMessageProcessor.cpp:10-56` —— `BeginPlay` / `EndPlay` / `StartListening` / `StopListening` / `AddListenerHandle` / `GetServerTime`
- 权威源 `Plugins\GameFeatures\ShooterCore\Source\ShooterCoreRuntime\Public\MessageProcessors\AssistProcessor.h:5,28,33` / `.cpp:16-21`
- 权威源 `Plugins\GameFeatures\ShooterCore\Source\ShooterCoreRuntime\Public\MessageProcessors\ElimChainProcessor.h:5,27,32` / `.cpp:16-19,29`
- 权威源 `Plugins\GameFeatures\ShooterCore\Source\ShooterCoreRuntime\Public\MessageProcessors\ElimStreakProcessor.h:5,17,22` / `.cpp:16-19`
- 全量扫描：`Source\LyraGame`、`Source\LyraEditor` 除本文件对以外 0 命中；`Plugins\*` 中仅上述 3 个派生类命中
- 还原工程 `Source\LyraGame\Messages\GameplayMessageProcessor.h:33`、`.cpp:4,15,25,47,53,58,65` —— 同款，目前无派生类

**相关**：`LyraVerbMessage哪里用到.md`（这些处理器回调的形参类型）、`LyraVerbMessageHelpers哪里用到.md`（`GetPlayerStateFromObject` 在 `AssistProcessor` 里的调用）