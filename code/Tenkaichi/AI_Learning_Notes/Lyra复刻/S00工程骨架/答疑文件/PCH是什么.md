# PCH 到底是个啥、为什么 Lyra 第 9 行要写它

> 疑问来源：`Source\LyraGame\LyraGame.Build.cs:9`
> ```csharp
> PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
> ```
>
> **结论先行**：
> - **PCH = Precompiled Header，预编译头**。把"一大堆每个 .cpp 都要用的公共头文件"**事先编译一次**，存成一个半成品，后面每个 .cpp 编译时直接拿来用，不用重复解析那堆头文件 —— 目的只有一个：**让编译变快**。
> - 这一行不是在"开启 PCH"，而是在**选 PCH 的流派**：Lyra 选的是"**不自己搞私人 PCH，用引擎提供的共享 PCH，同时每个 .cpp 必须自己写清楚用了哪些头文件**"。
> - ⚠️ **这里的 `Shared` 和《Unique和Shared构建环境区别.md》里的 `Shared` 完全是两码事**。那是"引擎二进制共不共用"，这是"公共头文件预编译结果共不共用"。上次没懂，多半是这两个串了。

---

## 一、先说人话：没有 PCH 会怎样

假设你写一个模块，里面有 **100 个 .cpp**，每个 .cpp 开头都得写：

```cpp
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/SceneComponent.h"
```

问题来了 —— `CoreMinimal.h` 自己又 include 了几十个头，那些头又 include 了几百个头。**编译器每编译一个 .cpp，都要把这棵几百个节点的头文件树重新展开、重新解析一遍**。

```text
没有 PCH：
  A.cpp → 展开 500 个头 → 编译
  B.cpp → 展开 500 个头 → 编译   ← 跟 A 一模一样，白干
  C.cpp → 展开 500 个头 → 编译   ← 又白干
  ... 100 个 .cpp = 展开 50000 次
```

🔑 **比喻：印考卷**。每个 .cpp 是一个考生，那堆公共头文件是"全校统一的 50 页考试说明"。没有 PCH = 每个考生进场后**自己手抄一份 50 页说明**再答题。100 个考生抄 100 遍，烦不烦？

**有了 PCH**：

```text
有 PCH：
  编译器先把 500 个头统一编译一次 → 存成 .pch 半成品（1 次）
  A.cpp → 直接读 .pch → 只编译自己的代码
  B.cpp → 直接读 .pch → 只编译自己的代码
  ... 100 个 .cpp = 展开 1 次 + 读 100 次现成的
```

回到比喻：**教务处在考前把 50 页说明印好一摞，考生进场直接领现成的，只管答题。**

> ⚠️ 上面的 500 / 100 是**示意数字**，不是 Lyra 的实测值。要记住的是"**同样一批头解析 N 遍 vs 解析 1 遍**"。

---

## 二、PCH 不是"一个头文件"，是"一次编译的成品"

这句话是理解的关键，很多人卡在这：

| 你以为 | 实际上 |
|---|---|
| PCH 是某个叫 `StdAfx.h` / `LyraGame.h` 的头文件 | PCH 是编译器把那批头文件**解析完之后存下来的二进制中间产物**（`.pch` / `.gch`） |
| 写 `PCHUsage = ...` 就是包含某个头 | 写这行是告诉 UBT："**用哪种策略去生成 / 寻找那个半成品，并在编译每个 .cpp 时自动塞给它**" |

引擎源码里能直接看到这个"自动塞"的动作（`UEBuildModuleCPP.cs:1647-1649`）：

```csharp
CompileEnvironment.PrecompiledHeaderAction = PrecompiledHeaderAction.Include;
CompileEnvironment.PrecompiledHeaderIncludeFilename = Instance.HeaderFile.Location;
CompileEnvironment.PCHInstance = Instance;
```

