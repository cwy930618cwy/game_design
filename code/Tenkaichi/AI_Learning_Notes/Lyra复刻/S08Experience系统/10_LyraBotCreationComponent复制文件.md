# 10 — `GameModes\LyraBotCreationComponent.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraBotCreationComponent.h`（**63 行**）+ `.cpp`（**182 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\GameModes\LyraBotCreationComponent.h` + `.cpp`
> **用法**：照下面逐行敲，**注释行整行 `//` 都不要抄**（`/** */` 块注释已译中文，`/**` `*/` 保留）。
> ⚠️ **S08 第 10 轮 —— S08 收官**。
> ⚠️ **全工程首次**：`UCLASS(Blueprintable, Abstract)`、`BlueprintNativeEvent`、`BlueprintAuthorityOnly`、`WITH_SERVER_CODE` / `!WITH_SERVER_CODE` 双实现。
> ⚠️ **`.cpp` 第 60 行是一个「两个 Tab 的空白行」**（`'\t\t'`）—— 源项目原文。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、`LyraBotCreationComponent.h`（63 行代码 / 101 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利
// Copyright Epic Games, Inc. All Rights Reserved.

// 只编译一次
#pragma once

// 引入游戏状态组件头；UGameStateComponent（本类的父类）在这里
#include "Components/GameStateComponent.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "LyraBotCreationComponent.generated.h"

// 前置声明 Experience 定义；第 26 行的形参类型
class ULyraExperienceDefinition;
// 前置声明 Pawn 配置数据；★ 本文件其实用不到（源项目原文，照抄）
class ULyraPawnData;
// 前置声明 AI 控制器；第 33 / 42 行的类型
class AAIController;

// 声明为 UCLASS；★ Blueprintable 可派生蓝图，Abstract 抽象类（不能直接放场景）
UCLASS(Blueprintable, Abstract)
// 继承游戏状态组件；★ 没有 LYRAGAME_API
class ULyraBotCreationComponent : public UGameStateComponent
{
// UHT 生成的样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:
// 构造函数声明；形参带默认值 = FObjectInitializer::Get()
	ULyraBotCreationComponent(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	//~UActorComponent 接口
// 覆写：开始播放时（注册 Experience 加载完成的回调）
	virtual void BeginPlay() override;
	//~UActorComponent 接口结束

// 访问修饰符 private
private:
// Experience 加载完成回调（低优先级）
	void OnExperienceLoaded(const ULyraExperienceDefinition* Experience);

// 访问修饰符 protected
protected:
// 默认值可编辑、蓝图只读；分类 Gameplay
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=Gameplay)
// 字段本体：要创建多少个机器人（默认 5）
	int32 NumBotsToCreate = 5;

// 默认值可编辑、蓝图只读；分类 Gameplay
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=Gameplay)
// 字段本体：机器人控制器类（TSubclassOf）
	TSubclassOf<AAIController> BotControllerClass;

// 默认值可编辑、蓝图只读；分类 Gameplay
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=Gameplay)
// 字段本体：随机机器人名字列表
	TArray<FString> RandomBotNames;

// 剩余的机器人名字（运行时消耗）
	TArray<FString> RemainingBotNames;

// 访问修饰符 protected（第二次出现 —— 源项目原文）
protected:
// 临时（不序列化）
	UPROPERTY(Transient)
// 字段本体：已生成的机器人控制器列表
	TArray<TObjectPtr<AAIController>> SpawnedBotList;

	/** 总是创建一个机器人 */
// 蓝图可调用 + 仅服务器权威端；分类 Gameplay
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Gameplay)
// 生成一个机器人（虚函数，可被蓝图/子类覆写）
	virtual void SpawnOneBot();

	/** 尽可能删除最后创建的机器人 */
// 蓝图可调用 + 仅服务器权威端；分类 Gameplay
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Gameplay)
// 删除最后生成的机器人（虚函数）
	virtual void RemoveOneBot();

	/** 生成机器人直到数量达到 NumBotsToCreate */
// ★ BlueprintNativeEvent：蓝图可覆写的事件（实现要带 _Implementation）
	UFUNCTION(BlueprintNativeEvent, BlueprintAuthorityOnly, Category=Gameplay)
// 生成机器人直到 NumBotsToCreate 个
	void ServerCreateBots();

