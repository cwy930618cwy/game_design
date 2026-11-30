# internal 是什么写法

> 疑问来源：`AI_Learning_Notes\自用练习用\LyraGame.Target.cs` 第 36 行
> `internal static void ApplySharedLyraTargetSettings(TargetRules Target)`
>
> **结论先行**：`internal` 是 **C# 的访问修饰符**，意思是「**只对同一个程序集可见**」。Lyra 这里用它，是因为这个共享设置方法要被 **4 个不同的 Target 类共同调用**——用 `private` 别人调不到，用 `public` 又没必要暴露到程序集外面，`internal` 刚好。

---

## 一、语言级权威定义

这是 C# 语言关键字，不是 UE 发明的。查微软官方文档（`https://learn.microsoft.com/zh-cn/dotnet/csharp/language-reference/keywords/internal`）：

> `internal` 关键字是类型和类型成员的访问修饰符。
> 内部访问级别：只能在**同一程序集**中的文件里访问，不能在定义该类型或成员的程序集外部访问。

**程序集**是什么（同一份文档）：从编译一个或多个源文件生成的**可执行文件或动态链接库（DLL）**。

所以 `internal` 的边界是「程序集」，**不是**「同一个文件」「同一个命名空间」「同一个文件夹」。只要几个 `.cs` 被一起编译进同一个 exe/DLL，它们就能互相访问彼此的 `internal` 成员。

---

## 二、为什么 Lyra 这里必须用 internal（4 个调用点）

这个方法定义在 `LyraGame.Target.cs` 里，但**另外三个 Target 类也要用它**：

| 角色 | 文件（均在 `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\`） | 行号 | 原文 |
|---|---|---|---|
| 定义 | `LyraGame.Target.cs` | 24 | `internal static void ApplySharedLyraTargetSettings(TargetRules Target)` |
| 调用 ① | `LyraGame.Target.cs` | 19 | `LyraGameTarget.ApplySharedLyraTargetSettings(this);` |
| 调用 ② | `LyraClient.Target.cs` | 14 | `LyraGameTarget.ApplySharedLyraTargetSettings(this);` |
| 调用 ③ | `LyraEditor.Target.cs` | 19 | `LyraGameTarget.ApplySharedLyraTargetSettings(this);` |
| 调用 ④ | `LyraServer.Target.cs` | 15 | `LyraGameTarget.ApplySharedLyraTargetSettings(this);` |

关键推理：

- 调用者来自**四个不同的类**：`LyraGameTarget`、`LyraClientTarget`、`LyraEditorTarget`、`LyraServerTarget`。
- 但它们都在同一次 UBT 编译中、同属一个程序集，所以 `internal` 对它们全部可见。
- 如果写成 `private static`，只有 `LyraGameTarget` 自己能调，另外三个文件直接编译报错（CS0122）。
- 如果写成 `public static`，功能也能跑，但把一个内部工具方法暴露给程序集外部，没必要。

**这就是 `internal` 的典型场景：跨类共享，但不对外暴露。**

---

## 三、`internal static` 拆开看

这是两个修饰符叠加，各管各的：

| 关键字 | 管什么 | 含义 |
|---|---|---|
| `internal` | **访问级别** | 只有同一程序集里的代码能访问 |
| `static` | **归属** | 属于类型本身，不属于某个实例；用 `类名.方法名` 直接调，不用 `new` |

合起来的完整读法：

> 一个「属于 `LyraGameTarget` 类型本身」的、「只在同程序集内可见」的方法。

这也解释了为什么调用处写的是 `LyraGameTarget.ApplySharedLyraTargetSettings(this)` —— 类名加点号，因为它是 `static`；而能跨文件点到它，因为它是 `internal`。

---

## 四、和 private / public 的对比（拿你自己文件对照）

你那份练习文件第 34 行正好有个 `private` 的例子，可以直接比：

| 修饰符 | 可见范围 | 你文件 / Lyra 里的实例 |
|---|---|---|
| `private` | 仅**声明它的类内部** | 第 34 行 `private static bool bHasWarnedAboutShared = false;` —— 只在本类用，别人不需要碰 |
| `internal` | **同一程序集**内所有代码 | 第 36 行 `ApplySharedLyraTargetSettings` —— 4 个 Target 类共用 |
| `public` | 本程序集 + 引用它的其他程序集 | 第 17 行 `public class LyraGameTarget : TargetRules` —— UBT 要能创建这个类 |

原则：**最小够用**。能 `private` 就别 `internal`，能 `internal` 就别 `public`。Lyra 这里的选择完全按这个原则来的。

> 顺带一个坑：如果类本身是 `internal`，那即使里面成员写 `public`，外部程序集也访问不到这个类。可见性取「类」和「成员」中更严格的那个。

---

## 五、引擎自己也大量这么写

在 UE5.6 的 UBT 源码里，`internal static void` 是标准写法，随便举两处：

| 文件 | 行号 | 原文 |
|---|---|---|
| `Configuration\UEBuildPlatform.cs` | 304 | `internal static void RegisterPlatforms(...)` |
| `System\Utils.cs` | 1691 | `internal static void WriteFileIfChanged(...)` |

都是「UBT 内部多个类要共用的工具方法」——和你看到的 Lyra 这个共享设置方法一模一样的用途。说明 Lyra 是照着引擎的常规写法来的。

---

## 六、几个要记住的点

1. **`internal` 是 C# 关键字**，不是 UE 专有，语言定义查微软文档。
2. **边界是「程序集」**：同一个 exe/DLL 内可见，不是「同一个文件」那么小，也不是「全工程」那么大。
3. **这里用它的原因**：4 个 Target 类共用这一个方法；`private` 不够，`public` 过头。
4. **`static` 单独负责「类名直接调」**：不用 `new LyraGameTarget()`。
5. **你文件里方法体是空的**：按「只做减法」先留空壳可以，但**签名要和 Lyra 一致**——`internal static void` + 参数 `TargetRules Target` 一个都不能改。
6. **别乱改**：改 `private` → 另外三个 Target 编译报错；改 `public` → 可见范围无意义扩大。

---

## 依据清单

**语言定义（权威）**
- 微软官方文档：`internal 关键字 - C# reference | Microsoft Learn`
  `https://learn.microsoft.com/zh-cn/dotnet/csharp/language-reference/keywords/internal`

**Lyra 真实源码**
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame.Target.cs:19,24`
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraClient.Target.cs:14`
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraEditor.Target.cs:19`
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraServer.Target.cs:15`

**引擎源码用例**
- `D:\ue5\Epic Games\UE_5.6\Engine\Source\Programs\UnrealBuildTool\Configuration\UEBuildPlatform.cs:304`
- `D:\ue5\Epic Games\UE_5.6\Engine\Source\Programs\UnrealBuildTool\System\Utils.cs:1691`

**你的练习文件**
- `E:\ue5\game_design\code\Tenkaichi\AI_Learning_Notes\自用练习用\LyraGame.Target.cs:17,34,36`
