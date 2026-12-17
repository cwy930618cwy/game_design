# 03 — `System\LyraAssetManager.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\System\LyraAssetManager.h`（**171 行**）+ `.cpp`（**273 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraAssetManager.h` + `.cpp`
> **用法**：照着下面代码逐行敲。**注释在每行上方，敲的时候整行 `//` 都不要抄**（`/** */` 块注释已译成中文，`/**` `*/` 保留）。
>
> ⚠️ **S07 第 3 轮 —— 总调度**（`.h` 171 行 / `.cpp` 273 行），目录 `Source\LyraGame\System\` 已存在。
> ⚠️ **`.h` 第 111 行是一个 Tab 的空行**（`'\t'`）—— 源项目原文。
> ⚠️ **`.cpp` 有 3 条 `//////` 分隔线**（第 20 / 28 / 33 行，各 70 个斜杠）。
> ⚠️ **第 30 行 `STARTUP_JOB_WEIGHTED` 宏是一整行**（源项目原文不换行，非常长）。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、`LyraAssetManager.h`（171 行代码 / 241 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致重复定义
#pragma once

// 引入资产管理器基类；UAssetManager 在这里
#include "Engine/AssetManager.h"
// 引入启动任务结构体；FLyraAssetManagerStartupJob 在这里（S07 第 1 轮已建）
#include "LyraAssetManagerStartupJob.h"
// 引入 TSubclassOf 模板；第 60 / 67 / 117 / 170 / 209 行的模板函数用到
#include "Templates/SubclassOf.h"
// UHT 生成的反射代码；★ 必须是最后一个 include，名字必须与 .h 同名
#include "LyraAssetManager.generated.h"

// 前置声明主数据资产；第 58 / 60 / 81 / 91 行用到
class UPrimaryDataAsset;

// 前置声明全局游戏数据；第 73 / 125 行用到
class ULyraGameData;
// 前置声明 Pawn 配置数据；第 75 / 135 行用到
class ULyraPawnData;

// 一组 AssetManager 的 bundle 名称常量
struct FLyraBundles
{
	// 已装备的 bundle 名；定义在 .cpp 第 18 行
	static const FName Equipped;
};


/**
 * ULyraAssetManager
 *
 *	资产管理器在本游戏里的实现：重写行为、并存放游戏专用类型。
 *	大多数游戏都应当重写 AssetManager，因为它很适合放游戏专用的加载逻辑。
 *	这个类通过在 DefaultEngine.ini 里设置 'AssetManagerClassName' 来启用。
 */
// 声明为 UCLASS；★ Config = Game —— 配置项从 Game.ini / DefaultGame.ini 读
UCLASS(Config = Game)
// 继承引擎资产管理器；★ 没有 LYRAGAME_API
class ULyraAssetManager : public UAssetManager
{
	// UHT 生成的样板代码
	GENERATED_BODY()

// 访问修饰符 public：构造函数 / Get / GetAsset / GetSubclass / Dump / 两个数据读取对外可见
public:

	// 构造函数；实现在 .cpp 第 35~38 行（把 DefaultPawnData 清空）
	ULyraAssetManager();

	// 返回资产管理器的单例
	static ULyraAssetManager& Get();

	// 返回 TSoftObjectPtr 指向的资产；未加载时同步加载
	// ★ 模板函数；第 2 个形参有默认值 true（加载后保留在内存里）
	// 声明模板形参 AssetType（调用时决定具体类型）
	template<typename AssetType>
	// 函数本体：按软对象指针取资产
	static AssetType* GetAsset(const TSoftObjectPtr<AssetType>& AssetPointer, bool bKeepInMemory = true);

	// 返回 TSoftClassPtr 指向的子类；未加载时同步加载
	// ★ 与 GetAsset 同款写法，返回 TSubclassOf 而不是指针
	// 声明模板形参 AssetType
	template<typename AssetType>
	// 函数本体：按软类指针取子类
	static TSubclassOf<AssetType> GetSubclass(const TSoftClassPtr<AssetType>& AssetPointer, bool bKeepInMemory = true);

	// 把资产管理器当前跟踪的所有资产打成日志
	static void DumpLoadedAssets();

