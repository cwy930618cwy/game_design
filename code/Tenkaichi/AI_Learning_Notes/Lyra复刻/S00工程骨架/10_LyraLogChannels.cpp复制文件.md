# 10 — `LyraLogChannels.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\LyraLogChannels.cpp`（**40 行 / 33 代码行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\LyraLogChannels.cpp`
> **用法**：照着下面代码逐行敲。**注释在每行上方，敲的时候整行 `//` 注释都不要抄**。

---

## 完整代码

```cpp
// 引入本模块的日志频道头文件；4 个频道的声明和函数声明都在这里
#include "LyraLogChannels.h"
// 引入 Actor 头文件；Cast<AActor>、GetLocalRole()、UActorComponent 都需要它
#include "GameFramework/Actor.h"

// 定义日志频道 LogLyra；与头文件里的 DECLARE_LOG_CATEGORY_EXTERN 配对，真正创建变量
DEFINE_LOG_CATEGORY(LogLyra);
// 定义日志频道 LogLyraExperience；Experience 系统专用
DEFINE_LOG_CATEGORY(LogLyraExperience);
// 定义日志频道 LogLyraAbilitySystem；GAS 专用
DEFINE_LOG_CATEGORY(LogLyraAbilitySystem);
// 定义日志频道 LogLyraTeams；队伍系统专用
DEFINE_LOG_CATEGORY(LogLyraTeams);

// 实现工具函数：根据传入对象返回「Server」/「Client」/ 编辑器上下文 / 空标记
// 参数 ContextObject 来自头文件声明，默认 nullptr
FString GetClientServerContextString(UObject* ContextObject)
{
	// 局部变量：先假定没有网络角色
	ENetRole Role = ROLE_None;

	// 情况一：传进来的是 Actor，取它的本地角色
	if (AActor* Actor = Cast<AActor>(ContextObject))
	{
		// GetLocalRole：服务端是 ROLE_Authority，客户端是 AutonomousProxy / SimulatedProxy
		Role = Actor->GetLocalRole();
	}
	// 情况二：传进来的是组件，取它 Owner 的角色
	else if (UActorComponent* Component = Cast<UActorComponent>(ContextObject))
	{
		// GetOwnerRole：转发到 Owner Actor 的 GetLocalRole
		Role = Component->GetOwnerRole();
	}

	// 拿到了角色（不是 ROLE_None）才开始判断服务端/客户端
	if (Role != ROLE_None)
	{
		// ROLE_Authority 就是服务端；其余（AutonomousProxy / SimulatedProxy）都是客户端
		return (Role == ROLE_Authority) ? TEXT("Server") : TEXT("Client");
	}
	// 没拿到角色，但当前在编辑器里跑（PIE）
	else
	{
// 编辑器专属代码：打包后这段被预处理器整段剔除
#if WITH_EDITOR
		// GIsEditor：是否处于编辑器进程
		if (GIsEditor)
		{
			// 声明外部全局变量；引擎定义的 PIE 上下文串，形如 "[Client 1]" / "[Server]"
			extern ENGINE_API FString GPlayInEditorContextString;
			// 直接返回它
			return GPlayInEditorContextString;
		}
#endif
	}

	// 兜底：既没有网络角色，也不在编辑器 → 返回空标记
	return TEXT("[]");
}
```

---

## 本段新元素（只列首次出现）

