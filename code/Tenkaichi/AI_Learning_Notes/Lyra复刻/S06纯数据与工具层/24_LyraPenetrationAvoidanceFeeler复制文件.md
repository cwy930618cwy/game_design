# 24 — `Camera\LyraPenetrationAvoidanceFeeler.h` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Camera\LyraPenetrationAvoidanceFeeler.h`（**66 行**，**无 `.cpp`**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Camera\LyraPenetrationAvoidanceFeeler.h`
> **用法**：照着下面代码逐行敲。**注释在每行上方，敲的时候整行 `//` 都不要抄**（`/** */` 块注释已全部译成中文，`/**` `*/` 保留）。
>
> ⚠️ **目录已存在**：`Source\LyraGame\Camera\`（第 23 轮已建）。
> ⚠️ **本轮无 `.cpp`** —— 66 行全在头文件里。
> ⚠️ **全工程第一次：结构体里写构造函数 + 初始化列表**（前 23 个 USTRUCT 都是纯数据、零成员函数）。
> ⚠️ **第 40~41 行连续两个空行**；**第 53~56 行行尾各有一个空格**；**第 53~57 行前有 9 个 Tab** —— 三处源项目原文，都要原样保留。
> ⚠️ **`UPROPERTY(transient)` 小写 t**（第 38 行）—— 源项目原文，不是 `Transient`。

---

## 一、先看全貌

```text
这个结构体是什么：摄像机避让的「触须」（feeler）

类比：猫的胡子
├─ 一根触须 = 从摄像机往某个方向探出去的一条射线
├─ 每根触须可以带：方向偏移、权重、粗细、探测间隔
└─ 哪根触须先碰到墙 → 摄像机就往反方向退

一个结构体 = 一根触须的参数：

┌─ 方向（相对主射线的偏移）
│   AdjustmentRot          FRotator   偏离主射线的角度
├─ 权重（碰到东西时对最终位置的影响程度）
│   WorldWeight            float      撞到世界（墙/地面）时的权重
│   PawnWeight             float      撞到 Pawn 时的权重（设 0 = 完全不检测 Pawn）
├─ 粗细
│   Extent                 float      探测时用的碰撞半径（Sweep 的球半径）
├─ 间隔（性能优化：不必每帧都测）
│   TraceInterval          int32      上次没撞到时，两次探测之间隔多少帧
│   FramesUntilNextTrace   int32      距离下一次探测还有几帧（运行时状态）
└─ 两个构造函数
    ├─ 无参：全部初始化成 0 / ForceInit
    └─ 带参：六个参数逐个赋值（后两个有默认值 0）
```

**它与 23 号的关系**：

```text
23 号 I LyraCameraAssistInterface（接口）—— 「谁能参与摄像机穿透」
24 号 F LyraPenetrationAvoidanceFeeler（数据）—— 「一根触须怎么配」

