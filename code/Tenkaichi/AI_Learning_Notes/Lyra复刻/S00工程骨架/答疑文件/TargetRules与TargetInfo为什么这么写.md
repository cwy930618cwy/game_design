# TargetRules 与 TargetInfo 有啥区别、为什么这么写

> 疑问来源：`Source\LyraGame.Target.cs:18-25`
> ```csharp
> // 定义 LyraGame 目标类；类名必须与文件名 LyraGame.Target.cs 的前缀一致
> public class LyraGameTarget : TargetRules
> {
> 	// 构造函数；UBT 创建目标时调用，TargetInfo 携带命令行传入的平台/配置信息
> 	public LyraGameTarget(TargetInfo Target) : base(Target)
> 	{
> 		// 目标类型 = 游戏；打包成可执行游戏，不含编辑器
> 		Type = TargetType.Game;
> ```
>
> **结论先行**：这是 UBT 规定的**固定套路**，三个部件各有强制理由，缺一不可：
> - `: TargetRules` —— UBT 只认「继承自 `TargetRules`、且类名 = 目标名 + `Target`」的类型
> - `(TargetInfo Target)` —— UBT 用反射按「唯一一个 `TargetInfo` 参数」找构造函数，签名不对直接报错
> - `: base(Target)` —— `TargetRules` **只有**带 `TargetInfo` 的构造函数，不写就无法编译；且父类在这里抄字段、读配置、校验 Logger

> 📌 三者（`TargetInfo` / `TargetRules` / `ReadOnlyTargetRules`）的完整对照见同目录 `TargetInfo_vs_ReadOnlyTargetRules.md`。本文聚焦「为什么这四行必须这么写」。

---

## 一、先分清两个名字

| | `TargetInfo` | `TargetRules` |
|---|---|---|
| 是什么 | 命令行传进来的**原始参数包**（7 个字段） | 描述一个目标怎么编译的**规则对象**（数百个属性） |
| 出现在 | `*.Target.cs` 构造函数的**参数** | `*.Target.cs` 里 `this` 的类型、你要继承的**父类** |
| 能不能改 | `readonly` 字段，**一个都不能改** | 可写：`Type` / `ExtraModuleNames` / `bUseLoggingInShipping` … |
| 谁创建 | UBT 的 `RulesAssembly.cs:848` `new TargetInfo(...)` | UBT 的 `TargetRules.cs:2811` `Create(...)` 反射创建 |
| 生命周期 | 临时参数包，交出去就不用了 | 一直活到编译结束 |

🔑 **比喻**：`TargetInfo` 是"报名表"（UBT 填好递给你），`TargetRules` 是"你填的正式档案"（你继承它来写规则）。

`TargetInfo` 的 7 个字段（`TargetInfo.cs:17-52`）：`Name`、`Platform`、`Configuration`、`Architectures`、`IntermediateEnvironment`、`ProjectFile`、`Arguments`、`Version`。**注意没有 `Type`**——`Type` 是你在 `TargetRules` 里自己设的（第 25 行）。

---

## 二、为什么 `: TargetRules`（必须继承）

UBT 找目标类的规则写在 `RulesAssembly.cs:844-852`：

```csharp
// Currently, we expect the user's rules object type name to be the same as the module name + 'Target'
string TargetTypeName = TargetName + "Target";

// The build module must define a type named '<TargetName>Target' that derives from our 'TargetRules' type.
TargetRules? TargetRules = CreateTargetRulesInstance(TargetTypeName, new TargetInfo(...), Logger, ...);

if (TargetRules == null)
{
	throw new CompilationResultException(..., "This type must derive from the 'TargetRules' type defined by UnrealBuildTool.", ...);
}
```

两条硬约束：