	// 返回全局游戏数据（内部调 GetOrLoadTypedGameData）
	const ULyraGameData& GetGameData();
	// 返回默认 Pawn 数据；★ 末尾 const
	const ULyraPawnData* GetDefaultPawnData() const;

// 访问修饰符 protected：模板方法 + 两个静态工具 + AddLoadedAsset + 两个 override 给派生类用
protected:
	// 读取（或按需加载）指定类型的游戏数据；模板方法（同 S06 08 号的 FindClassByShortName<T>）
	// 声明模板形参 GameDataClass
	template <typename GameDataClass>
	// 函数本体：按路径加载游戏数据
	const GameDataClass& GetOrLoadTypedGameData(const TSoftObjectPtr<GameDataClass>& DataPath)
	{
		// 先查缓存表：用类当 key 找
		if (TObjectPtr<UPrimaryDataAsset> const * pResult = GameDataMap.Find(GameDataClass::StaticClass()))
		{
			// 命中缓存：Cast 后解引用返回
			return *CastChecked<GameDataClass>(*pResult);
		}

		// 需要时做一次阻塞加载
		return *CastChecked<const GameDataClass>(LoadGameDataOfClass(GameDataClass::StaticClass(), DataPath, GameDataClass::StaticClass()->GetFName()));
	}


	// 按软对象路径同步加载一个资产（内部用）
	static UObject* SynchronousLoadAsset(const FSoftObjectPath& AssetPath);
	// 是否要记录资产加载耗时（命令行 -LogAssetLoads 控制）
	static bool ShouldLogAssetLoads();

	// 线程安全地把一个已加载资产加入「保留在内存」的列表
	void AddLoadedAsset(const UObject* Asset);

	//~UAssetManager interface
	// 覆写：启动时的首次加载（父类先扫描，然后排队跑 startup jobs）
	virtual void StartInitialLoading() override;
// 编辑器专属条件编译：PreBeginPIE 只在编辑器构建里存在
#if WITH_EDITOR
	// 覆写：PIE 开始前的预加载（编辑器里预热 GameData）
	virtual void PreBeginPIE(bool bStartSimulate) override;
// 编辑器专属条件编译结束
#endif
	//~End of UAssetManager interface

	// 按「类 / 路径 / 主资产类型」三样加载一个游戏数据资产
	UPrimaryDataAsset* LoadGameDataOfClass(TSubclassOf<UPrimaryDataAsset> DataClass, const TSoftObjectPtr<UPrimaryDataAsset>& DataClassPath, FPrimaryAssetType PrimaryAssetType);

// 访问修饰符 protected：三个配置 / 缓存字段留给派生类可见
protected:

	// 要用的全局游戏数据资产（配置项；从 ini 读）
	UPROPERTY(Config)
	// 字段本体：软对象指针，指向 ULyraGameData 资产
	TSoftObjectPtr<ULyraGameData> LyraGameDataPath;

	// 已加载的游戏数据（运行时缓存）
	UPROPERTY(Transient)
	// 字段本体：类 → 数据资产 的映射表
	TMap<TObjectPtr<UClass>, TObjectPtr<UPrimaryDataAsset>> GameDataMap;

	// 生成玩家 Pawn 时用的默认数据（PlayerState 上没设时用它）
	UPROPERTY(Config)
	// 字段本体：软对象指针，指向 ULyraPawnData 资产
	TSoftObjectPtr<ULyraPawnData> DefaultPawnData;

// 访问修饰符 private：三个私有函数 + StartupJobs 队列
private:
	// 把 StartupJobs 全部排空并执行完（启动加载的总调度）
	void DoAllStartupJobs();

	// 初始化 GAS 的 Cue 管理器
	void InitializeGameplayCueManager();

	// 加载期间周期性调用：可用来把进度喂给加载界面
	void UpdateInitialGameContentLoadPercent(float GameContentPercent);

	// 启动时要执行的任务队列；用来跟踪启动进度
	TArray<FLyraAssetManagerStartupJob> StartupJobs;

// 访问修饰符 private：第二个私有区，只放已加载资产集合与它的锁
private:
// 空行里保留一个 Tab（源项目原文）
	
