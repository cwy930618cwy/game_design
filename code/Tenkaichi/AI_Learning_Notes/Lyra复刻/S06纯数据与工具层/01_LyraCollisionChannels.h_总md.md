# 01 — `Source\LyraGame\Physics\LyraCollisionChannels.h` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Physics\LyraCollisionChannels.h`（**24 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Physics\LyraCollisionChannels.h`
> **⚠️ S06 第 1 个文件**，也是「纯数据与工具层」的第一个——零依赖，纯宏定义。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：这个文件是**碰撞通道的别名表**——引擎给每个自定义碰撞通道起了个难听的编号名 `ECC_GameTraceChannel1`，Lyra 给它起了个人话名字 `Lyra_TraceChannel_Interaction`。

```text
不用它写代码：  TraceChannel = ECC_GameTraceChannel1;   ← 1 是什么？没人记得住
用它写代码：    TraceChannel = Lyra_TraceChannel_Interaction;  ← 一眼看懂
```

**关键点**：这些 `#define` 只是**编译期文本替换**，不占内存、没有运行时开销。但它们必须和 `Config\DefaultEngine.ini` 里的 `[/Script/Engine.CollisionProfile]` 段严格对应——文件第 7~8 行的注释就是在提醒这件事。

```text
┌──────────────────────────────────┐        ┌────────────────────────────────┐
│ LyraCollisionChannels.h          │        │ DefaultEngine.ini              │
│ #define Lyra_TraceChannel_       │◀──对应──▶│ +DefaultChannelResponses=      │
│   Interaction ECC_GameTrace      │        │  (Channel=ECC_GameTraceChannel1│
│   Channel1                       │        │   ,Name="Lyra_TraceChannel_    │
│                                  │        │   Interaction")                │
└──────────────────────────────────┘        └────────────────────────────────┘
      C++ 里的别名                                     编辑器里的显示名
```

改一边不改另一边 → 编辑器碰撞面板里名字对不上，射线检测用错通道，**且不报错**（最难查的一类 bug）。

---

## 二、内部结构全景

```text
LyraCollisionChannels.h（24 行）
├─ 版权注释（1）
├─ #pragma once（3）
├─ 空行（4、5）
├─ 块注释：改这里要同步改 DefaultEngine.ini（6-9）
├─ #define Lyra_TraceChannel_Interaction        ECC_GameTraceChannel1（12）
├─ #define Lyra_TraceChannel_Weapon             ECC_GameTraceChannel2（15）
├─ #define Lyra_TraceChannel_Weapon_Capsule     ECC_GameTraceChannel3（18）
├─ #define Lyra_TraceChannel_Weapon_Multi       ECC_GameTraceChannel4（21）
└─ 注释：ECC_GameTraceChannel5 留给 ShooterCore（23-24）
```

---

## 三、依赖分析

| 依赖 | 作用 | 源码位置 |
|---|---|---|
| `ECC_GameTraceChannel1~4` | 引擎预留的自定义碰撞通道 | `Engine\Classes\Engine\EngineTypes.h:1069~1072`（`enum ECollisionChannel` 在 1048 行） |
| `#pragma once` | 头文件去重 | 编译器内建 |

**★ 本文件不 include 任何东西**：

```text
为什么不用 #include "Engine/EngineTypes.h"？
├─ ECC_GameTraceChannel1 只在 .cpp 里被用到，
│  用到它的 .cpp 自己会 include EngineTypes.h
└─ .h 里只是 #define 一个文本别名，
   预处理阶段不检查该名字是否存在 → 不需要提前 include
```

> 这是 UE 里常见的「宏头文件」写法：**能用 #define 就不 include**，编译更快。

---

## 四、四条通道各管什么

| 通道 | 别名 | 用途 | 谁在用 |
|---|---|---|---|
| `ECC_GameTraceChannel1` | `Lyra_TraceChannel_Interaction` | 检测可交互物体 | `Interaction` 模块的交互射线 |
| `ECC_GameTraceChannel2` | `Lyra_TraceChannel_Weapon` | 武器射线，打**物理资产**（骨骼体的精确判定） | 射击命中判定 |
| `ECC_GameTraceChannel3` | `Lyra_TraceChannel_Weapon_Capsule` | 武器射线，打**胶囊体**（粗略快速判定） | 服务器端快速校验 |
| `ECC_GameTraceChannel4` | `Lyra_TraceChannel_Weapon_Multi` | 武器射线，**穿透多个 Pawn** 不停止 | 狙击枪 / 穿透弹 |

```text
Weapon 与 Weapon_Capsule 的区别（很重要的设计）：
├─ Weapon          → 命中物理资产（每个骨骼体独立碰撞），精确，但慢
├─ Weapon_Capsule  → 命中胶囊体，粗略，但快
└─ Lyra 的做法：客户端用 Weapon 做精确表现，
               服务器用 Capsule 做快速校验，两边结果对齐
```

第 5 个通道 `ECC_GameTraceChannel5` 在 Lyra 主工程里是**空的**，注释写明留给 `ShooterCore` 这个 GameFeature 插件（S23 才用）。

---

## 五、怎么教（推进节奏）

1. 本轮只教这一个文件：**三件套 = 本总 md + `01_LyraCollisionChannels.h复制文件.md` + `01_LyraCollisionChannels.h_参数列表.json`**。
2. 你照抄到 `Source\LyraGame\Physics\LyraCollisionChannels.h`（**需要新建 `Physics` 目录**）。
3. ⚠️ **第 12/15/18/21 行的对齐空格要照抄**：别名和值之间用 Tab + 空格对齐，Lyra 原文就是这样。
4. 敲完说「下一步」→ 剔注释逐字比对（`codeOurs == codeEngine` 且 `diff == 0`）→ 通过才发 02。

---

## 六、注意：本文件不能单独编译

它是一个**纯宏头文件**，没有任何 `.cpp` 包含它的话，编译时它根本不会被读取。真正的效果要等 S16（Weapons）和 S16（Interaction）开始写射线检测时才体现。

---

**下一步**：第 2 个文件 `Source\LyraGame\Physics\PhysicalMaterialWithTags.h` + `.cpp`（带标签的物理材质）。