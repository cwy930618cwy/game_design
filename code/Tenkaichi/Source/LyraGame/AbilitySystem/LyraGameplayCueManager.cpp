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