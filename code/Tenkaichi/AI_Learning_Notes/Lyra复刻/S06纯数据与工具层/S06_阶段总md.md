# S06 — 纯数据与工具层 —— 阶段总 md

> **依据**：`E:\ue5\LyraStarterGame\Source\LyraGame\`（实查 **43 个文件 / 2205 行**，分布于 `Physics` / `System` / `Character` / `Messages` / `AbilitySystem` / `Interaction` / `Teams` / `Camera` / `Cosmetics` / `Performance` / `UI`）
> **你新建目录**：`Source\LyraGame\{Physics, System, Character, Messages, AbilitySystem, Interaction, Teams, Camera, Cosmetics, Performance, UI}`
> **阶段目标**：**主模块首次可编译** —— S00 建的 `LyraGame` 空模块，加上 S06 这 43 个文件后，第一次能真正编过。
> **本轮进度**：28 轮中 **已发 8 轮**（01~08），剩 20 轮。

---

## 一、这个阶段解决什么问题（为什么）

🔑 **一句话比喻**：S06 是**整栋楼的水电管道**——看不见摸不着，但后面 S07~S23 的每一面墙都得从这里接线。

```text
S00 建了空模块：LyraGame.uplugin + 空 .cpp → 能启动，但什么都没有
S01~S05 装了 11 个插件：CommonGame / GameSettings / ...
S06 铺基础设施：
├─ 一个碰撞通道宏（LyraCollisionChannels.h）
├─ 两个 FastArray 增量复制结构体（GameplayTagStack）
├─ 三个「全局数据资产」基类（LyraGameData / LyraPawnData / PhysicalMaterialWithTags）
├─ 两个蓝图函数库（LyraActorUtilities / LyraSystemStatics / LyraDevelopmentStatics）
├─ 一套消息系统（Messages\ 9 个文件）
├─ 一组 GAS 接口（LyraAbilitySourceInterface / LyraTaggedActor）
├─ 一组交互接口（Interaction\ 5 个文件）
└─ 零散的类型定义（Teams / Camera / Cosmetics / Performance / UI）
```

**为什么必须先有它**：
后面 S07 的 `ULyraAssetManager` 要 `#include "LyraGameData.h"`、S10 的 ASC 要 `#include "LyraAbilitySourceInterface.h"`、S16 的交互要 `#include "IInteractableTarget.h"` —— 缺一个都编不过。

---

## 二、43 个文件怎么分组（6 组，按依赖深度）

### 组 ① 零依赖类型层（11 个文件 / 6 轮）

| 轮 | 文件 | 行数 | 依赖 | 状态 |
|---|---|---|---|---|
| 01 | `Physics\LyraCollisionChannels.h` | 24 | 无（纯宏） | ✅ 已发 + 已还原 |
| 02 | `Physics\PhysicalMaterialWithTags.h/.cpp` | 42 + 15 | 引擎物理材质 | ✅ 已发 + 已还原 |
| 03 | `System\GameplayTagStack.h/.cpp` | 122 + 135 | GameplayTags | ✅ 已发 + 已还原 |
| 04 | `System\LyraGameData.h/.cpp` | 42 + 15 | GameplayAbilities | ✅ 已发 + 已还原 |
| 05 | `Character\LyraPawnData.h/.cpp` | 52 + 14 | 6 个前置声明 | ✅ 已发 + 已还原 |
| 06 | `System\LyraActorUtilities.h/.cpp` | 43 + 41 | BlueprintFunctionLibrary | ✅ 已发 + 已还原 |

**这一组的特点**：全部是「结构体 / 枚举 / 蓝图函数库」，没有任何引擎子系统的运行时依赖。敲完 6 轮就能把 `LyraGame` 模块从 0 条 include 变成 12 条 include。

---

### 组 ② 工具函数层（4 个文件 / 2 轮）

