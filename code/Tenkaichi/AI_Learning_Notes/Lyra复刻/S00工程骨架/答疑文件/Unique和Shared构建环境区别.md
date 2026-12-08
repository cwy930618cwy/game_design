# Unique 和 Shared 构建环境有什么区别、为什么要区分

> 疑问来源：`Source\LyraGame.Target.cs:58`
> `if (Target.BuildEnvironment == TargetBuildEnvironment.Unique)`
>
> **结论先行**：这是 UE 的「**引擎二进制是共用一份，还是每个目标单独一份**」的开关。
> - **Shared**：引擎的 dll/中间产物写进公共 `Engine/Binaries`，多个工程/目标共用；**代价是你不能改引擎级的构建设置**（改了会影响别人）。
> - **Unique**：给这个目标单独编译一套引擎二进制和中间产物；**代价是编译慢、磁盘大**，但你可以随便改编译选项、开关插件。
>
> Lyra 在第 58 行分支，就是因为「警告级别 / Shipping 日志 / 插件开关」这些设置**只在 Unique 下才生效**；Shared 下写了也会被忽略，所以干脆不写。

---

## 一、引擎权威定义（5.4）

枚举在 `TargetRules.cs:70-93`，注释原文翻译成中文：

> 指定是与其他工程共享引擎二进制文件和中间产物，还是创建各工程专属的版本。默认情况下，**编辑器构建始终使用共享构建环境**（引擎二进制写入 Engine/Binaries/Platform），但**单体构建和程序不使用共享环境**（安装版引擎除外）。使用共享构建环境会**阻止针对特定目标的构建环境修改**。

三个值：

| 值 | 行号 | 引擎注释（已译中文） | 白话 |
|---|---|---|---|
| `Shared` | 82 | 引擎二进制和中间产物输出到引擎目录；针对特定目标的构建环境修改会被忽略 | 产物写到引擎目录，各目标共用；**你做的目标级修改会被忽略** |
| `Unique` | 87 | 引擎二进制和中间产物是这个目标专属的 | 这个目标独占一套引擎二进制和中间文件 |
| `UniqueIfNeeded` | 92 | 必要时会切换为 Unique——启用了工程专属 SDK，或某个要求 Unique 的属性被改离默认值 | 默认 Shared，但一旦发现你改了「必须 Unique 的属性」或用了工程专属 SDK，自动切 Unique |

---

## 二、谁决定当前是 Unique 还是 Shared（不是你写的）

`TargetRules.BuildEnvironment` 的 getter（`TargetRules.cs:2450-2475`）自动判定：

```csharp
public TargetBuildEnvironment BuildEnvironment
{
	get
	{
		if (BuildEnvironmentOverride.HasValue) { ... return BuildEnvironmentOverride.Value; }
		if (Type == TargetType.Program && ProjectFile != null && File!.IsUnderDirectory(ProjectFile.Directory))
		{
			return TargetBuildEnvironment.Unique;                    // ① Program 目标 → Unique
		}
		else if (Unreal.IsEngineInstalled() || LinkType != TargetLinkType.Monolithic)
		{
			return TargetBuildEnvironment.Shared;                    // ② 安装版引擎 / 非单体 → Shared
		}
		else
		{
			return TargetBuildEnvironment.Unique;                    // ③ 源码版引擎 + 单体 → Unique
		}
	}
	set => BuildEnvironmentOverride = value;
}
```

判定优先级：

| 顺序 | 条件 | 结果 | 对应你的场景 |
|---|---|---|---|
| 0 | 命令行 `-SharedBuildEnvironment` / `-UniqueBuildEnvironment`（`2443-2445`） | 命令行说了算 | 手动强制 |
| ① | `Type == Program` 且文件在工程目录下 | Unique | 工具程序 |
| ② | `Unreal.IsEngineInstalled()` 为 true（安装版引擎）**或** `LinkType != Monolithic`（非单体） | Shared | **Editor 目标就是非单体**；从 Epic 启动器装的引擎也是 |
| ③ | 其他（源码版引擎 + 单体链接） | Unique | **打包 Game 的常见情况** |

**所以同一份 `LyraGame.Target.cs`，编 Editor 时是 Shared、打包 Game 时往往是 Unique** —— 这就是必须分支的根本原因。

> 命令行开关来自 `TargetRules.cs:2443-2445`：
> `[CommandLine("-SharedBuildEnvironment", Value = "Shared")]`
> `[CommandLine("-UniqueBuildEnvironment", Value = "Unique")]`

