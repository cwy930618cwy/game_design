# FFrame / KismetExecutionMessage / ELogVerbosity 都是啥

> 疑问来源：`Source\LyraGame\System\GameplayTagStack.cpp:30-31`
> ```cpp
> FFrame::KismetExecutionMessage(TEXT("An invalid tag was passed to AddStack"), ELogVerbosity::Warning);
> return;
> ```
>
> **结论先行**：这一行就是**打一条"蓝图/脚本级别"的警告日志**。
> - `FFrame` —— 引擎表示"一次脚本（蓝图）执行帧"的结构体
> - `KismetExecutionMessage` —— `FFrame` 的**静态成员函数**，专门用来报告脚本执行中的错误/警告
> - `ELogVerbosity::Warning` —— 日志**严重级别**枚举中的一个值（警告）
>
> 为什么不直接 `UE_LOG`？因为 `KismetExecutionMessage` 会**附带脚本调用栈**、走脚本异常处理、还会被编辑器的蓝图报错收集系统捕获。

---

## 一、FFrame 是什么

### 1.1 引擎定义（`Stack.h:132-147`）

```cpp
// 一层脚本执行的信息
struct FFrame : public FOutputDevice
{
public:
	// 变量
	UFunction* Node;     // 正在执行的函数
	UObject* Object;     // 执行这个函数的对象
	uint8* Code;         // 字节码指针（蓝图编译后的指令）
	uint8* Locals;       // 局部变量内存
	FProperty* MostRecentProperty;
	...
};
```

**白话**：蓝图被编译成一串字节码，引擎执行这些字节码时，需要一个"当前执行到哪了"的上下文——这就是 `FFrame`（执行帧）。它记着：正在执行哪个函数、在哪个对象上执行、字节码执行到哪条指令、局部变量在哪。

类比：

| 概念 | 类比 |
|---|---|
| `FFrame` | 函数调用栈里的**一帧**（像调试器看到的 call stack 的一行） |
| `Node` | 当前正在执行的函数名 |
| `Object` | 谁在调用它 |
| `Code` | 接下来要执行的字节码 |

### 1.2 你这里没用到"帧"本身

注意：`FFrame::KismetExecutionMessage` 是**静态函数**（`Stack.h:234`）：

```cpp
COREUOBJECT_API static void KismetExecutionMessage(const TCHAR* Message, ELogVerbosity::Type Verbosity, FName WarningId = FName());
```

静态函数**不需要对象实例**，直接 `FFrame::` 调用。所以你这里并不是"拿到某个执行帧再打日志"，只是**借用了 `FFrame` 这个命名空间下的一个工具函数**。

> 为什么放在 `FFrame` 里？因为这个函数的设计初衷就是"报告脚本执行期的错误"——它和 `FFrame` 的职责（脚本执行上下文）相关。而它是静态的，所以纯 C++ 代码也能调用（你的 `GameplayTagStack.cpp` 就是纯 C++，没有蓝图帧在跑）。

---

## 二、KismetExecutionMessage 是干嘛的

### 2.1 引擎实现（`ScriptCore.cpp:611-676`）

这是引擎处理"脚本错误/警告"的**统一入口**，实现分四段：

**① 非 Shipping 构建里可能提升级别（第 613-631 行）**

```cpp
#if !UE_BUILD_SHIPPING
	// 命令行带 -FATALSCRIPTWARNINGS 时，把警告变成 Fatal 崩溃
	if (Verbosity <= ELogVerbosity::Warning && FParse::Param(FCommandLine::Get(), TEXT("FATALSCRIPTWARNINGS")))
	{
		Verbosity = ELogVerbosity::Fatal;
	}
	// 特定 WarningId 可以被提升为错误，或被抑制
	else if (Verbosity == ELogVerbosity::Warning && WarningId != FName())
	{
		if (FBlueprintSupport::ShouldTreatWarningAsError(WarningId))
			Verbosity = ELogVerbosity::Error;
		else if (FBlueprintSupport::ShouldSuppressWarning(WarningId))
			return;   // 直接不报
	}
#endif
```

