# GetAllBlueprints 逐行讲解

> 疑问来源：`LyraDevelopmentStatics.cpp:134-156`
> 这个函数做一件事：**用 AssetRegistry 查出工程里所有的蓝图资产，返回列表**。
>
> 先给总览（函数结构）：

```cpp
// 实现（私有）：用 AssetRegistry 取全部蓝图资产
TArray<FAssetData> ULyraDevelopmentStatics::GetAllBlueprints()
{
	// ① 拿到 AssetRegistry 模块接口
	FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>(TEXT("AssetRegistry"));

	// ② 源项目声明了但没用的变量（照抄保留）
	FName PluginAssetPath;

	// ③ 准备结果数组和过滤器
	TArray<FAssetData> BlueprintList;
	FARFilter Filter;
	Filter.ClassPaths.Add(UBlueprint::StaticClass()->GetClassPathName());
	Filter.bRecursivePaths = true;

	// ④ 执行查询，结果填进数组
	AssetRegistryModule.Get().GetAssets(Filter, BlueprintList);

	// ⑤ 返回
	return BlueprintList;
}
```

---

## 一、逐行讲解

### 第 134 行 —— 注释

```cpp
// 实现（私有）：用 AssetRegistry 取全部蓝图资产
```

说明这是函数实现，`GetAllBlueprints` 在头文件里声明为 `private`。

### 第 135 行 —— 函数签名

```cpp
TArray<FAssetData> ULyraDevelopmentStatics::GetAllBlueprints()
```

| 部分 | 含义 |
|---|---|
| `TArray<FAssetData>` | 返回类型：**资产数据数组**（每个 `FAssetData` 描述一个资产） |
| `ULyraDevelopmentStatics::` | 属于 `ULyraDevelopmentStatics` 类 |
| `GetAllBlueprints()` | 函数名，无参数 |

### 第 137-138 行 —— 拿到 AssetRegistry 模块

```cpp
// 加载 AssetRegistry 模块；LoadModuleChecked 保证模块存在
FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>(TEXT("AssetRegistry"));
```

已经在上一份答疑讲透：通过 `FModuleManager` 单例加载 `AssetRegistry` 模块，拿到 `FAssetRegistryModule&` 接口引用。

- `LoadModuleChecked` = 加载并断言存在（AssetRegistry 是引擎必备模块）
- 已经加载过就直接返回现有实例，不重复加载

### 第 140-141 行 —— 一个没用的变量（照抄保留）

```cpp
// ★ 源项目声明了这个局部变量但从未使用，照抄保留
FName PluginAssetPath;
```

这是 Lyra 原文的"历史遗留"：声明了一个 `FName`（名字字符串类型）但**从没用过**。

| 事实 | 说明 |
|---|---|
| 会不会编译警告 | 通常不会（UE 构建没开那么严的警告） |
| 为什么要保留 | 按"只做减法、一比一还原"铁律——Lyra 原文有就照抄，不擅自删 |
| 能不能删 | 功能上能删，但教学项目要求一比一，**保留** |

### 第 143-144 行 —— 结果数组

```cpp
// 局部变量：存放查询结果的数组
TArray<FAssetData> BlueprintList;
```

创建一个**空数组**，用来接收查询结果。`FAssetData` 是 AssetRegistry 描述一个资产的轻量结构（资产名、路径、类名等）。

### 第 145-146 行 —— 过滤器

```cpp
// 局部变量：过滤器
FARFilter Filter;
```

`FARFilter` 是 AssetRegistry 的**查询条件**结构（定义见 `ARFilter.h:21`）。引擎注释：

> 用于 AssetRegistry 查询的过滤结构。每个条件组件内部是"或"（OR），组件之间是"与"（AND）。

它有一堆可填字段：

