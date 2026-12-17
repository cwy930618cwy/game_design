# 02 — `AbilitySystem\LyraGameplayCueManager.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\LyraGameplayCueManager.h`（**79 行**）+ `.cpp`（**406 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\AbilitySystem\LyraGameplayCueManager.h` + `.cpp`
> **用法**：照着下面代码逐行敲。**注释在每行上方，敲的时候整行 `//` 都不要抄**（`/** */` 块注释已全部译成中文，`/**` `*/` 保留）。
>
> ⚠️ **S07 第 2 轮 —— S07 最重的一轮**（`.cpp` 406 行），目录 `Source\LyraGame\AbilitySystem\` 已存在。
> ⚠️ **`//@TODO` 行（`.cpp` 第 77 行）保留英文原文** —— 源项目遗留待办，照抄不译。
> ⚠️ **`.cpp` 第 76 行是一个 Tab 的空行**（`'\t'`）—— 源项目原文，敲的时候按一次 Tab 再回车。
> ⚠️ **`.cpp` 有 3 条 `//////` 分隔线**（各 70 个斜杠）。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、`LyraGameplayCueManager.h`（79 行代码 / 146 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致重复定义
#pragma once

// 引入 GameplayCue 管理器基类；UGameplayCueManager 在这里（GameplayAbilities 模块）
#include "GameplayCueManager.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字必须与 .h 同名
#include "LyraGameplayCueManager.generated.h"

// 前置声明 FString 类；形参 TArray<FString> 只用类型名
class FString;
// 前置声明 UClass；RegisterPreloadedCue 的形参用到
class UClass;
// 前置声明 UObject；多个函数的形参用到
class UObject;
// 前置声明 UWorld；HandlePostLoadMap 的形参用到
class UWorld;
// 前置声明 FObjectKey 结构体；TMap / TSet 的键类型用到
struct FObjectKey;

/**
 * ULyraGameplayCueManager
 *
 * 本游戏专用的 GameplayCue 管理器
 */
