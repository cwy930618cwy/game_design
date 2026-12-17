# S07 — 资产与实例 —— 阶段总 md

> **依据**：`E:\ue5\LyraStarterGame\Source\LyraGame\`（实查 **6 轮 / 12 个文件 / 1476 行**，分布于 `System` / `AbilitySystem`）
> **你新建目录**：`Source\LyraGame\System\`（**已存在**，S06 已建）
> **阶段目标**：**AssetManager + 引擎实例层** —— 让工程能「启动加载资产、进入空场景」。
> **本轮进度**：6 轮中 **已发 6 轮**（01~06 全部发完），**S07 讲义已收官**。
> **⚠️ 本轮起只出两件**（总 md + 复制文件 md），**不再出 json**。

---

## 一、这个阶段解决什么问题（为什么）

🔑 **一句话比喻**：S06 铺完了水电管道，S07 装上的是**总闸 + 配电箱 + 总控台**。

```text
S00 建了空模块：LyraGame.uplugin + 空 .cpp
S06 铺了纯数据与工具层（43 个文件）：数据结构、消息系统、接口
S07 装「开机总闸」：

├─ ① 启动加载流水线
│   ├─ FLyraAssetManagerStartupJob   —— 一个「工位」（任务描述 + 执行器）
│   └─ ULyraAssetManager             —— 总调度：排队跑工位、汇总进度
├─ ② 动画提示管理器
│   └─ ULyraGameplayCueManager       —— 决定 GameplayCue 资产怎么同步 / 异步加载
└─ ③ 引擎 / 会话 / 实例三件
    ├─ ULyraGameEngine               —— 引擎层（可做资源加载策略）
    ├─ ALyraGameSession              —— 会话层（登录 / 开局 / 结束钩子）
    └─ ULyraGameInstance             —— 实例层（跨关卡的全局生命周期）
```

**为什么必须先有它**：

```text
S08 Experience 系的 LyraGameMode / LyraGameState 全都要调 ULyraAssetManager
S12 Player 的 LyraPlayerController 要 ULyraGameInstance 提供
S06 的 LyraGameData.cpp 有 6 行临时注释（等 LyraAssetManager.h 补上才恢复）
```

---

## 二、12 个文件怎么分组（3 组，6 轮）

### 组 ① 启动加载流水线（2 个文件 / 2 轮）

| 轮 | 文件 | 行数 | 依赖 | 状态 |
|---|---|---|---|---|
| 01 | `System\LyraAssetManagerStartupJob.h/.cpp` | 46 + 25 | Engine/StreamableManager.h + LyraLogChannels.h | ✅ 已发 / 已验收 |
| 03 | `System\LyraAssetManager.h/.cpp` | 171 + 273 | 01 + 02 + S06 的 GameData / PawnData | ✅ 已发 / 已验收 |

**这一组的特点**：
- 01 号是「一个工位」的描述 + 执行器（纯 C++ struct，不是 USTRUCT）。
- 03 号是「总调度」：`StartInitialLoading()` 里把一组 StartupJob 排队跑完，每跑完一个就上报进度。
- 01 → 03 是**严格递进**：03 的 `.cpp` 要 `#include "System/LyraAssetManagerStartupJob.h"` 并调 `DoJob()`。

```text
启动加载全景（03 号之后就能看懂）：

    ULyraAssetManager::StartInitialLoading()
              │
              ▼
    DoAllStartupJobs()
       ├─ 累加所有 JobWeight → 总权重
       ├─ 遍历 StartupJobs：
       │    ├─ StartupJob.SubstepProgressDelegate.BindLambda(...)   ← 绑进度回调
       │    ├─ StartupJob.DoJob()                                    ← 执行
       │    └─ SubstepProgressDelegate.Unbind()
       └─ 每完成一个 → UpdateInitialGameContentLoadPercent(进度)
              │
              ▼
    SCOPED_BOOT_TIMING("...") 打日志 + LoadingScreen 进度条
```

---

### 组 ② GameplayCue 管理器（2 个文件 / 1 轮）

| 轮 | 文件 | 行数 | 依赖 | 状态 |
|---|---|---|---|---|
| 02 | `AbilitySystem\LyraGameplayCueManager.h/.cpp` | 79 + 406 | GameplayAbilities 模块（GameplayCueManager.h） | ✅ 已发 / 已验收 |

