# 11 — `Source/LyraGame/LyraGameplayTags.h` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\LyraGameplayTags.h`（**60 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\LyraGameplayTags.h`
> **⚠️ 本节不能独立编译** —— 引用了插件的 `NativeGameplayTags.h`（`GameplayTags` 引擎模块，`LyraGame.Build.cs:54` 已声明），但整个 `LyraGame` 模块要等 S01~S05 插件就位才能编过。

---

## 一、这个文件解决什么问题（为什么）

### 场景：为什么不用编辑器里点出来的标签

UE 的 `FGameplayTag` 传统用法是**在编辑器里手工建标签**（`Project Settings > GameplayTags`、或者 `.ini` 的 `[/Script/GameplayTags.GameplayTagsSettings]`）。

问题有三个：

1. **C++ 里写标签要用字符串**：`FGameplayTag::RequestGameplayTag(FName("Status.Death"))` —— 拼错一个字母，编译期查不出来，运行时才发现「标签不存在」。
2. **标签改名要全工程搜字符串**：改 `Status.Death` → `State.Dead`，靠肉眼 grep，漏一处 = 静默失效。
3. **标签只在运行时注册**：模块加载顺序不对、ini 没加载完，`RequestGameplayTag` 可能返回空标签。

Lyra 的解法 = **原生游戏标签（Native Gameplay Tags）**：把标签声明成 `C++ 全局变量`。

```cpp
// 传统写法：字符串，编译期无保护
FGameplayTag::RequestGameplayTag(FName("Status.Death"))

// 原生标签：C++ 变量，编译期有保护
LyraGameplayTags::Status_Death
```

🔑 **一句话比喻**：传统标签像「用门牌号字符串找房子」（写错号就找不到）；原生标签像「手里直接攥着那把钥匙」（钥匙本身就是房子）。

### 核心设计三点

1. **`.h` 声明 + `.cpp` 定义** —— `UE_DECLARE_GAMEPLAY_TAG_EXTERN` 在头文件里声明 `extern FNativeGameplayTag Status_Death;`，`.cpp` 里用 `UE_DEFINE_GAMEPLAY_TAG_COMMENT` 定义（连带注册到 `UGameplayTagsManager`）。多文件 include `.h` 不会重复定义。
2. **全部塞进 `namespace LyraGameplayTags`** —— 避免污染全局；用的时候写 `LyraGameplayTags::Status_Death`，一看就知道是标签。
3. **`LYRAGAME_API` 前缀 + Tab 分隔** —— 让 `LyraEditor` 和插件也能引用这些标签变量。

> ⚠️ **源码细节必须原样保留**：每个 `LYRAGAME_API` 和后面的符号之间是 **一个 Tab 字符**（不是空格）。第 9 行 `FindTagByString` 那行也是 Tab。这是 Lyra 源码的真实排版，不许「规范化」成空格。

### 这个 `.h` 里有什么（3 类，共 38 个符号）

| 类 | 数量 | 说明 |
|---|---|---|
| `FindTagByString` | 1 个函数 | 按字符串查标签，查不到可退化成「部分匹配」 |
| `UE_DECLARE_GAMEPLAY_TAG_EXTERN` | **35 个标签** | 按用途分 9 组：Ability 激活失败 7 + Ability 行为 1 + Input 5 + InitState 4 + GameplayEvent 3 + SetByCaller 2 + Cheat 2 + Status 5 + Movement 6 |
| `MovementModeTagMap` | 1 个 `extern const TMap` | `EMovementMode` → 标签，供 GAS 判断「现在是不是在走路」 |
| `CustomMovementModeTagMap` | 1 个 `extern const TMap` | 自定义移动模式 → 标签（Lyra 留空，给扩展者填） |

### 35 个标签逐组说明

```
Ability.ActivateFail.*        技能激活失败的原因（死了 / 冷却 / 花费不够 / 被 Tag 挡住 / 缺 Tag / 网络 / 激活组）
Ability.Behavior.SurvivesDeath 带这个标签的技能，角色死了也不取消
InputTag.*                    增强输入的输入 ID（Move / Look.Mouse / Look.Stick / Crouch / AutoRun）
InitState.*                   Actor/组件初始化的 4 个阶段（Spawned → DataAvailable → DataInitialized → GameplayReady）
GameplayEvent.*               GAS 事件（死亡 / 重置 / 请求重置）
SetByCaller.*                 GE 的 SetByCaller 数据通道（伤害 / 治疗）
Cheat.*                       作弊开关（无敌 / 无限血）
Status.*                      角色状态（蹲下 / 自动跑 / 死亡三态）
Movement.Mode.*               移动模式（走 / 导航走 / 下落 / 游泳 / 飞 / 自定义）
```

---

## 二、内部结构全景