1. **类名必须 = 目标名 + `Target`**。目标名是 `LyraGame`（来自文件名 `LyraGame.Target.cs`），所以类名必须是 `LyraGameTarget`。写别的名字 UBT 找不到。
2. **必须派生自 `TargetRules`**。注释原文：`must define a type named '<TargetName>Target' that derives from our 'TargetRules' type`。不继承，第 852 行直接抛 `RulesError`。

`TargetRules` 本身是 `public abstract partial class`（`TargetRules.cs:481`）—— **抽象类，不能直接 new**，只能通过你派生的子类实例化。这就是 `: TargetRules` 不可省的原因。

---

## 三、为什么构造函数参数必须是 `(TargetInfo Target)`

`TargetRules.cs:2831-2839` 用**反射**找构造函数：

```csharp
// Find the constructor
ConstructorInfo? constructor = rulesType.GetConstructor(new Type[] { typeof(TargetInfo) })
	?? throw new CompilationResultException(CompilationResult.RulesError,
		"No constructor found on {TargetName} which takes an argument of type TargetInfo.", rulesType.Name);

// Invoke the regular constructor
constructor.Invoke(rules, new object[] { targetInfo });
```

关键点：

- `GetConstructor(new Type[] { typeof(TargetInfo) })` —— **只找参数类型恰好是 `TargetInfo` 的构造函数**
- 找不到就抛异常，原文："No constructor found ... which takes an argument of type TargetInfo"
- 找到后用 `Invoke` 调用，把 UBT 创建的 `targetInfo` 传进去

所以：

| 你写成 | 结果 |
|---|---|
| `public LyraGameTarget(TargetInfo Target)` ✅ | UBT 找到并调用 |
| `public LyraGameTarget()` ❌ | 反射找不到，报 `RulesError` |
| `public LyraGameTarget(ReadOnlyTargetRules Target)` ❌ | 类型不对，报 `RulesError` |
| 两个构造函数都有 | 只要有 `TargetInfo` 那个就行 |

> 参数名叫 `Target` 只是 Lyra 的命名习惯，UBT 不关心名字，只关心**类型**。

---

## 四、为什么 `: base(Target)` 不可省

### 4.1 C# 语法层面

`TargetRules` **只有一个构造函数**（全文搜索确认，仅 `TargetRules.cs:2853` 一处）：

```csharp
public TargetRules(TargetInfo target)
```

**没有无参构造**。C# 规定：派生类构造函数若不显式调用 `: base(...)`，编译器会尝试隐式调用父类的**无参**构造——这里不存在，直接编译错误。

### 4.2 功能层面：父类构造做了什么

`TargetRules.cs:2853-2878`：

```csharp
public TargetRules(TargetInfo target)
{
	DefaultName = target.Name;
	Platform = target.Platform;
	Configuration = target.Configuration;
	Architectures = target.Architectures;
	IntermediateEnvironment = target.IntermediateEnvironment;
	ProjectFile = target.ProjectFile;
	Version = target.Version;
	WindowsPlatform = new WindowsTargetRules(this);

	// Make sure the logger was initialized by the caller
	if (Logger == null)
	{
		throw new NotSupportedException("Logger property must be initialized by the caller.");
	}

	// Read settings from config files
	...
}
```

三件事：

1. **抄字段**：把 `TargetInfo` 的 7 个参数包字段搬到 `TargetRules` 自己身上，之后你写的 `Type`、`ExtraModuleNames` 才有地方放。
2. **校验 Logger**：`Logger` 必须在调用构造前由 UBT 设好（`TargetRules.cs:2829`），否则抛 `NotSupportedException`。
3. **读配置**：`ConfigCache.ReadSettings(...)`、`XmlConfig.ApplyTo(...)`、命令行参数应用。

所以 `: base(Target)` 不是形式主义——**没有它，`TargetRules` 对象就是没初始化的空壳**。

---

## 五、完整调用链（谁在什么时候调你）

