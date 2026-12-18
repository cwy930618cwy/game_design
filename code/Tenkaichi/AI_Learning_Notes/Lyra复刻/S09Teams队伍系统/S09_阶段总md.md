# S09 — Teams 队伍系统 —— 阶段总 md

> **依据**：`E:\ue5\LyraStarterGame\Source\LyraGame\Teams\`（实查 **22 个文件**；其中 `LyraTeamAgentInterface.h/.cpp` 已在 **S06 第 22 轮**建完，剩 **20 个文件 / 10 轮**）
> **你新建目录**：`Source\LyraGame\Teams\`（**已存在**，S06 第 22 轮建过 `LyraTeamAgentInterface`）
> **阶段目标**：**队伍系统** —— 给玩家分队伍、按队伍查人、队伍显示数据（颜色 / 材质）、队伍标签栈。
> **本轮进度**：**10 轮全部完成**。用户 2026-12-17 明确授权「一次性把队伍的 md 写完、相关代码也写完」，
> 因此 02~10 轮的源码已由 AI 直接写入 `Source\LyraGame\Teams\`，并补齐两件套 md。
> **⚠️ 只出两件**（总 md + 复制文件 md），**不再出 json**（除非你单独说「看不懂，新建 json」）。

---

## 一、这个阶段解决什么问题（为什么）

🔑 **一句话比喻**：S08 决定「这一局玩什么」，S09 决定「**谁跟谁一队**」—— 一张队伍登记表（`ULyraTeamSubsystem`）+ 每队一份档案（`ALyraTeamInfoBase`）+ 一份外观（`ULyraTeamDisplayAsset`）。

```text
World
└─ ULyraTeamSubsystem（WorldSubsystem，世界级子系统）
   ├─ 队伍注册表：TeamId → ALyraTeamInfoBase*
   ├─ RegisterTeamInfo / UnregisterTeamInfo
   ├─ 查询：ChangeTeamForActor / FindTeamFromObject / DoesTeamExist ...
   └─ 广播：OnTeamChangedDelegate

每支队伍一份档案：
├─ ALyraTeamInfoBase（抽象基类，AInfo 派生，网络复制）
│   ├─ TeamId（int32，ReplicatedUsing=OnRep_TeamId）
│   ├─ TeamTags（FGameplayTagStackContainer，Replicated）
│   ├─ BeginPlay → TryRegisterWithTeamSubsystem
│   └─ EndPlay → UnregisterTeamInfo
├─ ALyraTeamPublicInfo（公开信息：显示资产 ULyraTeamDisplayAsset）
└─ ALyraTeamPrivateInfo（私有信息，仅服务器用）

外观：
├─ ULyraTeamDisplayAsset（颜色 / 材质 / 显示名）
└─ ULyraTeamStatics（静态工具函数：按队伍取颜色等）

创建与交互：
├─ ULyraTeamCreationComponent（挂在 GameState 上，建队伍）
├─ AsyncAction_ObserveTeam / AsyncAction_ObserveTeamColors（蓝图异步节点）
└─ ULyraTeamCheats（编辑器作弊命令）
```

---

## 二、10 个文件怎么分组（4 组，10 轮）

### 组 ① 队伍档案（3 轮）

| 轮 | 文件 | 行数 | 依赖 | 状态 |
|---|---|---|---|---|
| 01 | `Teams\LyraTeamInfoBase.h/.cpp` | 51 + 85 | GameFramework/Info.h + System/GameplayTagStack.h | ✅ 已发 / 已还原（用户敲的） |
| 02 | `Teams\LyraTeamPublicInfo.h/.cpp` | 35 + 38 | LyraTeamInfoBase.h | ✅ AI 已写源码 + md |
| 03 | `Teams\LyraTeamPrivateInfo.h/.cpp` | 18 + 13 | LyraTeamInfoBase.h | ✅ AI 已写源码 + md |

### 组 ② 外观与工具（2 轮）

| 轮 | 文件 | 行数 | 依赖 | 状态 |
|---|---|---|---|---|
| 04 | `Teams\LyraTeamDisplayAsset.h/.cpp` | 55 + 119 | Engine/DataAsset.h | ✅ AI 已写源码 + md |
| 05 | `Teams\LyraTeamStatics.h/.cpp` | 37 + 95 | LyraTeamDisplayAsset.h + LyraTeamSubsystem.h | ✅ AI 已写源码 + md |

### 组 ③ 队伍子系统（1 轮）

| 轮 | 文件 | 行数 | 依赖 | 状态 |
|---|---|---|---|---|
| 06 | `Teams\LyraTeamSubsystem.h/.cpp` | 147 + 405 | WorldSubsystem + LyraTeamInfoBase.h | ✅ AI 已写源码 + md |

### 组 ④ 创建、异步观察、作弊（4 轮）

| 轮 | 文件 | 行数 | 依赖 | 状态 |
|---|---|---|---|---|
| 07 | `Teams\LyraTeamCreationComponent.h/.cpp` | 64 + 190 | GameStateComponent + TeamSubsystem | ✅ AI 已写源码 + md |
| 08 | `Teams\AsyncAction_ObserveTeam.h/.cpp` | 51 + 72 | BlueprintAsyncActionBase + TeamSubsystem | ✅ AI 已写源码 + md |
| 09 | `Teams\AsyncAction_ObserveTeamColors.h/.cpp` | 55 + 109 | BlueprintAsyncActionBase + TeamDisplayAsset | ✅ AI 已写源码 + md |
| 10 | `Teams\LyraTeamCheats.h/.cpp` | 31 + 65 | LyraTeamSubsystem | ✅ AI 已写源码 + md |

> 📌 **`LyraTeamAgentInterface.h/.cpp` 已在 S06 第 22 轮讲完**（32 + 19 行），本轮不重复。

---

## 三、依赖分析（谁卡谁）

```text
组① 队伍档案（01 → 02 / 03）        ← 01 是基类
 └─ 组③ 队伍子系统（06）            ← 06 的 RegisterTeamInfo 接受 ALyraTeamInfoBase*
     ├─ 组④ 创建 / 异步 / 作弊（07~10）
     └─ 组② 外观与工具（04 → 05）    ← 05 要 04 与 06