	// 由资产管理器加载并跟踪的资产集合
	UPROPERTY()
	// 字段本体：一组 const UObject 指针
	TSet<TObjectPtr<const UObject>> LoadedAssets;

	// 修改 LoadedAssets 列表时用的作用域锁
	FCriticalSection LoadedAssetsCritical;
};


// 模板函数实现（GetAsset）：按软对象指针取资产，未加载则同步加载
// 声明模板形参 AssetType
// 模板函数实现：GetAsset
template<typename AssetType>
// 函数签名：按软对象指针取资产
AssetType* ULyraAssetManager::GetAsset(const TSoftObjectPtr<AssetType>& AssetPointer, bool bKeepInMemory)
{
	// 结果指针，默认空
	AssetType* LoadedAsset = nullptr;

	// 先把软指针转成软路径
	const FSoftObjectPath& AssetPath = AssetPointer.ToSoftObjectPath();

	// 路径有效才加载
	if (AssetPath.IsValid())
	{
		// 先问软指针：资产可能已在内存里
		LoadedAsset = AssetPointer.Get();
		// 没加载就同步加载一次
		if (!LoadedAsset)
		{
			// 同步加载并 Cast 成 AssetType
			LoadedAsset = Cast<AssetType>(SynchronousLoadAsset(AssetPath));
			// 失败时打 ensure 警告（开发期提示，不崩溃）
			ensureAlwaysMsgf(LoadedAsset, TEXT("Failed to load asset [%s]"), *AssetPointer.ToString());
		}

		// 加载成功且需要保留在内存
		if (LoadedAsset && bKeepInMemory)
		{
			// 加入已加载资产列表
			Get().AddLoadedAsset(Cast<UObject>(LoadedAsset));
		}
	}

	// 返回结果（可能为空）
	return LoadedAsset;
}

// 模板函数实现（GetSubclass）：按软类指针取子类，未加载则同步加载
// 声明模板形参 AssetType
// 模板函数实现：GetSubclass
template<typename AssetType>
// 函数签名：按软类指针取子类
TSubclassOf<AssetType> ULyraAssetManager::GetSubclass(const TSoftClassPtr<AssetType>& AssetPointer, bool bKeepInMemory)
{
	// 结果句柄，默认空
	TSubclassOf<AssetType> LoadedSubclass;

	// 先把软类指针转成软路径
	const FSoftObjectPath& AssetPath = AssetPointer.ToSoftObjectPath();

	// 路径有效才加载
	if (AssetPath.IsValid())
	{
		// 先问软类指针：类可能已在内存里
		LoadedSubclass = AssetPointer.Get();
		// 没加载就同步加载一次
		if (!LoadedSubclass)
		{
			// 同步加载并 Cast 成 UClass
			LoadedSubclass = Cast<UClass>(SynchronousLoadAsset(AssetPath));
			// 失败时打 ensure 警告
			ensureAlwaysMsgf(LoadedSubclass, TEXT("Failed to load asset class [%s]"), *AssetPointer.ToString());
		}

		// 加载成功且需要保留在内存
		if (LoadedSubclass && bKeepInMemory)
		{
			// 加入已加载资产列表
			Get().AddLoadedAsset(Cast<UObject>(LoadedSubclass));
		}
	}

	// 返回结果（可能为空）
	return LoadedSubclass;
}
```

## 二、`LyraAssetManager.cpp`（273 行代码）

```cpp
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
```
---

## 本段新元素

### ① `struct FLyraBundles { static const FName Equipped; }`（`.h` 第 15~18 行 / `.cpp` 第 18 行）

```cpp
// .h
struct FLyraBundles
{
	static const FName Equipped;
};
// .cpp
const FName FLyraBundles::Equipped("Equipped");
```

```text
★ 一个「只有静态常量」的纯 C++ 结构体（不是 USTRUCT）

├─ .h 里只声明 static const FName Equipped;
│   （struct 内声明静态成员：只有声明，没有定义）
├─ .cpp 第 18 行才给它「定义」并赋初值 "Equipped"
├─ ★ 静态成员必须在 .cpp 定义一次（否则链接报 LNK2001）
├─ 为什么不用 constexpr FName：FName 不是字面量类型，不能 constexpr
└─ 名字叫 FLyraBundles（复数）：以后可能再加别的 bundle 名常量