---

## 三、为什么 Shared 下不能改设置（核心机制）

引擎用 `[RequiresUniqueBuildEnvironment]` 特性标记「**只有 Unique 才能改**」的属性（`TargetRules.cs:462-468`）：

```csharp
/// 用于标记那些在共享构建环境下、必须在各目标之间保持一致的字段
[AttributeUsage(AttributeTargets.Field | AttributeTargets.Property, AllowMultiple = false)]
sealed class RequiresUniqueBuildEnvironmentAttribute : Attribute { }
```

注释说得很直白：**「在共享构建环境里，这些字段必须在所有目标之间保持一致」**。

被这个特性标记的属性有很多（全在 `TargetRules.cs`）：

| 属性 | 行号 | 做什么 |
|---|---|---|
| `bUseStaticCRT` | 692 | 静态 CRT |
| `bDebugBuildsActuallyUseDebugCRT` | 702 | Debug 用调试 CRT |
| `UndecoratedConfiguration` | 716 | 哪个配置不带后缀 |
| `bShouldCompileAsDLL` | 807 | 编译成 DLL |
| `CustomConfig` | 815 | 自定义配置子目录 |
| `ExeBinariesSubFolder` | 822 | 可执行文件子目录 |
| `bEnableMeshEditor` | 833 | Mesh 编辑器 |
| `bCompileICU` | 913 | ICU 国际化 |
| `bCompileCEF3` | 920 | CEF3 |
| `bCompilePython` | 939 | Python 支持 |
| `bUseGameplayDebugger` | 945 | GameplayDebugger |

**逻辑**：Editor 是模块化构建、引擎 dll 被所有工程共用。如果工程 A 把 `bCompilePython` 关了、工程 B 开着，那 Engine.dll 到底该按谁的编？引擎的答案是：**Shared 下谁都不许改**，一律用默认。

`AllowsPerProjectSDKVersion()`（`TargetRules.cs:2639-2643`）也是同理：

```csharp
// 构建类型为 Shared 的模块化目标不允许使用工程专属的 SDK 版本
return LinkType == TargetLinkType.Monolithic || BuildEnvironment == TargetBuildEnvironment.Unique;
```

---

## 四、回到你的 LyraGame.Target.cs（第 58 行为什么这么写）

你的第 58-122 行是一个大分支：

```csharp
if (Target.BuildEnvironment == TargetBuildEnvironment.Unique)
{
	// ① 变量遮蔽警告提升为错误
	Target.ShadowVariableWarningLevel = WarningLevel.Error;
	// ② Shipping 也保留日志
	Target.bUseLoggingInShipping = true;
	// ③ Shipping/Test 禁止读生成/非 UFS 的 ini
	Target.bAllowGeneratedIniWhenCooked = false;
	Target.bAllowNonUFSIniWhenCooked = false;
	// ④ 非编辑器目标禁用 OpenImageDenoise
	Target.DisablePlugins.Add("OpenImageDenoise");
	// ⑤ 扫描配置 GameFeature 插件
	LyraGameTarget.ConfigureGameFeaturePlugins(Target);
}
else
{
	// Shared 分支：只有 Editor 能配插件
	if (Target.Type == TargetType.Editor)
	{
		LyraGameTarget.ConfigureGameFeaturePlugins(Target);
	}
	else
	{
		// 共享构建无法开关插件，警告一次
		Logger.LogWarning("LyraGameEOS and dynamic target options are disabled when packaging from an installed version of the engine");
	}
}
```

逐块解释为什么：

| 块 | 为什么放 Unique 分支 |
|---|---|
| ① `ShadowVariableWarningLevel = Error` | 改警告级别 = 改编译环境；Shared 下引擎 dll 共用，不能让一个工程把警告级别改掉 |
| ② `bUseLoggingInShipping = true` | 影响 Shipping 二进制的内容；Shared 下装的是引擎预编译版，改不动 |
| ③④ ini / 插件开关 | 同上，都会改变最终二进制行为 |
| ⑤ `ConfigureGameFeaturePlugins` | 里面调 `Target.EnablePlugins.Add` / `DisablePlugins.Add`（第 347、353 行）——**开关插件在 Shared 下无效**（装版引擎的二进制是现成的） |

**else 分支（Shared）为什么要单独判断 Editor**：

你的第 114-120 行注释写得很清楚——`!bHasWarnedAboutShared` 保证只警告一次，原文：