| 轮 | 文件 | 行数 | 依赖 | 状态 |
|---|---|---|---|---|
| 07 | `System\LyraSystemStatics.h/.cpp` | 49 + 112 | AssetManager / MeshComponent / LyraLogChannels | ✅ 已发 + 已还原（临时注释 4 处，见临时注释清单） |
| 08 | `System\LyraDevelopmentStatics.h/.cpp` | 53 + 200 | AssetRegistry / LyraDeveloperSettings | ✅ 已发 8 轮三件套，等用户敲 |

**这一组的特点**：
- 都是 `UBlueprintFunctionLibrary` 子类，但比 06 号复杂得多 —— 09 号开始用**模板方法**（`FindClassByShortName<T>`），10 号开始用 **AssetRegistry 遍历全工程蓝图**。
- ⚠️ `LyraSystemStatics.cpp` 引用了 `LyraLogChannels.h`（S00 已建 ✅）与 `LyraUserFacingExperienceDefinition.h`（**S08 才建**）→ 本轮会编译不过，属预期。
- ⚠️ `LyraDevelopmentStatics.cpp` 引用了 `LyraDeveloperSettings.h`（**S21 才建**）→ 同样编译不过。

---

### 组 ③ 消息系统（9 个文件 / 5 轮）

| 轮 | 文件 | 行数 | 依赖 | 状态 |
|---|---|---|---|---|
| 09 | `Messages\LyraVerbMessage.h` | 39 | GameplayTags | ⬜ |
| 10 | `Messages\LyraNotificationMessage.h/.cpp` | 40 + 9 | NativeGameplayTags | ⬜ |
| 11 | `Messages\LyraVerbMessageHelpers.h/.cpp` | 35 + 97 | **S01 GameplayMessageRouter** | ⬜ |
| 12 | `Messages\LyraVerbMessageReplication.h/.cpp` | 87 + 60 | S01 + FastArraySerializer | ⬜ |
| 13 | `Messages\GameplayMessageProcessor.h/.cpp` | 43 + 57 | S01 + ActorComponent | ⬜ |

**这一组的特点**：
- 09 → 10 → 11 → 12 → 13 是**严格递进**的依赖链，一轮都不能跳。
- 09 号 `FLyraVerbMessage` 是整个消息系统的**数据契约**：「谁 对 谁 做了什么（带多少、带什么标签）」。
- 11 号是**唯一依赖插件的一轮** —— 它的 `.cpp` 要 `#include "GameFramework/GameplayMessageSubsystem.h"`，这个头在 S01 建的 `GameplayMessageRouter` 插件里。

```text
数据流全景（13 号之后就能看懂了）：

  服务端                         网络                         客户端
┌──────────────┐          ┌──────────────┐          ┌──────────────┐
│ 12 Replication│──复制──▶│  FastArray   │──回调──▶│ 12 Replication│
│  .AddMessage  │          │  增量同步     │          │  广播给子系统  │
└──────┬───────┘          └──────────────┘          └──────┬───────┘
       │                                                    │
       ▼                                                    ▼
┌──────────────────────────────────────────────────────────────────┐
│ 11 VerbMessageHelpers  ←→  S01 GameplayMessageSubsystem（发布/订阅）│
└──────────────────────────────────────────────────────────────────┘
       ▲                                                    │
       │                                                    ▼
┌──────┴───────┐                                   ┌────────┴────────┐
│ 09 VerbMessage│                                   │ 13 Processor     │
│ （数据契约）   │                                   │ （组件，自动订阅） │
└──────────────┘                                   └─────────────────┘
```

---

### 组 ④ GAS 前置接口（3 个文件 / 3 轮）

| 轮 | 文件 | 行数 | 依赖 | 状态 |
|---|---|---|---|---|
| 14 | `AbilitySystem\Abilities\LyraAbilitySimpleFailureMessage.h` | 27 | GameplayTags | ⬜ |
| 15 | `AbilitySystem\LyraAbilitySourceInterface.h/.cpp` | 36 + 10 | UObject/Interface.h | ⬜ |
| 16 | `AbilitySystem\LyraTaggedActor.h/.cpp` | 36 + 30 | AActor + GameplayTagAssetInterface | ⬜ |

