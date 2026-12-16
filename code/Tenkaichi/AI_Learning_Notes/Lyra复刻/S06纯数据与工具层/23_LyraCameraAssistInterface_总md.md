# 23 — `Camera\LyraCameraAssistInterface.h` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Camera\LyraCameraAssistInterface.h`（**41 行**，**无 `.cpp`**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Camera\LyraCameraAssistInterface.h`
> **⚠️ S06 第 23 个文件**，组⑥ 第 2 轮。
> **⚠️ 先建目录**：`Source\LyraGame\Camera\`（一级，目前还不存在）。
> **⚠️ 三个方法全是「带默认实现的虚函数」** —— **没有一个 `= 0` 纯虚**。
> **⚠️ 第 40 行函数名拼写错误 `Pentration`（少 e）** —— 源项目原文，照抄不发修正。
> ⚠️ 按你最新要求：**本轮只出两件**（总 md + 复制文件 md），**不再生成 json**。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：第三人称摄像机被挡住时，向周围的 Actor 打三个「求助电话」。

```text
场景：玩家背靠墙壁，摄像机退到墙后 → 看不见角色了

摄像机需要问三件事：
├─ ① 哪些东西你可以穿透？        GetIgnoredActorsForCameraPentration
│     → 返回列表：Pawn / 载具 / 视角目标…别挡我
├─ ② 真正要防止穿进去的是谁？    GetCameraPreventPenetrationTarget
│     → 返回 TOptional<AActor*>（可空）
└─ ③ 我穿到你身上了               OnCameraPenetratingTarget
      → 回调，让你把自己隐藏起来

三个方法都给了「默认行为」（空实现 / 返回空），
所以 Actor 想参与就重写，不想参与就什么都不写。
```

**为什么全是「带默认实现」而不是 `= 0` 纯虚**：

```text
├─ 摄像机辅助是「增强」不是「契约」
├─ 未实现时默认行为本来就合理：
│   ├─ 返回空列表 → 没有要穿透的对象
│   ├─ 返回空 TOptional → 用默认 ViewTarget
│   └─ 空函数 → 穿透时什么都不做
└─ 强制实现反而给所有 Actor 添负担
```

---

## 二、九个设计要点

### ① `UINTERFACE(BlueprintType)` —— 只有 BlueprintType（第 17 行）

```cpp
UINTERFACE(BlueprintType)
```

```text
★ 全工程第一个「只带 BlueprintType 的 UINTERFACE」

| 文件 | UINTERFACE 说明符 |
|---|---|
| 15 号 | `()` 空括号 |
| 19/20 号 | `MinimalAPI, meta = (CannotImplementInterfaceInBlueprint)` |
| 22 号 | `meta=(CannotImplementInterfaceInBlueprint)` |
| 23 号（本轮） | **`BlueprintType`** |

为什么是 BlueprintType：
├─ 允许蓝图把这个接口当变量类型用（如 Cast To ILyraCameraAssistInterface 节点）
├─ 没有 CannotImplementInterfaceInBlueprint → 蓝图也能实现它
│   （与 19/20/22 号相反）
└─ 为什么蓝图能实现：三个方法全是带默认实现的虚函数（无纯虚），蓝图实现完全可行
```

### ② 三个方法全是带默认实现的虚函数（第 40 / 49 / 57 行）

```cpp
virtual void GetIgnoredActorsForCameraPentration(TArray<const AActor*>& OutActorsAllowPenetration) const { }
virtual TOptional<AActor*> GetCameraPreventPenetrationTarget() const
{
	return TOptional<AActor*>();
}
virtual void OnCameraPenetratingTarget() { }
```

```text
★ 与 15/19 号对比：那些接口都有 = 0 纯虚（派生类必须实现）
★ 本文件一个 = 0 都没有 —— 三个都是可选的「默认行为」

★ 三种函数体写法同时在文件里出现：
| 行 | 写法 |
|---|---|
| 40 | `{ }` 单行，大括号间一个空格 |
| 49~52 | 多行（`{` 换行 `return ...;` 换行 `}`） |
| 57 | `{ }` 单行，大括号间一个空格 |
```

### ③ 函数名拼写错误 `Pentration`（第 40 行）★

```cpp
virtual void GetIgnoredActorsForCameraPentration(TArray<const AActor*>& OutActorsAllowPenetration) const { }
                                       ↑ 少了 e