// 服务器代码专属条件编译（WITH_SERVER_CODE）
#if WITH_SERVER_CODE
// 访问修饰符 public（第三次出现 —— 源项目原文）
public:
// 作弊命令：加一个机器人（内联在头里）
	void Cheat_AddBot() { SpawnOneBot(); }
// 作弊命令：删一个机器人（内联在头里）
	void Cheat_RemoveBot() { RemoveOneBot(); }

// 生成机器人名字（按玩家索引 / 随机）
	FString CreateBotName(int32 PlayerIndex);
// 服务器代码条件编译结束
#endif
};
```

---

## 二、`LyraBotCreationComponent.cpp`（182 行代码 / 279 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利
// Copyright Epic Games, Inc. All Rights Reserved.

// 引入自己的头文件
#include "LyraBotCreationComponent.h"
// 引入游戏模式头（S08 第 9 轮已建）
#include "LyraGameMode.h"
// 引入世界头；UWorld 需要
#include "Engine/World.h"
// 引入玩家状态头；APlayerState 需要
#include "GameFramework/PlayerState.h"
// 引入 Experience 管理器组件头（S08 第 5 轮已建）
#include "GameModes/LyraExperienceManagerComponent.h"
// 引入开发者设置头；ULyraDeveloperSettings 在这里
#include "Development/LyraDeveloperSettings.h"
// 引入 Pawn 扩展组件头；ULyraPawnExtensionComponent 在这里
#include "Character/LyraPawnExtensionComponent.h"
// 引入 AI 控制器头；AAIController 在这里
#include "AIController.h"
// 引入游戏静态工具头；UGameplayStatics 需要
#include "Kismet/GameplayStatics.h"
// 引入 Lyra 血量组件头；ULyraHealthComponent 在这里
#include "Character/LyraHealthComponent.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraBotCreationComponent)

// 构造函数：转发 ObjectInitializer 给父类
ULyraBotCreationComponent::ULyraBotCreationComponent(const FObjectInitializer& ObjectInitializer)
// 初始化列表：转发给父类 UGameStateComponent
	: Super(ObjectInitializer)
{
}

// 覆写 BeginPlay：注册 Experience 加载完成的低优先级回调
void ULyraBotCreationComponent::BeginPlay()
{
// 先调父类
	Super::BeginPlay();

// 监听 Experience 加载完成
	// Listen for the experience load to complete
// 取游戏状态（GetGameStateChecked 取不到会断言）
	AGameStateBase* GameState = GetGameStateChecked<AGameStateBase>();
// 在游戏状态上找 Experience 管理器组件
	ULyraExperienceManagerComponent* ExperienceComponent = GameState->FindComponentByClass<ULyraExperienceManagerComponent>();
// 组件必须存在
	check(ExperienceComponent);
// 注册低优先级回调（加载完调 OnExperienceLoaded）
	ExperienceComponent->CallOrRegister_OnExperienceLoaded_LowPriority(FOnLyraExperienceLoaded::FDelegate::CreateUObject(this, &ThisClass::OnExperienceLoaded));
}

// Experience 加载完成回调：服务器权威端才创建机器人
void ULyraBotCreationComponent::OnExperienceLoaded(const ULyraExperienceDefinition* Experience)
{
// 服务器代码专属条件编译
#if WITH_SERVER_CODE
// 只有服务器权威端才做
	if (HasAuthority())
	{
// 开始创建机器人
		ServerCreateBots();
	}
// 服务器代码条件编译结束
#endif
}

// 服务器代码专属条件编译开始
#if WITH_SERVER_CODE

// 覆写蓝图事件 ServerCreateBots（必须带 _Implementation 后缀）
void ULyraBotCreationComponent::ServerCreateBots_Implementation()
{
// 没配机器人控制器类就不生成
	if (BotControllerClass == nullptr)
	{
// 直接返回
		return;
	}

// 把「剩余名字」重置成配置里的名字列表
	RemainingBotNames = RandomBotNames;

// 决定要生成多少个机器人
	// Determine how many bots to spawn
// 先取默认数量
	int32 EffectiveBotCount = NumBotsToCreate;

// 让开发者设置有机会覆盖它
	// Give the developer settings a chance to override it
// 编辑器里才读开发者设置
	if (GIsEditor)
	{
// 取开发者设置 CDO
		const ULyraDeveloperSettings* DeveloperSettings = GetDefault<ULyraDeveloperSettings>();
		
// 开发者设置里打开了覆盖
		if (DeveloperSettings->bOverrideBotCount)
		{
// 用开发者设置里的数量
			EffectiveBotCount = DeveloperSettings->OverrideNumPlayerBotsToSpawn;
		}
	}

// 让 URL 选项也有机会覆盖它
	// Give the URL a chance to override it
// 能取到游戏模式基类
	if (AGameModeBase* GameModeBase = GetGameMode<AGameModeBase>())
	{
// 从 OptionsString 读 NumBots 整数选项
		EffectiveBotCount = UGameplayStatics::GetIntOption(GameModeBase->OptionsString, TEXT("NumBots"), EffectiveBotCount);
	}

// 循环生成
	// Create them
// 循环 EffectiveBotCount 次
	for (int32 Count = 0; Count < EffectiveBotCount; ++Count)
	{
// 每次生成一个机器人
		SpawnOneBot();
	}
}

// 生成机器人名字：先从名单里随机挑，名单空了就随机编号拼
FString ULyraBotCreationComponent::CreateBotName(int32 PlayerIndex)
{
// 结果名字
	FString Result;
// 名单里还有名字
	if (RemainingBotNames.Num() > 0)
	{
// 随机挑一个下标
		const int32 NameIndex = FMath::RandRange(0, RemainingBotNames.Num() - 1);
// 取这个名字
		Result = RemainingBotNames[NameIndex];
// 从名单里移除（RemoveAtSwap：把末尾元素挪过来）
		RemainingBotNames.RemoveAtSwap(NameIndex);
	}
// 名单空了
	else
	{
//@TODO: 目前只有玩家才会初始化 PlayerId
		//@TODO: PlayerId is only being initialized for players right now
// 随机取一个 260~360 的编号
		PlayerIndex = FMath::RandRange(260, 260+100);
// 拼成 "Tinplate <数字>"
		Result = FString::Printf(TEXT("Tinplate %d"), PlayerIndex);
	}
// 返回名字
	return Result;
}

// 生成一个机器人
void ULyraBotCreationComponent::SpawnOneBot()
{
// 生成参数
	FActorSpawnParameters SpawnInfo;
// 碰撞处理：总是生成（不管撞到什么）
	SpawnInfo.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
// 覆盖关卡：用组件所在的关卡
	SpawnInfo.OverrideLevel = GetComponentLevel();
// 临时标记：不存进地图
	SpawnInfo.ObjectFlags |= RF_Transient;
// 生成 AI 控制器（位置与朝向都是零）
	AAIController* NewController = GetWorld()->SpawnActor<AAIController>(BotControllerClass, FVector::ZeroVector, FRotator::ZeroRotator, SpawnInfo);

// 生成成功
	if (NewController != nullptr)
	{
// 取 Lyra 游戏模式
		ALyraGameMode* GameMode = GetGameMode<ALyraGameMode>();
// 必须存在
		check(GameMode);

// 玩家状态存在
		if (NewController->PlayerState != nullptr)
		{
// 用 CreateBotName 给机器人起名（按 PlayerId）
			NewController->PlayerState->SetPlayerName(CreateBotName(NewController->PlayerState->GetPlayerId()));
		}

// 调游戏模式的通用玩家初始化
		GameMode->GenericPlayerInitialization(NewController);
// 让游戏模式重启（生成 Pawn）
		GameMode->RestartPlayer(NewController);

// 已经生成了 Pawn
		if (NewController->GetPawn() != nullptr)
		{
// 在 Pawn 上找扩展组件
			if (ULyraPawnExtensionComponent* PawnExtComponent = NewController->GetPawn()->FindComponentByClass<ULyraPawnExtensionComponent>())
			{
// 检查默认初始化
				PawnExtComponent->CheckDefaultInitialization();
			}
		}

// 把新控制器加进已生成列表
		SpawnedBotList.Add(NewController);
	}
}

// 删除一个机器人（随机挑一个）
void ULyraBotCreationComponent::RemoveOneBot()
{
// 列表非空才删
	if (SpawnedBotList.Num() > 0)
	{
// 目前随机删一个（反正机器人都一样）；以后可以按技巧高低等挑
		// Right now this removes a random bot as they're all the same; could prefer to remove one
		// that's high skill or low skill or etc... depending on why you are removing one
// 随机取一个下标
		const int32 BotToRemoveIndex = FMath::RandRange(0, SpawnedBotList.Num() - 1);

// 取要删的控制器
		AAIController* BotToRemove = SpawnedBotList[BotToRemoveIndex];
// 从列表里移除
		SpawnedBotList.RemoveAtSwap(BotToRemoveIndex);

// 控制器有效
		if (BotToRemove)
		{
// 能找出血量组件就自杀，否则直接销毁 Actor
			// If we can find a health component, self-destruct it, otherwise just destroy the actor
// 取它控制的 Pawn
			if (APawn* ControlledPawn = BotToRemove->GetPawn())
			{
// 找血量组件
				if (ULyraHealthComponent* HealthComponent = ULyraHealthComponent::FindHealthComponent(ControlledPawn))
				{
// 注意：目前效果并不完全理想 —— 控制器销毁时玩家状态也立刻没了，
					// Note, right now this doesn't work quite as desired: as soon as the player state goes away when
// 死亡动画之类的能力会被立刻打断
					// the controller is destroyed, the abilities like the death animation will be interrupted immediately
// 让血量组件自杀
					HealthComponent->DamageSelfDestruct();
				}
// 没有血量组件
				else
				{
// 直接销毁 Pawn
					ControlledPawn->Destroy();
				}
			}

// 销毁控制器（会让它 Logout 等）
			// Destroy the controller (will cause it to Logout, etc...)
// 销毁控制器
			BotToRemove->Destroy();
		}
	}
}

// 非服务器代码条件编译开始（!WITH_SERVER_CODE）
#else // !WITH_SERVER_CODE

// 非服务器构建里的 ServerCreateBots 实现：直接报错
void ULyraBotCreationComponent::ServerCreateBots_Implementation()
{
// ensureMsgf(0, ...)：条件永远假 → 必定打日志
	ensureMsgf(0, TEXT("Bot functions do not exist in LyraClient!"));
}

// 非服务器构建里的 SpawnOneBot 实现：直接报错
void ULyraBotCreationComponent::SpawnOneBot()
{
// ensureMsgf(0, ...)：条件永远假 → 必定打日志
	ensureMsgf(0, TEXT("Bot functions do not exist in LyraClient!"));
}

// 非服务器构建里的 RemoveOneBot 实现：直接报错
void ULyraBotCreationComponent::RemoveOneBot()
{
// ensureMsgf(0, ...)：条件永远假 → 必定打日志
	ensureMsgf(0, TEXT("Bot functions do not exist in LyraClient!"));
}

// 条件编译结束
#endif
```
---