两者不是同一个模块的上下游，但都属于 Camera 目录
24 号被 ULyraCameraComponent 里的一组 TArray<FLyraPenetrationAvoidanceFeeler> 用
```

---

## 二、`LyraPenetrationAvoidanceFeeler.h`（66 行代码 / 109 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致结构体重复定义
#pragma once

// 引入引擎基础类型；FRotator / float / int32 都由它带进
#include "CoreMinimal.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字必须与 .h 同名
#include "LyraPenetrationAvoidanceFeeler.generated.h"

/**
 * 定义一个「触须」（探测射线）的结构体，用于摄像机穿透避让。
 */
// 声明为 USTRUCT；★ 括号是空的 —— ★ 没有 BlueprintType（前 23 个 USTRUCT 里第一个不带 BlueprintType 的）
// ★ 只在 C++ 里用，不进蓝图
USTRUCT()
// 一根摄像机避让触须的参数
// ★ 全工程第一次「USTRUCT 里写构造函数」—— 前 23 个 USTRUCT 都是纯数据、零成员函数
struct FLyraPenetrationAvoidanceFeeler
{
	// UHT 生成的样板代码
	GENERATED_BODY()

	/** 相对主射线的方向偏差（旋转量） */
	// EditAnywhere 可在编辑器改；★ Category=PenetrationAvoidanceFeeler（无空格）
	UPROPERTY(EditAnywhere, Category=PenetrationAvoidanceFeeler)
	FRotator AdjustmentRot;

	/** 这根触须撞到世界（墙/地面）时，对最终位置的影响权重 */
	UPROPERTY(EditAnywhere, Category=PenetrationAvoidanceFeeler)
	float WorldWeight;

	/** 这根触须撞到 Pawn 时，对最终位置的影响权重（设为 0 就完全不和 Pawn 做碰撞检测） */
	UPROPERTY(EditAnywhere, Category=PenetrationAvoidanceFeeler)
	float PawnWeight;

	/** 这条触须做碰撞探测时使用的半径大小（Sweep 的球半径） */
	UPROPERTY(EditAnywhere, Category=PenetrationAvoidanceFeeler)
	float Extent;

	/** 上一次没撞到任何东西时，这根触须两次探测之间至少要隔多少帧 */
	UPROPERTY(EditAnywhere, Category=PenetrationAvoidanceFeeler)
	int32 TraceInterval;

	/** 距离下一次探测还有多少帧（运行时状态） */
	// ★ UPROPERTY(transient) —— transient 是小写 t（源项目原文，不是 Transient）；
	//   transient 表示「不参与序列化 / 存档」，是运行时临时值
	UPROPERTY(transient)
	int32 FramesUntilNextTrace;


	// 默认构造函数：把六个字段全部初始化成「中性值」
	// ★ 全工程第一次「USTRUCT 里写构造函数」
	// ★ 六项都写在成员初始化列表里，逗号在**行首**（与 19 号同款风格）
	FLyraPenetrationAvoidanceFeeler()
		: AdjustmentRot(ForceInit)
		, WorldWeight(0)
		, PawnWeight(0)
		, Extent(0)
		, TraceInterval(0)
		, FramesUntilNextTrace(0)
	{
	}

	// 带参构造函数：六个参数的版本（后两个有默认值 0）
	// ★ 第 53~57 行的续行缩进是**九个 Tab**（源项目原文，别改成对齐括号的 4 个 Tab）
	FLyraPenetrationAvoidanceFeeler(const FRotator& InAdjustmentRot,
									const float& InWorldWeight, 
									const float& InPawnWeight, 
									const float& InExtent, 
									const int32& InTraceInterval = 0, 
									const int32& InFramesUntilNextTrace = 0)
		: AdjustmentRot(InAdjustmentRot)
		, WorldWeight(InWorldWeight)
		, PawnWeight(InPawnWeight)
		, Extent(InExtent)
		, TraceInterval(InTraceInterval)
		, FramesUntilNextTrace(InFramesUntilNextTrace)
	{
	}
};
```

---

## 本段新元素

### ① 全工程第一次「USTRUCT 里写构造函数」（第 56~65 / 68~81 行）

```cpp
struct FLyraPenetrationAvoidanceFeeler
{
	GENERATED_BODY()

	... 六个 UPROPERTY ...

	FLyraPenetrationAvoidanceFeeler()          // 默认构造
		: AdjustmentRot(ForceInit)
		, WorldWeight(0)
		...
	{
	}

	FLyraPenetrationAvoidanceFeeler(const FRotator& InAdjustmentRot, ...)   // 带参构造
		: AdjustmentRot(InAdjustmentRot)
		...
	{
	}
};
```

```text
★ 前 23 个 USTRUCT 全是「纯数据、零成员函数」
★ 本文件第一次在 USTRUCT 里写成员函数（两个构造函数）

为什么需要构造函数：
├─ 默认构造：把所有字段初始化成「中性值」
│   ├─ AdjustmentRot 用 ForceInit —— FRotator 的「零旋转」初始化标记
│   └─ 其余五个都是 0
├─ 带参构造：一次性填好全部六个字段
│   └─ 调用方（摄像机组件）可以直接写：
│       FLyraPenetrationAvoidanceFeeler Feeler(FRotator(0, 15, 0), 1.f, 0.5f, 30.f);
└─ 没有这两个构造函数，字段会是未初始化状态（垃圾值）

★ 注意：USTRUCT 有构造函数是允许的
  ├─ 但构造函数里不能访问 UObject / 反射系统（USTRUCT 不是 UObject）
  └─ 这两个构造函数只做普通的成员初始化，合规
```

### ② `UPROPERTY(transient)` —— 全小写 `transient`（第 49 行）