翻译：`Include` = 「编译时把这份预编译结果包含进来」。**你的 .cpp 源码里一个字都不用改**，是 UBT 在背后给编译命令加参数。

---

## 三、五种流派全览（引擎原文 + 人话）

权威定义在 `ModuleRules.cs:193-219`，五个值的英文注释逐条译过来：

| 值 | 引擎注释译中文 | 人话 |
|---|---|---|
| `Default` | 默认：引擎模块用共享 PCH，游戏模块不用 | 让 UBT 按模块身份自己判断 |
| `NoPCHs` | 从不用任何 PCH | **每次都手抄 50 页**，最慢，但最干净 |
| `NoSharedPCHs` | 从不用共享 PCH；合适的话总为本模块生成专属 PCH | **每个班自己印自己的卷子**，不跟别班共用 |
| `UseSharedPCHs` | 共享 PCH 可以用 | **直接用全校通用卷**，老式做法 |
| `UseExplicitOrSharedPCHs` | 如果没有通过 `PrivatePCHHeaderFile` 指定显式私有 PCH，就可以用共享 PCH；**两种情况下源码都不许手动包含模块 PCH，而应该包含对应的头文件** | **Lyra 选这个**：不自己印卷子，领通用卷；但每道题用到的东西**必须自己写清楚**（详见第五节） |

🔑 最后一行那个 "**include what you use**" 就是著名的 **IWYU**，它是这一流的**配套代价**，不是可选项。

---

## 四、Lyra 这行到底走了哪条路

### 4.1 UBT 的判定顺序（`UEBuildModuleCPP.cs:1638-1704`）

```text
目标开了 bUsePCHFiles 且本模块不是 NoPCHs？
  ├─ 否 → 完全不用 PCH
  └─ 是
       ├─ 有 PrivatePCHHeaderFile 且模式是 NoSharedPCHs / UseExplicitOrSharedPCHs
       │    → 走【私有 PCH】：CreatePrivatePCH(...)，给本模块单独编译一份
       │
       └─ 没有私有 PCH，且模式允许共享（≠ NoSharedPCHs）
            → 走【共享 PCH】：FindOrCreateSharedPCH(...)，
              从 CompileEnvironment.SharedPCHs 里挑一个引擎做好的现成货
```

Lyra 的 `LyraGame.Build.cs` **没有写 `PrivatePCHHeaderFile`**，所以走的是**第二条：引擎共享 PCH**。

### 4.2 共享 PCH 是怎么"挑"的（`1655-1663`）

```csharp
// 找第一个能用、且不会反过来引用本模块的共享 PCH
PrecompiledHeaderTemplate? Template = CompileEnvironment.SharedPCHs.FirstOrDefault(
    x => !x.ModuleDependencies.Contains(this) && AllDependencies.Contains(x.Module) && x.IsValidFor(CompileEnvironment));
```

人话三条：

1. **那个 PCH 的模块必须已经在你的依赖里**（不能凭空用没依赖的东西）；
2. **它不能反过来依赖你**（防止循环）；
3. **编译环境要兼容**（宏定义、平台配置对得上）。

挑中后 `FindOrCreateSharedPCH(...)` 拿现成的或生成一份，再在 `1697-1699` 强制塞给每个 .cpp：

```csharp
CompileEnvironment.ForceIncludeFiles.Add(PrivateDefinitionsFileItem);
CompileEnvironment.PrecompiledHeaderAction = PrecompiledHeaderAction.Include;
CompileEnvironment.PrecompiledHeaderIncludeFilename = Instance.HeaderFile.Location;
```

> 顺带：`Definitions.<模块名>.h`（`1665`）是 UBT 自动生成的"补丁头"，用来补上共享 PCH 里没有、但本模块独有的宏定义。**也是自动的，不用你写**。

---

## 五、代价来了：IWYU 与那句经典报错

