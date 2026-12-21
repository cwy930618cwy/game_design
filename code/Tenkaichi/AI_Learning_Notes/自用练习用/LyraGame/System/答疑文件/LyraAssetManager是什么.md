# `LyraAssetManager.h` 是啥

> 这个文件是 **Lyra 的资产管理器**——继承引擎的 `UAssetManager`，负责"全局资产的加载、缓存、启动预加载"。
> 一句话：**它是游戏资产的"总管家"——你知道资产路径（软引用），它帮你加载、缓存、避免重复加载；启动时它按队列把必须的资产（GameData、Cue 管理器）提前备好。**
> 之前讲的 `LyraGameData` 就是从这里取的（`ULyraGameData::Get()` → `AssetManager.GetGameData()`）。

---

## 一、它是什么、怎么启用

`LyraAssetManager.h:31-41`：

```cpp
/**
 * 资产管理器在本游戏里的实现：重写行为、并存放游戏专用类型。
 * 大多数游戏都应当重写 AssetManager，因为它很适合放游戏专用的加载逻辑。
 * 这个类通过在 DefaultEngine.ini 里设置 'AssetManagerClassName' 来启用。
 */
UCLASS(Config = Game)
class ULyraAssetManager : public UAssetManager
```

三个关键点：

1. **继承 `UAssetManager`**：引擎的资产管理器基类，Lyra 在其上加自己的逻辑
2. **`UCLASS(Config = Game)`**：配置从 `DefaultGame.ini` 读（那两行 `LyraGameDataPath` / `DefaultPawnData` 就是它的配置）
3. **怎么启用**：`DefaultEngine.ini` 里 `AssetManagerClassName=/Script/LyraGame.LyraAssetManager`——不配的话引擎用默认基类，Lyra 这套就不生效

---

## 二、职责一：单例访问（`:53`）

```cpp
static ULyraAssetManager& Get();
```

实现（`.cpp:40-53`）：

```cpp
ULyraAssetManager& ULyraAssetManager::Get()
{
    check(GEngine);
    if (ULyraAssetManager* Singleton = Cast<ULyraAssetManager>(GEngine->AssetManager))
    {
        return *Singleton;
    }
    UE_LOG(LogLyra, Fatal, TEXT("Invalid AssetManagerClassName in DefaultEngine.ini. It must be set to LyraAssetManager!"));
    return *NewObject<ULyraAssetManager>();
}
```

**解释**：从 `GEngine->AssetManager` 取单例，Cast 成自己的类。如果失败（配置没设对）直接 **Fatal**——提醒你 `DefaultEngine.ini` 的 `AssetManagerClassName` 没配好。

---

## 三、职责二：两个通用加载模板（`GetAsset` / `GetSubclass`）

### `GetAsset`（`:58-60`）—— 软对象指针 → 资产指针

```cpp
template<typename AssetType>
static AssetType* GetAsset(const TSoftObjectPtr<AssetType>& AssetPointer, bool bKeepInMemory = true);
```

实现（`.h:168-202`）：

```cpp
AssetType* ULyraAssetManager::GetAsset(const TSoftObjectPtr<AssetType>& AssetPointer, bool bKeepInMemory)
{
    AssetType* LoadedAsset = nullptr;
    const FSoftObjectPath& AssetPath = AssetPointer.ToSoftObjectPath();   // 软指针转路径

    if (AssetPath.IsValid())
    {
        LoadedAsset = AssetPointer.Get();                                 // 先在内存里找
        if (!LoadedAsset)
        {
            LoadedAsset = Cast<AssetType>(SynchronousLoadAsset(AssetPath)); // 没有就同步加载
            ensureAlwaysMsgf(LoadedAsset, TEXT("Failed to load asset [%s]"), *AssetPointer.ToString());
        }
        if (LoadedAsset && bKeepInMemory)
        {
            Get().AddLoadedAsset(Cast<UObject>(LoadedAsset));              // 加入常驻列表
        }
    }
    return LoadedAsset;
}
```

**逐段解释**：

| 步骤 | 代码 | 解释 |
|---|---|---|
| ① | `AssetPointer.ToSoftObjectPath()` | 软引用里存的是路径，先取出来 |
| ② | `AssetPointer.Get()` | **先看资产是否已在内存**（软引用可能已经加载过） |
| ③ | `SynchronousLoadAsset` | 内存里没有 → 同步加载（阻塞当前线程） |
| ④ | `ensureAlwaysMsgf` | 加载失败打警告（开发期提示，不崩溃） |
| ⑤ | `AddLoadedAsset` | 成功了且 `bKeepInMemory=true` → 加入常驻列表，一直留在内存 |