```

```text
★ 源项目原文就是 Pentration（正确拼写是 Penetration）

├─ 这不是打字错误
├─ 同一行的形参名却写对了：OutActorsAllowPenetration（带 e）
├─ 同一行里错一个对一个
├─ ★ 铁律：源项目细节原样保留，不许「顺手修正」
└─ 改对了剔注释比对就会出现 1 条差异
```

### ④ `TOptional<AActor*>` —— 全工程首次出现（第 49 行）

```cpp
virtual TOptional<AActor*> GetCameraPreventPenetrationTarget() const
{
	return TOptional<AActor*>();
}
```

```text
★ 第一个用到 TOptional 的文件

TOptional<T> 是什么：
├─ 「可能有值，也可能没有」的容器（等价于 std::optional）
├─ 与指针 nullptr 的区别：
│   ├─ 指针的 nullptr 表示「没有对象」
│   ├─ TOptional 的空表示「这里没有给出选择」
│   └─ 语义更明确：调用方写 .IsSet() 而不是判 nullptr
└─ 这里返回 TOptional<AActor*>：
    ├─ 有值 → 「请防止穿透这个 Actor」
    └─ 空 → 「我没指定，用默认行为（ViewTarget 自身）」

★ 默认返回空 TOptional：return TOptional<AActor*>();
```

### ⑤ 三个方法的 const 不一致（第 40 / 49 / 57 行）

```cpp
virtual void GetIgnoredActorsForCameraPentration(...) const { }    // ✅ 有 const
virtual TOptional<AActor*> GetCameraPreventPenetrationTarget() const  // ✅ 有 const
virtual void OnCameraPenetratingTarget() { }                       // ❌ 无 const
```

```text
★ 前两个有 const，第三个没有 —— 源项目原文

为什么前两个有 const：它们是「查询」（只读）
为什么第三个没有：OnCameraPenetratingTarget 是「事件回调」，
  语义上可能修改自身（隐藏自己 / 改材质 / 播动画）

★ 注意：const 成员函数里仍可有非 const 引用形参
  （改的是调用方的容器，不是自己的成员）
```

### ⑥ 第 14 行 `/** */` 只有一个空格（第 14 行）

```cpp
/** */
UINTERFACE(BlueprintType)
```

```text
★ 对比 18/19/20 号的 `/**  */`（两个空格）

├─ 18 号第 15 行：`/**  */`（两个空格）
├─ 19 号 5 处：`/**  */`（两个空格）
├─ 20 号第 19 行：`/**  */`（两个空格）
└─ 23 号第 14 行：`/** */`（**一个空格**）

★ 铁律：源项目细节原样保留，空格数量也要一致
```

### ⑦ 第 31 行行尾有一个空格（中文块注释里）

```cpp
	 * unimplemented will remain true.  However, sometimes the view target, isn't the same as the root actor 
	 * you need to keep in frame.
```

```text
★ 源项目第 31 行（英文块注释第二行）行尾有一个空格（`root actor ` 之后）

├─ 肉眼看不出来
├─ ★ 敲的时候：写完 `root actor` 后按一下空格再回车
└─ ★ 铁律：源项目特殊空白原样保留
```

### ⑧ 三个方法的「输出方向」各不相同（第 40 / 49 / 57 行）

```text
| 方法 | 形参 | 返回值 | 输出方式 |
|---|---|---|---|
| GetIgnoredActorsForCameraPentration | TArray<const AActor*>& OutActorsAllowPenetration | void | 引用形参（Out 前缀） |
| GetCameraPreventPenetrationTarget | 无 | TOptional<AActor*> | 返回值 |
| OnCameraPenetratingTarget | 无 | void | 无输出，纯回调 |

★ 第一种与 19 号 GatherInteractionOptions 的 Builder 同款（引用形参输出）
★ 第二种与 20 号 ChooseBestInteractionOption 同款（返回值输出）
★ 第三种是纯通知回调
```

### ⑨ 不继承引擎接口 + 新写法宏（第 19 / 26 行）

```cpp
class ULyraCameraAssistInterface : public UInterface   // 直接继承 UInterface
{
	GENERATED_BODY()          // 新写法
};

