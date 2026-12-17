# 27 — `Performance\LyraPerformanceStatTypes.h` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Performance\LyraPerformanceStatTypes.h`（**86 行**，**无 `.cpp`**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Performance\LyraPerformanceStatTypes.h`
> **⚠️ S06 第 27 个文件**，组⑥ 第 6 轮。**先建目录** `Source\LyraGame\Performance\`。
> **⚠️ 纯枚举头文件** —— 2 个 UENUM，零 USTRUCT、零函数、零前置声明。
> **⚠️ 全工程第一次：`ENUM_RANGE_BY_COUNT` 宏 + `UMETA(Hidden)`**。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：这是**性能监测面板的「选项菜单」**——两本下拉列表。

```text
Lyra 有个性能监测 HUD（屏幕角落显示 FPS / 延迟 / 丢包等）

它需要两样「选项」：
├─ ① 有哪些性能数值可以显示？   → ELyraDisplayablePerformanceStat（15 项）
└─ ② 每个数值怎么显示？         → ELyraStatDisplayMode（4 种）

┌─────────────────────────────────────────────┐
│ ELyraDisplayablePerformanceStat（15 个值）    │
│  ClientFPS / ServerFPS / IdleTime / FrameTime │
│  FrameTime_GameThread / RenderThread / RHIThread / GPU │
│  Ping / PacketLoss_In/Out / PacketRate_In/Out │
│  PacketSize_In/Out                           │
│  Count UMETA(Hidden)  ← 哨兵值（不是统计项）  │
└─────────────────────────────────────────────┘
┌─────────────────────────────────────────────┐
│ ELyraStatDisplayMode（4 个值）                │
│  Hidden / TextOnly / GraphOnly / TextAndGraph │
└─────────────────────────────────────────────┘
```

**最后一个 `ENUM_RANGE_BY_COUNT` 宏（第 95 行）的作用**：

```text
注册这个枚举的「合法范围 = 0 .. Count-1」

有了它就能写：
    for (ELyraDisplayablePerformanceStat Stat : TEnumRange<ELyraDisplayablePerformanceStat>())
    {
        // 自动遍历 15 个真实统计项（不含 Count）
    }
```

---

## 二、九个设计要点

### ① 两个 `UENUM(BlueprintType)`（第 18 / 39 行）

```cpp
UENUM(BlueprintType)
enum class ELyraStatDisplayMode : uint8 { ... };

UENUM(BlueprintType)
enum class ELyraDisplayablePerformanceStat : uint8 { ... };
```

```text
★ 与 25 号的 `UENUM()` 空括号不同 —— 这里两个都带 BlueprintType

| 文件 | UENUM 说明符 |
|---|---|
| 06 号 EBlueprintExposedNetMode | `UENUM()` 空括号 |
| 25 号 ECharacterCustomizationCollisionMode | `UENUM()` 空括号 |
| 27 号（本轮两个） | **`UENUM(BlueprintType)`** |

为什么带 BlueprintType：策划 / UI 蓝图要能在下拉里选这两个枚举
★ `: uint8` 仍是必需（UHT 只支持 uint8 底层类型）
```

### ② `Count UMETA(Hidden)`（第 91 行）★ 全工程首次

```cpp
	// 新增的统计项应写在这之前
	Count UMETA(Hidden)
```

```text
★ 全工程第一次出现 UMETA(Hidden)

├─ Count 不是真的统计项，而是「哨兵值」= 枚举元素个数
│   （UHT 不会自动生成计数，只能手动在末尾加一个）
├─ UMETA(Hidden)：在编辑器 / 蓝图下拉列表里**隐藏**它
│   否则策划选统计项时会看见一个没意义的 "Count"
├─ UMETA 写法：紧跟在枚举值名后面，**不加逗号**（因为它是最后一个值）
│   若后面还有值才需要加逗号：`Count UMETA(Hidden),`
└─ ★ 源项目注释说「新值应加在这之前」—— Count 必须永远是最后一个
```

### ③ `ENUM_RANGE_BY_COUNT`（第 95 行）+ `#include "Misc/EnumRange.h"`（第 9 行）★ 全工程首次