**这一组的特点**：
- 都是「S10 GAS 核心要用的前置件」，但本身零 GAS 运行时依赖。
- 15 号是**纯接口**（`UINTERFACE` + `I` 前缀类），教 `GENERATED_UINTERFACE_BODY` 与 `GENERATED_IINTERFACE_BODY` 的区别。
- 16 号是第一个**非 UObject 的 AActor 子类**，教 `IGameplayTagAssetInterface` 怎么让 Actor 拥有标签。

---

### 组 ⑤ 交互系统接口（5 个文件 / 5 轮）

| 轮 | 文件 | 行数 | 依赖 | 状态 |
|---|---|---|---|---|
| 17 | `Interaction\InteractionOption.h` | 82 | GameplayAbility | ⬜ |
| 18 | `Interaction\InteractionQuery.h` | 28 | GameplayAbility | ⬜ |
| 19 | `Interaction\IInteractableTarget.h` | 51 | InteractionOption | ⬜ |
| 20 | `Interaction\IInteractionInstigator.h` | 31 | InteractionOption | ⬜ |
| 21 | `Interaction\LyraInteractionDurationMessage.h` | 24 | GameplayTags | ⬜ |

**这一组的特点**：
- 17 → 18 → 19 → 20 内部有依赖（19/20 都 include 17）。
- 17 号 `FInteractionOption` 是**最重的纯数据结构**：同时含 `TScriptInterface`、`TSubclassOf`、`TObjectPtr`、`TSoftClassPtr`、`FText` 五种成员类型，还自带三个重载运算符。
- 19/20 是**一对互补接口**：19 是「我是可交互物」，20 是「我能决定该交互哪个」。

---

### 组 ⑥ 零散类型定义（9 个文件 / 7 轮）

| 轮 | 文件 | 行数 | 依赖 | 状态 |
|---|---|---|---|---|
| 22 | `Teams\LyraTeamAgentInterface.h/.cpp` | 46 + 28 | GenericTeamAgentInterface | ⬜ |
| 23 | `Camera\LyraCameraAssistInterface.h` | 41 | UObject/Interface.h | ⬜ |
| 24 | `Camera\LyraPenetrationAvoidanceFeeler.h` | 66 | 无 | ⬜ |
| 25 | `Cosmetics\LyraCharacterPartTypes.h` | 77 | AActor | ⬜ |
| 26 | `Cosmetics\LyraCosmeticAnimationTypes.h/.cpp` | 82 + 35 | GameplayTags + SubclassOf | ⬜ |
| 27 | `Performance\LyraPerformanceStatTypes.h` | 86 | EnumRange | ⬜ |
| 28 | `UI\IndicatorSystem\IActorIndicatorWidget.h` | 30 | UObject/Interface.h | ⬜ |

**这一组的特点**：
- 全是「后面某个子系统要用、但本身零运行时逻辑」的类型定义。
- 22 号带 `.cpp`（`ConditionalBroadcastTeamChanged` 的实现），是 S09 Teams 系统的地基。
- 27 号是**唯一用 `EnumRange` 的**：两个 UENUM 都要被引擎的「全范围遍历」识别，靠 `ENUM_RANGE_BY_COUNT` 宏。

---

## 三、依赖分析（谁卡谁）

```text
组① 零依赖（01~06）✅ 全部已发
 └─ 组② 工具函数（07~08）  ⚠️ 07 卡 S08、08 卡 S21
     └─ 组③ 消息系统（09~13）  ⚠️ 11~13 卡 S01 插件
         └─ 组④ GAS 接口（14~16）
             └─ 组⑤ 交互接口（17~21）  ⚠️ 17~20 卡 Abilities/GameplayAbility.h
                 └─ 组⑥ 零散类型（22~28）
```

