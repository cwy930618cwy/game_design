# 23 — `Camera\LyraCameraAssistInterface.h` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Camera\LyraCameraAssistInterface.h`（**41 行**，**无 `.cpp`**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Camera\LyraCameraAssistInterface.h`
> **用法**：照着下面代码逐行敲。**注释在每行上方，敲的时候整行 `//` 都不要抄**（`/** */` 块注释已全部译成中文，`/**` `*/` 保留）。
>
> ⚠️ **先建目录**：`Source\LyraGame\Camera\`（一级，目前还不存在）。
> ⚠️ **本轮无 `.cpp`** —— 41 行全在头文件里。
> ⚠️ **三个方法全是「带默认实现的虚函数」**（没有一个 `= 0` 纯虚）—— 与 15/19 号的纯虚接口写法不同。
> ⚠️ **第 40 行函数名有拼写错误 `Pentration`（少了 e）** —— 源项目原文，照抄不改。
> ⚠️ **第 14 行的 `/** */` 只有一个空格**（对比 18 号的 `/**  */` 是两个空格）。

---

## 一、先看全貌

```text
这个文件解决什么问题：第三人称摄像机穿墙 / 遮挡时，怎么办？

场景：玩家背靠墙壁，摄像机退到墙后 → 看不见角色了

Lyra 给了摄像机三个「求助电话」（接口方法）：
├─ GetIgnoredActorsForCameraPentration → 「这些 Actor 你别挡我」
│   返回一个列表：Pawn / 载具 / 视角目标…摄像机可以穿透它们
├─ GetCameraPreventPenetrationTarget → 「真正要防止穿进去的是这个目标」
│   返回 TOptional<AActor*>（可空）
└─ OnCameraPenetratingTarget → 「我现在穿到目标身上了」回调
    UI / 角色可以借此把目标隐藏
```

**与前 22 号的对比**：

| | 22 号 `ILyraTeamAgentInterface` | 23 号 本文件 |
|---|---|---|
| 接口宏 | `GENERATED_UINTERFACE_BODY` / `GENERATED_IINTERFACE_BODY` | **`GENERATED_BODY`**（新写法） |
| `UINTERFACE` 说明符 | 只有 `meta=(...)` | **只有 `BlueprintType`** |
| 纯虚 `= 0` | 无（全是带默认实现） | **无**（全是带默认实现） |
| 继承 | 继承引擎 `IGenericTeamAgentInterface` | **不继承任何东西** |
| 有 `.cpp` | 有 | **无** |

---

## 二、`LyraCameraAssistInterface.h`（41 行代码 / 58 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致重复定义
#pragma once

// 引入引擎基础类型；TArray / TOptional / AActor 都靠它带进
#include "CoreMinimal.h"
// 引入接口基础设施；UInterface 与 GENERATED_BODY 的接口语义在这里
#include "UObject/Interface.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字必须与 .h 同名
#include "LyraCameraAssistInterface.generated.h"

/** */
// 声明 UINTERFACE；★ 只有一个说明符 BlueprintType（注意这里没有 MinimalAPI、没有 meta）
// ★ 注意第 14 行 `/** */` 中间只有**一个空格**（对比 18 号是两个空格）
UINTERFACE(BlueprintType)
// U 类（壳）；★ 继承 UInterface；★ 没有 LYRAGAME_API
class ULyraCameraAssistInterface : public UInterface
{
	// ★ 新写法宏（与 19/20 号一致，不是 15/22 号的老写法）
	GENERATED_BODY()
};

// I 类（本体）；★ 不继承任何东西；★ 没有 LYRAGAME_API；★ 没有前置声明
class ILyraCameraAssistInterface
{
	// ★ 新写法宏（与 19/20 号一致）
	GENERATED_BODY()

public:
	/**
	 * 取得「允许摄像机穿透」的 Actor 列表。在第三人称摄像机里很有用：
	 * 当你需要跟随摄像机忽略某些对象时（例如一批视角目标、Pawn、
	 * 载具等等）。
	 */
	// 虚函数，带空的函数体 `{ }` —— 派生类可选重写，不重写就不给任何可穿透对象
	// ★ 函数名里 Pentration 少了一个 e —— 源项目原文的拼写错误，照抄不改
	// ★ 形参是 TArray<const AActor*>& 非 const 引用，函数往里填；末尾 const
	virtual void GetIgnoredActorsForCameraPentration(TArray<const AActor*>& OutActorsAllowPenetration) const { }

	/**
	 * 要防止穿透的目标 Actor。通常几乎总是视角目标（ViewTarget）；
	 * 若不实现，这一默认行为保持不变。不过，有时视角目标并不是你想要保持在
	 * 画面里的那个根 Actor。
	 */
	// 返回 TOptional<AActor*>（可空的值类型）；默认返回空 TOptional，表示「用默认行为」
	// ★ 函数体写成**多行**（`{` 换行 `return ...;` 换行 `}`），不是 `{ }` 单行
	virtual TOptional<AActor*> GetCameraPreventPenetrationTarget() const
	{
		return TOptional<AActor*>();
	}

	/** 摄像机穿透焦点目标时调用。可用于在目标被重叠时把它隐藏起来。 */
	// 空实现 `{ }` —— 派生类可选重写，做「被穿透时隐藏自己」之类的表现
	// ★ 这个函数**没有 const**（对比前两个都有 const）
	virtual void OnCameraPenetratingTarget() { }
};
```

