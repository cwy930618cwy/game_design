# ExtraModuleNames 哪来的

> 疑问来源：`AI_Learning_Notes\自用练习用\LyraGame.Target.cs` 第 26 行
> `ExtraModuleNames.AddRange(new string[] { "LyraGame" });`
>
> **结论先行**：它**不是 Lyra 发明的，也不是这一行代码造出来的**。它是 UE5 引擎 `TargetRules` 基类自带的 `List<string>` 属性；你的 `LyraGameTarget` 继承自 `TargetRules`，所以直接继承了它。这一行只是**往继承来的空列表里塞一个模块名**。

---

## 一、它定义在引擎哪里（唯一权威依据）

| 项 | 内容 |
|---|---|
| 定义文件 | `D:\ue5\Epic Games\UE_5.6\Engine\Source\Programs\UnrealBuildTool\Configuration\TargetRules.cs` |
| 行号 | 第 2716 行 |
| 原文 | `public List<string> ExtraModuleNames { get; } = new();` |
| 引擎注释 | `List of additional modules to be compiled into the target.`（要额外编译进这个目标的模块列表） |
| 关键细节 | 只有 `get`，没有 `set` —— 不能整体赋值，只能 `.Add()` / `.AddRange()` |

同一文件里它还有个"只读外壳"，给后续构建流程用：

| 文件 | 行号 | 原文 | 作用 |
|---|---|---|---|
| `ReadOnlyTargetRules.cs` | 590 | `public IReadOnlyList<string> ExtraModuleNames => Inner.ExtraModuleNames.AsReadOnly();` | 构建阶段对外只读，防止再改 |

**所以它属于 UnrealBuildTool（UBT）的配置体系，是引擎 API，不是项目代码。**

---

## 二、为什么会"出现在"你的 LyraGameTarget 里

看你自己那份文件的两行（第 17、20 行）：

```csharp
// 定义 LyraGame 目录类: 类名必须与文件名 LyraGame.Target.cs 的前缀一致
public class LyraGameTarget : TargetRules
{
    // 构造函数：UBT 创建目标时调用，TargetInfo 携带命令行传入的平台/配置信息
    public LyraGameTarget(TargetInfo Target) : base(Target)
```

两条线索合起来就是答案：

1. `: TargetRules` —— 你的类**继承**了引擎的 `TargetRules`，基类里那个 `ExtraModuleNames` 属性就自动是你的成员了，不需要你声明。
2. `: base(Target)` —— 构造函数先调基类构造，基类把 `ExtraModuleNames` 初始化成空列表（`= new()`）。

所以第 26 行能直接写 `ExtraModuleNames.AddRange(...)`：**名字从父类来，列表从父类构造来，你只负责填内容。**

---

## 三、这一行到底干了什么

`AddRange(new string[] { "LyraGame" })` 往列表里加的字符串 `"LyraGame"`，是**模块名**，不是目标名、不是类名。

UBT 拿到它之后的真实消费链路（引擎源码，逐跳可查）：

| 步骤 | 文件:行号 | 原文 / 作用 |
|---|---|---|
| ① 收集 | `Configuration\UEBuildTarget.cs:4358-4360` | `List<string> ExtraModuleNames = new List<string>();` → `ExtraModuleNames.AddRange(Rules.ExtraModuleNames);` 把你在 Target.cs 里填的抄进来，再追加平台要求的额外模块 |
| ② 平台补充 | `Configuration\UEBuildTarget.cs:4360` | `UEBuildPlatform.GetBuildPlatform(Platform).AddExtraModules(Rules, ExtraModuleNames);` 例如 iOS/Mac 会往里加 `"MetalRHI"`（`Platform\IOS\UEBuildIOS.cs:792`、`Platform\Mac\UEBuildMac.cs:387`） |
| ③ 找模块 | `Configuration\UEBuildTarget.cs:4363-4365` | `foreach (string ModuleName in ExtraModuleNames)` → `FindOrCreateCppModuleByName(ModuleName, ...)` 按名字找 `Source\LyraGame\LyraGame.Build.cs` |
| ④ 挂进目标 | `Configuration\UEBuildTarget.cs:4366-4369` | `if (Module.Binary == null) { AddModuleToBinary(Module); }` 把模块链进最终可执行文件/DLL |