| 悬空依赖 | 出现在 | 依赖谁 | 何时补上 |
|---|---|---|---|
| `LyraUserFacingExperienceDefinition.h` | 07 `LyraSystemStatics.cpp` | S08 | S08 |
| `LyraDeveloperSettings.h` | 08 `LyraDevelopmentStatics.cpp` | S21 | S21 |
| `GameFramework/GameplayMessageSubsystem.h` | 11~13 `.cpp` | S01 插件 | ✅ 已有 |
| `Abilities/GameplayAbility.h` | 17~20 | 引擎模块（`GameplayAbilities`） | ✅ Build.cs 里已有 |
| `GameplayTagAssetInterface.h` | 16 | 引擎模块（`GameplayTags`） | ✅ 已有 |

> ⚠️ **S06 不会「整阶段编译通过」** —— 07/08 两份 `.cpp` 故意留着悬空 include，等 S08 / S21 建完对应文件才能编过。这是路线刻意的渐进式偏差，不是错误。

---

## 四、阶段里程碑（敲完 28 轮该看到什么）

| 检查项 | 通过标准 |
|---|---|
| 目录 | `Source\LyraGame\` 下新建 **11 个子目录** |
| 文件数 | `Physics` 3 / `System` 10 / `Character` 2 / `Messages` 9 / `AbilitySystem` 5 / `Interaction` 5 / `Teams` 2 / `Camera` 2 / `Cosmetics` 3 / `Performance` 1 / `UI\IndicatorSystem` 1 = **43 个 `.h/.cpp`** |
| 三件套 | 每轮 **3 份**（总 md + 复制文件 md + json），共 28 轮 = **84 份产物**（`.h/.cpp` 同轮合并，json 按文件拆） |
| 可编译性 | 01~06 + 09 + 10 + 14~28 可编；07 / 08 / 11 / 12 / 13 悬空等后续阶段 |
| UHT 检查 | 所有 `USTRUCT` 都有 `GENERATED_BODY()`，所有 `UENUM` 底层都是 `uint8` |

---

## 五、怎么教（推进节奏）

1. **一轮一个文件（或一对 `.h/.cpp`）** —— 发完就停，等「下一步」。
2. **每轮三件套**：
   - `NN_<文件名>_总md.md`（为什么 / 结构树 / 依赖 / 节奏）
   - `NN_<文件名>复制文件.md`（完整代码 + 每行上方中文注释）
   - `NN_<文件名>_参数列表.json`（`.h` / `.cpp` 各一份）
3. **验收前必做**：剔注释逐字比对，报 `codeOurs / codeEngine / diff`，`diff=0` 才推进。
4. **遇到悬空 include**：在该轮讲义里明说「本轮编译不过，等 SNN 补上」，不让用户自己猜。

---

## 六、S06 会教到的 18 个关键概念

| # | 概念 | 首次出现 |
|---|---|---|
| 1 | `#define` 碰撞通道宏 | 01 |
| 2 | `UCLASS` 三个说明符 `BlueprintType` / `Const` / `Meta` | 02 |
| 3 | `UPROPERTY` 的 `EditAnywhere` / `BlueprintReadOnly` | 02 |
| 4 | `FFastArraySerializerItem` + `FFastArraySerializer` 增量复制 | 03 |
| 5 | `TStructOpsTypeTraits` 全特化 + `WithNetDeltaSerializer` | 03 |
| 6 | `TSoftClassPtr` 软引用 vs `TSubclassOf` 硬引用 | 04 |
| 7 | `UPrimaryDataAsset` 与 `GetPrimaryAssetId()` | 04 |
| 8 | `LYRAGAME_API` 模块导出宏 | 05 |
| 9 | `TObjectPtr` 与裸指针的区别 | 05 |
| 10 | `UENUM()` + `enum class : uint8` | 06 |
| 11 | `meta=(ExpandEnumAsExecs=)` 展开执行引脚 | 06 |
| 12 | `meta=(DefaultToSelf=)` / `DeterminesOutputType=` | 07 |
| 13 | 蓝图函数库的模板方法 `FindClassByShortName<T>` | 08 |
| 14 | `USTRUCT` 作为消息契约 | 09 |
| 15 | `UE_DECLARE_GAMEPLAY_TAG_EXTERN` 原生标签声明 | 10 |
| 16 | `UINTERFACE` + `I` 前缀类的双类结构 | 15 |
| 17 | `IGameplayTagAssetInterface` 让 Actor 带标签 | 16 |
| 18 | `ENUM_RANGE_BY_COUNT` 枚举全范围遍历 | 27 |

