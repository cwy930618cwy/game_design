# 用 GameInstanceSubsystem 实现跨关卡常驻 UI

> 记录时间：2026-12-22
> 对应：`UE5的UI显示逻辑和跨关卡常驻方案.md` 第 153 行"监听关卡切换事件，重新 Add Widget"

## 一、先讲清楚难点

GameInstanceSubsystem 跨关卡存活，但 Widget 的 `AddToViewport` 是加到**当前世界**的视口子系统（引擎源码证实）。

跳关卡时：

- 旧世界销毁 → 旧 Widget 消失
- 新世界创建 → 视口是空的
- GameInstanceSubsystem 还活着 → 但它持有的 Widget 已经失效

所以要做的就一件事：**监听"新世界创建"事件，在新世界里重新创建 Widget 并 AddToViewport**。

## 二、完整代码

新建一对文件：

```text
Source/Nexus/GameplayAbilitySystem/GameplayTagsDemo/
├─ PersistentUISubsystem.h
└─ PersistentUISubsystem.cpp
```

### 2.1 `PersistentUISubsystem.h`

```cpp
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "PersistentUISubsystem.generated.h"

class UUserWidget;
class UWorld;

// 跨关卡常驻 UI：监听世界创建，每次新关卡自动重建 Widget
UCLASS()
class NEXUS_API UPersistentUISubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

private:
	// 世界创建完成时的回调
	void OnPostWorldInit(UWorld* World, const UWorld::InitializationValues IVS);

	// 当前 Widget（世界切换时要重建）
	UPROPERTY()
	TObjectPtr<UUserWidget> CurrentWidget;

	// 用来创建 Widget 的类（在蓝图里指定）
	UPROPERTY(EditAnywhere)
	TSubclassOf<UUserWidget> WidgetClass;

	// 委托句柄，用于反注册
	FDelegateHandle WorldInitHandle;
};
```

### 2.2 `PersistentUISubsystem.cpp`

```cpp
#include "PersistentUISubsystem.h"

#include "Blueprint/UserWidget.h"
#include "Engine/World.h"
#include "Engine/GameViewportClient.h"
#include "Engine/Engine.h"

void UPersistentUISubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	// 监听"世界初始化完成"事件
	WorldInitHandle = FWorldDelegates::OnPostWorldInitialization.AddUObject(
		this, &UPersistentUISubsystem::OnPostWorldInit);
}

void UPersistentUISubsystem::Deinitialize()
{
	// 反注册，防止悬空指针
	FWorldDelegates::OnPostWorldInitialization.Remove(WorldInitHandle);
	Super::Deinitialize();
}

void UPersistentUISubsystem::OnPostWorldInit(UWorld* World, const UWorld::InitializationValues IVS)
{
	// 只处理游戏世界的客户端实例（过滤编辑器的预览世界等）
	if (!World || World->WorldType != EWorldType::PIE && World->WorldType != EWorldType::Game)
	{
		return;
	}

	// 没指定 Widget 类就不做
	if (!WidgetClass)
	{
		return;
	}

	// 在新世界里创建 Widget
	CurrentWidget = CreateWidget<UUserWidget>(World, WidgetClass);
	if (CurrentWidget)
	{
		// 加到视口
		CurrentWidget->AddToViewport(0);

		// 定位右上角
		CurrentWidget->SetAnchorsInViewport(FAnchors(1.f, 0.f, 1.f, 0.f));
		CurrentWidget->SetAlignmentInViewport(FVector2D(1.f, 0.f));
		CurrentWidget->SetPositionInViewport(FVector2D(-20.f, 20.f));
	}
}
```

## 三、关键代码解释

| 代码 | 作用 |
| --- | --- |
| `FWorldDelegates::OnPostWorldInitialization` | 引擎的"世界初始化完成"事件，每次跳关卡（新世界创建）都会触发 |
| `.AddUObject(this, &...)` | 注册回调函数，世界创建时调 `OnPostWorldInit` |
| `.Remove(WorldInitHandle)` | 反注册，Subsystem 销毁时清理，防止崩溃 |
| `World->WorldType != PIE && != Game` | 过滤掉编辑器预览世界，只处理真正的游戏世界 |
| `CreateWidget(World, WidgetClass)` | 用新世界创建 Widget |
| `AddToViewport(0)` | 加到新世界的视口 |
| `SetAnchorsInViewport(FAnchors(1,0,1,0))` | 锚点右上角 |
| `SetAlignmentInViewport(FVector2D(1,0))` | 右对齐 |

## 四、怎么用（操作步骤）

1. 把上面两个文件建好
2. 编译项目
3. **建一个配置蓝图**（关键，用来指定 Widget 类）：
   - 内容浏览器右键 → Blueprint Class → 搜 `PersistentUISubsystem` → 建一个蓝图子类，比如 `BP_PersistentUI`
   - 打开它，在 Class Defaults 里找到 **Widget Class**，选你的 Widget 蓝图（`WBP_TagPanel`）
4. **注册这个 Subsystem**：项目设置 → 项目 → Subsystems → GameInstance Subsystems 里点 +，选 `BP_PersistentUI`
5. Play，右上角出现面板
6. 跳关卡（`Open Level`），新关卡里右上角**自动重新出现**面板

## 五、为什么这样能跨关卡

```text
游戏启动
   ↓
GameInstance 创建 → Subsystem 创建 → 注册世界监听
   ↓
关卡 A 世界创建 → 触发回调 → 创建 Widget → AddToViewport → 右上角显示
   ↓
跳到关卡 B（旧世界销毁，Widget 消失）
   ↓
关卡 B 世界创建 → 触发回调 → 重新创建 Widget → AddToViewport → 又显示
   ↓
GameInstance 一直活着，监听一直有效
```

## 六、注意事项 / 坑

| 坑 | 说明 |
| --- | --- |
| **多世界干扰** | 编辑器里 PIE 可能创建多个世界，代码里过滤了 `WorldType` |
| **WidgetClass 没指定** | 必须在蓝图子类里选 Widget 类，否则 `CreateWidget` 返回空 |
| **重复创建** | `OnPostWorldInitialization` 一个世界只触发一次，一般不会重复；但如果你手动调 OpenLevel 到同一关，会重建 |
| **Subsystem 配置** | 一定要在项目设置里注册 Subsystem 蓝图，否则 Subsystem 根本不创建 |
| **比 GameMode 复杂** | 如果只是想"每关显示"，用 GameMode 方案更简单；这个方案适合 Subsystem 里有状态要保持的情况 |

## 七、什么时候用这个方案

| 需求 | 用这个吗 |
| --- | --- |
| 只是每关显示右上角 UI | 不用，GameMode 更简单 |
| Widget 背后有**跨关卡要保持的数据**（如全局计数器） | 用，数据放 Subsystem 里不丢 |
| 想在 Subsystem 统一管理多个 UI | 用 |
| 纯显示、无状态 | 不用 |

## 八、一句话总结

- 思路：GameInstanceSubsystem 跨关卡存活 → 监听 `OnPostWorldInitialization` → 每个新世界重建 Widget
- 关键三步：注册世界事件回调 + 过滤游戏世界 + 在新世界 CreateWidget + AddToViewport
- 用途：Widget 背后有跨关卡要保持的数据时用；纯显示用 GameMode 更简单
- 必须在蓝图子类里指定 WidgetClass，并在项目设置注册 Subsystem

---

*本文件记录的是 2026-12-22 的实现说明，基于 UE 5.6 引擎源码。*