用共享 PCH 有个交换条件：**以前靠 PCH 隐式带进来的头文件，现在没了**。你用了 `FVector` 就得自己 `#include "Math/Vector.h"`，用了 `UActorComponent` 就得自己 include 对应头。

引擎还加了一道检查（`UEBuildModuleCPP.cs:1848-1875`）：

```csharp
if (Rules.PCHUsage == ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs)
{
    // 每个 .cpp 的第一个 include 必须和它自己的文件名同名
    string IncludeName = Path.GetFileNameWithoutExtension(FirstInclude);
    string ExpectedName = CppFile.Location.GetFileNameWithoutExtension();
    if (String.Compare(IncludeName, ExpectedName, StringComparison.OrdinalIgnoreCase) != 0)
    {
        InvalidIncludeDirectives.Add(new InvalidIncludeDirective(CppFile.Location, HeaderFile));
    }
}
```

不满足就在编译前报错（`UEBuildTarget.cs:2758`，原文字符串运行时输出，不翻译）：

```text
{CppFile}(1): error: Expected {HeaderFile} to be first header included.
```

中文意思：**「这个 .cpp 的第一个头文件应该是同名 .h」**。

具体到 Lyra：

```cpp
// ✅ 对：LyraHeroComponent.cpp 第一行必须是自己的头
#include "LyraHeroComponent.h"
#include "Camera/LyraCameraComponent.h"

// ❌ 错：第一行塞了 CoreMinimal.h
#include "CoreMinimal.h"
#include "LyraHeroComponent.h"
```

**为什么这么苛刻**：`Xxx.cpp` 的第一个 include 是 `Xxx.h`，能保证"实现文件跟着自己的声明走"，头文件缺失立刻暴露；如果第一行是万能头，就会掩盖"我忘了 include"这类错误。这就是 IWYU（Include What You Use）的核心纪律。

---

## 六、★ 澄清：两个 `Shared` 不是一回事（重点）

这是最容易绕晕的地方，单独拉出来对比：

| | 本文件的 `Shared` | 《Unique和Shared构建环境区别》里的 `Shared` |
|---|---|---|
| 全名 | `PCHUsageMode.UseSharedPCHs` / `UseExplicitOrSharedPCHs` | `TargetBuildEnvironment.Shared` |
| 出现位置 | `*.Build.cs` 的 `PCHUsage`（模块级） | `*.Target.cs` 的 `Target.BuildEnvironment`（目标级） |
| 共用的是什么 | **公共头文件预编译出来的半成品**（`.pch`） | **引擎二进制和中间产物**（`Engine/Binaries`、`Intermediate`） |
| 目的 | 减少头文件重复解析 → 编译更快 | 多个工程/目标共用引擎 dll → 省磁盘、省编译 |
| 改了会怎样 | 影响 .cpp 能不能编译、报不报 IWYU 错 | 影响目标级设置（警告级别 / 插件开关）生不生效 |
| 谁决定 | 你在 `Build.cs` 里写 | UBT 的 getter 按目标类型 / 引擎安装状态 / 链接类型自动判定 |

🔑 **一句话分开**：

> **PCH 的 Shared = 共享"预编译头文件"；构建环境的 Shared = 共享"引擎二进制"。两者毫无关系，只是英文单词撞车了。**

之前那篇讲 `if (Target.BuildEnvironment == TargetBuildEnvironment.Unique)` 时说的"Shared 下不能改设置"，**跟 PCH 一点关系都没有**，别套过来。

---

## 七、为什么 Lyra 明明"默认就是这个值"，还要手写一行

`ModuleRules.cs:768-772` 的 getter 逻辑：

```csharp
else if (Target.bIWYU || DefaultBuildSettings >= BuildSettingsVersion.V2)
{
    // Use shared or explicit PCHs, and enable IWYU
    return PCHUsageMode.UseExplicitOrSharedPCHs;
}
```

而 Lyra 自己的 `LyraGame.Target.cs:28` 写了：