- `DEFINE_LOG_CATEGORY` —— **定义**日志频道（与 `.h` 的 `DECLARE_LOG_CATEGORY_EXTERN` 配对），`LogMacros.h` 提供
- `ENetRole` —— 网络角色枚举：`ROLE_None` / `ROLE_Authority` / `ROLE_AutonomousProxy` / `ROLE_SimulatedProxy`
- `Cast<AActor>()` / `Cast<UActorComponent>()` —— UE 的运行时类型转换（失败返回 `nullptr`，不会崩）
- `GetLocalRole()` —— `AActor` 的成员函数，返回该 Actor 在本机的网络角色
- `GetOwnerRole()` —— `UActorComponent` 的成员函数，转发到 Owner Actor 的 `GetLocalRole()`
- `WITH_EDITOR` —— 引擎编译宏；编辑器构建为 1，打包（Game/Client/Server）为 0
- `GIsEditor` —— 引擎全局变量，标识当前是否在编辑器进程中
- `GPlayInEditorContextString` —— 引擎全局变量，PIE 时的上下文描述（`[Client 1]` 等），**仅编辑器存在**
- `ENGINE_API` —— 引擎模块的导出宏，告诉链接器这个符号来自 `Engine.dll`

---

## 逐段讲解

### 段 1：include（第 3~4 行）

```cpp
// 引入本模块的日志频道头文件；4 个频道的声明和函数声明都在这里
#include "LyraLogChannels.h"
// 引入 Actor 头文件；Cast<AActor>、GetLocalRole()、UActorComponent 都需要它
#include "GameFramework/Actor.h"
```

**include 顺序的两条规矩**：

| 规矩 | 原因 |
|---|---|
| **自己模块的头文件排第一** | 若它漏 include 了什么，会立刻在你的文件里暴露错误（而不是被别的 include 掩盖） |
| 引擎头文件排后面 | 按需 include，不拉进无关的大头文件 |

**为什么必须有 `GameFramework/Actor.h`**：

```
用了 Cast<AActor>(...)          → 需要 AActor 的完整继承链
用了 Actor->GetLocalRole()      → 需要该成员函数的声明
用了 UActorComponent*           → 由 Actor.h 间接引入（Actor 内含组件列表）
```

只写 `class AActor;` 前置声明**不够** —— `Cast<>` 需要 RTTI 信息、`->` 需要成员声明。

### 段 2：4 个 `DEFINE_LOG_CATEGORY`（第 6~9 行）

```cpp
// 定义日志频道 LogLyra；与头文件里的 DECLARE_LOG_CATEGORY_EXTERN 配对，真正创建变量
DEFINE_LOG_CATEGORY(LogLyra);
```

**声明 vs 定义**：

| 位置 | 宏 | 作用 | 类比 |
|---|---|---|---|
| `.h` | `DECLARE_LOG_CATEGORY_EXTERN(LogLyra, Log, All)` | 告诉编译器「有这么个变量，类型是 `FLogCategoryLogLyra`」 | 户口本登记 |
| `.cpp` | `DEFINE_LOG_CATEGORY(LogLyra)` | 真正分配内存、构造对象 | 本人到场 |

**只写声明不写定义会怎样**：

```
LNK2019: 无法解析的外部符号 "class FLogCategoryLogLyra LogLyra"
```

**4 个频道必须与 `.h` 里的 4 个声明一一对应**，顺序也一样。少一个 → 该频道链接失败；多一个 → 编译报「未声明」。

### 段 3：函数签名（第 11 行）

```cpp
// 实现工具函数：根据传入对象返回「Server」/「Client」/ 编辑器上下文 / 空标记
// 参数 ContextObject 来自头文件声明，默认 nullptr
FString GetClientServerContextString(UObject* ContextObject)
```

**注意：这里不能重复写默认值 `= nullptr`**。

| 位置 | 写法 |
|---|---|
| `.h`（声明） | `FString GetClientServerContextString(UObject* ContextObject = nullptr);` |
| `.cpp`（定义） | `FString GetClientServerContextString(UObject* ContextObject)` ← **不写默认值** |

C++ 规定：**默认参数只能在声明处写一次**。`.cpp` 再写一次 → 编译报错 `redefinition of default argument`。

### 段 4：三级类型判断（第 13~22 行）

