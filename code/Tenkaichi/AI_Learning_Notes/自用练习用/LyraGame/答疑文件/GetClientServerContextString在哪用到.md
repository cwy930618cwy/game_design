# `GetClientServerContextString` 在哪用到

> 承接 `LyraLogChannels在哪用到.md`：那份讲日志频道的声明/定义/使用三段式，这份讲文件里那个**工具函数** `GetClientServerContextString()`。
> 一句话：**它是日志前缀生成器——返回 `"Server"` / `"Client"` / `"[Client 1]"`，让你在 PIE 同时开多个窗口时，看日志就知道这条是哪台机器打的。**

---

## 一、它是谁（声明 + 定义）

还原工程 `LyraLogChannels.h:23-25`（声明）：

```cpp
// 声明工具函数：返回「服务端 / 客户端」上下文标记字符串，用于日志前缀
// 参数 ContextObject 默认 nullptr；传 Actor 取它的 LocalRole，传 Component 取它 Owner 的 Role
LYRAGAME_API FString GetClientServerContextString(UObject* ContextObject = nullptr);
```

还原工程 `LyraLogChannels.cpp:17-55`（实现，已按中文注释还原）：

```cpp
FString GetClientServerContextString(UObject* ContextObject)
{
    ENetRole Role = ROLE_None;

    if (AActor* Actor = Cast<AActor>(ContextObject))          // 传 Actor
        Role = Actor->GetLocalRole();
    else if (UActorComponent* Component = Cast<UActorComponent>(ContextObject))  // 传组件
        Role = Component->GetOwnerRole();

    if (Role != ROLE_None)
        return (Role == ROLE_Authority) ? TEXT("Server") : TEXT("Client");   // :39
    else
    {
#if WITH_EDITOR
        if (GIsEditor)
        {
            extern ENGINE_API FString GPlayInEditorContextString;
            return GPlayInEditorContextString;    // PIE 时返回 "[Client 1]" 这种
        }
#endif
    }

    return TEXT("");   // 都不满足返回空串
}
```

返回值三种：

| 传入对象 | 返回 |
|---|---|
| Actor/Component，`GetLocalRole() == ROLE_Authority` | `"Server"` |
| Actor/Component，其他角色 | `"Client"` |
| 传 `nullptr`（或在编辑器且没拿到角色） | `GPlayInEditorContextString`（PIE 里形如 `"[Client 1]"` / `"[Server]"`） |

---

## 二、哪里用（权威源 5.6 共 2 个业务文件、3 处调用）

### ① 队伍系统（传 Actor）

`Teams\LyraTeamAgentInterface.cpp:19-24`：

```cpp
UObject* ThisObj = This.GetObject();
UE_LOG(LogLyraTeams, Verbose, TEXT("[%s] %s assigned team %d"),
    *GetClientServerContextString(ThisObj),   // ← 传 Actor
    *GetPathNameSafe(ThisObj), NewTeamIndex);
```

日志效果：`[Server] /Game/...PlayerState assigned team 1`——一眼看出是服务端在分配队伍。

### ②③ Experience 加载系统（传组件 `this`）

`GameModes\LyraExperienceManagerComponent.cpp:128-130`：

```cpp
UE_LOG(LogLyraExperience, Log, TEXT("EXPERIENCE: StartExperienceLoad(CurrentExperience = %s, %s)"),
    *CurrentExperience->GetPrimaryAssetId().ToString(),
    *GetClientServerContextString(this));   // ← this 是组件，取 Owner 的角色
```

以及 `:219-221`：

```cpp
UE_LOG(LogLyraExperience, Log, TEXT("EXPERIENCE: OnExperienceLoadComplete(CurrentExperience = %s, %s)"),
    *CurrentExperience->GetPrimaryAssetId().ToString(),
    *GetClientServerContextString(this));
```

`this` 是 `ULyraExperienceManagerComponent`（挂在 GameState 上的组件），函数内部走 `GetOwnerRole()` 分支。日志效果：`EXPERIENCE: StartExperienceLoad(..., Server)`。

---

## 三、为什么需要它（PIE 多窗口的痛点）

UE 的 PIE（Play In Editor）可以同时开**一个服务端 + 多个客户端窗口**，所有窗口的日志混在同一个 Output Log 里。如果没有上下文前缀，你看到：

```
LogLyraExperience: EXPERIENCE: StartExperienceLoad(...)
LogLyraExperience: EXPERIENCE: StartExperienceLoad(...)
LogLyraExperience: EXPERIENCE: StartExperienceLoad(...)
```

三条一模一样，分不清哪个是服务器、哪个是客户端 1、哪个是客户端 2。

加上 `GetClientServerContextString()` 之后：

```
EXPERIENCE: StartExperienceLoad(..., Server)
EXPERIENCE: StartExperienceLoad(..., Client)
EXPERIENCE: StartExperienceLoad(..., [Client 1])
```

调试网络同步问题时（比如"客户端加载到一半服务器那边什么状态"），这个前缀能省大量时间。

---

## 四、用法套路

```cpp
UE_LOG(某个日志频道, 级别, TEXT("... [%s] ..."), *GetClientServerContextString(传入对象));
```

- 传入对象：**Actor**（如 PlayerState）或**组件**（如 ExperienceManagerComponent）都行
- 传 `nullptr` 时用 PIE 的 `GPlayInEditorContextString`
- 记得前面加 `*` 解引用（`FString` → `TCHAR*`）

**注意**：这函数只是**手动拼字符串**的辅助工具，不是 UE 的自动日志前缀机制。想用它就得在每个 `UE_LOG` 里手写调用——Lyra 自己也只在 3 处用了，不是所有日志都带。

---

## 五、一句话记住

> `GetClientServerContextString` = **日志里的"我是谁"前缀**。
> 传 Actor 取 `GetLocalRole`，传组件取 `GetOwnerRole` → `"Server"` / `"Client"`；传 nullptr 在 PIE 里返回 `"[Client 1]"` 这种。
> 用在 `LyraTeamAgentInterface.cpp:23` 和 `LyraExperienceManagerComponent.cpp:130,221` 三处 `UE_LOG`，解决 PIE 多窗口日志分不清的问题。

---

## 依据清单

- 还原工程 `LyraLogChannels.h:23-25` —— 声明
- 还原工程 `LyraLogChannels.cpp:17-55` —— 实现（Actor/Component/nullptr 三种分支 + PIE 上下文）
- 权威源 5.6 `Teams\LyraTeamAgentInterface.cpp:19-24` —— 使用 1（传 Actor）
- 权威源 5.6 `GameModes\LyraExperienceManagerComponent.cpp:128-130,219-221` —— 使用 2、3（传组件）

**相关**：`LyraLogChannels在哪用到.md`（日志频道的声明/定义/使用三段式）、`InitState注册了谁触发.md`（Experience 系统的初始化链）