class ILyraCameraAssistInterface                       // 不继承任何东西
{
	GENERATED_BODY()          // 新写法
};
```

```text
★ 与 22 号对比：
├─ 22 号：接口继承引擎接口（UGenericTeamAgentInterface / IGenericTeamAgentInterface）
└─ 23 号：直接继承 UInterface（不继承任何引擎接口），I 类干脆不继承

★ 与 19/20 号一致：用 GENERATED_BODY()（新写法）
★ 与 15/22 号不同：那两个用 GENERATED_UINTERFACE_BODY / GENERATED_IINTERFACE_BODY（老写法）

★ 本文件**零前置声明** —— AActor 靠第 7 行 CoreMinimal.h 间接包含
```

---

## 三、内部结构全景

```text
LyraCameraAssistInterface.h（41 行代码 / 58 行含注释）
├─ 版权注释（1）
├─ #pragma once（4）
├─ #include "CoreMinimal.h"（7）
├─ #include "UObject/Interface.h"（9）
├─ #include "LyraCameraAssistInterface.generated.h"（12）★ 必须最后
├─ /** */（14）★ 只有一个空格
├─ UINTERFACE(BlueprintType)（17）★ 只有 BlueprintType
├─ class ULyraCameraAssistInterface : public UInterface（19）
│  └─ GENERATED_BODY()（22）★ 新写法
├─ };（23）
├─ class ILyraCameraAssistInterface（26）★ 不继承任何东西
│  ├─ GENERATED_BODY()（29）★ 新写法
│  ├─ public:（31）
│  ├─ 块注释（32~36）★ 已译中文
│  ├─ GetIgnoredActorsForCameraPentration（40）★ 拼写错误 Pentration
│  ├─ 块注释（42~46）★ 已译中文
│  ├─ GetCameraPreventPenetrationTarget（49~52）★ TOptional 多行
│  ├─ 单行块注释（54）★ 已译中文
│  └─ OnCameraPenetratingTarget（57）★ 无 const
└─ };（58）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `CoreMinimal.h` | `TArray`、`TOptional`、`AActor` 声明 | 引擎 | ✅ |
| `UObject/Interface.h` | `UInterface`、`GENERATED_BODY` 接口语义 | 引擎 | ✅ |
| `AActor` | 第 40 / 49 行形参 | 引擎（靠间接包含，无前置声明） | ✅ |

> ✅ **本轮零悬空依赖，可独立编译**。

---

## 五、怎么教（推进节奏）

1. 本轮教 **两件**（总 md + 复制文件 md）—— 按你要求不再出 json。
2. ⚠️ **先建目录** `Source\LyraGame\Camera\`。
3. ⚠️ **第 40 行 `Pentration` 少 e** —— 照抄不改。
4. ⚠️ **第 31 行块注释里行尾有空格** —— 保留。
5. ⚠️ **第 14 行 `/** */` 一个空格**（对比 18 号两个）。
6. ⚠️ **三个方法全带默认实现，无 `= 0`**。
7. ⚠️ **`TOptional` 全工程首次** —— 讲清与 nullptr 的区别。
8. 敲完说「下一步」→ 剔注释逐字比对 → 通过才发 24 号。

---

## 六、本文件在项目里的位置

```text
现在：一个没人实现的摄像机辅助接口
往后：
├─ S18 摄像机系统：ALyraCameraManager / 视角目标类实现它
├─ S14 玩法：Pawn / 载具实现它，提供「允许穿透」列表
└─ 组⑥ 依赖链（22 → 23 → 24 → ... → 28）：
    22 LyraTeamAgentInterface  ✅
     ↓
    23 LyraCameraAssistInterface（本轮）
     ↓
    24 LyraPenetrationAvoidanceFeeler（穿透避让触须）
```

---

**下一步**：第 24 轮 `Source\LyraGame\Camera\LyraPenetrationAvoidanceFeeler.h`（66 行，穿透避让触须 —— 摄像机穿墙避让的射线参数）。