| 字段 | 用途 | 这里填了吗 |
|---|---|---|
| `PackageNames` | 按包名过滤 | ❌ |
| `PackagePaths` | 按包路径过滤 | ❌ |
| `SoftObjectPaths` | 按资产路径过滤 | ❌ |
| `ClassPaths` | 按类路径过滤 | ✅ **填了** |
| `TagsAndValues` | 按资产标签过滤 | ❌ |
| `bRecursivePaths` | 路径是否递归 | ✅ **填了** |
| `bRecursiveClasses` | 子类是否也算 | ❌（默认 false） |

### 第 147-148 行 —— 核心过滤条件：只要蓝图类

```cpp
// 只要 UBlueprint 这一类；ClassPaths 是 5.4 的写法
Filter.ClassPaths.Add(UBlueprint::StaticClass()->GetClassPathName());
```

这行拆成三段：

| 段 | 返回什么 | 说明 |
|---|---|---|
| `UBlueprint::StaticClass()` | `UClass*` | 拿到 `UBlueprint` 类的反射对象 |
| `->GetClassPathName()` | `FTopLevelAssetPath` | 把类转成"类路径"（`Class.h:3076`：`Returns class path name as a package + class FName pair`） |
| `Filter.ClassPaths.Add(...)` | void | 把这个类路径加入过滤器的 `ClassPaths` 数组 |

**为什么要转路径而不是直接塞类指针**：UE 5.1 起 `FARFilter::ClassNames`（`TArray<FName>`）被弃用，改用 `ClassPaths`（`TArray<FTopLevelAssetPath>`）——因为类名可能产生歧义，路径更安全。

`ARFilter.h:50-55` 的注释佐证：

```cpp
// 已弃用：类名过滤器。5.1 起类名用路径名表示，请改用 ClassPaths
UE_DEPRECATED(5.1, "Class names are now represented by path names. Please use ClassPaths.")
TArray<FName> ClassNames;

// 类路径名过滤器
TArray<FTopLevelAssetPath> ClassPaths;
```

### 第 149-150 行 —— 递归搜索子目录

```cpp
// 递归搜索所有子目录
Filter.bRecursivePaths = true;
```

`bRecursivePaths` 定义（`ARFilter.h:67-68`）：

```cpp
// 如果为 true，PackagePath 条件会递归
bool bRecursivePaths = false;
```

**这里有个细节**：你**没有填** `PackagePaths`（第 35 行那个字段），那 `bRecursivePaths=true` 有什么用？

| 情况 | 效果 |
|---|---|
| 没填 PackagePaths + `bRecursivePaths=true` | 不限制路径 → 搜索**整个工程所有目录**的资产（正是这个函数的目的："取全部蓝图"） |
| 如果填了 PackagePaths + `bRecursivePaths=true` | 只搜那些路径及其子目录 |

所以这里的含义是：**不加路径限制，全工程扫描**。这个 flag 在这里是"明确表达搜全部"的意图。

### 第 151-152 行 —— 执行查询

```cpp
// 执行查询，结果填进 BlueprintList
AssetRegistryModule.Get().GetAssets(Filter, BlueprintList);
```

链式调用拆开：

| 段 | 含义 |
|---|---|
| `AssetRegistryModule` | 前面拿到的 `FAssetRegistryModule&` |
| `.Get()` | 取真正的 `IAssetRegistry&` 接口（`AssetRegistryModule.h:38-41`：内部是 `IAssetRegistry::GetChecked()`） |
| `.GetAssets(Filter, BlueprintList)` | 用过滤器查资产，结果写进 `BlueprintList` |

`GetAssets` 的真实签名（`IAssetRegistry.h:270-276`）：

```cpp
/**
 * @param Filter 应用到 AssetRegistry 中资产的过滤器
 * @param OutAssetData 这个路径下的资产列表（输出参数）
 * @param bSkipARFilteredAssets 为 true 时跳过被平台过滤的资产
 */
virtual bool GetAssets(const FARFilter& Filter,
	TArray<FAssetData>& OutAssetData,
	bool bSkipARFilteredAssets = true) const = 0;
```