```cpp
	// 局部变量：先假定没有网络角色
	ENetRole Role = ROLE_None;

	// 情况一：传进来的是 Actor，取它的本地角色
	if (AActor* Actor = Cast<AActor>(ContextObject))
	{
		// GetLocalRole：服务端是 ROLE_Authority，客户端是 AutonomousProxy / SimulatedProxy
		Role = Actor->GetLocalRole();
	}
	// 情况二：传进来的是组件，取它 Owner 的角色
	else if (UActorComponent* Component = Cast<UActorComponent>(ContextObject))
	{
		// GetOwnerRole：转发到 Owner Actor 的 GetLocalRole
		Role = Component->GetOwnerRole();
	}
```

**`if (AActor* Actor = Cast<AActor>(...))` 这种写法在干什么**：

```
① Cast<AActor>(ContextObject)  →  成功返回有效指针，失败返回 nullptr
② 把结果赋给 if 条件里的新变量 Actor
③ C++ 规则：非空指针 → 条件为 true → 进入分支，且 Actor 在分支内可用
④ 失败 → nullptr → 条件为 false → 跳到 else if
```

**为什么先判 Actor 再判组件**：

| 类型 | 有 `GetLocalRole()` 吗 | 说明 |
|---|---|---|
| `AActor` | ✅ 直接有 | 最直接的来源 |
| `UActorComponent` | ❌ 没有，但有 `GetOwnerRole()` | 转发到 Owner |
| 其他 `UObject`（如 `UWorld` / `UGameInstance`） | ❌ 两者都没有 | 落到编辑器分支或兜底 |

> ⚠️ **`UActorComponent` 不是 `AActor`**，所以 `Cast<AActor>` 对组件必定失败，会正确走到 `else if`。

### 段 5：服务端 / 客户端判定（第 24~27 行）

```cpp
	// 拿到了角色（不是 ROLE_None）才开始判断服务端/客户端
	if (Role != ROLE_None)
	{
		// ROLE_Authority 就是服务端；其余（AutonomousProxy / SimulatedProxy）都是客户端
		return (Role == ROLE_Authority) ? TEXT("Server") : TEXT("Client");
	}
```

**`ENetRole` 四个值**：

| 值 | 含义 | 谁有 |
|---|---|---|
| `ROLE_None` | 没有网络角色（纯客户端对象 / 未复制） | 任意 |
| `ROLE_Authority` | 权威端 = **服务端** | 服务端的 Actor |
| `ROLE_AutonomousProxy` | 自主代理 = **客户端自己控制的那个** | 客户端玩家自己的 Pawn |
| `ROLE_SimulatedProxy` | 模拟代理 = **客户端上别人控制的** | 客户端看到的其他玩家 |

所以判断逻辑很粗暴但正确：**只要不是 `ROLE_None`，就按「是不是 Authority」二分**。

> 📌 这个函数只区分 Server/Client，**不区分** AutonomousProxy 与 SimulatedProxy —— 对日志前缀来说够了。

### 段 6：编辑器分支（第 28~37 行）

```cpp
	// 没拿到角色，但当前在编辑器里跑（PIE）
	else
	{
// 编辑器专属代码：打包后这段被预处理器整段剔除
#if WITH_EDITOR
		// GIsEditor：是否处于编辑器进程
		if (GIsEditor)
		{
			// 声明外部全局变量；引擎定义的 PIE 上下文串，形如 "[Client 1]" / "[Server]"
			extern ENGINE_API FString GPlayInEditorContextString;
			// 直接返回它
			return GPlayInEditorContextString;
		}
#endif
	}
```

**三个关键点**：

| # | 点 | 说明 |
|---|---|---|
| 1 | `#if WITH_EDITOR` **顶格写** | 预处理器指令**不能缩进**？其实可以，但 Lyra 原文是顶格，**必须一比一照抄** |
| 2 | `extern ENGINE_API FString GPlayInEditorContextString;` **写在函数体内** | 这是「块作用域外部声明」—— 只在这个函数里可见，不污染全局 |
| 3 | 打包后（`WITH_EDITOR=0`） | 这整段被剔除，`else` 变成空块，直接走到最后的 `return TEXT("[]")` |