> 原文（字符串字面量，运行时输出，不翻译）：`LyraGameEOS and dynamic target options are disabled when packaging from an installed version of the engine`
> 中文意思：**从安装版引擎打包时，LyraGameEOS 和动态目标选项会被禁用**

所以 Lyra 提前警告你。而 Editor 是例外——编辑器构建即使 Shared 也允许扫描配置插件（第 105-109 行），所以单独放出来。

---

## 五、UniqueIfNeeded 是什么（第三种）

`SetDefaultsForCookedEditor`（`TargetRules.cs:2986-2990`）用了它：

```csharp
LinkType = TargetLinkType.Monolithic;
BuildEnvironment = TargetBuildEnvironment.Unique;
```

`UpdateBuildEnvironmentIfNeeded()`（`TargetRules.cs:2736-2778`）负责把 `UniqueIfNeeded` 落地：

1. 检测工程是否覆盖了 SDK 版本（`UEBuildPlatformSDK.bHasAnySDKOverride`，2744-2760）→ 是则切 Unique
2. 否则调 `RequiresUniqueEnvironment(...)` 检查有没有属性被改离默认值（2767）→ 是则切 Unique（2771），否则切 Shared（2775）

日志会说明原因，例如：

> 原文（字符串字面量，运行时输出，不翻译）：`"Setting {Target}'s BuildEnvironment to Unique, because it had changed the values of the properties [...] away from the values specified in {BaseTarget}"`
> 中文意思：**把 {Target} 的构建环境设为 Unique，因为它把某些属性的值改得和 {BaseTarget} 里指定的默认值不一样了**

**这是 UE5 的新默认策略**：能共用就共用（省编译时间），一旦你动了需要独立的设置，自动切 Unique。

---

## 六、对照表（背这个就够）

| 问题 | Shared | Unique |
|---|---|---|
| 引擎二进制 | 写 `Engine/Binaries`，多个工程共用 | 每个目标单独一套 |
| 中间文件 | 共用 | 独立 |
| 能否改编译设置（警告级别/CRT/插件…） | ❌ 被忽略 | ✅ 生效 |
| 能否用工程专属 SDK | ❌（`AllowsPerProjectSDKVersion` 返回 false，除非 Monolithic） | ✅ |
| 编译速度 / 磁盘 | 快、省 | 慢、占空间 |
| 典型场景 | Editor 目标（非单体）；安装版引擎打包 | 源码版引擎 + 单体打包；Program 目标 |
| Lyra 在这里做什么 | 只给 Editor 配插件，其他情况警告 | 放开所有设置 + 配插件 |

---

## 七、几个要记住的点

1. **Shared = 共用引擎二进制，不许改设置**；**Unique = 独立一套，随便改**。
2. **不是你在 `Target.cs` 里决定的**——`BuildEnvironment` getter 按目标类型/引擎安装状态/链接类型自动判定（`TargetRules.cs:2462-2473`），命令行可强制覆盖。
3. **`[RequiresUniqueBuildEnvironment]`** 标记的属性在 Shared 下必须保持默认（462-468 行 + 一长串属性）。
4. **Lyra 第 58 行分支的原因**：分支里的设置（警告级别、Shipping 日志、插件开关）在 Shared 下无效，所以只对 Unique 执行。
5. **Shared 分支单独放行 Editor**：编辑器构建即使 Shared 也能扫描 GameFeature 插件；从安装版引擎打包则警告"动态选项被禁用"。
6. **`UniqueIfNeeded`** 是"能省则省、需要时自动独立"的新默认策略（2736-2778）。

---

## 依据清单

**你的文件**
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame.Target.cs:58-122`（分支）、`:347,353`（插件开关）、`:105-120`（Shared 分支）

**引擎源码（5.4，与项目关联版本一致）**
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Programs\UnrealBuildTool\Configuration\TargetRules.cs`
  - 70-93 —— 枚举定义与三个值的注释
  - 462-468 —— `RequiresUniqueBuildEnvironment` 特性
  - 692-945 —— 被该特性标记的属性实例
  - 2443-2445 —— 命令行覆盖开关
  - 2450-2475 —— `BuildEnvironment` getter 判定逻辑
  - 2639-2643 —— `AllowsPerProjectSDKVersion`
  - 2736-2778 —— `UpdateBuildEnvironmentIfNeeded`（UniqueIfNeeded 落地）
  - 2986-2990 —— `SetDefaultsForCookedEditor`