**这一组的特点**：
- **S07 里最大的一份**（406 行 `.cpp`）—— 本阶段最重的一轮。
- 它继承 UE 的 `UGameplayCueManager`，重写了「什么时候同步加载、什么时候异步加载」的策略。
- `.cpp` 里大量使用异步加载回调、垃圾回收回调、`TWeakObjectPtr`。

---

### 组 ③ 引擎 / 会话 / 实例三件（6 个文件 / 3 轮）

| 轮 | 文件 | 行数 | 依赖 | 状态 |
|---|---|---|---|---|
| 04 | `System\LyraGameEngine.h/.cpp` | 25 + 19 | Engine/GameEngine.h | ✅ 已发 / 已验收 |
| 05 | `System\LyraGameSession.h/.cpp` | 28 + 28 | GameFramework/GameSession.h | ✅ 已发 / 已验收 |
| 06 | `System\LyraGameInstance.h/.cpp` | 38 + 338 | CommonGame 插件 + CommonUser 插件 + DTLS 插件 + **S12 玩家类** | ✅ 已发，待还原 |

**这一组的特点**：
- 04 / 05 是「最小重写」：`ULyraGameEngine` 只重写 `Init`，`ALyraGameSession` 只重写几个会话钩子。各不到 30 行代码，`.cpp` 更是只有 include + `UE_INLINE_GENERATED_CPP_BY_NAME`。
- 06 是「大块头」：338 行 `.cpp`，跨 3 个插件（CommonGame / CommonUser / DTLSHandlerComponent）。
- 04 与 05 互不依赖，可以并行；06 必须先等 S12 的 `LyraPlayerController` / `LyraLocalPlayer` 建好。

---

## 三、依赖分析（谁卡谁）

```text
组① 启动加载流水线（01 → 03）
 └─ 组② GameplayCue 管理器（02）    ← 03 的 .cpp 要 include 它
     └─ 组③ 引擎/会话/实例（04 / 05 / 06）
         └─ 06 卡 S12（LyraPlayerController.h / LyraLocalPlayer.h）
```

| 悬空依赖 | 出现在 | 依赖谁 | 何时补上 |
|---|---|---|---|
| `Player/LyraPlayerController.h` | 06 `LyraGameInstance.cpp` | S12 | S12 |
| `Player/LyraLocalPlayer.h` | 06 `LyraGameInstance.cpp` | S12 | S12 |
| `CommonGameInstance.h` | 06 `.h` | 插件 CommonGame | ✅ Build.cs 已有 |
| `CommonSessionSubsystem.h` / `CommonUserSubsystem.h` | 06 `.cpp` | 插件 CommonUser | ✅ Build.cs 已有 |
| `DTLSCertStore.h` / `DTLSHandlerComponent.h` | 06 `.cpp` | 插件 DTLSHandlerComponent | ✅ uproject + Build.cs 已有 |
| `AbilitySystemGlobals.h` / `GameplayCueManager.h` | 02、03 | 引擎模块 GameplayAbilities | ✅ Build.cs 已有 |

> ⚠️ **S07 第 1~5 轮全部可编**；**第 6 轮**（`LyraGameInstance.cpp`）要等 **S12** 的 Player 类建完才能编过 —— 属路线刻意的渐进式偏差。
> ⚠️ **S07 第 3 轮建完 `LyraAssetManager.h` 后，S06 的 `LyraGameData.cpp` 有 6 行临时注释可以恢复**（见 `编译通过临时注释\临时注释清单.md` 第一节）。

---

## 四、阶段里程碑（敲完 6 轮该看到什么）

