// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraAssetManager.h"
// 引入日志频道头；UE_LOG(LogLyra, ...) 需要（S00 已建）
#include "LyraLogChannels.h"
// 引入全局标签头；本文件其实没直接用它的标签（源项目原文保留）
#include "LyraGameplayTags.h"
// 引入全局游戏数据头；ULyraGameData 完整定义在这里（S06 第 4 轮已建）
#include "LyraGameData.h"
// 引入 GAS 全局头；UAssetManager::IsInitialized / UGameplayAbility 相关
#include "AbilitySystemGlobals.h"
// 引入 Pawn 配置数据头；ULyraPawnData 完整定义在这里（S06 第 5 轮已建）
#include "Character/LyraPawnData.h"
// 引入应用信息头；FApp::GetProjectName() 需要
#include "Misc/App.h"
// 引入统计辅助头；SCOPE_LOG_TIME_IN_SECONDS / DECLARE_SCOPE_CYCLE_COUNTER 需要
#include "Stats/StatsMisc.h"
// 引入引擎头；GEngine 在这里
#include "Engine/Engine.h"
// 引入 Cue 管理器头；ULyraGameplayCueManager 在这里（S07 第 2 轮已建）
#include "AbilitySystem/LyraGameplayCueManager.h"
// 引入慢任务对话框头；FScopedSlowTask 需要
#include "Misc/ScopedSlowTask.h"
// 引入启动任务头；FLyraAssetManagerStartupJob 在这里（S07 第 1 轮已建）
#include "System/LyraAssetManagerStartupJob.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraAssetManager)

// 定义 FLyraBundles::Equipped 常量（静态成员必须在 .cpp 里定义）
const FName FLyraBundles::Equipped("Equipped");

//////////////////////////////////////////////////////////////////////

// 注册控制台命令 Lyra.DumpLoadedAssets
static FAutoConsoleCommand CVarDumpLoadedAssets(
	// 命令名
	TEXT("Lyra.DumpLoadedAssets"),
	// 命令帮助文本
	TEXT("Shows all assets that were loaded via the asset manager and are currently in memory."),
	// 命令回调：静态绑定到 ULyraAssetManager::DumpLoadedAssets
	FConsoleCommandDelegate::CreateStatic(ULyraAssetManager::DumpLoadedAssets)
// 控制台命令构造结束
);

//////////////////////////////////////////////////////////////////////

// 宏：往 StartupJobs 里加一条「带权重」的启动任务（任务本体是 lambda）
#define STARTUP_JOB_WEIGHTED(JobFunc, JobWeight) StartupJobs.Add(FLyraAssetManagerStartupJob(#JobFunc, [this](const FLyraAssetManagerStartupJob& StartupJob, TSharedPtr<FStreamableHandle>& LoadHandle){JobFunc;}, JobWeight))
// 宏：往 StartupJobs 里加一条权重为 1 的启动任务
#define STARTUP_JOB(JobFunc) STARTUP_JOB_WEIGHTED(JobFunc, 1.f)

//////////////////////////////////////////////////////////////////////

// 构造函数：把 DefaultPawnData 清空
ULyraAssetManager::ULyraAssetManager()
{
	// 默认没有配置过 Pawn 数据
	DefaultPawnData = nullptr;
}

// 静态 Get：从 GEngine->AssetManager 取单例并 Cast 成本类
ULyraAssetManager& ULyraAssetManager::Get()
{
	// 引擎对象必须存在
	check(GEngine);

	// 从 GEngine 取 AssetManager 并 Cast
	if (ULyraAssetManager* Singleton = Cast<ULyraAssetManager>(GEngine->AssetManager))
	{
		// 拿到就返回它的引用
		return *Singleton;
	}

	// 取不到就致命错误（配置错了 AssetManagerClassName）
	UE_LOG(LogLyra, Fatal, TEXT("Invalid AssetManagerClassName in DefaultEngine.ini.  It must be set to LyraAssetManager!"));

	// 上面 Fatal 后这行不会被执行到（只是让函数有返回值）
	return *NewObject<ULyraAssetManager>();
}

