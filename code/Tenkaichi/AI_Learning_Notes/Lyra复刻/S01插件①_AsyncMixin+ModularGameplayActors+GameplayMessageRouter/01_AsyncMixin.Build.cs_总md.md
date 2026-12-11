# 01 — `Plugins\AsyncMixin\Source\AsyncMixin.Build.cs` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Plugins\AsyncMixin\Source\AsyncMixin.Build.cs`（**29 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Plugins\AsyncMixin\Source\AsyncMixin.Build.cs`
> **⚠️ 本节是整个 S01 的第一个文件**，也是异步工具库的入口规则文件。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：`Build.cs` 是模块的**材料清单**——UBT 拿到这张单子才知道：这个模块叫什么、用哪个版本的预编译头、要依赖哪些别的模块。

没有它，`Plugins\AsyncMixin\Source\` 下的 `.h/.cpp` 就是一堆没人编译的散文件。

`AsyncMixin` 是最简单的插件之一，它的清单只有 3 个公共依赖：

```text
Core        ← FString / TArray / TSharedPtr（异步全靠智能指针）
CoreUObject ← UObject / TSubclassOf / FPrimaryAssetId
Engine      ← UGameInstance / 资产加载（StreamableManager）
```

---

## 二、内部结构全景

```text
AsyncMixin.Build.cs（29 行）
├─ 版权注释（1）
├─ using UnrealBuildTool;（3）
├─ public class AsyncMixin : ModuleRules（5-29）
│  ├─ 构造函数 public AsyncMixin(ReadOnlyTargetRules Target)（7-28）
│  ├─ PublicDependencyModuleNames.AddRange(...)（9-16）3 个模块
│  ├─ PublicIncludePathModuleNames.AddRange(...)（18-21）空数组
│  └─ PrivateDependencyModuleNames.AddRange(...)（23-27）空数组
└─ 文件结束
```

---

## 三、依赖分析

| 依赖 | 作用 | 源码位置 |
|---|---|---|
| `ModuleRules` | 模块规则基类 | `Engine\Source\Programs\UnrealBuildTool\Configuration\ModuleRules.cs:79` |
| `ReadOnlyTargetRules` | 目标规则的只读视图 | 同目录 `ReadOnlyTargetRules.cs` |
| `PublicDependencyModuleNames` | 公共依赖列表 | `ModuleRules.cs:1273` |
| `PublicIncludePathModuleNames` | 公共 include 路径模块列表 | `ModuleRules.cs` 内 `PublicIncludePathModuleNames` 字段 |
| `PrivateDependencyModuleNames` | 私有依赖列表 | `ModuleRules.cs:1284` |

> 源码依据：权威源根 = `E:\ue5\LyraStarterGame`（Lyra 5.4，已实查存在）；引擎源码 = `D:\ue5\Epic Games\UE_5.6`。

---

## 四、两处必须照抄的「怪写法」

| 位置 | 怪在哪 | 怎么敲 |
|---|---|---|
| 第 15 行 `}` 后 | 数组最后一个元素 `"Engine",` **带尾逗号**，而 `}` 也带逗号 | 照抄，C# 允许尾逗号 |
| 第 18~21 行 | 这段用了 **4 个空格缩进**，不是 Tab | 照抄，Lyra 源项目就是这样混用的 |
| 第 22 行 | 只有两个 Tab 的**空白行** | 敲一个空行即可，不要留 Tab |

> ⚠️ **这三处都属于「源项目细节」，铁律要求原样保留**，改成「规范写法」就是偏离一比一。

---

## 五、怎么教（推进节奏）

1. 本轮只教这一个文件：**三件套 = 本总 md + `01_AsyncMixin.Build.cs复制文件.md` + `01_AsyncMixin.Build.cs_参数列表.json`**。
2. 你照抄到 `Plugins\AsyncMixin\Source\AsyncMixin.Build.cs`，**注释行不抄**。
3. 本段新元素（`PublicIncludePathModuleNames`）已就地列在复制文件 md 里。
4. 敲完说「下一步」→ 剔注释逐字比对（`codeOurs == codeEngine` 且 `diff == 0`）→ 通过才发 02。

---

**下一步**：第 02 个文件 `Plugins\AsyncMixin\Source\Private\AsyncMixinModule.cpp`（模块入口，约 10 行）。