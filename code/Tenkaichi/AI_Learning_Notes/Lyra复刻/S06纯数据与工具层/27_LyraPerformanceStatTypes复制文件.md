# 27 — `Performance\LyraPerformanceStatTypes.h` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Performance\LyraPerformanceStatTypes.h`（**86 行**，**无 `.cpp`**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Performance\LyraPerformanceStatTypes.h`
> **用法**：照着下面代码逐行敲。**注释在每行上方，敲的时候整行 `//` 都不要抄**（`//////` 分隔线是纯符号，照抄）。
>
> ⚠️ **先建目录**：`Source\LyraGame\Performance\`（一级，目前还不存在）。
> ⚠️ **本轮无 `.cpp`** —— 86 行全在头文件里。
> ⚠️ **全工程第一次：`#include "Misc/EnumRange.h"` + `ENUM_RANGE_BY_COUNT` 宏**（第 9 / 95 行）。
> ⚠️ **全工程第一次：枚举值带 `UMETA(Hidden)`**（第 91 行 `Count UMETA(Hidden)`）。
> ⚠️ **三段 `//////` 分隔线**（第 14 / 35 / 97 行，各 70 个斜杠）；**第 48 行是一个 Tab 的空行**（`'\t'`）。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、`LyraPerformanceStatTypes.h`（86 行代码 / 97 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致重复定义
#pragma once

// 引入引擎基础类型
#include "CoreMinimal.h"
// 引入枚举范围辅助头；ENUM_RANGE_BY_COUNT 宏与 TRange 在这里
#include "Misc/EnumRange.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字必须与 .h 同名
#include "LyraPerformanceStatTypes.generated.h"

//////////////////////////////////////////////////////////////////////

// 这个性能数值要怎么显示
// 声明为蓝图可见枚举；★ 与 25 号的 UENUM() 空括号不同，这里带 BlueprintType
UENUM(BlueprintType)
// 强类型枚举，底层类型必须是 uint8 —— UHT 只支持 uint8
enum class ELyraStatDisplayMode : uint8
{
	// 不显示这项数值
	Hidden,

	// 以纯文本形式显示
	TextOnly,

	// 以图表形式显示
	GraphOnly,

	// 文本和图表同时显示
	TextAndGraph
};

//////////////////////////////////////////////////////////////////////

// 可以显示在屏幕上的各种性能统计项
// 声明为蓝图可见枚举
UENUM(BlueprintType)
// 第二个强类型枚举；★ 值多、★ 最后一个带 UMETA(Hidden)
enum class ELyraDisplayablePerformanceStat : uint8
{
	// stat fps（单位 Hz）
	ClientFPS,

	// 服务器 tick 频率（单位 Hz）
	ServerFPS,
	
	// 等待垂直同步或帧率限制时的空闲时间（单位秒）
	// ★ 【注意】上一行（ServerFPS 后）是一个 Tab 的空行（源项目原文）
	IdleTime,

	// Stat unit 总体耗时（单位秒）
	FrameTime,

	// Stat unit 游戏线程耗时（单位秒）
	FrameTime_GameThread,

	// Stat unit 渲染线程耗时（单位秒）
	FrameTime_RenderThread,

	// Stat unit RHI 线程耗时（单位秒）
	FrameTime_RHIThread,

	// Stat unit 推算的 GPU 耗时（单位秒）
	FrameTime_GPU,

	// 网络 ping（单位毫秒）
	Ping,

	// 收到的数据包丢失百分比（%）
	PacketLoss_Incoming,

	// 发出的数据包丢失百分比（%）
	PacketLoss_Outgoing,

	// 最近一秒收到的数据包数量
	PacketRate_Incoming,

	// 过去一秒发出的数据包数量
	PacketRate_Outgoing,

	// 收到的数据包平均大小（字节）
	PacketSize_Incoming,

	// 发出的数据包平均大小（字节）
	PacketSize_Outgoing,

	// 新增的统计项应写在这之前
	// ★ UMETA(Hidden) —— 在蓝图下拉列表里隐藏这个「计数哨兵」值
	Count UMETA(Hidden)
};

// 声明这个枚举的合法范围 = [0, Count)；供 TEnumRange<ELyraDisplayablePerformanceStat>() 遍历用
ENUM_RANGE_BY_COUNT(ELyraDisplayablePerformanceStat, ELyraDisplayablePerformanceStat::Count);

//////////////////////////////////////////////////////////////////////
```

---

## 本段新元素

### ① 两个 UENUM + BlueprintType（第 18 / 39 行）

```cpp
UENUM(BlueprintType)
enum class ELyraStatDisplayMode : uint8
{ ... };

UENUM(BlueprintType)
enum class ELyraDisplayablePerformanceStat : uint8
{ ... };
```

```text
★ 与 25 号的 UENUM() 空括号不同 —— 这里两个都带 BlueprintType

| 文件 | UENUM 说明符 |
|---|---|
| 06 号 EBlueprintExposedNetMode | `UENUM()` 空括号 |
| 25 号 ECharacterCustomizationCollisionMode | `UENUM()` 空括号 |
| 27 号（本轮两个） | **`UENUM(BlueprintType)`** |