**`GPlayInEditorContextString` 长什么样**（引擎赋值处 `UnrealEngine.cpp`）：

```
PIE 单客户端：      "[Client 1]"
PIE 监听服务器：    "[Server]"
PIE 专用服务器：    "[Server]"
多个客户端：        "[Client 2]" 等
```

> 📌 所以日志里会看到 `LogLyraTeams: Warning: [Client 1] Team 1 assigned` 这种前缀。

### 段 7：兜底（第 39 行）

```cpp
	// 兜底：既没有网络角色，也不在编辑器 → 返回空标记
	return TEXT("[]");
```

什么时候会走到这里：

| 场景 | 原因 |
|---|---|
| 打包后的游戏里，传了 `nullptr` 或非 Actor/Component 的 UObject | `Role` 仍是 `ROLE_None`，且 `WITH_EDITOR=0` 整段被剔除 |
| 编辑器里传了 `nullptr`，且 `GIsEditor` 为 false（极少） | 同上 |

---

## 敲完自查

| 检查项 | 通过标准 |
|---|---|
| 文件路径 | `Source\LyraGame\LyraLogChannels.cpp` |
| include 数 | **2 个**：`"LyraLogChannels.h"` + `"GameFramework/Actor.h"` |
| include 顺序 | 自己模块的头文件**在前** |
| `DEFINE_LOG_CATEGORY` 数 | **4 个**，顺序 `LogLyra` / `LogLyraExperience` / `LogLyraAbilitySystem` / `LogLyraTeams` |
| 函数签名 | `FString GetClientServerContextString(UObject* ContextObject)`，**末尾没有 `= nullptr`** |
| `ENetRole` 初值 | `ROLE_None` |
| 分支顺序 | 先 `Cast<AActor>` → 再 `else if Cast<UActorComponent>` |
| `#if WITH_EDITOR` | **顶格写**，不缩进；`#endif` 也顶格 |
| `extern` 声明 | 在 `if (GIsEditor)` 块内，带 `ENGINE_API` |
| 兜底返回值 | `TEXT("[]")`（不是 `TEXT("")`） |
| 注释 | 所有 `//` 开头的行**全部删掉** |
| 代码行 | 剔注释后 **33 行**（含空行 12 行 = 40 − 7 注释行） |
| 缩进 | Tab |

> ⚠️ **`#if WITH_EDITOR` / `#endif` 必须顶格** —— Lyra 原文如此（第 30、36 行）。写成缩进虽然能编译，但违反一比一。

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\LyraLogChannels.cpp:1-40`（源全文 40 行）
- `E:\ue5\LyraStarterGame\Source\LyraGame\LyraLogChannels.cpp:3-4`（两个 include）
- `E:\ue5\LyraStarterGame\Source\LyraGame\LyraLogChannels.cpp:6-9`（4 个 `DEFINE_LOG_CATEGORY`）
- `E:\ue5\LyraStarterGame\Source\LyraGame\LyraLogChannels.cpp:11-40`（`GetClientServerContextString` 实现）
- `E:\ue5\LyraStarterGame\Source\LyraGame\LyraLogChannels.cpp:30,36`（`#if WITH_EDITOR` / `#endif` 顶格）
- `E:\ue5\LyraStarterGame\Source\LyraGame\LyraLogChannels.h:9-14`（对应的 4 个声明 + 函数声明）
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Runtime\Core\Public\Logging\LogMacros.h`（`DEFINE_LOG_CATEGORY` 宏）
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Runtime\Engine\Classes\Engine\EngineTypes.h`（`ENetRole` 枚举四个值）
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Runtime\Engine\Classes\GameFramework\Actor.h`（`GetLocalRole()`）
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Runtime\Engine\Classes\Components\ActorComponent.h`（`GetOwnerRole()`）