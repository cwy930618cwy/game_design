# 01 — `LyraCollisionChannels.h` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Physics\LyraCollisionChannels.h`（**24 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Physics\LyraCollisionChannels.h`
> **用法**：照着下面代码逐行敲。**注释在每行上方，敲的时候整行 `//` 都不要抄**（第 6~9 行的块注释要敲成中文注释，原英文块注释不抄）。
> ⚠️ **本文件需要先新建 `Physics` 目录**。

---

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致宏重定义
#pragma once


// 修改本文件时必须同步修改 DefaultEngine.ini 的 [/Script/Engine.CollisionProfile] 段
// 否则编辑器碰撞面板里的通道名会对不上，且不报错
// 这些信息也会随实例一起保存

// 交互检测通道；用于检测可交互的 Actor / 组件
#define Lyra_TraceChannel_Interaction					ECC_GameTraceChannel1

// 武器通道；打物理资产而不是胶囊体（精确骨骼体判定）
#define Lyra_TraceChannel_Weapon						ECC_GameTraceChannel2

// 武器通道；打 Pawn 胶囊体而不是物理资产（快速粗略判定）
#define Lyra_TraceChannel_Weapon_Capsule				ECC_GameTraceChannel3

// 武器通道；穿透多个 Pawn 而不在第一个命中处停止
#define Lyra_TraceChannel_Weapon_Multi					ECC_GameTraceChannel4

// 通道 5 由 ShooterCore 这个 GameFeature 插件占用（本项目主模块不使用）
// 通道 5 的引擎枚举名（ECC_GameTraceChannel5），本模块不使用
```

---

## 本段新元素

### ① `#pragma once`（第 3 行）

```text
┌─ 是什么：编译器指令，不是 #include
├─ 作用：同一个 .cpp 里第二次 include 本文件时，整个文件被跳过
├─ 与 #ifndef XXX_H 的区别：
│   ├─ #pragma once   → 按物理文件路径判重，一行搞定，现代编译器全支持
│   └─ #ifndef        → 按宏名判重，需要三行，且不同路径的同名文件会失效
└─ UE 项目统一用 #pragma once
```

### ② `#define 别名 值`（第 12/15/18/21 行）

```text
#define Lyra_TraceChannel_Interaction		ECC_GameTraceChannel1
        └──────── 别名 ────────┘        └── 真实值 ──┘

├─ 预处理阶段：编译器把所有 Lyra_TraceChannel_Interaction 文本替换成 ECC_GameTraceChannel1
├─ 运行时开销：零（宏在编译后就消失了）
└─ 类型安全：没有（宏不检查类型，写错只会在使用处报错）
```

### ③ 对齐用的 Tab（第 12/15/18/21 行）

```text
Lyra 原文用「Tab + 空格」把四个值对齐到同一列：
第 12 行  别名后 5 个 Tab
第 15 行  别名后 6 个 Tab
第 18 行  别名后 4 个 Tab
第 21 行  别名后 5 个 Tab

照抄即可；如果觉得难数，敲成「Tab 直到值大致对齐」也可以，
但剔注释比对时空白差异会被视为差异，建议严格按上表敲
```

### ④ 为什么第 24 行是 `// 通道 5 的引擎枚举名（ECC_GameTraceChannel5），本模块不使用` 而不是 `#define`

```text
这是「占位注释」：
├─ Lyra 主模块只用 1~4 号通道
├─ 5 号被 ShooterCore 插件占用了（S23 才出现）
└─ 写一行注释说明「这个编号被谁占了」，避免以后重复分配

★ 注意：这一行是「被注释掉的代码」，按铁律要**抄**（不是删掉）
```

### ⑤ 块注释 `/** ... */`（第 6~9 行）

```text
原文是英文三行块注释，讲「改这里要同步改 ini」。
按铁律：英文注释一律改中文 → 讲义里压成 3 行 // 注释

★ 不能删掉它：它承载了「C++ 宏 与 ini 必须同步」这个关键信息
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| 文件行数 | 24 行 |
| 是否需要 include 任何头文件 | **不需要**（本文件全是宏） |
| 第 12/15/18/21 行 | 别名与值之间有 Tab 对齐 |
| 第 24 行 | 是 `// 通道 5 的引擎枚举名（ECC_GameTraceChannel5），本模块不使用`，被注释掉了但必须存在 |
| 目录 | 新建了 `Source\LyraGame\Physics\` |