// 声明为 UCLASS；★ 空括号零说明符；★ 本类没有 LYRAGAME_API
UCLASS()
// 继承 UE 的 UGameplayCueManager
class ULyraGameplayCueManager : public UGameplayCueManager
{
	// UHT 生成的样板代码
	GENERATED_BODY()

public:
	// 构造函数；★ 默认参数 = FObjectInitializer::Get() 只写在 .h
	ULyraGameplayCueManager(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	// 静态 Get：从 UAbilitySystemGlobals 取当前 Cue 管理器并 Cast 成本类
	static ULyraGameplayCueManager* Get();

	//~UGameplayCueManager 接口开始
	// 覆写：创建时的初始化（内部会重绑延迟加载委托）
	virtual void OnCreated() override;
	// 覆写：是否异步加载运行时对象库
	virtual bool ShouldAsyncLoadRuntimeObjectLibraries() const override;
	// 覆写：是否同步加载缺失的 Cue
	virtual bool ShouldSyncLoadMissingGameplayCues() const override;
	// 覆写：是否异步加载缺失的 Cue
	virtual bool ShouldAsyncLoadMissingGameplayCues() const override;
	//~UGameplayCueManager 接口结束

	// 控制台命令入口：把当前加载的 Cue 全部打日志
	static void DumpGameplayCues(const TArray<FString>& Args);

	// 延迟加载 Cue 时，把「必须始终加载」的那些先加载出来
	void LoadAlwaysLoadedCues();

	// 更新那个唯一的 GameplayCue 主资产的 Bundle 数据
	void RefreshGameplayCuePrimaryAsset();

private:
	// 某个 GameplayTag 被加载时的回调
	void OnGameplayTagLoaded(const FGameplayTag& Tag);
	// 垃圾回收结束后的处理
	void HandlePostGarbageCollect();
	// 处理排队的「已加载标签」
	void ProcessLoadedTags();
	// 把某个标签对应的 Cue 加入预加载
	void ProcessTagToPreload(const FGameplayTag& Tag, UObject* OwningObject);
	// 异步预加载完成后的回调
	void OnPreloadCueComplete(FSoftObjectPath Path, TWeakObjectPtr<UObject> OwningObject, bool bAlwaysLoadedCue);
	// 登记一个预加载好的 Cue 类
	void RegisterPreloadedCue(UClass* LoadedGameplayCueClass, UObject* OwningObject);
	// 切图之后的清理
	void HandlePostLoadMap(UWorld* NewWorld);
	// 按当前 LoadMode 重绑延迟加载委托
	void UpdateDelayLoadDelegateListeners();
	// 判断当前是否走延迟加载
	bool ShouldDelayLoadGameplayCues() const;

private:
	// 私有嵌套结构体：一条「待处理的已加载标签」记录
	struct FLoadedGameplayTagToProcessData
	{
		// 被加载的标签
		FGameplayTag Tag;
		// 拥有者（弱引用，可空）
		TWeakObjectPtr<UObject> WeakOwner;

		// 默认构造函数
		FLoadedGameplayTagToProcessData() {}
		// 带参构造函数
		FLoadedGameplayTagToProcessData(const FGameplayTag& InTag, const TWeakObjectPtr<UObject>& InWeakOwner) : Tag(InTag), WeakOwner(InWeakOwner) {}
	};

private:
	// 客户端上被内容引用而预加载的 Cue
	UPROPERTY(transient)
	TSet<TObjectPtr<UClass>> PreloadedCues;
	// 预加载 Cue → 引用它的那些对象
	TMap<FObjectKey, TSet<FObjectKey>> PreloadedCueReferencers;

	// 客户端上被预加载且始终加载的 Cue（代码引用或明确要求始终加载）
	UPROPERTY(transient)
	TSet<TObjectPtr<UClass>> AlwaysLoadedCues;

	// 等待处理的已加载标签队列
	TArray<FLoadedGameplayTagToProcessData> LoadedGameplayTagsToProcess;
	// 队列的临界区锁
	FCriticalSection LoadedGameplayTagsToProcessCS;
	// 是否有「等垃圾回收结束后再处理」的标记
	bool bProcessLoadedTagsAfterGC = false;
};
```

## 二、`LyraGameplayCueManager.cpp`（406 行代码 / 610 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraGameplayCueManager.h"
// 引入资产管理器头；UAssetManager::Get().AddDynamicAsset 需要
#include "Engine/AssetManager.h"
// 引入日志频道头；UE_LOG(LogLyra, ...) 需要（S00 已建）
#include "LyraLogChannels.h"
// 引入 GameplayCueSet 头；UGameplayCueSet / FGameplayCueNotifyData 在这里
#include "GameplayCueSet.h"
// 引入 GAS 全局头；UAbilitySystemGlobals::Get() 需要
#include "AbilitySystemGlobals.h"
// 引入标签管理器头；UGameplayTagsManager 在这里
#include "GameplayTagsManager.h"
// 引入 UObject 线程上下文；FUObjectThreadContext 在这里
#include "UObject/UObjectThreadContext.h"
// 引入异步任务头；TGraphTask 在这里
#include "Async/Async.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraGameplayCueManager)

//////////////////////////////////////////////////////////////////////

// 编辑器 / 运行时下 Cue 的加载模式
enum class ELyraEditorLoadMode
{
	// 一次性把所有 Cue 都加载好；编辑器里加载慢，但 PIE 快、特效不会加载失败
	LoadUpfront,

	// 编辑器外：Cue 标签注册时异步加载
	// 编辑器内：Cue 被触发时才异步加载
	// 注意：PIE 里可能出现「为什么我没看到 X 的特效」，适合快速迭代但对策划不友好
	PreloadAsCuesAreReferenced_GameOnly,

	// Cue 标签注册时就异步加载
	PreloadAsCuesAreReferenced
};

// 控制台命令与 cvars 的命名空间
namespace LyraGameplayCueManagerCvars
{
	// 注册控制台命令 Lyra.DumpGameplayCues
	static FAutoConsoleCommand CVarDumpGameplayCues(
		// 命令名
		TEXT("Lyra.DumpGameplayCues"),
		// 命令帮助文本
		TEXT("Shows all assets that were loaded via LyraGameplayCueManager and are currently in memory."),
		// 命令回调：静态绑定到 ULyraGameplayCueManager::DumpGameplayCues
		FConsoleCommandWithArgsDelegate::CreateStatic(ULyraGameplayCueManager::DumpGameplayCues));

	// 当前加载模式（默认 LoadUpfront）
	static ELyraEditorLoadMode LoadMode = ELyraEditorLoadMode::LoadUpfront;
}

// 编辑器里是否也预加载的开关（源项目原文常量）
const bool bPreloadEvenInEditor = true;

//////////////////////////////////////////////////////////////////////

// 把任务切回游戏线程执行的图任务
struct FGameplayCueTagThreadSynchronizeGraphTask : public FAsyncGraphTaskBase
{
	// 要执行的任务
	TFunction<void()> TheTask;
	// 构造函数：移动语义接收任务
	FGameplayCueTagThreadSynchronizeGraphTask(TFunction<void()>&& Task) : TheTask(MoveTemp(Task)) { }
	// 在指定线程执行任务
	void DoTask(ENamedThreads::Type CurrentThread, const FGraphEventRef& MyCompletionGraphEvent) { TheTask(); }
	// 期望在游戏线程执行
	ENamedThreads::Type GetDesiredThread() { return ENamedThreads::GameThread; }
};

//////////////////////////////////////////////////////////////////////

// 构造函数：转发 ObjectInitializer 给父类
ULyraGameplayCueManager::ULyraGameplayCueManager(const FObjectInitializer& ObjectInitializer)
	// 初始化列表：转发给父类 UGameplayCueManager
	: Super(ObjectInitializer)
{
}

// 静态 Get：从 GAS 全局取当前 Cue 管理器并 Cast 成本类
ULyraGameplayCueManager* ULyraGameplayCueManager::Get()
{
	// 取全局 Cue 管理器并 Cast 成本类
	return Cast<ULyraGameplayCueManager>(UAbilitySystemGlobals::Get().GetGameplayCueManager());
}

// 覆写 OnCreated：先调父类，再重绑延迟加载委托
void ULyraGameplayCueManager::OnCreated()
{
	// 先调父类
	Super::OnCreated();

	// 按当前 LoadMode 重绑延迟加载委托
	UpdateDelayLoadDelegateListeners();
}

// 延迟加载 Cue 时，把「必须始终加载」的那些先加载出来
void ULyraGameplayCueManager::LoadAlwaysLoadedCues()
{
	// 只有走延迟加载时才做这件事
	if (ShouldDelayLoadGameplayCues())
	{
		// 取全局标签管理器
		UGameplayTagsManager& TagManager = UGameplayTagsManager::Get();
	
		//@TODO: Try to collect these by filtering GameplayCue. tags out of native gameplay tags?
		// 额外的「始终加载」标签名列表（当前为空，源项目留作扩展点）
		TArray<FName> AdditionalAlwaysLoadedCueTags;

		// 遍历这些标签名
		for (const FName& CueTagName : AdditionalAlwaysLoadedCueTags)
		{
			// 根据名字请求 GameplayTag（找不到不报错）
			FGameplayTag CueTag = TagManager.RequestGameplayTag(CueTagName, /*ErrorIfNotFound=*/ false);
			// 标签有效就加入预加载
			if (CueTag.IsValid())
			{
				// 把该标签对应的 Cue 加入预加载（拥有者为空 = 始终加载）
				ProcessTagToPreload(CueTag, nullptr);
			}
			// 无效就打个警告
			else
			{
				// 警告日志：无效的标签
				UE_LOG(LogLyra, Warning, TEXT("ULyraGameplayCueManager::AdditionalAlwaysLoadedCueTags contains invalid tag %s"), *CueTagName.ToString());
			}
		}
	}
}

// 覆写：是否异步加载运行时对象库
bool ULyraGameplayCueManager::ShouldAsyncLoadRuntimeObjectLibraries() const
{
	// 按当前加载模式分支
	switch (LyraGameplayCueManagerCvars::LoadMode)
	{
	// 一上来全加载 → 异步
	case ELyraEditorLoadMode::LoadUpfront:
		// 返回 true
		return true;
	// 仅在游戏内预加载 → 编辑器里同步
	case ELyraEditorLoadMode::PreloadAsCuesAreReferenced_GameOnly:
		// 编辑器专属分支
		// 编辑器专属条件编译
#if WITH_EDITOR
		// 编辑器里
		if (GIsEditor)
		{
			// 不同步加载
			return false;
		}
		// 编辑器专属分支结束
#endif
		// 否则落到下面的默认判断
		// 跳出 switch
		break;
	// 预加载模式 → 落到下面的默认判断
	case ELyraEditorLoadMode::PreloadAsCuesAreReferenced:
		// 跳出 switch
		break;
	}

	// 默认：不走延迟加载才异步
	return !ShouldDelayLoadGameplayCues();
}

// 覆写：是否同步加载缺失的 Cue —— 恒 false
bool ULyraGameplayCueManager::ShouldSyncLoadMissingGameplayCues() const
{
	// 永远不同步
	return false;
}

// 覆写：是否异步加载缺失的 Cue —— 恒 true
bool ULyraGameplayCueManager::ShouldAsyncLoadMissingGameplayCues() const
{
	// 永远异步
	return true;
}
// 控制台命令：把当前加载的所有 Cue 分类打成日志
void ULyraGameplayCueManager::DumpGameplayCues(const TArray<FString>& Args)
{
	// 取当前 Cue 管理器并 Cast
	ULyraGameplayCueManager* GCM = Cast<ULyraGameplayCueManager>(UAbilitySystemGlobals::Get().GetGameplayCueManager());
	// 没取到就直接报错返回
	if (!GCM)
	{
		// 错误日志
		UE_LOG(LogLyra, Error, TEXT("DumpGameplayCues failed. No ULyraGameplayCueManager found."));
		// 提前返回
		return;
	}

	// 参数里带 "Refs" 时额外打印引用者
	const bool bIncludeRefs = Args.Contains(TEXT("Refs"));

	// === 段 1：始终加载的 Cue ===
	// 打印段标题
	UE_LOG(LogLyra, Log, TEXT("=========== Dumping Always Loaded Gameplay Cue Notifies ==========="));
	// 遍历始终加载列表
	for (UClass* CueClass : GCM->AlwaysLoadedCues)
	{
		// 打印每个类路径
		UE_LOG(LogLyra, Log, TEXT("  %s"), *GetPathNameSafe(CueClass));
	}

	// === 段 2：预加载的 Cue（含引用计数与引用者）===
	// 打印段标题
	UE_LOG(LogLyra, Log, TEXT("=========== Dumping Preloaded Gameplay Cue Notifies ==========="));
	// 遍历预加载列表
	for (UClass* CueClass : GCM->PreloadedCues)
	{
		// 从映射里找引用者集合
		TSet<FObjectKey>* ReferencerSet = GCM->PreloadedCueReferencers.Find(CueClass);
		// 收集引用计数（找不到就是 0）
		int32 NumRefs = ReferencerSet ? ReferencerSet->Num() : 0;
		// 打印类名与引用数
		UE_LOG(LogLyra, Log, TEXT("  %s (%d refs)"), *GetPathNameSafe(CueClass), NumRefs);
		// 需要时展开引用者
		if (bIncludeRefs && ReferencerSet)
		{
			// 遍历每个引用者
			for (const FObjectKey& Ref : *ReferencerSet)
			{
				// 把弱键解析成对象（可能已失效）
				UObject* RefObject = Ref.ResolveObjectPtr();
				// 打印引用者路径
				UE_LOG(LogLyra, Log, TEXT("    ^- %s"), *GetPathNameSafe(RefObject));
			}
		}
	}

	// === 段 3：按需加载的 Cue（既不在 AlwaysLoaded 也不在 Preloaded）===
	// 打印段标题
	UE_LOG(LogLyra, Log, TEXT("=========== Dumping Gameplay Cue Notifies loaded on demand ==========="));
	// 计数器
	int32 NumMissingCuesLoaded = 0;
	// 有 CueSet 才扫
	if (GCM->RuntimeGameplayCueObjectLibrary.CueSet)
	{
		// 遍历 CueSet 里的每条数据
		for (const FGameplayCueNotifyData& CueData : GCM->RuntimeGameplayCueObjectLibrary.CueSet->GameplayCueData)
		{
			// 已加载、且两边都不在 → 属于「按需加载」那一类
			if (CueData.LoadedGameplayCueClass && !GCM->AlwaysLoadedCues.Contains(CueData.LoadedGameplayCueClass) && !GCM->PreloadedCues.Contains(CueData.LoadedGameplayCueClass))
			{
				// 计数 +1
				NumMissingCuesLoaded++;
				// 打印该类路径
				UE_LOG(LogLyra, Log, TEXT("  %s"), *CueData.LoadedGameplayCueClass->GetPathName());
			}
		}
	}

	// === 段 4：汇总 ===
	// 打印汇总标题
	UE_LOG(LogLyra, Log, TEXT("=========== Gameplay Cue Notify summary ==========="));
	// 始终加载数量
	UE_LOG(LogLyra, Log, TEXT("  ... %d cues in always loaded list"), GCM->AlwaysLoadedCues.Num());
	// 预加载数量
	UE_LOG(LogLyra, Log, TEXT("  ... %d cues in preloaded list"), GCM->PreloadedCues.Num());
	// 按需加载数量
	UE_LOG(LogLyra, Log, TEXT("  ... %d cues loaded on demand"), NumMissingCuesLoaded);
	// 总数
	UE_LOG(LogLyra, Log, TEXT("  ... %d cues in total"), GCM->AlwaysLoadedCues.Num() + GCM->PreloadedCues.Num() + NumMissingCuesLoaded);
}

// 某个 GameplayTag 被加载时的回调：加锁把标签塞进待处理队列，并在需要时派发处理任务
void ULyraGameplayCueManager::OnGameplayTagLoaded(const FGameplayTag& Tag)
{
	// 上锁保护队列
	FScopeLock ScopeLock(&LoadedGameplayTagsToProcessCS);
	// 只有队列原本为空时才需要启动任务
	bool bStartTask = LoadedGameplayTagsToProcess.Num() == 0;
	// 取当前序列化上下文
	FUObjectSerializeContext* LoadContext = FUObjectThreadContext::Get().GetSerializeContext();
	// 取「正在加载谁」的对象（可能为空）
	UObject* OwningObject = LoadContext ? LoadContext->SerializedObject : nullptr;
	// 把标签与拥有者入队
	LoadedGameplayTagsToProcess.Emplace(Tag, OwningObject);
	// 队列原本为空才派发新任务
	if (bStartTask)
	{
		// 创建一个图任务，切回游戏线程执行
		TGraphTask<FGameplayCueTagThreadSynchronizeGraphTask>::CreateTask().ConstructAndDispatchWhenReady([]()
			{
				// 引擎还在跑才处理
				if (GIsRunning)
				{
					// 取管理器并 Cast 成强引用（防止中途被销毁）
					if (ULyraGameplayCueManager* StrongThis = Get())
					{
						// 正在垃圾回收时不能调 StaticFindObject 等 UObject 静态函数，所以等 GC 结束后再处理
						if (IsGarbageCollecting())
						{
							// 打标记，等 GC 结束再处理
							StrongThis->bProcessLoadedTagsAfterGC = true;
						}
						// 不在 GC 就直接处理
						else
						{
							// 立即处理队列
							StrongThis->ProcessLoadedTags();
						}
					}
				}
			// 任务派发语句结束
			});
	}
}

// 垃圾回收结束后：如果之前有标记，就补跑一次处理
void ULyraGameplayCueManager::HandlePostGarbageCollect()
{
	// 之前有「等 GC 结束再处理」的标记
	if (bProcessLoadedTagsAfterGC)
	{
		// 补跑处理
		ProcessLoadedTags();
	}
	// 清标记
	bProcessLoadedTagsAfterGC = false;
}

// 处理待处理的已加载标签：把队列拷贝出来并清空，然后逐个预加载
void ULyraGameplayCueManager::ProcessLoadedTags()
{
	// 本地副本
	TArray<FLoadedGameplayTagToProcessData> TaskLoadedGameplayTagsToProcess;
	{
		// 锁住队列，只花最短时间完成拷贝与清空
		FScopeLock TaskScopeLock(&LoadedGameplayTagsToProcessCS);
		// 拷贝出来
		TaskLoadedGameplayTagsToProcess = LoadedGameplayTagsToProcess;
		// 清空原队列
		LoadedGameplayTagsToProcess.Empty();
	}

	// 可能在关闭过程中被调用 —— 此时不继续
	if (GIsRunning)
	{
		// 有 CueSet 才处理
		if (RuntimeGameplayCueObjectLibrary.CueSet)
		{
			// 遍历每条待处理标签
			for (const FLoadedGameplayTagToProcessData& LoadedTagData : TaskLoadedGameplayTagsToProcess)
			{
				// 这个标签在 CueSet 的映射表里存在
				if (RuntimeGameplayCueObjectLibrary.CueSet->GameplayCueDataMap.Contains(LoadedTagData.Tag))
				{
					// 拥有者还没被回收才处理
					if (!LoadedTagData.WeakOwner.IsStale())
					{
						// 加入预加载
						ProcessTagToPreload(LoadedTagData.Tag, LoadedTagData.WeakOwner.Get());
					}
				}
			}
		}
		// 没有 CueSet 就打一条警告
		else
		{
			// 警告日志
			UE_LOG(LogLyra, Warning, TEXT("ULyraGameplayCueManager::OnGameplayTagLoaded processed loaded tag(s) but RuntimeGameplayCueObjectLibrary.CueSet was null. Skipping processing."));
		}
	}
}

// 把某个标签对应的 Cue 加入预加载
void ULyraGameplayCueManager::ProcessTagToPreload(const FGameplayTag& Tag, UObject* OwningObject)
{
	// 按当前加载模式分支
	switch (LyraGameplayCueManagerCvars::LoadMode)
	{
	// 一上来全加载 → 这里什么都不做
	case ELyraEditorLoadMode::LoadUpfront:
		// 直接返回
		return;
	// 仅游戏内预加载 → 编辑器里跳过
	case ELyraEditorLoadMode::PreloadAsCuesAreReferenced_GameOnly:
		// 编辑器专属分支
#if WITH_EDITOR
		// 编辑器里
		if (GIsEditor)
		{
			// 直接返回
			return;
		}
		// 编辑器专属分支结束
#endif
		// 否则继续往下
		break;
	// 预加载模式 → 继续往下
	case ELyraEditorLoadMode::PreloadAsCuesAreReferenced:
		// 跳出 switch
		break;
	}

	// 必须有 CueSet
	check(RuntimeGameplayCueObjectLibrary.CueSet);

	// 在映射表里找这个标签对应的数据下标
	int32* DataIdx = RuntimeGameplayCueObjectLibrary.CueSet->GameplayCueDataMap.Find(Tag);
	// 下标存在且数据数组里有效
	if (DataIdx && RuntimeGameplayCueObjectLibrary.CueSet->GameplayCueData.IsValidIndex(*DataIdx))
	{
		// 取这条 Cue 数据
		const FGameplayCueNotifyData& CueData = RuntimeGameplayCueObjectLibrary.CueSet->GameplayCueData[*DataIdx];

		// 先看这个类是不是已经加载在内存里
		UClass* LoadedGameplayCueClass = FindObject<UClass>(nullptr, *CueData.GameplayCueNotifyObj.ToString());
		// 已加载 → 直接登记
		if (LoadedGameplayCueClass)
		{
			// 登记为预加载
			RegisterPreloadedCue(LoadedGameplayCueClass, OwningObject);
		}
		// 没加载 → 异步请求
		else
		{
			// 拥有者为空 = 始终加载
			bool bAlwaysLoadedCue = OwningObject == nullptr;
			// 存成弱引用（避免延长拥有者生命周期）
			TWeakObjectPtr<UObject> WeakOwner = OwningObject;
			// 异步加载该 Cue 资产
			StreamableManager.RequestAsyncLoad(CueData.GameplayCueNotifyObj, FStreamableDelegate::CreateUObject(this, &ThisClass::OnPreloadCueComplete, CueData.GameplayCueNotifyObj, WeakOwner, bAlwaysLoadedCue), FStreamableManager::DefaultAsyncLoadPriority, false, false, TEXT("GameplayCueManager"));
		}
	}
}

// 异步预加载完成后的回调
void ULyraGameplayCueManager::OnPreloadCueComplete(FSoftObjectPath Path, TWeakObjectPtr<UObject> OwningObject, bool bAlwaysLoadedCue)
{
	// 始终加载的 Cue 不用管拥有者；否则拥有者必须还活着
	if (bAlwaysLoadedCue || OwningObject.IsValid())
	{
		// 把软路径解析成类
		if (UClass* LoadedGameplayCueClass = Cast<UClass>(Path.ResolveObject()))
		{
			// 登记为预加载
			RegisterPreloadedCue(LoadedGameplayCueClass, OwningObject.Get());
		}
	}
}

// 登记一个预加载好的 Cue 类
void ULyraGameplayCueManager::RegisterPreloadedCue(UClass* LoadedGameplayCueClass, UObject* OwningObject)
{
	// 必须非空
	check(LoadedGameplayCueClass);

	// 拥有者为空 = 始终加载
	const bool bAlwaysLoadedCue = OwningObject == nullptr;
	// 始终加载分支
	if (bAlwaysLoadedCue)
	{
		// 加入始终加载列表
		AlwaysLoadedCues.Add(LoadedGameplayCueClass);
		// 从预加载列表里移除
		PreloadedCues.Remove(LoadedGameplayCueClass);
		// 从引用者映射里移除
		PreloadedCueReferencers.Remove(LoadedGameplayCueClass);
	}
	// 排除「拥有者就是 Cue 类自身 / 它的 CDO」，也排除已在 AlwaysLoaded 里的
	else if ((OwningObject != LoadedGameplayCueClass) && (OwningObject != LoadedGameplayCueClass->GetDefaultObject()) && !AlwaysLoadedCues.Contains(LoadedGameplayCueClass))
	{
		// 加入预加载列表
		PreloadedCues.Add(LoadedGameplayCueClass);
		// 找到（或新建）该 Cue 的引用者集合
		TSet<FObjectKey>& ReferencerSet = PreloadedCueReferencers.FindOrAdd(LoadedGameplayCueClass);
		// 记录这个拥有者是引用者
		ReferencerSet.Add(OwningObject);
	}
}
// 切图之后的清理
void ULyraGameplayCueManager::HandlePostLoadMap(UWorld* NewWorld)
{
	// 有 CueSet 才清理
	if (RuntimeGameplayCueObjectLibrary.CueSet)
	{
		// 从 CueSet 里移除所有已加载类
		for (UClass* CueClass : AlwaysLoadedCues)
		{
			// 从 CueSet 移除这个类
			RuntimeGameplayCueObjectLibrary.CueSet->RemoveLoadedClass(CueClass);
		}

		// 预加载列表也一并移除
		for (UClass* CueClass : PreloadedCues)
		{
			// 从 CueSet 移除这个类
			RuntimeGameplayCueObjectLibrary.CueSet->RemoveLoadedClass(CueClass);
		}
	}

	// 清理已失效的引用者
	for (auto CueIt = PreloadedCues.CreateIterator(); CueIt; ++CueIt)
	{
		// 取该 Cue 的引用者集合
		TSet<FObjectKey>& ReferencerSet = PreloadedCueReferencers.FindChecked(*CueIt);
		// 遍历引用者
		for (auto RefIt = ReferencerSet.CreateIterator(); RefIt; ++RefIt)
		{
			// 引用者已被回收
			if (!RefIt->ResolveObjectPtr())
			{
				// 从集合里移除该项
				RefIt.RemoveCurrent();
			}
		}
		// 引用者全没了
		if (ReferencerSet.Num() == 0)
		{
			// 删掉映射项
			PreloadedCueReferencers.Remove(*CueIt);
			// 并把这个 Cue 也从预加载列表里移除
			CueIt.RemoveCurrent();
		}
	}
}

// 按当前 LoadMode 重绑延迟加载的委托监听
void ULyraGameplayCueManager::UpdateDelayLoadDelegateListeners()
{
	// 先全部解绑
	UGameplayTagsManager::Get().OnGameplayTagLoadedDelegate.RemoveAll(this);
	// 解绑 GC 结束委托
	FCoreUObjectDelegates::GetPostGarbageCollect().RemoveAll(this);
	// 解绑切图委托
	FCoreUObjectDelegates::PostLoadMapWithWorld.RemoveAll(this);

	// 按当前加载模式分支
	switch (LyraGameplayCueManagerCvars::LoadMode)
	{
	// 一上来全加载 → 不需要任何监听
	case ELyraEditorLoadMode::LoadUpfront:
		// 直接返回
		return;
	// 仅游戏内预加载 → 编辑器里不绑
	case ELyraEditorLoadMode::PreloadAsCuesAreReferenced_GameOnly:
		// 编辑器专属分支
#if WITH_EDITOR
		// 编辑器里
		if (GIsEditor)
		{
			// 直接返回
			return;
		}
		// 编辑器专属分支结束
#endif
		// 否则继续往下
		break;
	// 预加载模式 → 继续往下
	case ELyraEditorLoadMode::PreloadAsCuesAreReferenced:
		// 跳出 switch
		break;
	}

	// 三个委托：标签加载 / GC 结束 / 切图
	UGameplayTagsManager::Get().OnGameplayTagLoadedDelegate.AddUObject(this, &ThisClass::OnGameplayTagLoaded);
	// 绑定 GC 结束委托
	FCoreUObjectDelegates::GetPostGarbageCollect().AddUObject(this, &ThisClass::HandlePostGarbageCollect);
	// 绑定切图委托
	FCoreUObjectDelegates::PostLoadMapWithWorld.AddUObject(this, &ThisClass::HandlePostLoadMap);
}

// 判断当前是否走延迟加载：非专用服务器 + 客户端延迟开关
bool ULyraGameplayCueManager::ShouldDelayLoadGameplayCues() const
{
	// 客户端延迟加载开关（源项目原文常量）
	const bool bClientDelayLoadGameplayCues = true;
	// 非专用服务器且开关打开 → 走延迟加载
	return !IsRunningDedicatedServer() && bClientDelayLoadGameplayCues;
}

// 三个全局常量（从 Fortnite 沿用过来的命名，源项目原文）
// 主资产类型：GameplayCueRefs
const FPrimaryAssetType UFortAssetManager_GameplayCueRefsType = TEXT("GameplayCueRefs");
// 主资产名：GameplayCueReferences
const FName UFortAssetManager_GameplayCueRefsName = TEXT("GameplayCueReferences");
// 加载状态名：Client
const FName UFortAssetManager_LoadStateClient = FName(TEXT("Client"));

// 更新那个唯一的 GameplayCue 主资产的 Bundle 数据
void ULyraGameplayCueManager::RefreshGameplayCuePrimaryAsset()
{
	// 收集运行时 CueSet 里所有 Cue 的软路径
	TArray<FSoftObjectPath> CuePaths;
	// 取运行时 CueSet
	UGameplayCueSet* RuntimeGameplayCueSet = GetRuntimeCueSet();
	// 有 CueSet 就收集路径
	if (RuntimeGameplayCueSet)
	{
		// 把所有 Cue 的软路径填进数组
		RuntimeGameplayCueSet->GetSoftObjectPaths(CuePaths);
	}

	// 构造 Bundle 数据并加进去
	FAssetBundleData BundleData;
	// 截断加入 Client 这个 bundle（有上限保护）
	BundleData.AddBundleAssetsTruncated(UFortAssetManager_LoadStateClient, CuePaths);

	// 用类型 + 名字构造主资产 id
	FPrimaryAssetId PrimaryAssetId = FPrimaryAssetId(UFortAssetManager_GameplayCueRefsType, UFortAssetManager_GameplayCueRefsName);
	// 向资产管理器注册这个动态资产
	UAssetManager::Get().AddDynamicAsset(PrimaryAssetId, FSoftObjectPath(), BundleData);
}
```

---

## 本段新元素

### ① `UGameplayCueManager` 子类 + 四个虚函数覆写（`.h` 第 31~34 行）

```cpp
virtual void OnCreated() override;
virtual bool ShouldAsyncLoadRuntimeObjectLibraries() const override;
virtual bool ShouldSyncLoadMissingGameplayCues() const override;
virtual bool ShouldAsyncLoadMissingGameplayCues() const override;
```

```text
★ 四个都是父类 UGameplayCueManager 的虚函数，重写来改变加载策略

| 函数 | 返回 | 干什么 |
|---|---|---|
| OnCreated() | void | 创建时初始化（这里重绑延迟加载委托） |
| ShouldAsyncLoadRuntimeObjectLibraries() | bool | 运行时对象库异步加载？ |
| ShouldSyncLoadMissingGameplayCues() | bool | 缺失 Cue 同步加载？（恒 false） |
| ShouldAsyncLoadMissingGameplayCues() | bool | 缺失 Cue 异步加载？（恒 true） |

★ 注意 `OnCreated()` **没有 const**（要改成员），另三个都有 const
★ 覆写带 `override` 关键字（与 13 号同款）
```

### ② `ELyraEditorLoadMode` 三档加载模式（`.cpp` 第 16~28 行）

```cpp
enum class ELyraEditorLoadMode
{
	LoadUpfront,
	PreloadAsCuesAreReferenced_GameOnly,
	PreloadAsCuesAreReferenced
};
```

```text
三档的含义（源项目注释已译）：
├─ LoadUpfront —— 一次性全加载（编辑器慢、PIE 快）
├─ PreloadAsCuesAreReferenced_GameOnly —— 编辑器外按引用异步；编辑器内用到才加载
└─ PreloadAsCuesAreReferenced —— 标签一注册就异步加载

★ 这个 enum class **没有 UENUM**（纯 C++ 枚举，不进蓝图）
★ 默认值是 LoadUpfront（第 37 行 LoadMode = LoadUpfront）
```

### ③ `FAutoConsoleCommand` + `FConsoleCommandWithArgsDelegate::CreateStatic`（`.cpp` 第 32~35 行）

```cpp
static FAutoConsoleCommand CVarDumpGameplayCues(
	TEXT("Lyra.DumpGameplayCues"),
	TEXT("Shows all assets that were loaded via LyraGameplayCueManager and are currently in memory."),
	FConsoleCommandWithArgsDelegate::CreateStatic(ULyraGameplayCueManager::DumpGameplayCues));
```

```text
★ 全工程第一次注册控制台命令

三个实参：
├─ 第 1 个：命令名（TEXT("Lyra.DumpGameplayCues")）
├─ 第 2 个：帮助文本（`help` 命令里显示的说明）
└─ 第 3 个：回调委托
    ├─ 类型：FConsoleCommandWithArgsDelegate（带参数的委托）
    └─ CreateStatic(静态函数)：绑定到静态成员 ULyraGameplayCueManager::DumpGameplayCues

为什么用 static FAutoConsoleCommand（局部静态）：
├─ 定义在匿名命名空间外、文件作用域
├─ 构造时自动注册命令（无需手动调）
└─ 函数签名为 void(const TArray<FString>& Args)
```

### ④ `FAsyncGraphTaskBase` + `TGraphTask`（`.cpp` 第 44~50 / 189 行）

```cpp
struct FGameplayCueTagThreadSynchronizeGraphTask : public FAsyncGraphTaskBase
{
	TFunction<void()> TheTask;
	FGameplayCueTagThreadSynchronizeGraphTask(TFunction<void()>&& Task) : TheTask(MoveTemp(Task)) { }
	void DoTask(ENamedThreads::Type CurrentThread, const FGraphEventRef& MyCompletionGraphEvent) { TheTask(); }
	ENamedThreads::Type GetDesiredThread() { return ENamedThreads::GameThread; }
};
```

```text
★ 用「图任务」（Graph Task）把工作切回游戏线程执行

三个关键：
├─ 继承 FAsyncGraphTaskBase（引擎的「异步图任务」基类）
├─ 必须实现三个方法：
│   ├─ DoTask(...) —— 任务本体
│   ├─ GetDesiredThread() —— 返回期望在哪个线程跑（这里 ENamedThreads::GameThread）
│   └─ （CreateTask 用 TGraphTask<> 模板）
├─ 构造函数用 `TFunction<void()>&& Task`（右值引用）+ MoveTemp 移动
└─ 派发（第 189 行）：
    TGraphTask<FGameplayCueTagThreadSynchronizeGraphTask>::CreateTask().ConstructAndDispatchWhenReady(lambda);
```

### ⑤ `FScopeLock` 临界区（`.cpp` 第 182 / 224 行）

```cpp
FScopeLock ScopeLock(&LoadedGameplayTagsToProcessCS);
```

```text
★ 全工程第一次用 FScopeLock

├─ 它是什么：RAII 作用域的互斥锁
├─ 构造时 Lock，离开作用域自动 Unlock（不用手动调）
└─ 配套成员是 FCriticalSection LoadedGameplayTagsToProcessCS;

为什么需要它：
├─ OnGameplayTagLoaded 可能被任意线程调用
└─ LoadedGameplayTagsToProcess 数组要被多线程读写 → 必须加锁
```

### ⑥ `FUObjectThreadContext` + `SerializedObject`（`.cpp` 第 184~185 行）

```cpp
FUObjectSerializeContext* LoadContext = FUObjectThreadContext::Get().GetSerializeContext();
UObject* OwningObject = LoadContext ? LoadContext->SerializedObject : nullptr;
```

```text
├─ FUObjectThreadContext::Get() —— 取「当前线程的 UObject 上下文」
├─ GetSerializeContext() —— 取「正在序列化」的上下文
├─ SerializedObject —— 当前正在加载的那个对象
└─ 作用：把「谁触发了这个标签」记下来，之后用作预加载的「引用者」

★ 三目运算符处理 LoadContext 可能为空的情况
```

### ⑦ `GIsRunning` / `IsGarbageCollecting()` / `GIsEditor`（`.cpp`）

```text
| 符号 | 出现行 | 含义 |
|---|---|---|
| GIsRunning | 191 / 230 | 引擎是否还在运行（关闭过程中为 false） |
| IsGarbageCollecting() | 196 | 当前是否正在垃圾回收 |
| GIsEditor | 103 / 260 / 366 | 当前是否在编辑器构建 |

★ 用途：避免在「关闭中 / GC 中 / 编辑器里」做不该做的事
```

### ⑧ `TWeakObjectPtr` / `IsStale()`（`.cpp` 第 238 / 293 行）

```cpp
if (!LoadedTagData.WeakOwner.IsStale())
    ProcessTagToPreload(LoadedTagData.Tag, LoadedTagData.WeakOwner.Get());
```

```text
├─ WeakOwner 是 TWeakObjectPtr<UObject>（与 18 号同款）
├─ IsStale()：对象是否已被回收（= 弱引用过期）
├─ IsValid()：对象是否还活着
├─ Get()：取裸指针
★ 这里用 IsStale() 而不是 IsValid()（语义略有差别，但源项目原文如此）
```

### ⑨ `TSet<TObjectPtr<UClass>>` / `TMap<FObjectKey, TSet<FObjectKey>>`（`.h` 第 69~74 行）

```cpp
UPROPERTY(transient)
TSet<TObjectPtr<UClass>> PreloadedCues;
TMap<FObjectKey, TSet<FObjectKey>> PreloadedCueReferencers;

UPROPERTY(transient)
TSet<TObjectPtr<UClass>> AlwaysLoadedCues;
```

```text
├─ TSet<TObjectPtr<UClass>> —— 一组 UClass（有 UPROPERTY(transient)，不序列化，但不被 GC 回收）
├─ TMap<FObjectKey, TSet<FObjectKey>> —— 「Cue 类 → 引用者集合」的映射
│   ★ FObjectKey 是轻量键，不持有引用（同 17 号 Operator< 里的 FObjectKey 用法）
└─ ★ 注意 PreloadedCueReferencers 没有 UPROPERTY（它键是 FObjectKey，本身不参与反射）

★ UPROPERTY(transient) 是小写 transient（与 24 号一致，源项目原文）
```

### ⑩ `TArray<FLoadedGameplayTagToProcessData>` 私有嵌套结构体（`.h` 第 57~64 行）

```cpp
struct FLoadedGameplayTagToProcessData
{
	FGameplayTag Tag;
	TWeakObjectPtr<UObject> WeakOwner;

	FLoadedGameplayTagToProcessData() {}
	FLoadedGameplayTagToProcessData(const FGameplayTag& InTag, const TWeakObjectPtr<UObject>& InWeakOwner) : Tag(InTag), WeakOwner(InWeakOwner) {}
};
```

```text
├─ 定义在类内的私有嵌套 struct（★ 不带 U 前缀、不是 USTRUCT、没有 GENERATED_BODY）
├─ 两个构造函数都内联在一行里（第二个把初始化列表也写在同一行）
└─ 用 `TArray<FLoadedGameplayTagToProcessData>` 排队待处理的已加载标签
```

### ⑪ `UFortAssetManager_*` 三个全局常量（`.cpp` 第 387~389 行）

```cpp
const FPrimaryAssetType UFortAssetManager_GameplayCueRefsType = TEXT("GameplayCueRefs");
const FName UFortAssetManager_GameplayCueRefsName = TEXT("GameplayCueReferences");
const FName UFortAssetManager_LoadStateClient = FName(TEXT("Client"));
```

```text
★ 名字里带 `UFort` —— 从 Fortnite 沿用的命名（源项目原文，照抄不改）
├─ 三个都定义在 .cpp 文件作用域（不是类成员）
├─ 第一个是 FPrimaryAssetType（主资产类型）
└─ 后两个是 FName（名字 / 状态名）

为什么命名这么怪：
└─ Lyra 从 Fortnite 的代码库派生出来，Epic 没改这些全局名
```

### ⑫ 成员初始化列表与 `Super`（`.cpp` 第 54~57 行）

```cpp
ULyraGameplayCueManager::ULyraGameplayCueManager(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}
```

```text
├─ 与 15/22 号同款：转发 ObjectInitializer 给父类
├─ `{` 与 `}` 各占一行（对比 15 号的 `{}` 单行、24 号的 `{` 换行 `}`）
└─ `.h` 里默认参数 = FObjectInitializer::Get() 只写在声明处
```

### ⑬ `GetRuntimeCueSet()`（`.cpp` 第 394 行）

```cpp
UGameplayCueSet* RuntimeGameplayCueSet = GetRuntimeCueSet();
```

```text
├─ 父类 UGameplayCueManager 提供的成员函数
├─ 返回当前运行时的 UGameplayCueSet*
└─ 为 nullptr 时表示「还没准备好」
```

### ⑭ `//@TODO` 保留英文（`.cpp` 第 77 行）

```cpp
//@TODO: Try to collect these by filtering GameplayCue. tags out of native gameplay tags?
```

```text
★ 源项目遗留待办，照抄不译

├─ `//@TODO` 是 Epic 的待办标记约定
├─ 改了会丢原意（作者写了什么、想做什么）
└─ 属于「允许保留英文」的三类之一（同 03/11 号的 `//@TODO`）
```

### ⑮ `AddDynamicAsset` / `AddBundleAssetsTruncated`（`.cpp` 第 400~404 行）

```cpp
FAssetBundleData BundleData;
BundleData.AddBundleAssetsTruncated(UFortAssetManager_LoadStateClient, CuePaths);

FPrimaryAssetId PrimaryAssetId = FPrimaryAssetId(UFortAssetManager_GameplayCueRefsType, UFortAssetManager_GameplayCueRefsName);
UAssetManager::Get().AddDynamicAsset(PrimaryAssetId, FSoftObjectPath(), BundleData);
```

```text
├─ `AddBundleAssetsTruncated(State, CuePaths)` —— 把一个状态名下的软路径列表塞进 BundleData
│   （Truncated = 有数量上限保护）
├─ `FAssetBundleData` —— 「Bundle 数据」容器，AssetManager 靠它做「按需加载」
├─ `UAssetManager::Get().AddDynamicAsset(...)` —— 向资产管理器注册一个动态主资产
└─ ★ 这一整套是 UE 的 AssetManager Bundle 机制：主资产 → 一组 Bundle → 每个 Bundle 里一堆软路径
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| 目录 | `Source\LyraGame\AbilitySystem\`（已存在） |
| `.h` 行数 | 代码 79 行 / 含注释 115 行 |
| `.cpp` 行数 | 代码 406 行 / 含注释 610 行 |
| `.h` 第 26 行 | 构造函数带 **`= FObjectInitializer::Get()`**（只写在 .h） |
| `.h` 第 31~34 行 | 四个 `override`（onCreated / 三个 Should*） |
| `.h` 第 68 / 73 行 | `UPROPERTY(transient)` —— **小写 transient** |
| `.h` 第 57~64 行 | 私有嵌套 struct `FLoadedGameplayTagToProcessData`（**无 U 前缀**） |
| `.cpp` 第 16~28 行 | `enum class ELyraEditorLoadMode` —— **不是 UENUM** |
| `.cpp` 第 32~35 行 | `FAutoConsoleCommand` + `CreateStatic` —— **控制台命令注册** |
| `.cpp` 第 44~50 行 | `FAsyncGraphTaskBase` 子类（`GetDesiredThread` 返回 GameThread） |
| `.cpp` 第 76 行 | **一个 Tab 的空行**（`'\t'`） |
| `.cpp` 第 77 行 | `//@TODO:` —— **保留英文** |
| `.cpp` 第 82 行 | `/*ErrorIfNotFound=*/ false` —— **行内块注释** |
| `.cpp` 第 182 / 224 行 | `FScopeLock` 临界区锁 |
| `.cpp` 第 191 / 196 行 | `GIsRunning` / `IsGarbageCollecting()` |
| `.cpp` 第 238 / 293 行 | `IsStale()` / `IsValid()`（TWeakObjectPtr） |
| `.cpp` 第 254 / 360 行 | `switch (LoadMode)` 三档分支（各有一份） |
| `.cpp` 第 270 / 304 行 | `check(...)` 断言 |
| `.cpp` 第 387~389 行 | 三个 `UFortAssetManager_*` 全局常量 —— **名字带 Fort，照抄** |
| `.cpp` 第 404 行 | `UAssetManager::Get().AddDynamicAsset(...)` |
| `.cpp` 第 14 / 42 / 52 行 | 三条 `//////` 分隔线，各 **70 个斜杠** |
| `.cpp` 末行 | 406 行，末尾空行 |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\LyraGameplayCueManager.h:1-79`（全 79 行实查）
- `E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\LyraGameplayCueManager.cpp:1-406`（全 406 行实查）
- `UGameplayCueManager`：`GameplayAbilities\Public\GameplayCueManager.h`
- `FAsyncGraphTaskBase` / `TGraphTask`：`Core\Public\Async\TaskGraphInterfaces.h`
- `FScopeLock` / `FCriticalSection`：`Core\Public\HAL\CriticalSection.h`
- `FAutoConsoleCommand`：`Core\Public\HAL\IConsoleManager.h`
- `UAbilitySystemGlobals`：`GameplayAbilities\Public\AbilitySystemGlobals.h`
- `UGameplayTagsManager`：`GameplayTags\Public\GameplayTagsManager.h`