# 01 — `Teams\LyraTeamInfoBase.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Teams\LyraTeamInfoBase.h`（**51 行**）+ `.cpp`（**85 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Teams\LyraTeamInfoBase.h` + `.cpp`
> **⚠️ S09 第 1 轮**（目录 `Source\LyraGame\Teams\` 已存在 —— S06 第 22 轮建过 `LyraTeamAgentInterface`）。
> **⚠️ 全工程首次**：`AInfo` 派生、`UCLASS(Abstract)`（单独用）、`friend` 友元类、`namespace EEndPlayReason { enum Type : int; }`、`COND_InitialOnly`。
> ⚠️ **`.cpp` 第 7 行 `Teams/LyraTeamSubsystem.h` 悬空**（第 06 轮才建）→ 本轮 `.cpp` 现在编不过。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：**每支队伍一份「档案卡」** —— 放在场景里（Actor，能网络复制），上面写着「我是第几队」和「我身上带着哪些标签层级」。

```text
ALyraTeamInfoBase（AInfo 派生，UCLASS(Abstract) 抽象基类）
│
├─ TeamId   : int32（ReplicatedUsing=OnRep_TeamId，COND_InitialOnly 只复制一次）
├─ TeamTags : FGameplayTagStackContainer（Replicated，来自 S06 的 GameplayTagStack.h）
│
├─ BeginPlay()  → TryRegisterWithTeamSubsystem()
├─ EndPlay()    → TeamSubsystem->UnregisterTeamInfo(this)
├─ SetTeamId()  → 三个 check + 赋值 + 尝试注册（friend 给 TeamCreationComponent 用）
└─ OnRep_TeamId() → 客户端收到 TeamId 后尝试注册
```

**它是 S09 所有「队伍档案」的基类** —— 02 号 `ALyraTeamPublicInfo` 和 03 号 `ALyraTeamPrivateInfo` 都从它派生。

---

## 二、十二个要点

### ① `AInfo` 派生（`.h` 18）★

```cpp
class ALyraTeamInfoBase : public AInfo
```

- **全工程第一次继承 `AInfo`**（引擎的「不移动的信息 Actor」）
- `#include "GameFramework/Info.h"`
- 选用 AInfo 的原因：**要网络复制**（只有 Actor 能复制），但它不是场景里看得见的东西
- 类名带 **A** 前缀（`AActor` 派生）

### ② `UCLASS(Abstract)`（`.h` 17）★

| 轮 | 写法 |
|---|---|
| S08 10 | `UCLASS(Blueprintable, Abstract)` |
| **S09 01** | **`UCLASS(Abstract)`** —— 只有 Abstract |

### ③ `friend ULyraTeamCreationComponent;`（`.h` 43）★ 全工程首次

- 允许创建组件（第 07 轮）直接访问本类 **private 成员**（`SetTeamId`）
- **写法没有 `class` 关键字**；放在 `public:` 区（源项目原文）
- `.h` 第 12 行有前置声明 `class ULyraTeamCreationComponent;`

### ④ `namespace EEndPlayReason { enum Type : int; }`（`.h` 10）★ 全工程首次

- 前置声明 `EndPlay` 形参用的枚举（引擎定义在别处）
- 一行写完；对比 S08 09 号的 `enum class ECommonSessionOnlineMode : uint8;`（另一种风格）

### ⑤ `FGameplayTagStackContainer TeamTags`（`.h` 45~46）

```cpp
UPROPERTY(Replicated)
FGameplayTagStackContainer TeamTags;
```

- 来自 `System/GameplayTagStack.h`（**S06 已建**）
- 「标签 → 层数」的容器

### ⑥ `UPROPERTY(ReplicatedUsing=OnRep_TeamId)`（`.h` 49）

- 本轮 **`=` 两边无空格**
- 对比 S08 08 号的 `ReplicatedUsing = OnRep_RecorderPlayerState`（**有空格**）

### ⑦ 构造函数里 4 个网络字段（`.cpp` 17~20）

```cpp
bReplicates = true;
bAlwaysRelevant = true;
NetPriority = 3.0f;
SetReplicatingMovement(false);
```

- 第 4 个是**函数调用**（不是赋值）

### ⑧ `COND_InitialOnly`（`.cpp` 28）★ 全工程首次

```cpp
DOREPLIFETIME(ThisClass, TeamTags);
DOREPLIFETIME_CONDITION(ThisClass, TeamId, COND_InitialOnly);
```

对比 S08 08 号的 `COND_ReplayOnly`（只在回放时复制）。

### ⑨ `SetTeamId` 三个 check（`.cpp` 70~79）

```cpp
check(HasAuthority());
check(TeamId == INDEX_NONE);
check(NewTeamId != INDEX_NONE);
TeamId = NewTeamId;
TryRegisterWithTeamSubsystem();
```