★ 用法（S06 之外）：AssetManager 的 Bundle 名
   —— 本文件里没用到 Equipped，但它是「Bundle 名」的统一出口
```

### ② `UCLASS(Config = Game)`（`.h` 第 28 行）

```cpp
UCLASS(Config = Game)
class ULyraAssetManager : public UAssetManager
```

```text
★ 第一个带 Config 说明符的 UCLASS

├─ Config = Game：这个类的 UPROPERTY(Config) 字段从 Game.ini 读
├─ 本类里三个 Config 字段：LyraGameDataPath / DefaultPawnData
├─ ★ 注意写成 `Config = Game`（等号两边有空格）
└─ 对比 22 号 UCLASS(Config = Game) 也是同款 —— 那个是 ALyraGameSession（S07 第 5 轮）
```

### ③ 两个模板方法声明 + 两个模板函数实现（`.h` 第 41~46 / 121~171 行）★

```cpp
// 声明（.h 里）
template<typename AssetType>
static AssetType* GetAsset(const TSoftObjectPtr<AssetType>& AssetPointer, bool bKeepInMemory = true);

template<typename AssetType>
static TSubclassOf<AssetType> GetSubclass(const TSoftClassPtr<AssetType>& AssetPointer, bool bKeepInMemory = true);
```

```text
★ 模板函数「声明在类里、定义在 .h 文件尾」—— 因为模板必须在头里给定义

├─ 若把模板定义放到 .cpp，别的 .cpp 调用时看不到实现 → 链接失败
│   所以两个模板函数**实现放在 .h 第 121~171 行**
├─ 写法：template<typename AssetType> 写在函数签名上一行
├─ 静态成员模板（static）：调用时写 ULyraAssetManager::GetAsset<UTexture2D>(...)
│   或让编译器推导（ULyraAssetManager::GetAsset(SoftPtr)）
└─ 第 2 个形参默认值 = true（bKeepInMemory：加载后加入 LoadedAssets 防被回收）

★ GetAsset 与 GetSubclass 的差异：
| | GetAsset | GetSubclass |
|---|---|---|
| 形参 | TSoftObjectPtr<AssetType> | TSoftClassPtr<AssetType> |
| 返回 | AssetType* | TSubclassOf<AssetType> |
| 加载后 Cast | Cast<AssetType>(...) | Cast<UClass>(...) |
| 失败提示 | "Failed to load asset [%s]" | "Failed to load asset class [%s]" |
| 保留调用 | AddLoadedAsset(Cast<UObject>(...)) | 同 |
```

### ④ 模板方法 `GetOrLoadTypedGameData`（`.h` 第 55~65 行）★

```cpp
template <typename GameDataClass>
const GameDataClass& GetOrLoadTypedGameData(const TSoftObjectPtr<GameDataClass>& DataPath)
{
	if (TObjectPtr<UPrimaryDataAsset> const * pResult = GameDataMap.Find(GameDataClass::StaticClass()))
	{
		return *CastChecked<GameDataClass>(*pResult);
	}

	// Does a blocking load if needed
	return *CastChecked<const GameDataClass>(LoadGameDataOfClass(GameDataClass::StaticClass(), DataPath, GameDataClass::StaticClass()->GetFName()));
}
```

```text
★ 模板方法（写在类体里），返回「const 引用」不是指针

├─ 先查缓存 GameDataMap（key 是 GameDataClass::StaticClass()）
│   ├─ 命中 → CastChecked<GameDataClass>(*pResult) 解引用返回
│   └─ 没命中 → 调 LoadGameDataOfClass(...) 阻塞加载后返回
├─ ★ `TObjectPtr<UPrimaryDataAsset> const * pResult` —— 指针本身是 const（const *），
│   不是 const 对象指针（* const）—— 源项目原文写法
├─ ★ 两个 CastChecked：
│   ├─ 第一次：CastChecked<GameDataClass>(*pResult)（已缓存）
│   └─ 第二次：CastChecked<const GameDataClass>(LoadGameDataOfClass(...))（新加载）
└─ 返回引用：调用方拿到的就是那份数据的引用，不用判空（CastChecked 失败会崩）
```

### ⑤ `UPROPERTY(Config)` / `UPROPERTY(Transient)` / `UPROPERTY()`（`.h` 第 86 / 90 / 113 行）

```cpp
UPROPERTY(Config)
TSoftObjectPtr<ULyraGameData> LyraGameDataPath;