**② 拼出脚本调用栈（第 633-661 行）**

```cpp
	TStringBuilder<4096> ScriptStack;
	// 错误/Fatal 会附上 "Script call stack:\n" + 完整脚本调用栈
	// 警告则看选项；拿不到栈时至少记下 "Script Msg called by: <对象名>"
```

这就是为什么它比 `UE_LOG` 有用——**报错时告诉你"是哪条蓝图链路调进来的"**。

**③ Fatal 直接崩（第 664-667 行）**

```cpp
	if (Verbosity == ELogVerbosity::Fatal)
	{
		UE_LOG(LogScriptCore, Fatal, TEXT("Script Msg: %s\n%s"), Message, *ScriptStack);
	}
```

**④ 其余走脚本异常处理器（第 671-674 行）**

```cpp
	else if (!LogScriptCore.IsSuppressed(Verbosity))
	{
		FScriptExceptionHandler::Get().HandleException(Verbosity, Message, *ScriptStack);
	}
```

**关键**：`FScriptExceptionHandler` 会把这个警告送进**编辑器的蓝图报错收集系统**——你在蓝图的"编译结果/消息日志"面板里能看到它，甚至会标红节点。

### 2.2 和 UE_LOG 的区别

| | `UE_LOG(LogCat, Warning, TEXT("..."))` | `FFrame::KismetExecutionMessage(...)` |
|---|---|---|
| 输出到 | 控制台 + 日志文件 | 日志 + **脚本异常处理器** |
| 脚本调用栈 | 不带 | **带**（`Script call stack`） |
| 编辑器蓝图面板 | 不显示 | **显示**，能定位到蓝图节点 |
| 命令行提升为错误 | 不支持 | `-FATALSCRIPTWARNINGS` 可提升 |
| 按 WarningId 抑制 | 不支持 | `FBlueprintSupport` 支持 |
| 适合场景 | 纯 C++ 内部日志 | **可能被蓝图调用的 API 的参数校验** |

### 2.3 为什么 `GameplayTagStack` 用它

`AddStack` / `RemoveStack` 这类函数很可能被蓝图调用（标签堆栈系统暴露给 GameplayAbility）。如果蓝图传进来一个无效标签：

- 用普通 `UE_LOG`：日志里飘过一行警告，策划可能根本没看到，或者看到了也不知道是哪条蓝图链路传的
- 用 `KismetExecutionMessage`：警告出现在**蓝图编译/运行面板**，还附带脚本调用栈，直接能定位到哪个节点传错了

---

## 三、ELogVerbosity 是什么

### 3.1 定义（`LogVerbosity.h:14-61`）

```cpp
// 定义日志系统详细级别的枚举
// 还定义了一些非级别的 hack 值，用来在指定日志行断点或设置颜色
namespace ELogVerbosity
{
	enum Type : uint8
	{
		NoLogging = 0,  // 未使用
		Fatal,          // 致命错误：打到控制台和日志文件，然后崩溃（即使禁用日志也崩）
		Error,          // 错误：打到控制台和日志文件；命令行工具和编辑器会收集并上报
		Warning,        // 警告：打到控制台和日志文件；编辑器会收集警告，警告也可被当成错误
		Display,        // 显示：打到控制台和日志文件
		Log,            // 日志：只写到日志文件（不打到控制台）
		Verbose,        // 详细：只有该类别开启 Verbose 时才写日志
		VeryVerbose,    // 非常详细：开启 VeryVerbose 时才写（否则会刷屏）
		...
	};
}
```

### 3.2 七级对照（从最严重到最啰嗦）