## 本段新元素

### ① `UCLASS(Blueprintable, Abstract)`（`.h` 第 13 行）★

```cpp
UCLASS(Blueprintable, Abstract)
class ULyraBotCreationComponent : public UGameStateComponent
```

```text
★ 全工程第一次出现 `Abstract`

├─ Blueprintable：允许派生蓝图子类（对比 02 号 S08 的 NotBlueprintable 正好相反）
├─ Abstract：**抽象类**，不能在编辑器里直接 new / 放场景
│   —— 实际用法：在蓝图里派生子类再挂到 GameState 上
├─ 对比 UCLASS 说明符：
│   ├─ 01 号：BlueprintType, Const
│   ├─ 02 号：BlueprintType, NotBlueprintable
│   └─ 本轮：**Blueprintable, Abstract**
└─ ★ 没有 LYRAGAME_API
```

### ② `BlueprintNativeEvent`（`.h` 第 53 行）★ 全工程首次

```cpp
UFUNCTION(BlueprintNativeEvent, BlueprintAuthorityOnly, Category=Gameplay)
void ServerCreateBots();
```

```text
★ 与之前见过的 UFUNCTION 三种说明符对比：

| 说明符 | 含义 |
|---|---|
| `BlueprintCallable` | 蓝图可调用（C++ 实现） |
| `BlueprintNativeEvent` | **蓝图可覆写**，C++ 给默认实现 |
| `BlueprintImplementableEvent` | 蓝图必须实现，C++ 不实现 |

├─ ★ C++ 侧实现函数名必须带 `_Implementation` 后缀（`.cpp` 第 44 行）
├─ ★ `.h` 里声明的是**不带后缀**的名字（`ServerCreateBots`）
├─ `BlueprintAuthorityOnly`：只有服务器权威端能调（第一次出现）
└─ ★ 全工程此前只在 05 号 S08 见过 `BlueprintNativeEvent`？没有 —— 05 号是 C++ 委托
   → 本轮是**第一次**出现
```