**注意**：`GetAssets` 返回 `bool`（表示查询是否成功），代码里**没接这个返回值**——因为这里不关心成功失败，失败了 `BlueprintList` 就是空的。

`OutAssetData` 是非 const 引用——又一个**输出参数**（和上一份答疑的 `GetComponents` 一样）：结果直接写进你的 `BlueprintList`。

### 第 154-155 行 —— 返回结果

```cpp
// 返回全部蓝图
return BlueprintList;
```

直接返回填充好的数组。这里**没有** `MoveTemp`——编译器会做 NRVO（具名返回值优化），通常零拷贝。Lyra 原文这么写，照抄。

---

## 二、整体流程一张图

```
GetAllBlueprints()
   │
   ├─ FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry")
   │     └─ 拿到模块接口（AssetRegistry 是引擎必备模块）
   │
   ├─ FName PluginAssetPath;              ← 没用的变量，照抄
   │
   ├─ TArray<FAssetData> BlueprintList;   ← 准备空结果数组
   │
   ├─ FARFilter Filter;                   ← 准备过滤器
   │     ├─ Filter.ClassPaths.Add(UBlueprint 的类路径)  ← 只看蓝图
   │     └─ Filter.bRecursivePaths = true              ← 全工程扫描
   │
   ├─ AssetRegistryModule.Get().GetAssets(Filter, BlueprintList)
   │     └─ 输出参数：结果写进 BlueprintList
   │
   └─ return BlueprintList                ← 返回所有蓝图资产
```

---

## 三、执行结果举例

假设工程里有这些资产：

```
/Game/Blueprints/BP_PlayerCharacter.uasset
/Game/Blueprints/UI/BP_MainMenu.uasset
/Game/Weapons/BP_Rifle.uasset
/Game/Materials/M_Steel.uasset          ← 材质，不是蓝图
/Game/Data/DA_PawnData.uasset           ← 数据资产，不是蓝图
```

调用 `GetAllBlueprints()` 返回的 `BlueprintList` 包含前 3 个（`ClassPaths` 过滤掉了材质和数据资产），每个元素是 `FAssetData`，里面有资产名、路径、类路径等信息。

---

## 四、几个要记住的点

1. **这个函数就是"查全部蓝图"**：用 AssetRegistry 按 `UBlueprint` 类路径过滤，扫描全工程。
2. **第 138 行**：拿 AssetRegistry 模块接口（上份答疑讲过）。
3. **第 141 行 `PluginAssetPath`**：Lyra 原文的遗留变量，没用但照抄保留。
4. **第 148 行 `ClassPaths`**：UE 5.1+ 的新写法，替代弃用的 `ClassNames`；填的是 `FTopLevelAssetPath` 不是类指针。
5. **第 150 行 `bRecursivePaths=true`**：配合"没填 PackagePaths"= 全工程扫描。
6. **第 152 行 `GetAssets`**：又一个输出参数模式——结果写进 `BlueprintList`，返回的 `bool` 不需要接。
7. **第 155 行 `return`**：直接返回，没有 MoveTemp（NRVO 优化）。

---

## 依据清单

**你的文件**
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraDevelopmentStatics.cpp:134-156`（疑问处）

**Lyra 真实源码**
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\System\LyraDevelopmentStatics.cpp`（GetAllBlueprints 原文）

**引擎源码（5.4，与项目关联版本一致）**
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Runtime\CoreUObject\Public\AssetRegistry\ARFilter.h:16-77` —— `FARFilter` 定义、各字段、`ClassPaths` 弃用说明、`bRecursivePaths`
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Runtime\AssetRegistry\Public\AssetRegistry\IAssetRegistry.h:270-276` —— `GetAssets` 签名与注释
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Runtime\CoreUObject\Public\UObject\Class.h:3073-3079` —— `GetClassPathName` 定义
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Runtime\AssetRegistry\Public\AssetRegistry\AssetRegistryModule.h:27-41` —— `FAssetRegistryModule` 与 `.Get()`