---

## 七、进度追踪

| 组 | 轮次 | 文件数 | 状态 |
|---|---|---|---|
| ① 零依赖类型 | 01~06 | 11 | ✅ **6/6 轮已发**（01~06 全部还原并 `diff=0` 通过） |
| ② 工具函数 | 07~08 | 4 | ✅ **2/2 轮已发**（07 已敲含临时注释；08 讲义三件套已发） |
| ③ 消息系统 | 09~13 | 9 | ⬜ 0/5 轮 |
| ④ GAS 前置接口 | 14~16 | 5 | ⬜ 0/3 轮 |
| ⑤ 交互接口 | 17~21 | 5 | ⬜ 0/5 轮 |
| ⑥ 零散类型 | 22~28 | 9 | ⬜ 0/7 轮 |
| **合计** | **28 轮** | **43 个文件** | **8/28 轮已发** |

---

## 八、S06 产出的三件套清单（已发部分）

| 轮 | 总 md | 复制文件 md | 参数列表 json |
|---|---|---|---|
| 01 | `01_LyraCollisionChannels.h_总md.md` | `01_LyraCollisionChannels.h复制文件.md` | `01_LyraCollisionChannels.h_参数列表.json` |
| 02 | `02_PhysicalMaterialWithTags_总md.md` | `02_PhysicalMaterialWithTags复制文件.md` | `.h_参数列表.json` + `.cpp_参数列表.json` |
| 03 | `03_GameplayTagStack_总md.md` | `03_GameplayTagStack复制文件.md` | `.h_参数列表.json` + `.cpp_参数列表.json` |
| 04 | `04_LyraGameData_总md.md` | `04_LyraGameData复制文件.md` | `.h_参数列表.json` + `.cpp_参数列表.json` |
| 05 | `05_LyraPawnData_总md.md` | `05_LyraPawnData复制文件.md` | `.h_参数列表.json` + `.cpp_参数列表.json` |
| 06 | `06_LyraActorUtilities_总md.md` | `06_LyraActorUtilities复制文件.md` | `.h_参数列表.json` + `.cpp_参数列表.json` |
| 07 | `07_LyraSystemStatics_总md.md` | `07_LyraSystemStatics复制文件.md` | `.h_参数列表.json` + `.cpp_参数列表.json` |
| 08 | `08_LyraDevelopmentStatics_总md.md` | `08_LyraDevelopmentStatics复制文件.md` | `.h_参数列表.json` + `.cpp_参数列表.json` |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\`（实查 43 个文件 / 2205 行）
- 各文件 include 关系实查（见各组内详表）
- `01_复刻路线总纲.md:417-451`（S06 原始 28 条清单）
- 用户 2026-12-14 完成 01~07 七轮还原（工程实查 `.h` 9 / `.cpp` 10，含 S00 残留）；07 有 4 处临时注释见 `编译通过临时注释\临时注释清单.md`

---

**下一步**：用户敲完第 8 轮后验收 → 第 9 轮 `Source\LyraGame\Messages\LyraVerbMessage.h`（39 行，`USTRUCT` 消息契约，S06 组③ 消息系统开头）。第 8 轮 `.cpp` 悬空 include `LyraDeveloperSettings.h`（S21 才建），编译不过属预期。