---

## 本段新元素

### ① `UINTERFACE(BlueprintType)` —— 只有 BlueprintType 一个说明符（第 17 行）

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
├─ 允许蓝图把这个接口当变量类型用 / 在蓝图函数里引用
├─ 没有 CannotImplementInterfaceInBlueprint → 蓝图也能实现它
│   （与 19/20/22 号相反）
└─ 为什么蓝图能实现：三个方法都是带默认实现的虚函数（无纯虚），
    蓝图实现完全可行
```

### ② 三个方法**全是带默认实现的虚函数**，没有一个 `= 0`（第 40 / 49 / 57 行）

```cpp
virtual void GetIgnoredActorsForCameraPentration(...) const { }
virtual TOptional<AActor*> GetCameraPreventPenetrationTarget() const { return ...; }
virtual void OnCameraPenetratingTarget() { }
```

```text
★ 与 15/19 号对比：那些接口都有 = 0 纯虚（派生类必须实现）
★ 本文件一个 = 0 都没有 —— 三个都是可选的「默认行为」

为什么不需要 = 0：
├─ 摄像机辅助接口是「增强」不是「契约」
├─ 未实现时默认行为已经合理：
│   ├─ 返回空列表 → 没有要穿透的对象
│   ├─ 返回空 TOptional → 用默认 ViewTarget
│   └─ 空函数 → 穿透时什么都不做
└─ 实现者按需重写

★ 三种函数体写法同时在文件里出现：
| 行 | 写法 |
|---|---|
| 40 | `{ }` 单行，大括号间一个空格 |
| 49~52 | 多行（`{` 换行 `return ...;` 换行 `}`） |
| 57 | `{ }` 单行，大括号间一个空格 |
```

### ③ 函数名拼写错误 `Pentration`（第 40 行）★ 源项目原文

```cpp
virtual void GetIgnoredActorsForCameraPentration(TArray<const AActor*>& OutActorsAllowPenetration) const { }
                                       ↑ 少了 e
```

```text
★ 源项目原文就是 Pentration（正确拼写是 Penetration）

├─ 这不是我的打字错误
├─ 注意同一行的形参名却写对了：OutActorsAllowPenetration（带 e）
├─ 同一行里错一个对一个
├─ ★ 铁律：源项目细节原样保留，不许「顺手修正」
└─ 校验时若改对了，剔注释比对会出现 1 条差异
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

为什么用 TOptional<AActor*> 而不是 AActor*：
├─ 若返回 AActor* nullptr：调用方分不清「没有目标」和「目标是 nullptr」
├─ TOptional 明确区分「有目标（可能是 nullptr）」和「未指定」
└─ 与引擎的 GetViewTarget 系列 API 保持一致风格

★ 默认返回空 TOptional：return TOptional<AActor*>();
  （构造一个空的可选值）
```

### ⑤ 三个方法的 const 不一致（第 40 / 49 / 57 行）

```cpp
virtual void GetIgnoredActorsForCameraPentration(...) const { }     // ✅ 有 const
virtual TOptional<AActor*> GetCameraPreventPenetrationTarget() const   // ✅ 有 const
virtual void OnCameraPenetratingTarget() { }                        // ❌ 无 const
```

```text
★ 前两个有 const，第三个没有 —— 源项目原文

为什么前两个有 const：
├─ 它们只「查询」（只读），不改自身状态
└─ 形参 OutActorsAllowPenetration 是非 const 引用 —— 改的是调用方的容器，不是自己

为什么第三个没有 const：
├─ OnCameraPenetratingTarget 是「事件回调」，语义上可能修改自身
│   （比如隐藏自己 / 改变材质 / 触发动画）
└─ 所以不给 const