### `GetSubclass`（`:65-67`）—— 软类指针 → 子类

```cpp
template<typename AssetType>
static TSubclassOf<AssetType> GetSubclass(const TSoftClassPtr<AssetType>& AssetPointer, bool bKeepInMemory = true);
```

实现（`.h:207-241`）和 `GetAsset` **几乎一模一样**，只有两点不同：

| 不同点 | `GetAsset` | `GetSubclass` |
|---|---|---|
| 参数类型 | `TSoftObjectPtr`（资产） | `TSoftClassPtr`（类） |
| 返回类型 | `AssetType*`（对象指针） | `TSubclassOf<AssetType>`（类句柄） |
| 加载后 Cast | `Cast<AssetType>` | `Cast<UClass>` |

**这就是上一份文档说的固定套路**：`ULyraAssetManager::GetSubclass(ULyraGameData::Get().DamageGameplayEffect_SetByCaller)` —— 因为 GE 字段是 `TSoftClassPtr`，所以用 `GetSubclass` 加载。

---

## 四、职责三：游戏专用数据读取（`:73-75`）

```cpp
const ULyraGameData& GetGameData();              // 全局游戏数据
const ULyraPawnData* GetDefaultPawnData() const; // 默认 Pawn 数据
```

两个"专用快捷入口"：

- `GetGameData()`（`.cpp:134-137`）→ `GetOrLoadTypedGameData<ULyraGameData>(LyraGameDataPath)`——按 ini 配的 `LyraGameDataPath` 加载（上一份文档讲过）
- `GetDefaultPawnData()`（`.cpp:139-142`）→ `GetAsset(DefaultPawnData)`——按 ini 配的 `DefaultPawnData` 加载

### `GetOrLoadTypedGameData` 模板（`:81-94`）—— 缓存 + 加载

```cpp
template <typename GameDataClass>
const GameDataClass& GetOrLoadTypedGameData(const TSoftObjectPtr<GameDataClass>& DataPath)
{
    if (TObjectPtr<UPrimaryDataAsset> const * pResult = GameDataMap.Find(GameDataClass::StaticClass()))
    {
        return *CastChecked<GameDataClass>(*pResult);   // 缓存命中，直接返回
    }
    return *CastChecked<const GameDataClass>(LoadGameDataOfClass(...));  // 没命中，加载
}
```

**逐行解释**：
- `:86` 先查 `GameDataMap` 缓存（用类当 key）
- `:89` 命中 → 直接返回，不重复加载
- `:93` 没命中 → 调 `LoadGameDataOfClass` 阻塞加载

---

## 五、职责四：配置字段（`:122-135`）

```cpp
UPROPERTY(Config)   TSoftObjectPtr<ULyraGameData> LyraGameDataPath;   // 全局 GameData 路径
UPROPERTY(Transient) TMap<TObjectPtr<UClass>, TObjectPtr<UPrimaryDataAsset>> GameDataMap; // 加载缓存
UPROPERTY(Config)   TSoftObjectPtr<ULyraPawnData> DefaultPawnData;    // 默认 Pawn 数据路径
```

| 字段 | 标记 | 作用 |
|---|---|---|
| `LyraGameDataPath` | `Config` | 从 `DefaultGame.ini:55` 读，指定 GameData 资产路径 |
| `GameDataMap` | `Transient` | 运行时缓存（不保存），类 → 已加载数据资产 |
| `DefaultPawnData` | `Config` | 从 `DefaultGame.ini:56` 读，默认 Pawn 数据路径 |

`Transient` = 不序列化、不存盘，纯运行时内存缓存。

---

## 六、职责五：启动预加载（`:107-113`）

```cpp
virtual void StartInitialLoading() override;
virtual void PreBeginPIE(bool bStartSimulate) override;  // 仅编辑器
```

### `StartInitialLoading()`（`.cpp:106-122`）

```cpp
void ULyraAssetManager::StartInitialLoading()
{
    Super::StartInitialLoading();                        // 父类先扫描资产

    STARTUP_JOB(InitializeGameplayCueManager());         // 排任务：初始化 Cue 管理器
    STARTUP_JOB_WEIGHTED(GetGameData(), 25.f);           // 排任务：加载 GameData（权重 25）

    DoAllStartupJobs();                                  // 执行所有任务
}
```

