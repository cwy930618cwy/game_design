# `LyraGameData` 在哪赋值

> 承接 `LyraGameData哪里用到.md`：那份讲"三个 GE 字段被谁用"，这份讲"这三个字段的值从哪来"。
> 一句话：**这是 DataAsset，赋值不在 C++ 代码里，是两层——① 在编辑器里打开 `DefaultGameData` 资产手配三个 GE；② 在 `DefaultGame.ini` 里指定"用这个资产"。** C++ 只负责加载，不写死值。

---

## 一、两层赋值（关键：C++ 里没有赋值代码）

`ULyraGameData` 是 `UPrimaryDataAsset`（`LyraGameData.h:28`），它的三个字段标了 `EditDefaultsOnly`（`:44,48,52`）——**意思是只能在编辑器/资产里配，不能运行时改**。

```
【第 1 层：资产内容】在编辑器里打开 DefaultGameData.uasset，配三个 GE 字段
【第 2 层：指定资产】在 DefaultGame.ini 里写 LyraGameDataPath=/Game/DefaultGameData
【C++ 做的事】启动时 AssetManager 按这个路径加载资产 → 存进 GameDataMap → 各处 Get() 取用
```

---

## 二、第 1 层：编辑器里配资产

### 资产在哪

权威源：`Content\DefaultGameData.uasset`（1.95 KB，已确认存在）

### 怎么配

内容浏览器找到 `DefaultGameData` → 双击打开 → Details 面板能看到三个字段（`Category = "Default Gameplay Effects"`）：

| 显示名（DisplayName） | 字段名 | 配什么 |
|---|---|---|
| Damage Gameplay Effect (SetByCaller) | `DamageGameplayEffect_SetByCaller` | 一个伤害 GE 资产 |
| Heal Gameplay Effect (SetByCaller) | `HealGameplayEffect_SetByCaller` | 一个治疗 GE 资产 |
| Dynamic Tag Gameplay Effect | `DynamicTagGameplayEffect` | 一个动态标签 GE 资产 |

你在下拉框里选对应的 GE 资产，编辑器就把软引用路径存进这个 uasset。**这就是"赋值"的真相——手配的，不是代码写的。**

依据是 `LyraGameData.h:44-53` 的 `EditDefaultsOnly` + `TSoftClassPtr`：

```cpp
UPROPERTY(EditDefaultsOnly, Category = "Default Gameplay Effects", meta = (DisplayName = "Damage Gameplay Effect (SetByCaller)"))
TSoftClassPtr<UGameplayEffect> DamageGameplayEffect_SetByCaller;
```

`EditDefaultsOnly` = 只能在资产默认值里编辑；`TSoftClassPtr` = 存的是软引用（资产路径），按需加载。

---

## 三、第 2 层：ini 指定用哪个资产

`DefaultGame.ini:54-56`：

```ini
[/Script/LyraGame.LyraAssetManager]
LyraGameDataPath=/Game/DefaultGameData.DefaultGameData
DefaultPawnData=/Game/Characters/Heroes/EmptyPawnData/DefaultPawnData_EmptyPawn.DefaultPawnData_EmptyPawn
```

`LyraGameDataPath` 对应 `LyraAssetManager.h:87-89` 的字段：

```cpp
// Global game data asset to use.
UPROPERTY(Config)
TSoftObjectPtr<ULyraGameData> LyraGameDataPath;
```

`UPROPERTY(Config)` = 值从 ini 读。这行 ini 告诉 AssetManager：**全局游戏数据用 `/Game/DefaultGameData` 这个资产**。

另外 `DefaultGame.ini:62` 把这个资产注册进 AssetManager 的扫描列表：

```ini
+PrimaryAssetTypesToScan=(PrimaryAssetType="LyraGameData",AssetBaseClass="/Script/LyraGame.LyraGameData",...,SpecificAssets=("/Game/DefaultGameData.DefaultGameData"),...,CookRule=AlwaysCook)
```

`CookRule=AlwaysCook` = 打包时一定包含这个资产。

---

## 四、C++ 侧的加载链路（只读，不赋值）

### 启动时预加载

`LyraAssetManager.cpp:115-118`：

```cpp
{
    // Load base game data asset
    STARTUP_JOB_WEIGHTED(GetGameData(), 25.f);   // 启动时加载 GameData，权重 25
}
```

### `GetGameData()` → 按路径加载

`LyraAssetManager.cpp:134-137`：

```cpp
const ULyraGameData& ULyraAssetManager::GetGameData()
{
    return GetOrLoadTypedGameData<ULyraGameData>(LyraGameDataPath);   // ← 用 ini 配的路径
}
```

### `GetOrLoadTypedGameData` → 查缓存或加载

`LyraAssetManager.h:57-67`：