为什么带 BlueprintType：策划 / UI 蓝图要能在下拉里选这两个枚举
★ `: uint8` 仍是必需的（UHT 只支持 uint8 做 UENUM 底层类型）
```

### ② `Count UMETA(Hidden)`（第 91 行）

```cpp
	// 新增的统计项应写在这之前
	Count UMETA(Hidden)
```

```text
★ 全工程第一次出现 UMETA(Hidden)

├─ `Count` 不是真的统计项，而是「哨兵值」= 枚举元素个数
│   （UHT 不给它自动生成计数，只能靠手动在末尾加一个）
├─ UMETA(Hidden)：在编辑器 / 蓝图的下拉列表里**隐藏**它
│   否则策划选统计项时会看见一个没意义的 "Count"
├─ UMETA 的写法：紧跟在枚举值名后面，**不加逗号**（最后一个值）
│   如果后面还有值就要加逗号：`Count UMETA(Hidden),`
└─ ★ 源项目注释说「新值应加在这之前」—— Count 必须永远是最后一个
```

### ③ `ENUM_RANGE_BY_COUNT`（第 95 行）+ `#include "Misc/EnumRange.h"`（第 9 行）

```cpp
#include "Misc/EnumRange.h"
...
ENUM_RANGE_BY_COUNT(ELyraDisplayablePerformanceStat, ELyraDisplayablePerformanceStat::Count);
```

```text
★ 全工程第一次用 ENUM_RANGE_BY_COUNT

它是什么：
├─ 声明「这个枚举的合法取值范围」
├─ 配合 TEnumRange<ELyraDisplayablePerformanceStat>() 使用：
│
│     for (ELyraDisplayablePerformanceStat Stat : TEnumRange<ELyraDisplayablePerformanceStat>())
│     {
│         // 遍历 0 .. Count-1 全部值 —— 不用手写 for (int i = 0; i < Count; ++i)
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
├─ 每条 **70 个斜杠**（同 25 / 26 号）
├─ 第 14 行：头文件区 → 第一个枚举
├─ 35 行：两个枚举之间
└─ 97 行：文件末尾（收尾分隔线）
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
★ 命名风格：大驼峰 + 下划线区分方向（Incoming / Outgoing）与线程（GameThread / RenderThread / RHIThread）
★ 每个值上方都有一行英文注释（单位：Hz / 秒 / 毫秒 / % / 字节），已全部译中文
```

### ⑧ 单位注释的对照（已译中文）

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

### ⑨ 没有 `CoreMinimal.h` 之外的额外前置声明

```text
├─ 整个文件**零前置声明**（全是枚举，没有 USTRUCT / 指针类型）
├─ 只 include 三个：CoreMinimal.h / Misc/EnumRange.h / generated.h
└─ ★ 与 12 个 USTRUCT 文件不同，本文件没有任何类型声明需要前置
```

### ⑩ 与 25 号的对比

```text
| | 25 号 LyraCharacterPartTypes.h | 27 号（本轮） |
|---|---|---|
| UENUM | 1 个（`UENUM()` 空括号） | **2 个（`UENUM(BlueprintType)`）** |
| USTRUCT | 2 个 | **0 个** |
| 分隔线 | 3 条（70 斜杠） | 3 条（70 斜杠） |
| 脏行 | 无 | **1 处 Tab 空行（48 行）** |
| EnumRange 宏 | 无 | **有（95 行）** |

★ 本文件是「纯枚举头文件」—— 一个 USTRUCT / 函数都没有
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| 目录 | 新建了 `Source\LyraGame\Performance\`（**一级**） |
| 行数 | 代码 86 行 / 含注释 97 行 |
| 文件数 | 只有 `.h`，**没有 `.cpp`** |
| 第 9 行 | `#include "Misc/EnumRange.h"` —— 全工程首次 |
| 第 18 / 39 行 | `UENUM(BlueprintType)` —— **带 BlueprintType**（不是空括号） |
| 第 20 / 41 行 | 两个 `enum class ... : uint8` |
| 第 91 行 | `Count UMETA(Hidden)` —— **UMETA 后无逗号** |
| 第 95 行 | `ENUM_RANGE_BY_COUNT(ELyraDisplayablePerformanceStat, ELyraDisplayablePerformanceStat::Count);` |
| **第 48 行** | **一个 Tab 的空行**（`'\t'`） |
| 第 14 / 35 / 97 行 | 三条 `//////` 分隔线，各 **70 斜杠** |
| 前置声明 | **零个** |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\Performance\LyraPerformanceStatTypes.h:1-86`（全 86 行实查）
- `ENUM_RANGE_BY_COUNT` / `TEnumRange`：`D:\ue5\Epic Games\UE_5.6\Engine\Source\Runtime\Core\Public\Misc\EnumRange.h`
- `UMETA(Hidden)`：`UObject\ObjectMacros.h`