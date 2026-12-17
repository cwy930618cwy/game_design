# S08 — Experience 系统（GameModes）—— 阶段总 md

> **依据**：`E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\`（实查 **20 个文件 / 10 轮**）
> **你新建目录**：`Source\LyraGame\GameModes\`
> **阶段目标**：**Experience 系统** —— Lyra 的「一局玩法」由 Experience 资产描述（要启用哪些 GameFeature 插件、动作、ActionSet、默认 Pawn 数据），由 `ULyraExperienceManagerComponent` 负责加载并广播。
> **本轮进度**：10 轮中 **已发 10 轮**（01~10 全部发完），**S08 讲义已收官**。
> **⚠️ 本轮起只出两件**（总 md + 复制文件 md），**不再出 json**（除非你单独说「看不懂，新建 json」）。

---

## 一、这个阶段解决什么问题（为什么）

🔑 **一句话比喻**：S07 已经把发动机、调度台、档案室装好；S08 装上的是**「剧本选择器」** —— 同一套引擎，换个 Experience 资产就变成「射击 / 占点 / 大逃杀」不同玩法。

```text
一局游戏怎么开始：

├─ 地图的 WorldSettings 上挂一个「默认 Experience」（ULyraExperienceDefinition 资产）
├─ ULyraExperienceManagerComponent（挂在 GameState 上）读到它
│   ├─ 读 GameFeaturesToEnable → 让 GameFeatureSubsystem 激活对应插件
│   ├─ 读 Actions（UGameFeatureAction*）→ 逐个 AddToWorld / OnGameInstanceInit ...
│   ├─ 读 ActionSets → 把多个 ExperienceActionSet 组合进来
│   └─ 每激活一个 Action 就广播进度 → 全完了广播「Experience 加载完毕」
│
└─ 玩家这边：
    ├─ AsyncAction_ExperienceReady 等待「Experience 加载完毕」
    ├─ ALyraGameMode 决定默认 Pawn / 出生点 / 会话
    └─ ALyraGameState 是 Experience 的宿主
```

---

## 二、10 个文件怎么分组（4 组，10 轮）

### 组 ① 数据资产（3 轮）

| 轮 | 文件 | 行数 | 依赖 | 状态 |
|---|---|---|---|---|
| 01 | `GameModes\LyraExperienceDefinition.h/.cpp` | 52 + 82 | Engine/DataAsset.h + GameFeatureAction.h | ✅ 已发 / 已验收 |
| 02 | `GameModes\LyraExperienceActionSet.h/.cpp` | 41 + 60 | GameFeatureActionSet.h | ✅ 已发 / 已验收 |
| 03 | `GameModes\LyraUserFacingExperienceDefinition.h/.cpp` | 75 + 50 | LyraExperienceDefinition.h | ✅ 已发 / 已验收（cpp 悬空 S21 回放） |

### 组 ② 加载器（2 轮）

| 轮 | 文件 | 行数 | 依赖 | 状态 |
|---|---|---|---|---|
| 04 | `GameModes\LyraExperienceManager.h/.cpp` | 31 + 54 | Subsystem.h + LyraExperienceDefinition.h | ✅ 已发 / 已验收 |
| 05 | `GameModes\LyraExperienceManagerComponent.h/.cpp` | 102 + 467 | 上述全部 + GameFeature 子系统 | ✅ 已发 / 已验收（cpp 悬空 S19 设置） |

### 组 ③ 等待与场地（2 轮）

| 轮 | 文件 | 行数 | 依赖 | 状态 |
|---|---|---|---|---|
| 06 | `GameModes\AsyncAction_ExperienceReady.h/.cpp` | 45 + 95 | UBlueprintAsyncActionBase + Component | ✅ 已发 / 已验收 |
| 07 | `GameModes\LyraWorldSettings.h/.cpp` | 43 + 54 | GameFramework/WorldSettings.h | ✅ 已发 / 已验收 |

### 组 ④ 游戏流程（3 轮）

| 轮 | 文件 | 行数 | 依赖 | 状态 |
|---|---|---|---|---|
| 08 | `GameModes\LyraGameState.h/.cpp` | 98 + 145 | ModularGameState.h + ExperienceManagerComponent | ✅ 已发 / 已验收 |
| 09 | `GameModes\LyraGameMode.h/.cpp` | 85 + 522 | LyraGameSession / LyraGameInstance / Experience | ✅ 已发 / 已验收（8 个悬空 include） |
| 10 | `GameModes\LyraBotCreationComponent.h/.cpp` | 63 + 182 | Component + LyraExperience | ✅ 已发，待还原（3 个悬空 include） |

---

## 三、依赖分析（谁卡谁）

```text
组① 数据资产（01 → 02 → 03）
 └─ 组② 加载器（04 → 05）        ← 05 要 01~03 的全部类型
     └─ 组③ 等待与场地（06 / 07） ← 06 要 05；07 要 01
         └─ 组④ 游戏流程（08 / 09 / 10）
