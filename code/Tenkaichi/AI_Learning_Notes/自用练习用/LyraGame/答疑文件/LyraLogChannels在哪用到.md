# `LyraLogChannels.h` 在哪用到

> 疑问：`LyraLogChannels.h:1-25`（4 个日志频道声明 + 1 个工具函数），这文件在哪用到？
>
> **一句话**：它是**全项目打日志用的"公用频道表"**——declare 在 `.h`、define 在 `.cpp`、然后 12 个文件用 `UE_LOG(LogLyra...)` 打日志。

---

## 三段式：声明 → 定义 → 使用

### ① 声明（`.h:15-21`）

```cpp
DECLARE_LOG_CATEGORY_EXTERN(LogLyra, Log, All);              // 通用
DECLARE_LOG_CATEGORY_EXTERN(LogLyraExperience, Log, All);    // Experience 专用
DECLARE_LOG_CATEGORY_EXTERN(LogLyraAbilitySystem, Log, All); // GAS 专用
DECLARE_LOG_CATEGORY_EXTERN(LogLyraTeams, Log, All);         // 队伍专用
```

**只是告诉编译器"有这 4 个频道变量，定义在别处"**（`EXTERN` = 外部的）。放在 `.h` 里，谁 include 谁就能用。

### ② 定义（`.cpp:7-13`）

```cpp
DEFINE_LOG_CATEGORY(LogLyra);
DEFINE_LOG_CATEGORY(LogLyraExperience);
DEFINE_LOG_CATEGORY(LogLyraAbilitySystem);
DEFINE_LOG_CATEGORY(LogLyraTeams);
```

**这才真正创建变量**——和 `DECLARE_EXTERN` 配对，缺一个链接就报错。

### ③ 使用（12 个文件）

```cpp
// LyraGameMode.cpp:219 —— 用 Experience 频道
UE_LOG(LogLyraExperience, Error, TEXT("EXPERIENCE: Wanted to use %s but couldn't find it..."), ...);

// LyraGameMode.cpp:522 —— 用通用频道
UE_LOG(LogLyra, Error, TEXT("Game mode was unable to set PawnData..."), ...);
```

**这就是"用"**： anywhere 需要打日志，include 这个 `.h`，写 `UE_LOG(频道名, 级别, 内容)`。

---

## 四个频道分别谁在用（我查过）

| 频道 | 用在哪些文件 | 出现次数 |
|---|---|---|
| `LogLyra`（通用） | `LyraGameplayCueManager`、`LyraAssetManager`、`LyraGameMode`、`LyraAssetManagerStartupJob`、`LyraSystemStatics`、`LyraGameState`、`LyraGameplayTags` | 最多 |
| `LogLyraExperience` | `LyraGameMode`、`LyraExperienceManagerComponent`、`LyraWorldSettings` | 若干 |
| `LogLyraTeams` | `LyraTeamSubsystem`、`LyraTeamStatics`、`LyraTeamAgentInterface` | 若干 |
| `LogLyraAbilitySystem` | （声明了但本工程暂未用） | 0 |

**为什么要分频道**：在输出日志窗口可以按频道过滤——只想看 Experience 加载日志就筛 `LogLyraExperience`，不被别的刷屏。

---

## 那个工具函数在哪用

`GetClientServerContextString()`（`.h:25` 声明、`.cpp:17-59` 实现）——返回 `"Server"` / `"Client"` / `"[Client 1]"` 这种标记，放在日志前面让你知道**这条日志是服务端还是客户端打的**。

用在哪（查到的 3 处）：

```cpp
// LyraTeamAgentInterface.cpp:33
UE_LOG(LogLyraTeams, Verbose, TEXT("[%s] %s assigned team %d"),
    *GetClientServerContextString(ThisObj), ...);   // ← 日志前缀

// LyraExperienceManagerComponent.cpp:212, 353
UE_LOG(..., *GetClientServerContextString(this));
```

实现逻辑（`.cpp:17-59`）：传 Actor → 取 `GetLocalRole()`；传组件 → 取 Owner 的角色 → `ROLE_Authority` = Server，其余 = Client；编辑器里用 `GPlayInEditorContextString`（如 `[Client 1]`）。

---

## 一句话记住

> **`.h` 声明 4 个频道 → `.cpp` 定义它们 → 12 个文件用 `UE_LOG(LogLyra...)` 打日志。**
> 分频道是为了能过滤；`GetClientServerContextString` 给日志加"服务端/客户端"前缀。

---

## 依据清单

- `e:\ue5\game_design\code\Tenkaichi\Source\LyraGame\LyraLogChannels.h:15-25` —— 疑问处（声明 + 函数）
- 同目录 `.cpp:7-13,17-59` —— 定义 + 函数实现
- `GameModes\LyraGameMode.cpp:219,398,404,419,432,522,536,543,717,731` —— 10 处 `UE_LOG`
- `Teams\LyraTeamAgentInterface.cpp:33` —— 工具函数用法
- `GameModes\LyraExperienceManagerComponent.cpp:212,353` —— 工具函数用法