UPROPERTY(Transient)
TMap<TObjectPtr<UClass>, TObjectPtr<UPrimaryDataAsset>> GameDataMap;

UPROPERTY()
TSet<TObjectPtr<const UObject>> LoadedAssets;
```

```text
三种 UPROPERTY 写法并排：

| 行 | 说明符 | 含义 |
|---|---|---|
| 86 | `Config` | 从 ini 读配置（搭配 UCLASS(Config=Game)） |
| 90 | `Transient` | 不序列化（这里首字母大写！） |
| 113 | `()` 空括号 | 只注册反射（参与 GC），不给编辑器 |

★ 注意 90 行是 **Transient**（首字母大写），而 24/02 号是 **transient**（小写）
  —— 源项目两种写法并存，照抄！
★ 第 114 行 `TSet<TObjectPtr<const UObject>>`：元素是「指向 const UObject 的 TObjectPtr」
★ 第 117 行 `FCriticalSection LoadedAssetsCritical;` —— 没有 UPROPERTY（不是反射类型）
```

### ⑥ `FCriticalSection`（`.h` 第 117 行 / `.cpp` 第 88 行）

```cpp
// .h
FCriticalSection LoadedAssetsCritical;
// .cpp
FScopeLock LoadedAssetsLock(&LoadedAssetsCritical);
```

```text
├─ 与 02 号的 FScopeLock 同款（RAII 锁）
├─ 为什么需要锁：`AddLoadedAsset` 可能被任意线程调用（加载线程）
└─ 第 88 行 FScopeLock 在作用域结束时自动解锁
```

### ⑦ `#define STARTUP_JOB_WEIGHTED` 宏（`.cpp` 第 30~31 行）★

```cpp
#define STARTUP_JOB_WEIGHTED(JobFunc, JobWeight) StartupJobs.Add(FLyraAssetManagerStartupJob(#JobFunc, [this](const FLyraAssetManagerStartupJob& StartupJob, TSharedPtr<FStreamableHandle>& LoadHandle){JobFunc;}, JobWeight))
#define STARTUP_JOB(JobFunc) STARTUP_JOB_WEIGHTED(JobFunc, 1.f)
```

```text
★ 两个宏，第二行用第一行实现（权重固定 1.f）

第一行展开：
  StartupJobs.Add(
      FLyraAssetManagerStartupJob(
          #JobFunc,                                   ← 第 1 实参：任务名（字符串化 #）
          [this](...){JobFunc;},                      ← 第 2 实参：任务本体（lambda）
          JobWeight));                                ← 第 3 实参：权重
★ `#JobFunc` 是「字符串化」运算符：把 `InitializeGameplayCueManager()` 变成字符串
  作为任务名（日志里打印用）
★ 宏参数里写 `GetGameData()` 会变成 `#GetGameData()` → 任务名 "GetGameData()"
  lambda 里直接 `{GetGameData();}` → 调一次方法

用法（.cpp 第 113 / 117 行）：
  STARTUP_JOB(InitializeGameplayCueManager());        ← 权重 1.f
  STARTUP_JOB_WEIGHTED(GetGameData(), 25.f);          ← 权重 25.f
★ 注意这行超长（源项目原文不换行）；宏定义里 `[this](...){...}` 没有空格
```

### ⑧ `static FAutoConsoleCommand CVarDumpLoadedAssets`（`.cpp` 第 22~26 行）

```cpp
static FAutoConsoleCommand CVarDumpLoadedAssets(
	TEXT("Lyra.DumpLoadedAssets"),
	TEXT("Shows all assets that were loaded via the asset manager and are currently in memory."),
	FConsoleCommandDelegate::CreateStatic(ULyraAssetManager::DumpLoadedAssets)
);
```

```text
★ 与 02 号的 CVarDumpGameplayCues 同款（但委托类型不同！）