### ③ `BlueprintAuthorityOnly`（`.h` 第 45 / 49 / 53 行）

```cpp
UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Gameplay)
virtual void SpawnOneBot();
```

```text
├─ 三个 UFUNCTION 都带这个说明符：
│   ├─ 45 行：SpawnOneBot
│   ├─ 49 行：RemoveOneBot
│   └─ 53 行：ServerCreateBots
├─ 含义：只能在服务器权威端（HasAuthority）在蓝图里调
└─ ★ 与 `.cpp` 第 35 行 `if (HasAuthority())` 呼应
```

### ④ `#if WITH_SERVER_CODE` / `#else // !WITH_SERVER_CODE`（`.h` 56~62 行、`.cpp` 34~182 行）★

```cpp
// .h
#if WITH_SERVER_CODE
public:
	void Cheat_AddBot() { SpawnOneBot(); }
	void Cheat_RemoveBot() { RemoveOneBot(); }

	FString CreateBotName(int32 PlayerIndex);
#endif
```

```cpp
// .cpp
#if WITH_SERVER_CODE
void ULyraBotCreationComponent::ServerCreateBots_Implementation() { ... }
FString ULyraBotCreationComponent::CreateBotName(int32 PlayerIndex) { ... }
void ULyraBotCreationComponent::SpawnOneBot() { ... }
void ULyraBotCreationComponent::RemoveOneBot() { ... }
#else // !WITH_SERVER_CODE
void ULyraBotCreationComponent::ServerCreateBots_Implementation() { ensureMsgf(0, TEXT("Bot functions do not exist in LyraClient!")); }
void ULyraBotCreationComponent::SpawnOneBot() { ... }
void ULyraBotCreationComponent::RemoveOneBot() { ... }
#endif
```

