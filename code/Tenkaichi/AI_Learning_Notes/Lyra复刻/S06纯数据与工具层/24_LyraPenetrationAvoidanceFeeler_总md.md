# 24 — `Camera\LyraPenetrationAvoidanceFeeler.h` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Camera\LyraPenetrationAvoidanceFeeler.h`（**66 行**，**无 `.cpp`**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Camera\LyraPenetrationAvoidanceFeeler.h`
> **⚠️ S06 第 24 个文件**，组⑥ 第 3 轮（目录已存在，第 23 轮已建 `Camera\`）。
> **⚠️ 全工程第一次「USTRUCT 里写构造函数」** —— 前 23 个 USTRUCT 都是纯数据、零成员函数。
> **⚠️ 第 40~41 行连续两个空行**；**第 69~73 行九个 Tab 缩进**；**第 69~72 行行尾各一个空格**。
> **⚠️ 第 49 行 `UPROPERTY(transient)` 全小写** —— 源项目原文，不是 `Transient`。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：摄像机避让的「**猫胡子**」—— 从摄像机往几个方向探出去的射线。

```text
场景：玩家背靠墙，摄像机往后拉会穿进墙里

做法：从摄像机向四周探出若干条「触须」（射线）
├─ 哪条触须先碰到墙 → 摄像机就往反方向缩回来
├─ 每根触须可以配：
│   ├─ 朝哪个方向探（相对主射线的偏移角度）
│   ├─ 撞到墙 / 撞到 Pawn 时各占多少权重
│   ├─ 探多粗（Sweep 球半径）
│   └─ 多久探一次（性能优化）
└─ 一个 FLyraPenetrationAvoidanceFeeler 就是「一根触须的配置」
```

**六个字段的语义**：

| 字段 | 类型 | 说明 |
|---|---|---|
| `AdjustmentRot` | `FRotator` | 相对主射线的方向偏移 |
| `WorldWeight` | `float` | 撞到世界（墙 / 地面）时的影响权重 |
| `PawnWeight` | `float` | 撞到 Pawn 时的权重（**设 0 = 完全不检测 Pawn**） |
| `Extent` | `float` | 探测球半径（Sweep 的粗细） |
| `TraceInterval` | `int32` | 上次没撞到时，两次探测之间隔多少帧 |
| `FramesUntilNextTrace` | `int32` | 距离下一次探测还有几帧（**运行时状态**） |

---

## 二、十个设计要点

### ① 全工程第一次「USTRUCT 里写构造函数」（第 56~65 / 68~81 行）

```cpp
struct FLyraPenetrationAvoidanceFeeler
{
	GENERATED_BODY()

	... 六个 UPROPERTY ...

	FLyraPenetrationAvoidanceFeeler()          // 默认构造
		: AdjustmentRot(ForceInit)
		, WorldWeight(0)
		, PawnWeight(0)
		, Extent(0)
		, TraceInterval(0)
		, FramesUntilNextTrace(0)
	{
	}

	FLyraPenetrationAvoidanceFeeler(const FRotator& InAdjustmentRot, ...)   // 带参构造
		: AdjustmentRot(InAdjustmentRot)
		, ...
	{
	}
};
```

```text
★ 前 23 个 USTRUCT 全是「纯数据、零成员函数」
★ 本文件第一次在 USTRUCT 里写成员函数（两个构造函数）

为什么需要：
├─ 默认构造：六字段初始化成「中性值」（AdjustmentRot 用 ForceInit，其余 0）
├─ 带参构造：一次填好六个字段，调用方写一行就配好一根触须
└─ 没有它们，字段会是未初始化的垃圾值

★ 合规性：USTRUCT 可以有构造函数
  （构造函数里不访问 UObject / 反射系统即合规）