| | 02 号 | 03 号（本轮） |
|---|---|---|
| 委托类型 | `FConsoleCommandWithArgsDelegate`（带参数） | `FConsoleCommandDelegate`（无参数） |
| 回调签名 | `void(const TArray<FString>& Args)` | `void()` |
| 回调函数 | `DumpGameplayCues(const TArray<FString>&)` | `DumpLoadedAssets()` |

★ 第 25~26 行：CreateStatic(...) 后面是**换行 + `);`** —— 与 02 号的同一行写法不同
```

### ⑨ `SCOPED_BOOT_TIMING` / `SCOPE_LOG_TIME_IN_SECONDS` / `DECLARE_SCOPE_CYCLE_COUNTER`（`.cpp` 第 108 / 148 / 158 行）★

```cpp
SCOPED_BOOT_TIMING("ULyraAssetManager::StartInitialLoading");
DECLARE_SCOPE_CYCLE_COUNTER(TEXT("Loading GameData Object"), STAT_GameData, STATGROUP_LoadTime);
SCOPE_LOG_TIME_IN_SECONDS(TEXT("    ... GameData loaded!"), nullptr);
```

```text
★ 三个不同的「计时宏」：都是 RAII 作用域计时

| 宏 | 行 | 用途 |
|---|---|---|
| SCOPED_BOOT_TIMING(名字) | 108 / 126 / 195 | 启动阶段耗时统计（配合 boot timing 报表） |
| DECLARE_SCOPE_CYCLE_COUNTER(名字, STAT_xxx, STATGROUP) | 148 | 性能计数器（Unreal Insight / stat 命令可见） |
| SCOPE_LOG_TIME_IN_SECONDS(名字, nullptr) | 158 / 267 | 作用域结束打一条秒数日志 |

★ DECLARE_SCOPE_CYCLE_COUNTER 第 2 个实参 STAT_GameData 是本文件新定义的（不是全局的）
★ SCOPE_LOG_TIME_IN_SECONDS 第 2 个实参 nullptr（第二个参数通常是附加对象）
```

### ⑩ `FScopedSlowTask`（`.cpp` 第 152~155 / 259~262 行）★ 全工程首次

```cpp
FScopedSlowTask SlowTask(0, FText::Format(NSLOCTEXT("LyraEditor", "BeginLoadingGameDataTask", "Loading GameData {0}"), FText::FromName(DataClass->GetFName())));
const bool bShowCancelButton = false;
const bool bAllowInPIE = true;
SlowTask.MakeDialog(bShowCancelButton, bAllowInPIE);
```

```text
★ 编辑器里显示「慢任务进度对话框」

├─ 构造: FScopedSlowTask(阶段数, 标题文字)
│   ├─ 阶段数 0（不细分阶段）
│   └─ 标题用 FText::Format(NSLOCTEXT(...), 参数) 拼出来
│       NSLOCTEXT 三参：命名空间 / key / 显示文本（含 {0} 占位）
├─ MakeDialog(是否显示取消按钮, 是否 PIE 里也显示)
├─ ★ 全在 `#if WITH_EDITOR` 里（编辑器专属）
└─ 同款第二次出现在 .cpp 第 259~262 行（PreBeginPIE 里，标题不同）
```

### ⑪ `FScopedSlowTask` 之外的 `GIsEditor`（`.cpp` 第 161 行）

```cpp
if (GIsEditor)
{
	Asset = DataClassPath.LoadSynchronous();
	LoadPrimaryAssetsWithType(PrimaryAssetType);
}
else { ... }
```

```text
├─ 编辑器走同步加载（DataClassPath.LoadSynchronous()）
├─ 非编辑器走异步句柄（LoadPrimaryAssetsWithType 返回 FStreamableHandle）
├─ 为什么编辑器要同步：注释里说「可能被 PostLoad 递归调用」
└─ 为什么用 GIsEditor 而不是 #if WITH_EDITOR：
   ★ 本行是**运行期判断**（GIsEditor 是运行时变量），不是编译期条件