// 同步加载：按软对象路径加载一个资产
UObject* ULyraAssetManager::SynchronousLoadAsset(const FSoftObjectPath& AssetPath)
{
	// 路径有效才加载
	if (AssetPath.IsValid())
	{
		// 耗时记录器（仅在开关打开时创建）
		TUniquePtr<FScopeLogTime> LogTimePtr;

		// 若命令行带 -LogAssetLoads 才记耗时
		if (ShouldLogAssetLoads())
		{
			// 创建耗时记录器（作用域结束自动打日志）
			LogTimePtr = MakeUnique<FScopeLogTime>(*FString::Printf(TEXT("Synchronously loaded asset [%s]"), *AssetPath.ToString()), nullptr, FScopeLogTime::ScopeLog_Seconds);
		}

		// 资产管理器已初始化 → 走它的 StreamableManager
		if (UAssetManager::IsInitialized())
		{
			// 同步加载（第 2 个实参 false = 不阻塞）
			return UAssetManager::GetStreamableManager().LoadSynchronous(AssetPath, false);
		}

		// 资产管理器还没好 → 用 LoadObject
		return AssetPath.TryLoad();
	}

	// 路径无效 → 返回空
	return nullptr;
}

// 是否记录资产加载耗时：命令行带 -LogAssetLoads 时为 true
bool ULyraAssetManager::ShouldLogAssetLoads()
{
	// 静态局部变量：只解析一次命令行
	static bool bLogAssetLoads = FParse::Param(FCommandLine::Get(), TEXT("LogAssetLoads"));
	// 返回结果
	return bLogAssetLoads;
}

// 线程安全地把一个已加载资产加入列表
void ULyraAssetManager::AddLoadedAsset(const UObject* Asset)
{
	// 资产非空才加（ensureAlways 失败会打日志）
	if (ensureAlways(Asset))
	{
		// 上锁保护列表
		FScopeLock LoadedAssetsLock(&LoadedAssetsCritical);
		// 加入集合
		LoadedAssets.Add(Asset);
	}
}

// 控制台命令：打印当前加载池里的所有资产
void ULyraAssetManager::DumpLoadedAssets()
{
	// 打印起始标题
	UE_LOG(LogLyra, Log, TEXT("========== Start Dumping Loaded Assets =========="));

	// 遍历已加载资产集合
	for (const UObject* LoadedAsset : Get().LoadedAssets)
	{
		// 打印每个资产名字（安全版）
		UE_LOG(LogLyra, Log, TEXT("  %s"), *GetNameSafe(LoadedAsset));
	}

	// 打印总数
	UE_LOG(LogLyra, Log, TEXT("... %d assets in loaded pool"), Get().LoadedAssets.Num());
	// 打印结束标题
	UE_LOG(LogLyra, Log, TEXT("========== Finish Dumping Loaded Assets =========="));
}

// 覆写：启动时的首次加载
void ULyraAssetManager::StartInitialLoading()
{
	// 启动耗时统计（SCOPED_BOOT_TIMING 会在作用域结束时打日志）
	SCOPED_BOOT_TIMING("ULyraAssetManager::StartInitialLoading");

	// 这一步做全部扫描，即便加载延后也必须现在做
	Super::StartInitialLoading();

	// 排一条启动任务：初始化 Cue 管理器（权重 1）
	STARTUP_JOB(InitializeGameplayCueManager());

	{
		// 加载基础游戏数据资产
		STARTUP_JOB_WEIGHTED(GetGameData(), 25.f);
	}

	// 把排队的启动任务全部跑掉
	DoAllStartupJobs();
}

// 初始化 GAS 的 Cue 管理器
void ULyraAssetManager::InitializeGameplayCueManager()
{
	// 启动耗时统计
	SCOPED_BOOT_TIMING("ULyraAssetManager::InitializeGameplayCueManager");

	// 取 Cue 管理器并 Cast 成本类
	ULyraGameplayCueManager* GCM = ULyraGameplayCueManager::Get();
	// 必须非空
	check(GCM);
	// 加载「始终加载」的 Cue
	GCM->LoadAlwaysLoadedCues();
}