| 检查项 | 通过标准 |
|---|---|
| 目录 | `Source\LyraGame\System\` 复用 S06 已建；无需新建目录 |
| 文件数 | `System\` 新增 8 个 + `AbilitySystem\` 新增 2 个 = **12 个 `.h/.cpp`** |
| 两件套 | 每轮 **2 份**（总 md + 复制文件 md），共 6 轮 = **12 份产物**（`.h/.cpp` 同轮合并） |
| 可编译性 | 01~05 可编；06 需等 S12 |
| 临时注释恢复 | 03 轮建完后恢复 `LyraGameData.cpp` 6 行 |
| 启动链路 | `ULyraAssetManager::Get()` 能取到单例 + 能跑完 startup jobs |

---

## 五、怎么教（推进节奏）

1. **一轮一个文件（或一对 `.h/.cpp`）** —— 发完就停，等「下一步」。
2. **每轮两件**（**不再出 json**）：
   - `NN_<文件名>_总md.md`（为什么 / 结构树 / 依赖 / 节奏）
   - `NN_<文件名>复制文件.md`（完整代码 + 每行上方中文注释 + 本段新元素 + 自查表）
3. **验收前必做**：剔注释逐字比对，报 `codeOurs / codeEngine / diff`，`diff=0` 才推进。
4. **遇到悬空 include**：在该轮讲义里明说「本轮编译不过，等 SNN 补上」，不让用户自己猜。
5. **写完每份 md 必跑围栏扫描** —— 关闭围栏行只能是纯 ` ``` `。

---

## 六、S07 会教到的关键概念

| # | 概念 | 首次出现 |
|---|---|---|
| 1 | `DECLARE_DELEGATE_OneParam`（普通单播委托） | 01 |
| 2 | `TFunction`（std::function 的 UE 版） | 01 |
| 3 | `mutable` 成员（在 const 函数里改） | 01 |
| 4 | `TSharedPtr`（可空） vs `TSharedRef`（不可空） | 01 |
| 5 | `FStreamableHandle` / 异步加载回调 | 01、02 |
| 6 | `UGameplayCueManager` 子类 + 加载策略重写 | 02 |
| 7 | `UAssetManager` 单例 + `StartInitialLoading()` | 03 |
| 8 | `SCOPED_BOOT_TIMING` + `FScopedSlowTask` | 03 |
| 9 | `UGameEngine` 子类重写 `Init` | 04 |
| 10 | `AGameSession` 子类（登录 / 开局 / 结束钩子） | 05 |
| 11 | `UCommonGameInstance` 子类 + 用户系统回调 | 06 |
| 12 | DTLS 加密（`DTLSCertStore` / `DTLSHandlerComponent`） | 06 |

---

## 七、进度追踪

| 组 | 轮次 | 文件数 | 状态 |
|---|---|---|---|
| ① 启动加载流水线 | 01、03 | 4 | ⬜ 01 已发（待还原），03 未发 |
| ② GameplayCue 管理器 | 02 | 2 | ⬜ 0/1 轮 |
| ③ 引擎/会话/实例 | 04~06 | 6 | ⬜ 0/3 轮 |
| **合计** | **6 轮** | **12 个文件** | **1/6 轮已发** |

---

## 八、S07 产出的两件套清单

| 轮 | 总 md | 复制文件 md |
|---|---|---|
| 01 | `01_LyraAssetManagerStartupJob_总md.md` | `01_LyraAssetManagerStartupJob复制文件.md` |
| 02 | `02_LyraGameplayCueManager_总md.md` | `02_LyraGameplayCueManager复制文件.md` |
| 03 | `03_LyraAssetManager_总md.md` | `03_LyraAssetManager复制文件.md` |
| 04 | `04_LyraGameEngine_总md.md` | `04_LyraGameEngine复制文件.md` |
| 05 | `05_LyraGameSession_总md.md` | `05_LyraGameSession复制文件.md` |
| 06 | `06_LyraGameInstance_总md.md` | `06_LyraGameInstance复制文件.md` |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\` 实查（12 个文件 / 1476 行）
- `AI_Learning_Notes\Lyra复刻\01_复刻路线总纲.md:454-463`（S07 原始 6 条清单）
- `AI_Learning_Notes\Lyra复刻\01_复刻路线总纲.md:75`（S07 阶段表：12 轮，依赖 S03、S06）
- `Source\LyraGame\LyraGame.Build.cs`（公共依赖含 GameplayAbilities / GameplayTags，私有依赖含 CommonGame / CommonUser / DTLSHandlerComponent）
- `Tenkaichi.uproject`（已启用 CommonGame / CommonUser / DTLSHandlerComponent 等插件）

---

**下一步**：第 01 轮等用户敲完 → 验收 → 第 02 轮 `Source\LyraGame\AbilitySystem\LyraGameplayCueManager.h` + `.cpp`（79 + 406 行，`UGameplayCueManager` 子类，S07 最重的一轮）。