```

### ② `UPROPERTY(transient)` 全小写（第 49 行）

```cpp
UPROPERTY(transient)
int32 FramesUntilNextTrace;
```

```text
★ 平时见到的写法是首字母大写的 Transient
★ 源项目这里写的是全小写 transient
★ UE 的说明符解析**大小写不敏感**，两种都能编过
★ 铁律：源项目原文照抄，不许「统一」成 Transient
└─ 语义不变：不参与序列化 / 存档，纯运行时状态

为什么这个字段要 transient：
├─ FramesUntilNextTrace 是「还要等几帧再探测」的计数器
├─ 运行时状态量，不该存进关卡存档 / 资产文件
```

### ③ `USTRUCT()` 空括号 —— 没有 BlueprintType（第 17 行）

```cpp
USTRUCT()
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
└─ 所以不给
```

### ④ 五个 `UPROPERTY(EditAnywhere, Category=PenetrationAvoidanceFeeler)`（第 27 / 31 / 35 / 39 / 43 行）

```cpp
UPROPERTY(EditAnywhere, Category=PenetrationAvoidanceFeeler)
FRotator AdjustmentRot;
```

```text
├─ 前五个字段是**配置参数** → EditAnywhere + Category=PenetrationAvoidanceFeeler
├─ 第六个字段（FramesUntilNextTrace）是 **UPROPERTY(transient)**，没有 EditAnywhere
│   └─ 它是运行时状态，不可编辑、不序列化

★ 注意 Category= 等号两边无空格（与 19/20 号 meta = (...) 有空格不同）
★ 五个说明符逐字相同，源项目原文
```

### ⑤ `ForceInit`（第 57 行）

```cpp
: AdjustmentRot(ForceInit)
```

```text
├─ ForceInit 是引擎里的全局枚举值（EForceInit）
├─ 用它构造 FRotator = 「零旋转」的初始化标记
├─ 等效于 FRotator(0, 0, 0)，但写法更明确（「强制初始化」）
├─ FRotator 有专门的构造函数 FRotator(EForceInit)
└─ 类似用法：FVector(ForceInit)、FQuat(ForceInit)
```

### ⑥ 九个 Tab 的续行缩进 + 行尾空格（第 69~73 行）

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

├─ 正常写法（对齐左括号）：1 个 Tab + 33 个空格
├─ 源项目写法：9 个 Tab（第 1 个对齐函数名，其余 8 个往右推）

★ 第 69~72 行**行尾各有一个空格**（`InWorldWeight, ` 等）
├─ 源项目原文（Editor 里的行尾空白）
└─ ★ 铁律：源项目特殊空白原样保留

★ 实操：写完 `const float& InWorldWeight,` 后按一下空格再回车
```

### ⑦ 第 40~41 行连续两个空行

```cpp
	int32 FramesUntilNextTrace;


	FLyraPenetrationAvoidanceFeeler()
```

```text
├─ 第 40、41 行都是纯空行（0 字符）
├─ 源项目原文 —— 字段区与构造函数区之间多留了一个空行
├─ 对比 18 号（InteractionQuery）也是两个连续空行
└─ ★ 照抄，别只留一个空行
```

### ⑧ 初始化列表逗号在行首（第 57~62 / 74~79 行）

```cpp
	FLyraPenetrationAvoidanceFeeler()
		: AdjustmentRot(ForceInit)
		, WorldWeight(0)
		, PawnWeight(0)
		...
```

```text
├─ 与 19 号 FInteractionOptionBuilder 同款风格：逗号在**行首**
├─ 第 57 行是 `: AdjustmentRot(ForceInit)`（冒号在前）
├─ 第 58~62 行是 `, 成员(初值)`（逗号在前）
└─ 两个构造函数都是这个风格（共 12 行）
```

### ⑨ 两个构造函数默认值写在定义处（第 72 / 73 行）

```cpp
const int32& InTraceInterval = 0,
const int32& InFramesUntilNextTrace = 0)
```