```cpp
UPROPERTY(transient)
int32 FramesUntilNextTrace;
```

```text
★ 大小写与平时见的 UPROPERTY 说明符不同

├─ 平时见到的写法是首字母大写的 Transient（如 UPROPERTY(Transient)）
├─ 源项目这里写的是**全小写** transient
├─ UE 的 UPARAM / UPROPERTY 说明符解析**大小写不敏感**，所以两种都能编过
├─ ★ 铁律：源项目原文照抄，不许「统一」成 Transient
└─ 语义不变：不参与序列化 / 存档，纯运行时状态

为什么这个字段要 transient：
├─ FramesUntilNextTrace 是「还要等几帧再探测」的计数器
├─ 它是运行时状态量，不该存进关卡存档 / 资产文件
└─ 所以加 transient 让保存时跳过它
```

### ③ `USTRUCT()` 空括号 —— 没有 BlueprintType（第 17 行）

```cpp
USTRUCT()
struct FLyraPenetrationAvoidanceFeeler
```

```text
★ 全工程第一个「不带 BlueprintType 的 USTRUCT」

| 文件 | USTRUCT 说明符 |
|---|---|
| 09/10/12/14/17/18/21 号 | `USTRUCT(BlueprintType)` |
| 24 号（本轮） | **`USTRUCT()` 空括号** |

为什么这里不给 BlueprintType：
├─ BlueprintType = 蓝图能把它当变量类型用
├─ 本结构体只给 ULyraCameraComponent（C++ 类）的成员数组用
├─ 摄像机避让配置属于引擎内部参数，策划不需要在蓝图里手填
└─ 所以不给 BlueprintType
```

### ④ 五个 `UPROPERTY(EditAnywhere, Category=PenetrationAvoidanceFeeler)`（第 27 / 31 / 35 / 39 / 43 行）

```cpp
UPROPERTY(EditAnywhere, Category=PenetrationAvoidanceFeeler)
FRotator AdjustmentRot;
```

```text
├─ 前五个字段（AdjustmentRot / WorldWeight / PawnWeight / Extent / TraceInterval）
│   都是 **EditAnywhere + Category=PenetrationAvoidanceFeeler**
├─ 第六个字段（FramesUntilNextTrace）是 **UPROPERTY(transient)**，没有 EditAnywhere

为什么这样分：
├─ 前五个是「配置参数」→ 编辑器里可调，且归在同一个 Category 分组
├─ 第六个是「运行时状态」→ 不可编辑，也不序列化
└─ 设计意图：策划能在细节面板里一次性调好一根触须

★ 注意 Category= 等号两边无空格（与 19/20 号 meta = (...) 有空格不同）
```

### ⑤ `ForceInit`（第 57 行）

```cpp
: AdjustmentRot(ForceInit)
```

```text
├─ ForceInit 是引擎里的一个全局枚举值（EForceInit）
├─ 用它构造 FRotator = 「零旋转」的初始化标记
├─ 等效于 FRotator(0, 0, 0)，但写法更明确（"强制初始化"）
├─ FRotator 有专门的构造函数 FRotator(EForceInit)
└─ ★ 类似用法：FVector(ForceInit)、FQuat(ForceInit) 等
```

### ⑥ 九个 Tab 的续行缩进（第 69~73 行）

```cpp
	FLyraPenetrationAvoidanceFeeler(const FRotator& InAdjustmentRot,
									const float& InWorldWeight, 
									const float& InPawnWeight, 
									const float& InExtent, 
									const int32& InTraceInterval = 0, 
									const int32& InFramesUntilNextTrace = 0)
```

```text
★ 续行前有 **9 个 Tab**，不是「对齐左括号」常用的 4 个 Tab

├─ 正常写法（对齐左括号）：
│   FLyraPenetrationAvoidanceFeeler(const FRotator& InAdjustmentRot,
│                                     const float& InWorldWeight,
│                                     ...)
│     缩进 = 1 个 Tab + 33 个空格
├─ 源项目写法：9 个 Tab（即 9 列）
│   ├─ 第 1 个 Tab 对齐函数名缩进
│   └─ 其余 8 个 Tab 往右推
└─ ★ 铁律：源项目特殊缩进原样保留，别改成对齐左括号

★ 注意 53~56 行行尾还各有一个空格（`InWorldWeight, ` 等）
  ├─ 这是源项目原文（Editor 里的行尾空白）
  └─ 敲的时候：写完之后按一下空格再回车
```