```csharp
Target.DefaultBuildSettings = BuildSettingsVersion.V5;
```

**V5 ≥ V2**，所以就算 `Build.cs` 一个字不写，UBT 默认也会得到 `UseExplicitOrSharedPCHs`。那 Lyra 为什么还要写？

1. **显式声明意图**：读代码的人一眼看到"本模块遵守 IWYU 纪律"，不用去翻 `Target.cs` 推默认值；
2. **锁定行为**：万一以后有人改了 `DefaultBuildSettings` 或全局默认策略，这一行保证 LyraGame 模块不受影响；
3. **新项目模板也这么写**：引擎自己的模板 `NativeProjects.cs:200` 生成的 `Build.cs` 就带这行，属于 UE5 的标准起手式。

> 一句话：**这行是"表态"，不是"改行为"。**

---

## 八、几个要记住的点

1. **PCH = 预编译头 = 把公共头文件提前编译好的半成品**，唯一目的是编译提速。
2. **它不是头文件，是编译中间产物**；`PCHUsage` 选的是"怎么生成/找这份半成品"的策略，UBT 在背后自动塞给每个 .cpp（`PrecompiledHeaderAction.Include`）。
3. 五种模式里只需记住两极端：`NoPCHs` = 完全不用、`UseExplicitOrSharedPCHs` = 用共享 PCH + IWYU；Lyra 用后者。
4. **Lyra 没写 `PrivatePCHHeaderFile`，所以走的是引擎共享 PCH**，不是私有 PCH。
5. **代价是 IWYU**：每个 .cpp 第一个 include 必须是自己的同名 .h，否则报 `Expected X.h to be first header included.`（`UEBuildTarget.cs:2758`）。
6. **`Shared` 撞车警告**：PCH 的共享 ≠ 构建环境的共享，前者管头文件半成品，后者管引擎二进制。
7. **Lyra 写这行是显式表态**：`DefaultBuildSettings = V5` 已让默认值等于它，写出来是为稳定和可读。

---

## 依据清单

**你的文件**
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\LyraGame.Build.cs:9` —— `PCHUsage = ...`
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame.Target.cs:28-29` —— `DefaultBuildSettings = V5`、`IncludeOrderVersion`

**引擎源码（5.4，与项目关联版本一致）**
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Programs\UnrealBuildTool\Configuration\ModuleRules.cs`
  - 190-192 —— `PCHUsageMode` 枚举的说明
  - 193-219 —— 五个枚举值及逐条英文注释
  - 736-739 —— `PrivatePCHHeaderFile`（显式私有 PCH）
  - 741-745 —— `SharedPCHHeaderFile`
  - 755-786 —— `PCHUsage` 属性 getter（默认值判定链）
  - 1100-1111 —— `bEnforceIWYU` / `IWYUSupport`（IWYU 说明）
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Programs\UnrealBuildTool\Configuration\UEBuildModuleCPP.cs`
  - 1636-1707 —— `SetupPrecompiledHeaders`，私有/共享两条分支
  - 1647-1649 —— `PrecompiledHeaderAction.Include`（自动塞 PCH）
  - 1655-1663 —— 共享 PCH 的挑选条件
  - 1665-1699 —— `Definitions.<模块名>.h` 补丁头与强制包含
  - 1846-1883 —— `CheckFirstIncludeMatchesEachCppFile`（IWYU 检查）
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Programs\UnrealBuildTool\Configuration\UEBuildTarget.cs:2752-2760` —— 报错原文
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Programs\UnrealBuildTool\System\NativeProjects.cs:194-206` —— 引擎新项目模板默认写这一行

**相关答疑**
- 同目录 `Unique和Shared构建环境区别.md` —— 目标级 Shared/Unique（**与本文的 Shared 不同**）
- 同目录 `TargetInfo_vs_ReadOnlyTargetRules.md` —— Build.cs / Target.cs 两类文件的定位差异