### ⑩ `GetTeamId()` 内联在头里（`.h` 25）

```cpp
int32 GetTeamId() const { return TeamId; }
```

### ⑪ `EndPlay` 先判空再调（`.cpp` 42~47）

```cpp
ULyraTeamSubsystem* TeamSubsystem = GetWorld()->GetSubsystem<ULyraTeamSubsystem>();
if (TeamSubsystem) { TeamSubsystem->UnregisterTeamInfo(this); }
```

注释说明「EndPlay 可能发生在子系统已销毁的时机」。

### ⑫ `.cpp` 第 11 行前置声明 `class FLifetimeProperty;`

---

## 三、内部结构全景

```text
LyraTeamInfoBase.h（51 行 / 含注释 82 行）
├─ #pragma once（3）
├─ #include "GameFramework/Info.h"（5）
├─ #include "System/GameplayTagStack.h"（6）
├─ #include "LyraTeamInfoBase.generated.h"（8）
├─ namespace EEndPlayReason { enum Type : int; }（10）★
├─ 4 个前置声明（12~15）★ UObject / FFrame 用不到
├─ UCLASS(Abstract)（17）
├─ class ALyraTeamInfoBase : public AInfo（18~51）
│  ├─ GENERATED_BODY()（20）
│  ├─ public:（22）构造函数（23）+ GetTeamId 内联（25）
│  │  ├─ BeginPlay / EndPlay override（28~29）
│  ├─ protected:（32）RegisterWithTeamSubsystem / TryRegisterWithTeamSubsystem（33~34）
│  ├─ private:（36）SetTeamId（37）+ UFUNCTION OnRep_TeamId（39~40）
│  ├─ public:（42）friend（43）+ TeamTags（45~46）
│  └─ private:（48）ReplicatedUsing TeamId（49~50）
└─ };

LyraTeamInfoBase.cpp（85 行 / 含注释 124 行）
├─ #include "LyraTeamInfoBase.h"（3）
├─ #include "Engine/World.h"（5）
├─ #include "Net/UnrealNetwork.h"（6）
├─ #include "Teams/LyraTeamSubsystem.h"（7）★ 悬空
├─ UE_INLINE_GENERATED_CPP_BY_NAME（9）
├─ class FLifetimeProperty;（11）
├─ 构造函数（13~21）
├─ GetLifetimeReplicatedProps（23~29）
├─ BeginPlay（31~36）
├─ EndPlay（38~51）
├─ RegisterWithTeamSubsystem（53~56）
├─ TryRegisterWithTeamSubsystem（58~68）
├─ SetTeamId（70~79）
└─ OnRep_TeamId（81~84）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `GameFramework/Info.h` | `AInfo` 基类 | 引擎 | ✅ |
| `System/GameplayTagStack.h` | `FGameplayTagStackContainer` | **S06 已建**（122 行） | ✅ |
| `Engine/World.h` | `GetWorld()` | 引擎 | ✅ |
| `Net/UnrealNetwork.h` | `DOREPLIFETIME` | 引擎 | ✅ |
| `Teams/LyraTeamSubsystem.h` | `ULyraTeamSubsystem` | **S09 第 06 轮** | ⚠️ **悬空** |

> ⚠️ **`.cpp` 第 7 行无条件 include → 现在编不过**（等第 06 轮）。

---

## 五、怎么教（推进节奏）

1. **只出两件**（总 md + 复制文件 md），**无 json**。
2. ⚠️ `.h` 10 行 `namespace EEndPlayReason { enum Type : int; }` —— 一行写法。
3. ⚠️ `.h` 17 行 `UCLASS(Abstract)` —— 只有 Abstract。
4. ⚠️ `.h` 43 行 `friend ULyraTeamCreationComponent;` —— **无 class 关键字**。
5. ⚠️ `.h` 49 行 `ReplicatedUsing=OnRep_TeamId` —— `=` 两边**无空格**。
6. ⚠️ `.cpp` 17~20 行四个网络字段（第 4 个是函数调用）。
7. ⚠️ `.cpp` 28 行 `COND_InitialOnly`。
8. 敲完说「下一步」→ 剔注释逐字比对 → 发第 2 轮 `LyraTeamPublicInfo.h` + `.cpp`（35 + 38 行）。

---

## 六、本文件在项目里的位置

```text
现在：队伍档案的抽象基类（S09 的根）
往后：
├─ 02 LyraTeamPublicInfo（公开信息：显示资产）
├─ 03 LyraTeamPrivateInfo（私有信息）
├─ 06 LyraTeamSubsystem（接收 RegisterTeamInfo(this)）
└─ 07 LyraTeamCreationComponent（friend，调 SetTeamId）
```

---

**下一步**：第 2 轮 `Source\LyraGame\Teams\LyraTeamPublicInfo.h` + `.cpp`（35 + 38 行）。