```
LyraGameplayTags.h（60 行）
├─ 版权注释（1）
├─ #pragma once（3）
├─ #include "NativeGameplayTags.h"（5）        // 4 个宏的来源（引擎 GameplayTags 模块）
└─ namespace LyraGameplayTags（7~60）
   ├─ FindTagByString（9）                     // 按字符串查标签（实现见第 12 轮）
   ├─ Ability 组（11~20）
   │  ├─ ActivateFail：IsDead / Cooldown / Cost / TagsBlocked / TagsMissing / Networking / ActivationGroup（12~18）
   │  └─ Behavior：SurvivesDeath（20）
   ├─ InputTag 组（22~26）                      // Move / Look_Mouse / Look_Stick / Crouch / AutoRun
   ├─ InitState 组（28~31）                     // Spawned / DataAvailable / DataInitialized / GameplayReady
   ├─ GameplayEvent 组（33~35）                 // Death / Reset / RequestReset
   ├─ SetByCaller 组（37~38）                   // Damage / Heal
   ├─ Cheat 组（40~41）                         // GodMode / UnlimitedHealth
   ├─ Status 组（43~47）                        // Crouching / AutoRunning / Death / Death_Dying / Death_Dead
   ├─ 两个 TMap 声明（49~51）                   // MovementModeTagMap / CustomMovementModeTagMap
   └─ Movement 组（53~59）                      // Walking / NavWalking / Falling / Swimming / Flying / Custom
```

---

## 三、依赖分析

| 文件 | 依赖工程内类？ | 能否独立编译 | 需挂起？ |
|---|---|---|---|
| `LyraGameplayTags.h` | ❌ 不依赖工程内任何类 | ⚠️ 单文件语法可以；模块整体等 S05 | 编译验收放到 S05 末 |

**关键依赖表**

| 依赖 | 作用 | 源码位置 |
|---|---|---|
| `NativeGameplayTags.h` | 提供 `UE_DECLARE_GAMEPLAY_TAG_EXTERN` / `UE_DEFINE_GAMEPLAY_TAG_COMMENT` / `FNativeGameplayTag` | `Engine\Source\Runtime\GameplayTags\Public\NativeGameplayTags.h` |
| `FGameplayTag` | 标签类型；间接由上面头文件带进来 | `Engine\Source\Runtime\GameplayTags\Public\GameplayTagContainer.h` |
| `TMap` | 两个映射的容器类型；间接由 `CoreMinimal.h` 带进来 | `Engine\Source\Runtime\Core\Public\Containers\Map.h` |
| `uint8` | `TMap` 的 Key 类型（对应 `EMovementMode`） | `CoreTypes.h` |
| `LYRAGAME_API` | 模块导出宏，UBT 按模块名 `LyraGame` 自动生成 | 由 UBT 生成 |

> ⚠️ **为什么 Key 是 `uint8` 而不是 `EMovementMode`**：
> `TMap` 的 Key 要求可哈希，`EMovementMode` 是 `UENUM`，直接当 Key 会牵扯 UHT 生成；Lyra 干脆用它的底层类型 `uint8`。
> 用的时候 `(uint8)MovementComponent->MovementMode` 强转即可（S11 角色移动组件会用到）。

---

## 四、怎么教（推进节奏）

1. 本轮只教这一个文件：**两件套 = 本总 md + `11_LyraGameplayTags.h复制文件.md`**。
2. 你新建文件 `Source\LyraGame\LyraGameplayTags.h`，注释行不抄。
3. 敲完说「下一步」→ 剔注释逐字比对（`codeOurs == codeEngine` 且 `diff == 0`）→ 通过才发 12（`.cpp`，99 行，40 个 `UE_DEFINE_GAMEPLAY_TAG_COMMENT` + 两个 TMap 定义 + `FindTagByString` 实现）。
4. **本轮敲完仍然不能编译** —— `LyraGame` 模块的插件依赖要等 S01~S05。

---

## 五、预期现象（不是错误）

| 现象 | 原因 | 什么时候好 |
|---|---|---|
| IDE 里 `LYRAGAME_API` 标红 | UBT 生成不了 makefile → 宏未展开 | S05 末 |
| IDE 里 `FGameplayTag` / `TMap` 标红 | `NativeGameplayTags.h` 找不到（`LyraGame.Build.cs` 有 `GameplayTags`，但模块没编过） | S05 末 |
| `UE_DECLARE_GAMEPLAY_TAG_EXTERN` 报「未定义标识符」 | 同上，头文件没被解析 | S05 末 |
| 编辑器里 `Project Settings > GameplayTags` 看不到这些标签 | 标签由 `.cpp` 的 `UE_DEFINE_GAMEPLAY_TAG_COMMENT` 注册，本轮还没写 `.cpp` | 第 12 轮敲完 + 编译成功 |

---

**下一步**：第 12 轮 `Source\LyraGame\LyraGameplayTags.cpp`（99 行，40 个标签定义 + 2 个 TMap + `FindTagByString` 实现）—— S00 收尾，敲完就能进 S01 插件。