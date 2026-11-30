# PluginsBase.EnumeratePlugins 是干嘛的

> 疑问来源：`AI_Learning_Notes\自用练习用\LyraGame.Target.cs` 第 173 行
> `CombinedPluginList.addRange(PluginsBase.EnumeratePlugins(SearchDir, "uplugin"));`
>
> **结论先行**：它是 **UBT 提供的工具方法**，作用是「**给你一个目录，递归找出这个目录下所有 `.uplugin` 插件描述文件，返回它们的路径列表**」。Lyra 用它来收集工程里所有 GameFeature 插件，然后逐个读配置决定编译期启用还是禁用。
>
> ⚠️ **你写的这一行有两处会导致编译失败**，见第五节。

---

## 一、它定义在引擎哪里

| 项 | 内容 |
|---|---|
| 文件 | `D:\ue5\Epic Games\UE_5.6\Engine\Source\Programs\Shared\EpicGames.Build\System\EnumeratePlugins.cs` |
| 类 | `PluginsBase`（第 13 行） |
| 命名空间 | `UnrealBuildBase`（第 11 行）—— 对应 Lyra 文件顶部的 `using UnrealBuildBase;`（第 12 行），所以能直接写 `PluginsBase.EnumeratePlugins` |
| 返回类型 | `IEnumerable<FileReference>` —— 一串插件文件路径 |

---

## 二、它有两个重载（Lyra 用的是第二个）

### 重载 ①：给项目文件

```csharp
public static IEnumerable<FileReference> EnumeratePlugins(FileReference? ProjectFile)
```

第 41 行。传入 `.uproject` 文件，它自动去这些地方找：
- 引擎目录下的 `Plugins`（第 43 行）
- 项目目录下的 `Plugins` 和 `Mods`（第 46-47 行）

### 重载 ②：给目录（★ Lyra 用的这个）

```csharp
public static IEnumerable<FileReference> EnumeratePlugins(DirectoryReference ParentDirectory)
```

第 56 行。传入一个 `DirectoryReference` 目录，**递归**找出里面所有 `.uplugin` 文件。

Lyra 第 137 行的调用正好匹配这个重载：

```csharp
CombinedPluginList.AddRange(PluginsBase.EnumeratePlugins(SearchDir));
```

`SearchDir` 的类型就是 `DirectoryReference`（来自第 135 行 `foreach (DirectoryReference SearchDir in GameFeaturePluginRoots)`）。

> **注意：只有这两个重载，没有第二个参数。**

---

## 三、它内部怎么找的（源码逐段）

### 3.1 先查缓存

第 18、58 行：

```csharp
static ConcurrentDictionary<DirectoryReference, List<FileReference>> PluginFileCache = new ...
return PluginFileCache.GetOrAdd(ParentDirectory, _ => { ... });
```

同一个目录只扫一次，结果缓存起来；UBT 一次构建里很多地方都要查插件，避免反复扫磁盘。

### 3.2 目录不存在就返回空

第 62-69 行：`ParentDirectoryItem.Exists` 为假时直接跳过，所以传一个不存在的目录不会崩，只会得到空列表。

### 3.3 递归遍历（核心算法）

第 83-109 行 `EnumeratePluginsInternal`：

| 步骤 | 行号 | 做什么 |
|---|---|---|
| ① | 85 | 遍历当前目录的**每一个子目录** `ChildDirectory` |
| ② | 87 | 先假设 `bSearchSubDirectories = true`（要继续往里递归） |
| ③ | 88-97 | 遍历子目录里的文件，只要发现扩展名是 `.uplugin`（第 90 行 `PluginFile.HasExtension(".uplugin")`）→ 加入结果列表（第 94 行），并**停止往这个子目录深处递归**（第 96 行） |
| ④ | 98-101 | 如果发现 `.ubtignore` 文件 → 也停止递归（这个目录被忽略） |
| ⑤ | 104-107 | 如果上面都没触发，用 `ThreadPoolWorkQueue` 把子目录**并行**丢进队列继续递归 |

一句话：**在指定目录下层层下钻，哪个子目录里找到 `.uplugin` 就把那个文件收走、不再往更深找；遇到 `.ubtignore` 就整个跳过。**

### 3.4 排序保证确定性

第 72 行：

```csharp
FileNames = [.. FileNames.OrderBy(x => x.FullName, StringComparer.OrdinalIgnoreCase)];
```

按路径排序，确保每次构建顺序一致（源码注释：否则响应文件每次构建都会变）。

