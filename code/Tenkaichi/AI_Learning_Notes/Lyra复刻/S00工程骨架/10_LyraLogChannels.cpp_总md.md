# 10 — `Source/LyraGame/LyraLogChannels.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\LyraLogChannels.cpp`（**40 行 / 33 代码行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\LyraLogChannels.cpp`
> **⚠️ 本节不能独立编译** —— 整个 `LyraGame` 模块要等 S01~S05 插件就位（`Build.cs` 依赖 9 个插件模块）。

---

## 一、这个文件解决什么问题（为什么）

上一轮 `LyraLogChannels.h` 里的 4 个 `DECLARE_LOG_CATEGORY_EXTERN` 只是**声明**（「引擎，我有个叫 LogLyra 的频道」）。
声明不会真的创建那个变量 —— 必须在本文件里 `DEFINE_LOG_CATEGORY` **定义**，链接时才找得到符号。

另外上一轮还声明了一个工具函数 `GetClientServerContextString`，它的**函数体**也在这里。

**核心设计三点**：

1. **声明 / 定义分离** —— `.h` 里 `DECLARE_..._EXTERN`，`.cpp` 里 `DEFINE_LOG_CATEGORY`。多个 `.cpp` include 头文件不会重复定义。
2. **`GetClientServerContextString` 三级判断** —— 传 `AActor` 取 `GetLocalRole()` → 传 `UActorComponent` 取 `GetOwnerRole()` → 都不是且处于编辑器 PIE 时返回 `GPlayInEditorContextString`（形如 `[Client 1]`）→ 兜底返回 `"[]"`。
3. **`#if WITH_EDITOR` 包住编辑器分支** —— `GPlayInEditorContextString` 只在编辑器构建里存在，打包后这段被预处理器剔除。

🔑 一句话比喻：`.h` 是「户口本上登记了这个人」，`.cpp` 是「这个人真的到场」。缺 `.cpp` → 链接报 `unresolved external symbol "LogLyra"`。

---

## 二、内部结构全景

```
LyraLogChannels.cpp（40 行 / 33 代码行）
├─ 版权注释（1）                                  → 中文
├─ #include "LyraLogChannels.h"（3）               ← 自己模块的头文件永远排第一
├─ #include "GameFramework/Actor.h"（4）           ← Cast<AActor> / GetLocalRole 需要完整定义
├─ 4 个频道定义（6-9）
│  ├─ DEFINE_LOG_CATEGORY(LogLyra);
│  ├─ DEFINE_LOG_CATEGORY(LogLyraExperience);
│  ├─ DEFINE_LOG_CATEGORY(LogLyraAbilitySystem);
│  └─ DEFINE_LOG_CATEGORY(LogLyraTeams);
└─ FString GetClientServerContextString(UObject*)（11-40）
   ├─ ENetRole Role = ROLE_None;                （13）  局部变量，默认无角色
   ├─ if (AActor* Actor = Cast<AActor>(..))     （15-18）  Actor 路径：GetLocalRole()
   ├─ else if (UActorComponent* Comp = ..)      （19-22）  组件路径：GetOwnerRole()
   ├─ if (Role != ROLE_None)                    （24-27）  有角色 → "Server" / "Client"
   ├─ else { #if WITH_EDITOR ... }              （28-37）  无角色 + 编辑器 → GPlayInEditorContextString
   └─ return TEXT("[]");                        （39）    兜底
```

---

## 三、依赖分析

| 文件 | 依赖工程内类？ | 能否独立编译 | 需挂起？ |
|---|---|---|---|
| `LyraLogChannels.cpp` | ❌ 只依赖引擎 | ⚠️ 文件本身可以；模块整体等 S05 | 编译验收放到 S05 末 |

**关键依赖表**

| 依赖 | 作用 | 源码位置 |
|---|---|---|
| `LyraLogChannels.h` | 拿到 4 个频道的声明 + 函数声明 | 上一轮你敲的文件 |
| `GameFramework/Actor.h` | `AActor` 完整定义（`Cast<AActor>` / `GetLocalRole()`） | `Engine\Source\Runtime\Engine\Classes\GameFramework\Actor.h` |
| `ENetRole` | 网络角色枚举（`ROLE_None` / `ROLE_Authority` / `ROLE_AutonomousProxy` / `ROLE_SimulatedProxy`） | `Engine\Classes\Engine\EngineTypes.h` |
| `UActorComponent` | 组件基类，`GetOwnerRole()` 返回其 Owner 的 Role | `Engine\Classes\Components\ActorComponent.h` |
| `GPlayInEditorContextString` | PIE 上下文描述串（如 `[Client 1]`），**仅编辑器存在** | `Engine\Private\UnrealEngine.cpp` |

> ⚠️ **`GameFramework/Actor.h` 为什么必须 include**：`Cast<AActor>()` 需要知道 `AActor` 的继承关系与 `GetLocalRole()` 的声明；`UActorComponent` 则是通过 `Actor.h` 间接拿到的。

---

## 四、怎么教（推进节奏）

1. 本轮只教这一个文件：**两件套 = 本总 md + `10_LyraLogChannels.cpp复制文件.md`**。
2. 你新建 `Source\LyraGame\LyraLogChannels.cpp`，注释行不抄。
3. 敲完说「下一步」→ 我先验收（剔注释逐字比对，`diff=0` 才通过）→ 通过才发 11。
4. **本轮敲完仍然不能编译** —— 缺 `LyraGame.Build.cs` 的插件依赖（S01~S05）。这是设计好的。

---

**下一步**：`Source\LyraGame\LyraGameplayTags.h`（60 行，原生 GameplayTag 声明）。