一句话：**这行就是告诉 UBT「这个目标要编译 `LyraGame` 这个模块」，UBT 顺着名字去找 `.Build.cs` 并链接。**

补充一个旁证：引擎自己新建项目时生成的模板也写这行，见 `System\NativeProjects.cs:164`：

```csharp
Writer.WriteLine("\t\tExtraModuleNames.Add(\"{0}\");", ProjectName);
```

说明这是**引擎标准做法**，Lyra 只是照用。

---

## 四、Lyra 自己的 Target.cs 都填了什么（对照）

| 文件（均在 `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\`） | 行号 | 填的内容 | 为什么 |
|---|---|---|---|
| `LyraGame.Target.cs` | 17 | `{ "LyraGame" }` | Game 目标：只要运行时模块 |
| `LyraClient.Target.cs` | 12 | `{ "LyraGame" }` | Client 目标：同样只要运行时模块 |
| `LyraEditor.Target.cs` | 12 | `{ "LyraGame", "LyraEditor" }` | Editor 目标：运行时模块 + 编辑器模块，两个都要 |

对照你那份练习文件：你按「只做减法」删掉了 `ApplySharedLyraTargetSettings(this)` 等一堆配置，但**保留了 `ExtraModuleNames` 这一行**——这是对的。删掉它，UBT 就不知道要编译哪个模块，工程会构建失败。

---

## 五、几个要记住的点

1. **归属**：`ExtraModuleNames` 是引擎 `TargetRules` 的属性（`TargetRules.cs:2716`），不是 Lyra 写的、也不是你写的。
2. **来源路径**：`你的 Target 类 : TargetRules` → `: base(Target)` → 继承得到一个空列表 → 你 `AddRange` 填模块名。
3. **填的是模块名**：`"LyraGame"` 对应 `Source\LyraGame\LyraGame.Build.cs`，不是类名、不是 `.Target.cs` 文件名。
4. **只读属性**：`{ get; } = new();` 不能整体赋值，只能 `.Add` / `.AddRange`。
5. **每个 Target 都要填**：Game/Client 填一个，Editor 填两个（多一个 `LyraEditor`）。
6. **不能删**：你的练习版做了减法，但这一行是构建必需项，属于"不能减"的部分。

---

## 源码依据清单

- `D:\ue5\Epic Games\UE_5.6\Engine\Source\Programs\UnrealBuildTool\Configuration\TargetRules.cs:2716` —— 属性定义
- `D:\ue5\Epic Games\UE_5.6\Engine\Source\Programs\UnrealBuildTool\Configuration\ReadOnlyTargetRules.cs:590` —— 只读暴露
- `D:\ue5\Epic Games\UE_5.6\Engine\Source\Programs\UnrealBuildTool\Configuration\UEBuildTarget.cs:4355-4370` —— UBT 消费链路
- `D:\ue5\Epic Games\UE_5.6\Engine\Source\Programs\UnrealBuildTool\System\NativeProjects.cs:164` —— 引擎模板写法
- `D:\ue5\Epic Games\UE_5.6\Engine\Source\Programs\UnrealBuildTool\Platform\IOS\UEBuildIOS.cs:792`、`Platform\Mac\UEBuildMac.cs:387` —— 平台追加模块示例
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame.Target.cs:17`、`LyraClient.Target.cs:12`、`LyraEditor.Target.cs:12` —— Lyra 真实用法
- `E:\ue5\game_design\code\Tenkaichi\AI_Learning_Notes\自用练习用\LyraGame.Target.cs:17,20,26` —— 你的练习文件