```cpp
#include "Misc/EnumRange.h"
...
ENUM_RANGE_BY_COUNT(ELyraDisplayablePerformanceStat, ELyraDisplayablePerformanceStat::Count);
```

```text
它是什么：
├─ 声明「这个枚举的合法取值范围」
├─ 配合 TEnumRange<ELyraDisplayablePerformanceStat>() 使用：
│
│     for (ELyraDisplayablePerformanceStat Stat : TEnumRange<ELyraDisplayablePerformanceStat>())
│     {
│         // 遍历 0 .. Count-1 全部值
│     }
│
├─ 为什么需要它：
│   ├─ 普通 enum class 不能直接范围 for（不知道起止）
│   ├─ 有了它，`for (auto X : TEnumRange<E>())` 就能跑
│   └─ 比 `for (int32 i = 0; i < (int32)E::Count; ++i)` 更清晰
└─ 两个参数：枚举类型名 + 「计数哨兵」枚举值

★ 为什么宏名是 BY_COUNT：以「Count」作为上界（0 到 Count-1）
  （另有 ENUM_RANGE_BY_FIRST_AND_LAST 用于起止值）

★ 头文件位置：Core\Public\Misc\EnumRange.h
```

### ④ 三个 `//////` 分隔线（第 14 / 35 / 97 行）

```text
//////////////////////////////////////////////////////////////////////
```

```text
├─ 每条 **70 个斜杠**（同 25/26 号）
├─ 第 14 行：头文件区 → 第一个枚举
├─ 第 35 行：两个枚举之间
└─ 第 97 行：文件末尾（收尾分隔线）
```

### ⑤ 第 48 行「一个 Tab 的空行」（`'\t'`）

```cpp
	ServerFPS,
	
	// 等待垂直同步或帧率限制时的空闲时间（单位秒）
	IdleTime,
```

```text
★ 第 48 行（ServerFPS 与 IdleTime 之间）只有一个 Tab 字符：'\t'

├─ 不是纯空行（纯空行 = 0 字符）
├─ 与 21 号第 34 行、22 号第 64 行同款脏行
├─ ★ 铁律：原样保留 —— 那一行按一次 Tab 再回车
└─ 其余枚举值之间都是普通空行（0 字符）
```

### ⑥ 第一个枚举只有 4 个值（第 20~33 行）

```cpp
enum class ELyraStatDisplayMode : uint8
{
	Hidden,        // 不显示
	TextOnly,      // 纯文本
	GraphOnly,     // 图表
	TextAndGraph   // 文本 + 图表
};
```

```text
├─ 描述「怎么显示一个性能数值」的 4 种模式
├─ 没有 Count 哨兵、没有 UMETA(Hidden) —— 只有第二个枚举有
└─ ★ 源项目原文如此：第一个枚举不需要范围宏
```

### ⑦ 第二个枚举的 15 个真实值（第 36~91 行）

```text
分类：
├─ 帧率类：ClientFPS / ServerFPS
├─ 时间类：IdleTime / FrameTime / FrameTime_GameThread / FrameTime_RenderThread / FrameTime_RHIThread / FrameTime_GPU
├─ 网络类：Ping
├─ 丢包类：PacketLoss_Incoming / PacketLoss_Outgoing
├─ 包率类：PacketRate_Incoming / PacketRate_Outgoing
├─ 包大小：PacketSize_Incoming / PacketSize_Outgoing
└─ 哨兵：Count UMETA(Hidden)

★ 共 15 个真实统计项 + 1 个 Count = 16 个枚举项
★ 命名风格：大驼峰 + 下划线区分方向（Incoming/Outgoing）与线程（GameThread/RenderThread/RHIThread）
★ 每个值上方都有一行英文注释（单位：Hz / 秒 / 毫秒 / % / 字节），已全部译中文
```

### ⑧ 单位注释的对照

```text
| 枚举值 | 原注释单位 |
|---|---|
| ClientFPS / ServerFPS | Hz |
| IdleTime / FrameTime / FrameTime_* | 秒（seconds） |
| Ping | 毫秒（ms） |
| PacketLoss_Incoming / Outgoing | % |
| PacketRate_Incoming / Outgoing | 每秒包数 |
| PacketSize_Incoming / Outgoing | 字节（bytes） |

★ 铁律：单位信息不能丢（翻译时保留在中文注释里）
```