---

## 四、Lyra 这段代码在干嘛（把上下文串起来）

这段属于 `ConfigureGameFeaturePlugins`（Lyra 源文件第 124 行开始），完整流程：

| 步骤 | Lyra 行号 | 做什么 |
|---|---|---|
| ① | 134 | `Unreal.GetExtensionDirs(...)` 找出所有可能的 GameFeature 插件根目录（工程目录 + 引擎扩展目录下的 `Plugins\GameFeatures`） |
| ② | 135-138 | **对每个根目录调 `EnumeratePlugins(SearchDir)`**，把找到的 `.uplugin` 路径全部汇总到 `CombinedPluginList` |
| ③ | 140 | 如果列表非空，进入下一步 |
| ④ | 144-276 | 逐个打开 `.uplugin` 读 JSON，检查 `EnabledByDefault`、`ExplicitlyLoaded`、`EditorOnly`、`RestrictToBranch`、`NeverBuild` 等字段 |
| ⑤ | 268-275 | 根据检查结果 `Target.EnablePlugins.Add(...)` 或 `Target.DisablePlugins.Add(...)`，决定编译期开/关这个插件 |

**为什么要先枚举**：因为后面要「逐个读 `.uplugin` 做判断」，第一步当然得先把所有 `.uplugin` 文件的路径收集齐。`EnumeratePlugins` 就是干这第一步的。

---

## 五、⚠️ 你这一行的两个编译错误（必须改）

你写的是：

```csharp
CombinedPluginList.addRange(PluginsBase.EnumeratePlugins(SearchDir, "uplugin"));
```

Lyra 原文是：

```csharp
CombinedPluginList.AddRange(PluginsBase.EnumeratePlugins(SearchDir));
```

### 错误 ①：`addRange` 大小写错了

- C# **大小写敏感**，方法名是 `AddRange`（大写 `A`），不是 `addRange`。
- `List<FileReference>` 只有 `AddRange`，写 `addRange` 会报「`List<FileReference>` 不包含 `addRange` 的定义」（CS1061）。
- 上一轮答疑里那个 `ExtraModuleNames.AddRange` 也是同样的写法，可以对照。

### 错误 ②：多传了第二个参数 `"uplugin"`

- 真实签名只有第 41 行和第 56 行那两个重载，**没有** `EnumeratePlugins(DirectoryReference, string)` 这个版本。
- 传两个参数会报「没有与给定参数对应的重载」。
- **`.uplugin` 不需要你传**——扩展名判断写死在方法内部第 90 行 `PluginFile.HasExtension(".uplugin")`，它自己就知道要找什么文件。

### 正确写法

照 Lyra 原文改：`AddRange` 大写 + 只传 `SearchDir` 一个参数。

---

## 六、几个要记住的点

1. **归属**：`PluginsBase.EnumeratePlugins` 是引擎 UBT 的工具方法，在 `UnrealBuildBase` 命名空间，不是 Lyra 写的。
2. **作用**：给一个目录，递归收集所有 `.uplugin` 文件的路径，返回 `IEnumerable<FileReference>`。
3. **两个重载**：传 `.uproject` 文件（自动搜引擎+项目）或传目录（Lyra 用的）。**没有第二个参数**。
4. **`.uplugin` 写死在方法内部**，不用也不能当参数传。
5. **有缓存、会排序**：同目录只扫一次；结果按路径排序保证构建确定性。
6. **Lyra 的用途**：先收集所有 GameFeature 插件路径，再逐个读配置决定编译期启用/禁用。
7. **你代码的两处错**：`addRange` → `AddRange`；去掉 `, "uplugin"`。

---

## 依据清单

**引擎源码**
- `D:\ue5\Epic Games\UE_5.6\Engine\Source\Programs\Shared\EpicGames.Build\System\EnumeratePlugins.cs:11-18,41-50,56-75,83-109` —— 类定义 / 两个重载 / 缓存 / 递归算法 / 排序
- `D:\ue5\Epic Games\UE_5.6\Engine\Source\Programs\UnrealBuildTool\System\Plugins.cs:589`、`TargetMakefile.cs:949`、`CleanMode.cs:114` —— 引擎内部同类调用

**Lyra 真实源码**
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame.Target.cs:12,124,134-138,140-144,268-275`

**你的练习文件**
- `E:\ue5\game_design\code\Tenkaichi\AI_Learning_Notes\自用练习用\LyraGame.Target.cs:168,171-173`