```

| 悬空依赖 | 出现在 | 依赖谁 | 何时补上 |
|---|---|---|---|
| `LyraPawnData.h` | 01 `.h` 第 9 行前置声明 | **S06 第 5 轮已建** | ✅ 已有 |
| `Player/LyraPlayerController.h` | 09 / 10 | S12 | S12 |
| `LyraLocalPlayer.h` | 09 | S12 | S12 |
| `LyraGameplayTags.h` | 08 / 09 | **S00 已建** | ✅ |
| `AbilitySystem/LyraAbilitySystemComponent.h` | 08 `.cpp` 第 5 行 | S10 | S10 |
| `Player/LyraPlayerState.h` | 08 `.cpp` 第 10 行 | S12 | S12 |

---

## 四、怎么教（推进节奏）

1. **一轮一个文件（或一对 `.h/.cpp`）** —— 发完就停，等「下一步」。
2. **每轮两件**（总 md + 复制文件 md），**默认不生成 json**。
3. **验收前必做**：剔注释逐字比对，报 `codeOurs / codeEngine / diff`，`diff=0` 才推进。
4. **遇到悬空 include**：在该轮讲义里明说「本轮编译不过，等 SNN 补上」。
5. **写完每份 md 必跑围栏扫描** —— 关闭围栏行只能是纯 ` ``` `。

---

## 五、S08 会教到的关键概念

| # | 概念 | 首次出现 |
|---|---|---|
| 1 | `UPRIMARYDATAASSET` 数据资产 + `UCLASS(BlueprintType, Const)` | 01 |
| 2 | `EDataValidationResult` / `IsDataValid`（编辑器数据校验） | 01 |
| 3 | `UpdateAssetBundleData()`（编辑器捆绑数据） | 01 |
| 4 | `UGameFeatureAction`（GameFeature 动作基类） | 01 |
| 5 | `ULyraExperienceActionSet`（动作集合） | 02 |
| 6 | `ULyraExperienceManager`（UEngineSubsystem） | 04 |
| 7 | `ULyraExperienceManagerComponent`（GameStateComponent） | 05 |
| 8 | `UBlueprintAsyncActionBase`（蓝图异步节点） | 06 |
| 9 | `ALyraWorldSettings`（WorldSettings 子类） | 07 |
| 10 | `ALyraGameState` / `ALyraGameMode` | 08 / 09 |
| 11 | `ULyraBotCreationComponent` | 10 |

---

## 六、进度追踪

| 组 | 轮次 | 文件数 | 状态 |
|---|---|---|---|
| ① 数据资产 | 01~03 | 6 | ✅ 全部已发 / 已验收 |
| ② 加载器 | 04~05 | 4 | ✅ 全部已发 / 已验收 |
| ③ 等待与场地 | 06~07 | 4 | ✅ 全部已发 / 已验收 |
| ④ 游戏流程 | 08~10 | 6 | ✅ 09 已验收，10 已发（待还原） |
| **合计** | **10 轮** | **20 个文件** | **10/10 轮已发（S08 收官）** |

---

## 七、S08 产出的两件套清单

| 轮 | 总 md | 复制文件 md |
|---|---|---|
| 01 | `01_LyraExperienceDefinition_总md.md` | `01_LyraExperienceDefinition复制文件.md` |
| 02 | `02_LyraExperienceActionSet_总md.md` | `02_LyraExperienceActionSet复制文件.md` |
| 03 | `03_LyraUserFacingExperienceDefinition_总md.md` | `03_LyraUserFacingExperienceDefinition复制文件.md` |
| 04 | `04_LyraExperienceManager_总md.md` | `04_LyraExperienceManager复制文件.md` |
| 05 | `05_LyraExperienceManagerComponent_总md.md` | `05_LyraExperienceManagerComponent复制文件.md` |
| 06 | `06_AsyncAction_ExperienceReady_总md.md` | `06_AsyncAction_ExperienceReady复制文件.md` |
| 07 | `07_LyraWorldSettings_总md.md` | `07_LyraWorldSettings复制文件.md` |
| 08 | `08_LyraGameState_总md.md` | `08_LyraGameState复制文件.md` |
| 09 | `09_LyraGameMode_总md.md` | `09_LyraGameMode复制文件.md` |
| 10 | `10_LyraBotCreationComponent_总md.md` | `10_LyraBotCreationComponent复制文件.md` |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\` 实查（20 个文件 / 10 轮）
- `AI_Learning_Notes\Lyra复刻\01_复刻路线总纲.md:467-480`（S08 原始 10 条清单）
- `AI_Learning_Notes\Lyra复刻\01_复刻路线总纲.md:76`（S08 阶段表：20 文件，依赖 S07）

---

**下一步**：第 10 轮等用户敲完 → 验收 → **进入 S09 Teams**（阶段总 md 待建）。