```text
★ 全工程第一次见到「同一批函数的两套实现」：

├─ `WITH_SERVER_CODE` 为真（含服务器代码的构建）：正常实现
├─ 为假（纯客户端构建）：三个函数都变成 `ensureMsgf(0, ...)` —— 一调就报警告
├─ ★ `.h` 里 3 个作弊/命名函数只在 `#if WITH_SERVER_CODE` 里声明
├─ ★ `.h` 第 56~62 行里 `public:` 出现**第三次**（第 18 / 57 行）
├─ ★ `.cpp` 第 165 行 `#else // !WITH_SERVER_CODE`（带注释的 else）
└─ ★ 注意 `.cpp` 第 34 行 `#if WITH_SERVER_CODE` 包的是 OnExperienceLoaded 里的 5 行（小范围）
```

### ⑤ `GetGameStateChecked<AGameStateBase>()`（`.cpp` 第 26 行）★

```cpp
AGameStateBase* GameState = GetGameStateChecked<AGameStateBase>();
```

```text
├─ UGameStateComponent 提供的方法：取所属的游戏状态（取不到就断言）
├─ 对比 05 号 S08 用的是 `GameState->FindComponentByClass<...>()`
└─ 还有对应的 `GetGameMode<AGameModeBase>()`（`.cpp` 第 68 行、`GetGameMode<ALyraGameMode>()` 第 108 行）
```

### ⑥ `GetGameMode<T>()`（`.cpp` 第 68 / 108 行）

```cpp
if (AGameModeBase* GameModeBase = GetGameMode<AGameModeBase>())
...
ALyraGameMode* GameMode = GetGameMode<ALyraGameMode>();
check(GameMode);
```

```text
├─ 同样是 UGameStateComponent 提供的方法（从 GameState 反查 GameMode）
├─ 第 68 行用基类 `AGameModeBase`（因为只用它的 OptionsString）
└─ 第 108 行用 `ALyraGameMode`（要用它的 GenericPlayerInitialization / RestartPlayer）
```

### ⑦ `FMath::RandRange` / `RemoveAtSwap` / `FString::Printf`（`.cpp` 85 / 87 / 137 / 140 / 92 / 93）

```cpp
const int32 NameIndex = FMath::RandRange(0, RemainingBotNames.Num() - 1);
Result = RemainingBotNames[NameIndex];
RemainingBotNames.RemoveAtSwap(NameIndex);
...
PlayerIndex = FMath::RandRange(260, 260+100);
Result = FString::Printf(TEXT("Tinplate %d"), PlayerIndex);
```

```text
├─ `FMath::RandRange(下, 上)`：闭区间随机整数（含两端）
├─ `RemoveAtSwap(i)`：**把末尾元素挪到 i 再弹出末尾**（O(1)，但会打乱顺序）
├─ 名字格式 `"Tinplate %d"` —— ★ 这个字符串是源项目原文（照抄，别翻成中文）
└─ `RemoveAtSwap(BotToRemoveIndex)` 在 140 行同样用
```

### ⑧ `FActorSpawnParameters` + `ESpawnActorCollisionHandlingMethod`（`.cpp` 100~104）

```cpp
FActorSpawnParameters SpawnInfo;
SpawnInfo.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
SpawnInfo.OverrideLevel = GetComponentLevel();
SpawnInfo.ObjectFlags |= RF_Transient;
AAIController* NewController = GetWorld()->SpawnActor<AAIController>(BotControllerClass, FVector::ZeroVector, FRotator::ZeroRotator, SpawnInfo);
```

```text
├─ 与 09 号 S08 的 SpawnDefaultPawnAtTransform 同款 `FActorSpawnParameters`
├─ ★ 新增：`SpawnCollisionHandlingOverride = AlwaysSpawn`（不因碰撞而失败）
├─ ★ 新增：`OverrideLevel = GetComponentLevel()`
├─ `RF_Transient` 同上（不存进地图）
└─ `SpawnActor<T>(类, 位置, 朝向, 参数)` —— 这里位置与朝向都是 ZeroVector / ZeroRotator
```

### ⑨ `ULyraHealthComponent::FindHealthComponent` + `DamageSelfDestruct()`（`.cpp` 147 / 151）

```cpp
if (ULyraHealthComponent* HealthComponent = ULyraHealthComponent::FindHealthComponent(ControlledPawn))
{
	HealthComponent->DamageSelfDestruct();
}
else
{
	ControlledPawn->Destroy();
}
```

```text
├─ `FindHealthComponent(Pawn)`：静态工具，从 Pawn 上找血量组件
├─ `DamageSelfDestruct()`：自杀（走正常死亡流程）
├─ 找不到 → 直接 `ControlledPawn->Destroy()`
└─ ★ `ULyraHealthComponent` 是 **S10 / S11 的类**（`.cpp` 第 12 行 include → 现在悬空）
```

### ⑩ `SpawnCollisionHandlingOverride` 里的 `ESpawnActorCollisionHandlingMethod`（`.cpp` 101）

见上。第一次出现「碰撞处理策略」枚举。

### ⑪ `UGameplayStatics::GetIntOption`（`.cpp` 第 70 行）★

```cpp
EffectiveBotCount = UGameplayStatics::GetIntOption(GameModeBase->OptionsString, TEXT("NumBots"), EffectiveBotCount);
```

```text
├─ 第一次出现 `GetIntOption(OptionsString, 键, 默认值)`
├─ 从 URL 选项里读整数 `NumBots`
└─ 与 09 号 S08 的 `HasOption` / `ParseOption` 是同一套工具
```

### ⑫ `DeveloperSettings` 覆盖（`.cpp` 57~65）

```cpp
if (GIsEditor)
{
	const ULyraDeveloperSettings* DeveloperSettings = GetDefault<ULyraDeveloperSettings>();
	if (DeveloperSettings->bOverrideBotCount)
	{
		EffectiveBotCount = DeveloperSettings->OverrideNumPlayerBotsToSpawn;
	}
}
```

- `GetDefault<ULyraDeveloperSettings>()` 取 CDO（同 09 号 S08 的 `GetDefault<ULyraDeveloperSettings>()->ExperienceOverride`）
- ★ `ULyraDeveloperSettings` 工程里还没有（悬空）

### ⑬ `.cpp` 第 60 行是**两个 Tab 的空白行**（`'\t\t'`）

```text
源文件第 60 行：`'\t\t'`   ← 不是空行，是两个 Tab
```

★ 注释版原样保留在 `const ULyraDeveloperSettings*` 之后那一行里。

### ⑭ `OnExperienceLoaded` 里小范围 `#if WITH_SERVER_CODE`（`.cpp` 32~40）

