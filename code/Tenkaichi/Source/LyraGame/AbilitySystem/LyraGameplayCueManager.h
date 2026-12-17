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