```

| 悬空依赖 | 出现在 | 依赖谁 | 何时补上 |
|---|---|---|---|
| `System/GameplayTagStack.h` | 01 `.h` 第 6 行 | **S06 已建**（122 行） | ✅ 已有 |
| `Teams/LyraTeamSubsystem.h` | 01 `.cpp` 第 7 行 | **S09 第 06 轮** | 06 轮之后 |
| `LyraTeamDisplayAsset.h` | 02 / 04 / 05 | 04 轮 | 04 之后 |
| `LyraTeamAgentInterface.h` | 06 / 08 | **S06 第 22 轮已建** | ✅ 已有 |

> ⚠️ **S09 第 01 轮起就有一处悬空**：`Teams/LyraTeamSubsystem.h`（第 06 轮才建）→ 第 01 `.cpp` 现在编不过。
> ✅ `FGameplayTagStackContainer` 来自 S06 已建的 `System/GameplayTagStack.h`（122 行）。

---

## 四、怎么教（推进节奏）

1. **一轮一个文件（或一对 `.h/.cpp`）** —— 发完就停，等「下一步」。
2. **每轮两件**（总 md + 复制文件 md），**默认不生成 json**。
3. **验收前必做**：剔注释逐字比对，报 `codeOurs / codeEngine / diff`，`diff=0` 才推进。
4. **遇到悬空 include**：在该轮讲义里明说「本轮编译不过，等 SNN 补上」。
5. **写完每份 md 必跑围栏扫描** —— 关闭围栏行只能是纯 ` ``` `。

---

## 五、S09 会教到的关键概念

| # | 概念 | 首次出现 |
|---|---|---|
| 1 | `AInfo` 派生（信息 Actor，不移动） | 01 |
| 2 | `UCLASS(Abstract)` | 01 |
| 3 | `friend ULyraTeamCreationComponent`（友元类） | 01 |
| 4 | `FGameplayTagStackContainer`（标签栈，S06 已建） | 01 |
| 5 | `bReplicates` / `bAlwaysRelevant` / `NetPriority` | 01 |
| 6 | `COND_InitialOnly`（只复制一次） | 01 |
| 7 | `ULyraTeamPublicInfo` / `ULyraTeamPrivateInfo` | 02 / 03 |
| 8 | `ULyraTeamDisplayAsset`（队伍外观数据资产） | 04 |
| 9 | `ULyraTeamSubsystem`（WorldSubsystem） | 06 |
| 10 | `ULyraTeamCreationComponent`（建队伍） | 07 |
| 11 | `AsyncAction_ObserveTeam`（蓝图异步节点） | 08 |

---

## 六、进度追踪

| 组 | 轮次 | 文件数 | 状态 |
|---|---|---|---|
| ① 队伍档案 | 01~03 | 6 | ✅ 全部完成 |
| ② 外观与工具 | 04~05 | 4 | ✅ 全部完成 |
| ③ 队伍子系统 | 06 | 2 | ✅ 全部完成 |
| ④ 创建/异步/作弊 | 07~10 | 8 | ✅ 全部完成 |
| **合计** | **10 轮** | **20 个文件** | **10/10 全部完成** |

---

## 七、S09 产出的两件套清单

| 轮 | 总 md | 复制文件 md |
|---|---|---|
| 01 | `01_LyraTeamInfoBase_总md.md` | `01_LyraTeamInfoBase复制文件.md` |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\Teams\` 实查（22 个文件；`LyraTeamAgentInterface` 已在 S06 第 22 轮）
- `AI_Learning_Notes\Lyra复刻\01_复刻路线总纲.md:484-497`（S09 原始 10 条清单）
- `AI_Learning_Notes\Lyra复刻\01_复刻路线总纲.md:77`（S09 阶段表：22 文件，依赖 S06、S08）

---

**下一步**：第 01 轮等用户敲完 → 验收 → 第 02 轮 `Teams\LyraTeamPublicInfo.h` + `.cpp`。