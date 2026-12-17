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