```cpp
void ULyraBotCreationComponent::OnExperienceLoaded(const ULyraExperienceDefinition* Experience)
{
#if WITH_SERVER_CODE
	if (HasAuthority())
	{
		ServerCreateBots();
	}
#endif
}
```

★ 这个 `#if` 只包住函数体中间 5 行 —— 与 `.cpp` 第 42 行起的另一段不是同一块。

### ⑮ `Cheat_AddBot` / `Cheat_RemoveBot` 内联在头里（`.h` 第 58~59 行）

```cpp
void Cheat_AddBot() { SpawnOneBot(); }
void Cheat_RemoveBot() { RemoveOneBot(); }
```

```text
├─ 两个「作弊命令」：函数体直接写在 .h 里（内联）
├─ 对比 08 号 S08 的 `GetLyraAbilitySystemComponent() const { return AbilitySystemComponent; }`
├─ ★ 整个块包在 `#if WITH_SERVER_CODE` 里 -> 客户端构建里根本没有这两个函数
└─ 函数名带 `Cheat_` 前缀
```

---

## 敲完自查

> 下表「第 N 行」均指**源码行号**（不含注释）；注释版行号见上方代码块。

| 检查项 | 正确结果 |
|---|---|
| `.h` 行数 | 代码 63 行 / 含注释 101 行 |
| `.cpp` 行数 | 代码 182 行 / 含注释 279 行 |
| `.h` 第 13 行 | `UCLASS(Blueprintable, Abstract)` ★ 全工程首次 `Abstract` |
| `.h` 第 14 行 | `class ULyraBotCreationComponent : public UGameStateComponent` |
| `.h` 第 19 行 | 构造函数带默认值 `= FObjectInitializer::Get()` |
| `.h` 第 30 / 33 / 36 行 | 三个 `UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=Gameplay)` |
| `.h` 第 30 行 | `int32 NumBotsToCreate = 5;` |
| `.h` 第 38 行 | `TArray<FString> RemainingBotNames;` —— **没有 UPROPERTY** |
| `.h` 第 40 行 | 第二个 `protected:` |
| `.h` 第 41 行 | `UPROPERTY(Transient)` |
| `.h` 第 45 / 49 行 | `UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Gameplay)` |
| `.h` 第 53 行 | `UFUNCTION(BlueprintNativeEvent, BlueprintAuthorityOnly, Category=Gameplay)` ★ |
| `.h` 第 54 行 | `void ServerCreateBots();` —— 不带 `_Implementation` |
| `.h` 第 56 / 62 行 | `#if WITH_SERVER_CODE` / `#endif` |
| `.h` 第 57 行 | `public:` **第三次出现** |
| `.h` 第 58~59 行 | 两个 `Cheat_*` 内联函数 |
| `.cpp` 第 44 行 | `ServerCreateBots_Implementation()` —— **带后缀** |
| `.cpp` 第 26 行 | `GetGameStateChecked<AGameStateBase>()` |
| `.cpp` 第 68 / 108 行 | `GetGameMode<AGameModeBase>()` / `GetGameMode<ALyraGameMode>()` |
| `.cpp` **第 60 行** | **两个 Tab 的空白行**（`'\t\t'`） |
| `.cpp` 第 70 行 | `UGameplayStatics::GetIntOption(..., TEXT("NumBots"), ...)` |
| `.cpp` 第 87 / 140 行 | `RemoveAtSwap(...)` |
| `.cpp` 第 101 行 | `ESpawnActorCollisionHandlingMethod::AlwaysSpawn` |
| `.cpp` 第 93 行 | `FString::Printf(TEXT("Tinplate %d"), PlayerIndex)` —— 英文保留 |
| `.cpp` 第 165 / 182 行 | `#else // !WITH_SERVER_CODE` / `#endif` |
| `.cpp` 第 169 / 174 / 179 行 | 三处 `ensureMsgf(0, TEXT("Bot functions do not exist in LyraClient!"));` |

---

## 依赖分析（悬空 include）

| `.cpp` 行 | include | 什么时候有 |
|---|---|---|
| 8 | `Development/LyraDeveloperSettings.h` | 工程里还没有 |
| 9 | `Character/LyraPawnExtensionComponent.h` | S11 |
| 12 | `Character/LyraHealthComponent.h` | S10 |

> ⚠️ 这 3 个 include 全是无条件 include → 本轮 `.cpp` 现在编不过。

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraBotCreationComponent.h:1-63`
- `E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraBotCreationComponent.cpp:1-182`
- `UGameStateComponent`：`Components/GameStateComponent.h`
- `AAIController`：`AIController.h`
- `ULyraHealthComponent` / `ULyraPawnExtensionComponent`：S10 / S11
- `ULyraDeveloperSettings`：工程里还没有
- `AGameModeBase::OptionsString`：09 号 S08 用过