★ 注意：即使前两个有 const，形参 TArray<...>& 仍然是非 const 引用
  （这是 C++ 的 const 成员函数可以改「引用形参指向的对象」的规则）
```

### ⑥ 第 14 行 `/** */` 只有一个空格（第 14 行）

```cpp
/** */
UINTERFACE(BlueprintType)
```

```text
★ 对比：18 号 / 19 号 / 20 号的空块注释是 `/**  */`（两个空格）

├─ 18 号第 15 行：`/**  */`（两个空格）
├─ 19 号 5 处：`/**  */`（两个空格）
├─ 20 号第 19 行：`/**  */`（两个空格）
└─ 23 号第 14 行：`/** */`（**一个空格**）

★ 铁律：源项目细节原样保留，空格数量也要一致
```

### ⑦ 第 31 行行尾有一个空格（`.h` 第 31 行）

```cpp
	 * unimplemented will remain true.  However, sometimes the view target, isn't the same as the root actor 
	 * you need to keep in frame.
```

```text
★ 源项目第 31 行（英文块注释的第二行）行尾有一个空格

├─ 在 `root actor ` 之后、换行之前
├─ 肉眼看不出来
├─ ★ 敲的时候：写完 `root actor` 后按一下空格再回车
└─ ★ 铁律：源项目特殊空白原样保留
```

### ⑧ 三个方法的「参数输出方向」（第 40 / 49 / 57 行）

```text
| 方法 | 形参 | 返回值 | 方向 |
|---|---|---|---|
| GetIgnoredActorsForCameraPentration | `TArray<const AActor*>& OutActorsAllowPenetration` | void | 输出（填进调用方数组） |
| GetCameraPreventPenetrationTarget | 无 | `TOptional<AActor*>` | 输出（通过返回值） |
| OnCameraPenetratingTarget | 无 | void | 通知（回调，无输出） |

★ 第一种用「引用形参」输出（Out 前缀），与 19 号 GatherInteractionOptions 的 Builder 同款
★ 第二种用「返回值」输出（与 20 号 ChooseBestInteractionOption 同款）
★ 第三种是纯回调 —— 只通知「发生了」，不给数据
```

### ⑨ 接口不继承任何东西，但用新写法宏（第 19 / 26 行）

```cpp
class ULyraCameraAssistInterface : public UInterface   // 直接继承 UInterface（不是引擎的某个接口）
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
```

### ⑩ 本文件没有前置声明（第 11 行是空行，第 14 行直接块注释）

```text
├─ AActor 出现在第 40 / 49 行（TArray<const AActor*> / TOptional<AActor*>）
├─ 但本文件**没有** class AActor; 前置声明
├─ 靠第 7 行 CoreMinimal.h 的间接包含带进 AActor 的声明
└─ ★ 铁律：源项目原文如此，照抄不补
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| 目录 | 新建了 `Source\LyraGame\Camera\`（**一级**） |
| 行数 | 代码 41 行 / 含注释 58 行 |
| 文件数 | 只有 `.h`，**没有 `.cpp`** |
| 第 14 行 | `/** */` —— **只有一个空格**（对比 18 号的两个空格） |
| 第 17 行 | `UINTERFACE(BlueprintType)` —— **只有 BlueprintType** |
| 第 19 行 | `class ULyraCameraAssistInterface : public UInterface` |
| 第 22 行 | `GENERATED_BODY()` —— **新写法** |
| 第 26 行 | `class ILyraCameraAssistInterface` —— **不继承任何东西** |
| 第 29 行 | `GENERATED_BODY()` —— **新写法** |
| 第 32~36 行 | 第一段英文块注释（已译中文，4 行正文） |
| **第 40 行** | `GetIgnoredActorsForCameraPentration` —— **`Pentration` 少 e** |
| 第 40 行 | 形参 `TArray<const AActor*>& OutActorsAllowPenetration` + `const { }` |
| 第 42~46 行 | 第二段英文块注释（已译中文，4 行正文） |
| 第 49 行 | `TOptional<AActor*> GetCameraPreventPenetrationTarget() const` |
| 第 51 行 | `return TOptional<AActor*>();` —— **默认空** |
| 第 54 行 | 单行块注释已译中文 |
| 第 57 行 | `virtual void OnCameraPenetratingTarget() { }` —— **无 const** |
| 方法数 | **3 个，全部带默认实现，无 `= 0`** |
| 前置声明 | **零个** |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\Camera\LyraCameraAssistInterface.h:1-41`（全 41 行实查）
- `UInterface`：`UObject\Interface.h`
- `TOptional`：`Core\Public\Templates\Optional.h`（经 CoreMinimal 带进）