// 返回全局游戏数据（内部调模板方法）
const ULyraGameData& ULyraAssetManager::GetGameData()
{
	// 用模板方法读（必要时加载）
	return GetOrLoadTypedGameData<ULyraGameData>(LyraGameDataPath);
}

// 返回默认 Pawn 数据（用软指针读）
const ULyraPawnData* ULyraAssetManager::GetDefaultPawnData() const
{
	// 按软指针取资产（内部走 GetAsset 模板）
	return GetAsset(DefaultPawnData);
}

// 按「类 / 路径 / 主资产类型」加载一个游戏数据资产
UPrimaryDataAsset* ULyraAssetManager::LoadGameDataOfClass(TSubclassOf<UPrimaryDataAsset> DataClass, const TSoftObjectPtr<UPrimaryDataAsset>& DataClassPath, FPrimaryAssetType PrimaryAssetType)
{
	// 结果指针，默认空
	UPrimaryDataAsset* Asset = nullptr;

	// 性能计数器：给「加载 GameData」这段计时
	DECLARE_SCOPE_CYCLE_COUNTER(TEXT("Loading GameData Object"), STAT_GameData, STATGROUP_LoadTime);
	// 路径非空才加载
	if (!DataClassPath.IsNull())
	{
// 编辑器专属：弹一个慢任务对话框（显示加载进度）
#if WITH_EDITOR
		// 慢任务对话框：0 个阶段、显示 "Loading GameData {类名}"
		FScopedSlowTask SlowTask(0, FText::Format(NSLOCTEXT("LyraEditor", "BeginLoadingGameDataTask", "Loading GameData {0}"), FText::FromName(DataClass->GetFName())));
		// 不显示取消按钮
		const bool bShowCancelButton = false;
		// PIE 里也允许显示
		const bool bAllowInPIE = true;
		// 把对话框弹出来
		SlowTask.MakeDialog(bShowCancelButton, bAllowInPIE);
// 编辑器专属条件编译结束
#endif
		// 打印加载日志
		UE_LOG(LogLyra, Log, TEXT("Loading GameData: %s ..."), *DataClassPath.ToString());
		// 作用域耗时日志（秒）
		SCOPE_LOG_TIME_IN_SECONDS(TEXT("    ... GameData loaded!"), nullptr);

		// 编辑器里可能被递归调用（PostLoad 时按需调），所以强制同步加载主资产
		if (GIsEditor)
		{
			// 同步加载主资产
			Asset = DataClassPath.LoadSynchronous();
			// 按类型把所有主资产加载出来
			LoadPrimaryAssetsWithType(PrimaryAssetType);
		}
		// 非编辑器：走异步句柄
		else
		{
			// 按主资产类型加载出句柄
			TSharedPtr<FStreamableHandle> Handle = LoadPrimaryAssetsWithType(PrimaryAssetType);
			// 句柄有效就等它完成
			if (Handle.IsValid())
			{
				// 阻塞等它完成
				Handle->WaitUntilComplete(0.0f, false);

				// 取加载到的资产并 Cast
				Asset = Cast<UPrimaryDataAsset>(Handle->GetLoadedAsset());
			}
		}
	}

	// 加载成功 → 加进缓存表
	if (Asset)
	{
		// 以类为 key 存进映射表
		GameDataMap.Add(DataClass, Asset);
	}
	// 加载失败 → 致命错误（GameData 加载失败不可接受）
	else
	{
		// 致命日志：把路径 / 类型 / 项目名都打出来
		UE_LOG(LogLyra, Fatal, TEXT("Failed to load GameData asset at %s. Type %s. This is not recoverable and likely means you do not have the correct data to run %s."), *DataClassPath.ToString(), *PrimaryAssetType.ToString(), FApp::GetProjectName());
	}

	// 返回加载结果
	return Asset;
}