```

### ⑫ `FStreamableHandle`（`.cpp` 第 168~175 行）

```cpp
TSharedPtr<FStreamableHandle> Handle = LoadPrimaryAssetsWithType(PrimaryAssetType);
if (Handle.IsValid())
{
	Handle->WaitUntilComplete(0.0f, false);
	Asset = Cast<UPrimaryDataAsset>(Handle->GetLoadedAsset());
}
```

```text
★ 与 01 号（LyraAssetManagerStartupJob）同款句柄用法

├─ LoadPrimaryAssetsWithType 返回 TSharedPtr<FStreamableHandle>
├─ Handle.IsValid() 判空
├─ WaitUntilComplete(0.0f, false) —— 阻塞等待（同 01 号第 29 行）
└─ GetLoadedAsset() 取加载到的资产
```

### ⑬ `ensureAlways` / `ensureAlwaysMsgf` / `CastChecked`（`.cpp` 第 86 / 134 / 160 行）

```cpp
if (ensureAlways(Asset))
ensureAlwaysMsgf(LoadedAsset, TEXT("Failed to load asset [%s]"), *AssetPointer.ToString());
return *CastChecked<GameDataClass>(*pResult);
```

```text
三种「失败处理」工具的层次：

| 工具 | 失败时 | 用在哪 |
|---|---|---|
| `check(...)` | 崩溃（开发期断言） | 02 号、本文件 129 行 check(GCM) |
| `ensureAlways(...)` | 打日志，继续 | 第 86 行（资产为 null 时） |
| `ensureAlwaysMsgf(cond, fmt, ...)` | 打日志（带格式化消息），继续 | 第 134 / 160 行 |
| `CastChecked<T>(...)` | 类型不对就断言崩溃 | 第 60 / 64 行（缓存命中时） |

★ ensureAlwaysMsgf 会**永远执行**（不像 ensure 会限频）
★ CastChecked 失败直接崩 —— 因为它期望「一定是对的」
```

### ⑭ `FScopeLogTime` / `TUniquePtr`（`.cpp` 第 59~64 行）

```cpp
TUniquePtr<FScopeLogTime> LogTimePtr;

if (ShouldLogAssetLoads())
{
	LogTimePtr = MakeUnique<FScopeLogTime>(*FString::Printf(TEXT("Synchronously loaded asset [%s]"), *AssetPath.ToString()), nullptr, FScopeLogTime::ScopeLog_Seconds);
}
```

```text
├─ FScopeLogTime：作用域计时器（构造时记时间，析构时打日志）
├─ 用它包在 TUniquePtr 里：只有开关打开时才创建
├─ MakeUnique<FScopeLogTime>(...) 创建并直接赋给 TUniquePtr
├─ ★ 第 1 实参解引用 `*FString::Printf(...)` —— 传 TCHAR* 不是 FString
├─ 第 2 实参 nullptr（附加对象）
└─ 第 3 实参 FScopeLogTime::ScopeLog_Seconds —— 输出单位用秒
```

### ⑮ `GEngine->AssetManager`（`.cpp` 第 42~47 行）

```cpp
check(GEngine);

if (ULyraAssetManager* Singleton = Cast<ULyraAssetManager>(GEngine->AssetManager))
{
	return *Singleton;
}
```

```text
├─ GEngine 是全局变量（引擎实例）
├─ AssetManager 是 UGameEngine 的成员（UAssetManager* 类型）
├─ Cast 成本类成功 → 返回引用（*Singleton）
├─ 失败 → UE_LOG(Fatal, ...) 后 return *NewObject<...>() 
│   ★ Fatal 会崩溃，所以那行 return 实际执行不到
│   ★ 写它是为了让函数「有返回值」（否则编译器报「不是所有路径都有返回值」）
└─ 第 52 行 NewObject<ULyraAssetManager>() 是兜底（但实际到不了）
```

### ⑯ `.cpp` 第 243 行 `StartupJobs.Empty();`（收尾）

```cpp
StartupJobs.Empty();