```
命令行：UnrealBuildTool.exe LyraGame Win64 Development -Project=Tenkaichi.uproject
   ↓
① UBT 解析命令行 → 得到目标名 "LyraGame" / 平台 / 配置
   ↓
② RulesAssembly.cs:845 拼出类名 "LyraGameTarget"
   ↓
③ RulesAssembly.cs:848  new TargetInfo(名称, 平台, 配置, 架构, 工程文件, 参数)
   ↓
④ TargetRules.cs:2811 TargetRules.Create(...)
   ├─ 2829  先设好 rules.Logger
   ├─ 2832  GetConstructor(typeof(TargetInfo)) ← 按签名找构造
   └─ 2838  constructor.Invoke(rules, targetInfo) ← 调用你的构造函数
   ↓
⑤ public LyraGameTarget(TargetInfo Target) : base(Target)
   └─ TargetRules.cs:2853 父类构造：抄字段 + 校验 Logger + 读配置
   ↓
⑥ 你的构造函数体执行：
   Type = TargetType.Game;                       ← 改 this.Type（TargetRules 的属性）
   ExtraModuleNames.AddRange(new string[] { "LyraGame" });
   LyraGameTarget.ApplySharedLyraTargetSettings(this);  ← this 是 TargetRules
   ↓
⑦ 后续 Build.cs 拿到 ReadOnlyTargetRules（只读壳），只能读不能改
```

---

## 六、四行逐行回答

| 行 | 写法 | 为什么 |
|---|---|---|
| 20 | `public class LyraGameTarget : TargetRules` | UBT 要求类名 = 目标名 + `Target`，且必须派生自 `TargetRules`（`RulesAssembly.cs:844-852`）；`TargetRules` 是抽象类，不能直接 new |
| 23 | `public LyraGameTarget(TargetInfo Target)` | UBT 反射只找「参数类型恰好是 `TargetInfo`」的构造（`TargetRules.cs:2832`） |
| 23 | `: base(Target)` | `TargetRules` 没有无参构造（仅 2853 一处），不写编译不过；且父类在这里抄字段、校验 Logger、读配置 |
| 25 | `Type = TargetType.Game;` | `Type` 是 `TargetRules` 的可写属性（`TargetRules.cs:633`），`TargetInfo` 里**没有**这个字段，只能在这设 |

---

## 七、几个要记住的点

1. **这套写法是 UBT 的强制协议**，不是 Lyra 的偏好：类名、父类、构造签名、base 调用，四项全被源码写死。
2. **`TargetInfo` 是参数包**，7 个只读字段，交完就走；**`TargetRules` 是规则对象**，可写，一直活到编译结束。
3. **`Type` 不在 `TargetInfo` 里**——所以必须自己在构造函数里设 `Type = TargetType.Game`。
4. **`: base(Target)` 双重必要**：语法上父类没有无参构造；功能上父类要抄字段、校验 Logger、读 ini。
5. **反射按类型不按名字**：参数叫 `Target` 还是 `targetInfo` 都行，但类型必须是 `TargetInfo`。
6. **别和 `Build.cs` 搞混**：那边是 `ReadOnlyTargetRules`（只读壳），见同目录另一份答疑。

---

## 依据清单

**你的文件**
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame.Target.cs:19-25`

**引擎源码（5.4，与项目关联版本一致）**
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Programs\UnrealBuildTool\Configuration\TargetInfo.cs:12-52,54-81` —— 类定义、7 个字段、构造函数
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Programs\UnrealBuildTool\Configuration\TargetRules.cs`
  - 481 —— `public abstract partial class TargetRules`
  - 633 —— `Type` 可写属性
  - 2811-2839 —— `Create` 反射找构造并调用
  - 2853-2878 —— 唯一构造函数的实现
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Programs\UnrealBuildTool\System\RulesAssembly.cs:844-852` —— 类名拼接与继承约束

**相关答疑**
- 同目录 `TargetInfo_vs_ReadOnlyTargetRules.md` —— 三者完整对照