### ⑨ 与 25 号的对比

```text
| | 25 号 LyraCharacterPartTypes.h | 27 号（本轮） |
|---|---|---|
| UENUM | 1 个（`UENUM()` 空括号） | **2 个（`UENUM(BlueprintType)`）** |
| USTRUCT | 2 个 | **0 个** |
| 分隔线 | 3 条（70 斜杠） | 3 条（70 斜杠） |
| 脏行 | 无 | **1 处 Tab 空行（48 行）** |
| EnumRange 宏 | 无 | **有（95 行）** |
| 前置声明 | 3 个 | **0 个** |

★ 本文件是「纯枚举头文件」—— 零 USTRUCT / 零函数 / 零前置声明
```

---

## 三、内部结构全景

```text
LyraPerformanceStatTypes.h（86 行代码 / 97 行含注释）
├─ 版权注释（1）
├─ #pragma once（4）
├─ #include "CoreMinimal.h"（7）
├─ #include "Misc/EnumRange.h"（9）★ 全工程首次
├─ #include "LyraPerformanceStatTypes.generated.h"（12）★ 必须最后
├─ ////// 分隔线（14）★ 70 斜杠
├─ 注释：Way to display the stat → 已译（16）
├─ UENUM(BlueprintType)（18）★ 带 BlueprintType
├─ enum class ELyraStatDisplayMode : uint8（20~33）
├─ ////// 分隔线（35）
├─ 注释 → 已译（37）
├─ UENUM(BlueprintType)（39）
├─ enum class ELyraDisplayablePerformanceStat : uint8（41~92）
│  ├─ ClientFPS（43）
│  ├─ ServerFPS（45）
│  ├─ 【Tab 空行】（48）★ '\t'
│  ├─ IdleTime（50）
│  ├─ ... 其余 12 个值 ...
│  └─ Count UMETA(Hidden)（91）★ 哨兵值
├─ ENUM_RANGE_BY_COUNT(...)（95）★ 全工程首次
└─ ////// 分隔线（97）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `CoreMinimal.h` | `uint8` 等基础类型 | 引擎 | ✅ |
| `Misc/EnumRange.h` | `ENUM_RANGE_BY_COUNT` 宏 | 引擎 Core | ✅ |

> ✅ **本轮零悬空依赖，可独立编译**。

---

## 五、怎么教（推进节奏）

1. **只出两件**（总 md + 复制文件 md），无 json。
2. ⚠️ **先建目录** `Source\LyraGame\Performance\`。
3. ⚠️ **`UENUM(BlueprintType)` 带说明符**（不是 25 号的空括号）。
4. ⚠️ **`Count UMETA(Hidden)`** —— UMETA 后**无逗号**。
5. ⚠️ **`ENUM_RANGE_BY_COUNT`** —— 全工程第一次，配合 `TEnumRange<E>()` 用。
6. ⚠️ **第 48 行一个 Tab 的空行** —— 别写成纯空行。
7. ⚠️ **三条分隔线各 70 个斜杠**。
8. 敲完说「下一步」→ 剔注释逐字比对 → 通过才发 28 号（S06 最后一轮）。

---

## 六、本文件在项目里的位置

```text
现在：两本还没人翻的「性能选项菜单」
往后：
├─ S18 UI：LyraPerformanceStatSubsystem / 统计 HUD 用两个枚举配置显示
└─ 组⑥ 依赖链（22 → ... → 28）：
    22 LyraTeamAgentInterface         ✅
    23 LyraCameraAssistInterface      ✅
    24 LyraPenetrationAvoidanceFeeler ✅
    25 LyraCharacterPartTypes         ✅（用户已还原）
    26 LyraCosmeticAnimationTypes     ✅
    27 LyraPerformanceStatTypes       ← 本轮
    28 IActorIndicatorWidget          ⬜ S06 最后一轮
```

---

**下一步**：第 28 轮（S06 最后一轮）`Source\LyraGame\UI\IndicatorSystem\IActorIndicatorWidget.h`（30 行，指示器控件接口）。