UE_LOG(LogLyra, Display, TEXT("All startup jobs took %.2f seconds to complete"), FPlatformTime::Seconds() - AllStartupJobsStartTime);
```

```text
├─ 跑完所有任务后清空队列
├─ 最后打一条日志：总耗时（%.2f = 两位小数）
└─ Display 级别（默认会输出）
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| 目录 | `Source\LyraGame\System\`（已存在） |
| `.h` 行数 | 代码 171 行 / 含注释 241 行 |
| `.cpp` 行数 | 代码 273 行 / 含注释 392 行 |
| `.h` 第 15~18 行 | `struct FLyraBundles { static const FName Equipped; };` |
| `.h` 第 28 行 | `UCLASS(Config = Game)`（等号两边**有空格**） |
| `.h` 第 41~46 行 | 两个 `template<typename AssetType>` 的 `static` 声明 |
| `.h` 第 55~65 行 | 模板方法 `GetOrLoadTypedGameData`（类体内） |
| `.h` 第 58 行 | `TObjectPtr<UPrimaryDataAsset> const * pResult` —— **`const *` 不是 `* const`** |
| `.h` 第 76 / 78 行 | `#if WITH_EDITOR` / `#endif` —— 顶格 |
| `.h` 第 86 / 94 行 | `UPROPERTY(Config)` |
| `.h` 第 90 行 | `UPROPERTY(Transient)` —— **首字母大写**（对比 02/24 号小写） |
| `.h` 第 113 行 | `UPROPERTY()` —— 空括号 |
| `.h` **第 111 行** | **一个 Tab 的空行**（`'\t'`） |
| `.h` 第 121~171 行 | 两个模板函数**实现**（在类外、.h 文件尾） |
| `.cpp` 第 18 行 | `const FName FLyraBundles::Equipped("Equipped");` —— **静态成员在 .cpp 定义** |
| `.cpp` 第 20 / 28 / 33 行 | 三条 `//////` 分隔线，各 **70 斜杠** |
| `.cpp` 第 25 行 | `FConsoleCommandDelegate::CreateStatic(...)` —— **无参数委托**（对比 02 号带参数） |
| `.cpp` 第 30 行 | `STARTUP_JOB_WEIGHTED` 宏 —— **一整行不换行** |
| `.cpp` 第 31 行 | `STARTUP_JOB` 宏 —— 权重固定 `1.f` |
| `.cpp` 第 108 / 126 / 195 行 | `SCOPED_BOOT_TIMING(...)` ×3 |
| `.cpp` 第 148 行 | `DECLARE_SCOPE_CYCLE_COUNTER(...)` |
| `.cpp` 第 152 / 259 行 | `FScopedSlowTask` + `SlowTask.MakeDialog(...)` |
| `.cpp` 第 161 行 | `if (GIsEditor)` —— **运行时判断**，不是 `#if` |
| `.cpp` 第 228 / 230 行 | `SubstepProgressDelegate.BindLambda(...)` / `.Unbind()` |
| `.cpp` 第 174 行 | `Handle->WaitUntilComplete(0.0f, false);` |
| `.cpp` 第 243 行 | `StartupJobs.Empty();` |
| `.cpp` 第 253 / 273 行 | `#if WITH_EDITOR` / `#endif` —— 顶格 |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\System\LyraAssetManager.h:1-171`（全 171 行实查）
- `E:\ue5\LyraStarterGame\Source\LyraGame\System\LyraAssetManager.cpp:1-273`（全 273 行实查）
- `UAssetManager` / `FLyraAssetManagerStartupJob`：`Engine/AssetManager.h` 与 S07 第 1 轮
- `ULyraGameplayCueManager`：S07 第 2 轮 `AbilitySystem\LyraGameplayCueManager.h`
- `FScopeLogTime` / `SCOPE_LOG_TIME_IN_SECONDS`：`Stats/StatsMisc.h`
- `FScopedSlowTask`：`Misc/ScopedSlowTask.h`
- `FAutoConsoleCommand` / `FConsoleCommandDelegate`：`HAL/IConsoleManager.h`
- `FLyraBundles::Equipped`：本文件 `.h` 第 17 行声明、`.cpp` 第 18 行定义