```text
├─ 后两个形参有默认值 `= 0`
├─ 本文件构造函数**内联在类里**，所以默认值出现在定义处是唯一选择
├─ 对比 16 号 ALyraTaggedActor：声明在 .h、定义在 .cpp，默认值只写 .h
└─ 为什么后两个有默认值：调用方往往不关心（用 0 就行），省掉两个参
```

### ⑩ 两个构造函数的参数类型全用 `const T&`（第 52~57 行）

```cpp
FLyraPenetrationAvoidanceFeeler(const FRotator& InAdjustmentRot,
								const float& InWorldWeight, 
								const float& InPawnWeight, 
								const float& InExtent, 
								const int32& InTraceInterval = 0, 
								const int32& InFramesUntilNextTrace = 0)
```

```text
★ 连 float / int32 这种标量也用了 const&（源项目原文）

├─ 通常建议：float / int32 → 按值传（拷贝比引用还快）
├─ 源项目这里全部用 const T&
├─ 为什么：可能是为了与 FRotator& 保持风格统一
└─ ★ 照抄，不许「优化」成按值
```

---

## 三、内部结构全景

```text
LyraPenetrationAvoidanceFeeler.h（66 行代码 / 82 行含注释）
├─ 版权注释（1）
├─ #pragma once（4）
├─ #include "CoreMinimal.h"（7）
├─ #include "LyraPenetrationAvoidanceFeeler.generated.h"（10）★ 必须最后
├─ 块注释（12~14）★ 已译中文
├─ USTRUCT()（17）★ 第一个空括号 USTRUCT
├─ struct FLyraPenetrationAvoidanceFeeler（20）
│  ├─ GENERATED_BODY()（23）
│  ├─ AdjustmentRot（25~28）★ 单行块注释已译
│  ├─ WorldWeight（30~32）
│  ├─ PawnWeight（34~36）
│  ├─ Extent（38~40）
│  ├─ TraceInterval（42~44）
│  ├─ FramesUntilNextTrace（46~50）★ UPROPERTY(transient) 小写
│  ├─ （51~52 行连续两个空行）
│  ├─ 默认构造函数（56~65）★ 逗号行首
│  ├─ 带参构造函数（68~81）★ 9 Tab 缩进 + 行尾空格
│  └─ };（82）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `CoreMinimal.h` | `FRotator`、`float`、`int32`、`ForceInit` | 引擎 | ✅ |

> ✅ **本轮零悬空依赖，可独立编译**。
> ★ 没有前置声明 —— 没有任何 UObject 指针字段。

---

## 五、怎么教（推进节奏）

1. 本轮**只出两件**（总 md + 复制文件 md），**无 json**。
2. ⚠️ **第 17 行 `USTRUCT()` 空括号** —— 第一个不带 BlueprintType 的。
3. ⚠️ **第 49 行 `UPROPERTY(transient)` 小写** —— 别写成 `Transient`。
4. ⚠️ **第 40~41 行连续两个空行**。
5. ⚠️ **第 69~73 行九个 Tab 缩进 + 第 69~72 行行尾各一个空格** —— 这两处最容易漏。
6. ⚠️ **第 57 行 `ForceInit` 不是 0**。
7. ⚠️ **六个形参全用 `const T&`**（连 float 也是）。
8. 敲完说「下一步」→ 剔注释逐字比对 → 通过才发 25 号。

---

## 六、本文件在项目里的位置

```text
现在：一根还没被用上的「触须配置」
往后：
├─ S18 摄像机系统：ULyraCameraMode / ULyraCameraComponent 里有一组触须数组
└─ 组⑥ 依赖链（22 → 23 → 24 → ... → 28）：
    22 LyraTeamAgentInterface  ✅
     ↓
    23 LyraCameraAssistInterface  ✅
     ↓
    24 LyraPenetrationAvoidanceFeeler（本轮）
     ↓
    25 LyraCharacterPartTypes（角色部件类型）
```

---

**下一步**：第 25 轮 `Source\LyraGame\Cosmetics\LyraCharacterPartTypes.h`（77 行，角色部件类型）。