**解释**：引擎启动时，父类先做资产扫描，然后 Lyra 把两个必须的任务排进 `StartupJobs` 队列——初始化 GAS 的 Cue 管理器、加载 GameData（权重 25 表示它比较重，影响进度条），最后统一执行。

`STARTUP_JOB` 是个宏（`.cpp:30-31`），把函数调用包装成 `FLyraAssetManagerStartupJob` 放进队列。

### `DoAllStartupJobs()`（`.cpp:193-246`）

按权重计算总进度，逐个执行任务并更新加载百分比；专用服务器直接跑不报进度，客户端/编辑器会回调 `UpdateInitialGameContentLoadPercent`（`:248-251`，目前是空实现，留着接加载界面）。

### `PreBeginPIE`（`.cpp:254-272`，仅编辑器）

PIE 开始前预热：`GetGameData()` 提前加载，避免进游戏时卡顿。

---

## 七、职责六：日志与调试（`:70`、`:98-103`）

- `DumpLoadedAssets()`（`.cpp:93-104`）：打印所有已加载资产。绑定了控制台命令 `Lyra.DumpLoadedAssets`（`.cpp:22-26`）——**输这个命令就能看哪些资产常驻内存**。
- `SynchronousLoadAsset()`（`.cpp:55-76`）：同步加载的底层实现，AssetManager 没初始化时用 `AssetPath.TryLoad()` 兜底。
- `ShouldLogAssetLoads()`（`.cpp:78-82`）：命令行加 `-LogAssetLoads` 就记录每次加载耗时。
- `FLyraBundles::Equipped`（`:24-28`，`.cpp:18` 定义）：一个 bundle 名常量，值为 `"Equipped"`，用于 AssetManager 的 bundle 分组。

---

## 八、整个文件的功能地图

```
ULyraAssetManager（资产总管家）
  │
  ├─ 【单例】Get()                          → 拿自己
  ├─ 【通用加载】
  │    ├─ GetAsset(软对象指针)              → 资产指针（内存有就取，没有就同步加载）
  │    └─ GetSubclass(软类指针)             → 类句柄（同上，返回 UClass）
  ├─ 【专用数据】
  │    ├─ GetGameData()                     → 全局 GameData（ini 配路径）
  │    ├─ GetDefaultPawnData()              → 默认 Pawn 数据（ini 配路径）
  │    └─ GetOrLoadTypedGameData<T>()       → 查缓存 or 加载
  ├─ 【配置/缓存字段】
  │    ├─ LyraGameDataPath (Config)         ← DefaultGame.ini:55
  │    ├─ GameDataMap (Transient)           → 运行时缓存
  │    └─ DefaultPawnData (Config)          ← DefaultGame.ini:56
  ├─ 【启动预加载】
  │    ├─ StartInitialLoading()             → 排任务 + 执行
  │    ├─ DoAllStartupJobs()                → 按权重跑队列、报进度
  │    └─ PreBeginPIE()                     → 编辑器预热
  └─ 【工具】
       ├─ SynchronousLoadAsset              → 同步加载底层
       ├─ ShouldLogAssetLoads               → -LogAssetLoads
       ├─ AddLoadedAsset                    → 加入常驻列表（线程安全）
       ├─ DumpLoadedAssets                  → 控制台 Lyra.DumpLoadedAssets
       └─ FLyraBundles::Equipped            → bundle 名常量
```

---

## 九、一句话记住

> `ULyraAssetManager` = **游戏资产总管家**：继承引擎 `UAssetManager`，负责①软引用按需加载（`GetAsset`/`GetSubclass`）、②全局数据读取（`GetGameData`/`GetDefaultPawnData`，路径从 ini 配）、③启动时预加载必须资产（Cue 管理器 + GameData）、④缓存和常驻管理。
> 通过 `DefaultEngine.ini` 的 `AssetManagerClassName` 启用；`LyraGameData` 就是从它这里取的。

---

## 依据清单

- 还原工程 `System\LyraAssetManager.h:1-241` —— 本文件（类声明 + 模板实现）
- 权威源 5.6 `System\LyraAssetManager.cpp:18,22-26,30-31,35-53,55-104,106-122,134-142,193-272` —— 各函数实现
- 权威源 5.6 `Config\DefaultGame.ini:54-56` —— `LyraGameDataPath` / `DefaultPawnData` 配置

**相关**：`LyraGameData哪里用到.md`（`GetGameData` 的使用方）、`LyraGameData在哪赋值.md`（GameData 资产从哪来）、`怎么查谁配置了属性.md`（编辑器查法）