```cpp
template <typename GameDataClass>
const GameDataClass& GetOrLoadTypedGameData(const TSoftObjectPtr<GameDataClass>& DataPath)
{
    if (TObjectPtr<UPrimaryDataAsset> const * pResult = GameDataMap.Find(GameDataClass::StaticClass()))
    {
        return *CastChecked<GameDataClass>(*pResult);   // 缓存命中，直接返回
    }
    // 没命中 → 阻塞加载
    return *CastChecked<const GameDataClass>(LoadGameDataOfClass(GameDataClass::StaticClass(), DataPath, ...));
}
```

**逐行解释**：
- 先查 `GameDataMap` 缓存（`:60-63`）——加载过就直接返回，不重复加载
- 没命中才调 `LoadGameDataOfClass`（`:66`）真正加载

### `LoadGameDataOfClass` → 加载并缓存

`LyraAssetManager.cpp:144-190`：

```cpp
if (!DataClassPath.IsNull())
{
    if (GIsEditor)
        Asset = DataClassPath.LoadSynchronous();       // 编辑器里同步加载
    else
        ... // 打包后异步加载
}

if (Asset)
{
    GameDataMap.Add(DataClass, Asset);                 // :181 存进缓存
}
else
{
    UE_LOG(LogLyra, Fatal, TEXT("Failed to load GameData asset at %s ..."));  // :186 加载失败直接 Fatal
}
```

**两个关键点**：
- `:181` 加载成功后存进 `GameDataMap`，下次 `Get()` 直接从缓存取
- `:186` **加载失败是 Fatal 错误**（不是普通日志）——说明 GameData 是必须的，缺失游戏跑不起来

---

## 五、完整赋值→加载链

```
【编辑阶段】
开发者打开 DefaultGameData.uasset
  → 在 Details 里配 3 个 GE 字段（值存进 uasset）

【配置阶段】
DefaultGame.ini:55 写 LyraGameDataPath=/Game/DefaultGameData
  → 告诉 AssetManager 用这个资产

【运行阶段】
引擎启动 → ULyraAssetManager 初始化
  → STARTUP_JOB(GetGameData()) 预加载
  → GetGameData() → GetOrLoadTypedGameData(LyraGameDataPath)
  → LoadGameDataOfClass → 按 ini 路径加载 DefaultGameData.uasset
  → GameDataMap.Add(ULyraGameData::StaticClass(), Asset) 缓存

【使用阶段】
任何地方 ULyraGameData::Get().DamageGameplayEffect_SetByCaller
  → 从 GameDataMap 取缓存 → 拿到配好的 GE 软引用
```

---

## 六、想改这三个 GE 怎么做

| 目标 | 操作 |
|---|---|
| 换伤害 GE | 打开 `DefaultGameData.uasset` → Details 改 `Damage Gameplay Effect (SetByCaller)` |
| 换治疗 GE | 同上，改 `Heal Gameplay Effect (SetByCaller)` |
| 换动态标签 GE | 同上，改 `Dynamic Tag Gameplay Effect` |
| 换成另一个 GameData 资产 | 改 `DefaultGame.ini:55` 的 `LyraGameDataPath` |

**不用改 C++ 代码**——这正是数据驱动的好处：配置变了不用重编译。

---

## 七、一句话记住

> `LyraGameData` 的赋值 = **两层，都不在 C++**：
> ① 编辑器里打开 `DefaultGameData.uasset` 手配三个 GE 字段；
> ② `DefaultGame.ini:55` 的 `LyraGameDataPath` 指定用这个资产。
> C++ 只做加载：`GetGameData()` 按 ini 路径加载 → 存进 `GameDataMap` 缓存 → 各处 `Get()` 取用；加载失败是 Fatal。

---

## 依据清单

- 还原工程 `System\LyraGameData.h:28,44-53` —— 类声明 + 三个 `EditDefaultsOnly` 字段
- 权威源 5.6 `System\LyraGameData.cpp:12-15` —— `Get()` 转发给 AssetManager
- 权威源 5.6 `System\LyraAssetManager.h:53,57-67,87-93` —— `GetGameData` / 模板 / `LyraGameDataPath` 字段 / `GameDataMap`
- 权威源 5.6 `System\LyraAssetManager.cpp:115-118,134-137,144-190` —— 启动预加载 / 加载链路 / 缓存 / Fatal
- 权威源 5.6 `Config\DefaultGame.ini:54-56,62` —— `LyraGameDataPath` 配置 + AssetManager 扫描注册
- 资产 `Content\DefaultGameData.uasset`（1.95 KB，已确认存在）—— 三个 GE 字段的存放处

**相关**：`LyraGameData哪里用到.md`（三个 GE 字段的使用点）、`怎么查谁配置了属性.md`（编辑器查法）、`控制台输入命令怎么生效的.md`（另一类 ini/反射配置）