### ⑦ 一行 9 个 Tab + 行尾空格 —— 怎么敲

```text
实操建议：
├─ 第 52 行（构造签名第一行）：1 个 Tab
├─ 第 53~57 行：按 9 次 Tab，然后粘贴后面的 `const xxx...`，其中 53~56 行末尾加一个空格
├─ 第 58 行（初始化列表）：2 个 Tab 后写 `: AdjustmentRot(InAdjustmentRot)`
└─ 第 59~63 行：2 个 Tab 后写 `, WorldWeight(InWorldWeight)` 等
```

### ⑧ 第 40~41 行连续两个空行

```cpp
	int32 FramesUntilNextTrace;


	FLyraPenetrationAvoidanceFeeler()
```

```text
├─ 第 40 行和第 41 行都是纯空行（0 字符）
├─ 源项目原文如此 —— 两个字段区与构造函数区之间多留了一个空行
├─ 对比 18 号（InteractionQuery）也是两个连续空行
└─ ★ 照抄，别只留一个空行
```

### ⑨ 初始化列表逗号在行首（第 57~62 / 74~79 行）

```cpp
	FLyraPenetrationAvoidanceFeeler()
		: AdjustmentRot(ForceInit)
		, WorldWeight(0)
		, PawnWeight(0)
		, Extent(0)
		, TraceInterval(0)
		, FramesUntilNextTrace(0)
```

```text
├─ 与 19 号 FInteractionOptionBuilder 同款风格：逗号在**行首**
├─ 第 57 行是 `: AdjustmentRot(ForceInit)`（冒号在前）
├─ 第 58~62 行是 `, 成员(初值)`（逗号在前）
└─ 两个构造函数都是这个风格（共 12 行）
```

### ⑩ 两个构造函数默认值只写在声明处（第 72 / 73 行）

```cpp
const int32& InTraceInterval = 0,
const int32& InFramesUntilNextTrace = 0)
```

```text
├─ 后两个形参有默认值 `= 0`
├─ 这是**构造函数定义**（写在类内），所以默认值就写在这里
├─ 对比 16 号 ALyraTaggedActor：那个声明在 .h、定义在 .cpp，默认值只写 .h
└─ 本文件两个构造函数都内联在类里，所以默认值出现在定义处是唯一选择

★ 为什么后两个有默认值：
├─ 调用时 TraceInterval / FramesUntilNextTrace 往往不关心（用 0 就行）
└─ 让调用方省掉两个参
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| 目录 | `Source\LyraGame\Camera\`（已存在） |
| 行数 | 代码 66 行 / 含注释 82 行 |
| 文件数 | 只有 `.h`，**没有 `.cpp`** |
| 第 17 行 | `USTRUCT()` —— **空括号，没有 BlueprintType** |
| 第 27 / 31 / 35 / 39 / 43 行 | `UPROPERTY(EditAnywhere, Category=PenetrationAvoidanceFeeler)` —— **五个相同** |
| **第 49 行** | `UPROPERTY(transient)` —— **全小写 transient** |
| 第 40~41 行 | **连续两个空行** |
| 第 56 行 | `FLyraPenetrationAvoidanceFeeler()` —— 无参构造函数 |
| 第 57 行 | `: AdjustmentRot(ForceInit)` —— **ForceInit 不是 0** |
| 第 57~62 行 | 初始化列表逗号在**行首** |
| 第 68 行 | 带参构造函数签名（1 个 Tab） |
| **第 69~73 行** | 续行 **9 个 Tab**，且 **69~72 行行尾各有一个空格** |
| 第 72 / 73 行 | 后两个形参有默认值 `= 0` |
| 第 74~79 行 | 初始化列表逗号在**行首**（2 个 Tab） |
| 第 82 行 | `};` 结构体收尾**带分号** |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\Camera\LyraPenetrationAvoidanceFeeler.h:1-66`（全 66 行实查）
- `FRotator(ForceInit)` / `EForceInit`：`Core\Public\Math\Rotator.h`
- `UPROPERTY(transient)` 大小写不敏感：`UObject\ObjectMacros.h` 的说明符解析