// 把 StartupJobs 全部排空并执行完
void ULyraAssetManager::DoAllStartupJobs()
{
	// 启动耗时统计
	SCOPED_BOOT_TIMING("ULyraAssetManager::DoAllStartupJobs");
	// 记下开始时间
	const double AllStartupJobsStartTime = FPlatformTime::Seconds();

	// 专用服务器：不需要进度更新，直接跑完
	if (IsRunningDedicatedServer())
	{
		// 遍历所有任务
		for (const FLyraAssetManagerStartupJob& StartupJob : StartupJobs)
		{
			// 执行该任务
			StartupJob.DoJob();
		}
	}
	// 客户端：跑的同时要更新进度
	else
	{
		// 有任务才跑
		if (StartupJobs.Num() > 0)
		{
			// 总权重
			float TotalJobValue = 0.0f;
			// 第一遍：累加总权重
			for (const FLyraAssetManagerStartupJob& StartupJob : StartupJobs)
			{
				// 累加当前任务的权重
				TotalJobValue += StartupJob.JobWeight;
			}

			// 已完成的累计权重
			float AccumulatedJobValue = 0.0f;
			// 第二遍：真正执行
			for (FLyraAssetManagerStartupJob& StartupJob : StartupJobs)
			{
				// 本任务的权重
				const float JobValue = StartupJob.JobWeight;
				// 绑进度回调到 lambda（捕获 This / 当前累计 / 本任务权重 / 总权重）
				StartupJob.SubstepProgressDelegate.BindLambda([This = this, AccumulatedJobValue, JobValue, TotalJobValue](float NewProgress)
					{
						// 子步骤进度限制在 0~1，再乘以本任务权重
						const float SubstepAdjustment = FMath::Clamp(NewProgress, 0.0f, 1.0f) * JobValue;
						// 总进度 = （已完成 + 本次子进度）/ 总权重
						const float OverallPercentWithSubstep = (AccumulatedJobValue + SubstepAdjustment) / TotalJobValue;

						// 更新加载界面进度
						This->UpdateInitialGameContentLoadPercent(OverallPercentWithSubstep);
				// lambda 结束
					});

				// 执行该任务（会回调上面的 lambda）
				StartupJob.DoJob();

				// 解绑进度回调
				StartupJob.SubstepProgressDelegate.Unbind();

				// 本任务完成，累加权重
				AccumulatedJobValue += JobValue;

				// 更新一次总进度
				UpdateInitialGameContentLoadPercent(AccumulatedJobValue / TotalJobValue);
			}
		}
		// 没有任务 → 直接报 100%
		else
		{
			// 进度拉满
			UpdateInitialGameContentLoadPercent(1.0f);
		}
	}

	// 清空任务队列
	StartupJobs.Empty();

	// 打日志：所有任务总耗时
	UE_LOG(LogLyra, Display, TEXT("All startup jobs took %.2f seconds to complete"), FPlatformTime::Seconds() - AllStartupJobsStartTime);
}

// 加载期间周期性调用：可用来喂加载界面（本实现是空壳）
void ULyraAssetManager::UpdateInitialGameContentLoadPercent(float GameContentPercent)
{
	// 可以把进度转到启动加载界面上（本实现留空）
}

// 编辑器专属：PIE 开始前的预加载
#if WITH_EDITOR
// PreBeginPIE 实现：PIE 开始前的预加载
void ULyraAssetManager::PreBeginPIE(bool bStartSimulate)
{
	// 先调父类
	Super::PreBeginPIE(bStartSimulate);

	{
		// 慢任务对话框
		FScopedSlowTask SlowTask(0, NSLOCTEXT("LyraEditor", "BeginLoadingPIEData", "Loading PIE Data"));
		// 不显示取消按钮
		const bool bShowCancelButton = false;
		// PIE 里也允许显示
		const bool bAllowInPIE = true;
		// 把对话框弹出来
		SlowTask.MakeDialog(bShowCancelButton, bAllowInPIE);

		// 取全局游戏数据（触发预热）
		const ULyraGameData& LocalGameDataCommon = GetGameData();

		// 故意放在 GetGameData 之后，避免把 GameData 的耗时算进这个计时器
		SCOPE_LOG_TIME_IN_SECONDS(TEXT("PreBeginPIE asset preloading complete"), nullptr);

		// 可以在这里加其它预加载（比如默认 Experience）
		// （例如从 WorldSettings 取默认 Experience + 开发者设置里的覆盖）
	}
}
// 编辑器专属条件编译结束
#endif