| 值 | 级别 | 后果 | 典型用途 |
|---|---|---|---|
| `Fatal` | 致命 | **打印并崩溃** | 绝不可能发生的状态 |
| `Error` | 错误 | 打印，编辑器收集上报 | 真出错，功能失效 |
| `Warning` | 警告 | 打印，编辑器收集（可视为错误） | 参数不对、有隐患但还能跑 |
| `Display` | 显示 | 控制台 + 日志 | 重要的运行信息 |
| `Log` | 日志 | 只进日志文件 | 一般调试信息 |
| `Verbose` | 详细 | 要开启对应类别才写 | 详细流程追踪 |
| `VeryVerbose` | 非常详细 | 要开 VeryVerbose 才写 | 逐帧/逐字节级别 |

**数值关系**：`Fatal=1, Error=2, Warning=3, Display=4, Log=5, Verbose=6, VeryVerbose=7`。**数值越小越严重**。所以引擎代码里的 `Verbosity <= ELogVerbosity::Warning` 意思是"警告或更严重"（Warning/Error/Fatal）。

### 3.3 你这里为什么用 Warning

```cpp
if (!Tag.IsValid())
{
	FFrame::KismetExecutionMessage(TEXT("An invalid tag was passed to AddStack"), ELogVerbosity::Warning);
	return;   // 打了警告就返回，不崩溃
}
```

- 传了无效标签是**调用方错了**，但函数还能安全退出（直接 return），不至于崩游戏
- 所以用 `Warning` 而不是 `Error`/`Fatal`
- 但也不能默默忽略——所以用警告让开发者看见

---

## 四、这一行完整拆解

```cpp
FFrame::KismetExecutionMessage(TEXT("An invalid tag was passed to AddStack"), ELogVerbosity::Warning);
```

| 部分 | 含义 |
|---|---|
| `FFrame::` | 调用 `FFrame` 类的静态函数，不需要实例 |
| `KismetExecutionMessage` | 引擎的脚本错误/警告报告入口 |
| `TEXT("An invalid tag was passed to AddStack")` | 消息内容（字符串字面量，按铁律保留英文原文） |
| `ELogVerbosity::Warning` | 级别 = 警告（第 3 严重级别，不崩溃但会记录） |
| 第三参数 `WarningId` | 没传，用默认值 `FName()`（空）——所以不走"按 ID 抑制/提升"逻辑 |

**中文意思**：「传给 AddStack 的标签是无效的」警告。

---

## 五、几个要记住的点

1. **`FFrame`**：表示"一次脚本执行帧"的结构体（当前函数、对象、字节码、局部变量）；这里只借用它的**静态**工具函数。
2. **`KismetExecutionMessage`**：脚本错误/警告的统一报告入口——带脚本调用栈、走脚本异常处理器、编辑器蓝图面板可见。
3. **比 `UE_LOG` 强的地方**：附带调用栈 + 编辑器能定位蓝图节点 + 命令行 `-FATALSCRIPTWARNINGS` 可提升为崩溃。
4. **`ELogVerbosity`**：日志级别枚举，`Fatal > Error > Warning > Display > Log > Verbose > VeryVerbose`（数值越小越严重）。
5. **这里选 `Warning`**：参数错了但能安全返回，不崩溃但要让人看见。
6. **为什么会蓝图调用**：`GameplayTagStackContainer` 是给技能/属性系统用的，蓝图会调它；所以参数校验用脚本级日志。

---

## 依据清单

**你的文件**
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\GameplayTagStack.cpp:6-7,25-32,66-70`（疑问处及另一处同类调用）

**Lyra 真实源码**
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\System\GameplayTagStack.cpp:20-26`（相同写法）

**引擎源码（5.4，与项目关联版本一致）**
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Runtime\CoreUObject\Public\UObject\Stack.h:132-147` —— `FFrame` 结构体定义与注释
- `Stack.h:234` —— `KismetExecutionMessage` 静态函数声明
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Runtime\CoreUObject\Private\UObject\ScriptCore.cpp:607-676` —— 完整实现（级别提升、调用栈、异常处理）
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Runtime\Core\Public\Logging\LogVerbosity.h:14-61` —— `ELogVerbosity` 全部级别
