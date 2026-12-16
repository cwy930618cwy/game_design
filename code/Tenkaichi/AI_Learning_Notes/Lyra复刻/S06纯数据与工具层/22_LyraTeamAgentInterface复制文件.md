# 22 — `Teams\LyraTeamAgentInterface.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Teams\LyraTeamAgentInterface.h`（**46 行**）+ `.cpp`（**28 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Teams\LyraTeamAgentInterface.h` + `.cpp`
> **用法**：照着下面代码逐行敲。**注释在每行上方，敲的时候整行 `//` 都不要抄**（`/** */` 块注释已全部译成中文，`/**` `*/` 保留）。
>
> ⚠️ **先建目录**：`Source\LyraGame\Teams\`（一级，目前还不存在）。
> ⚠️ **全工程第一个「带 `.cpp` 的接口」**（15 / 19 / 20 号接口都只有 `.h`）。
> ⚠️ **与 15 号同款老写法宏**：`GENERATED_UINTERFACE_BODY()` / `GENERATED_IINTERFACE_BODY()`，**不是** 19/20 号的 `GENERATED_BODY()`。
> ⚠️ **全工程第一次「接口继承另一个接口」**：`ULyraTeamAgentInterface : public UGenericTeamAgentInterface` + `ILyraTeamAgentInterface : public IGenericTeamAgentInterface`。
> ⚠️ **`.h` 第 64 行只有一个 Tab**（源项目脏行）；**`.cpp` 第 27 行行尾有一个空格**（源项目原文）—— 两处都要原样保留。

---

## 一、先看全貌

```text
这个文件解决什么：让「能归属队伍的对象」有一个统一接口

引擎已有 IGenericTeamAgentInterface（AIModule）：
├─ FGenericTeamId GetGenericTeamId() const
├─ void SetGenericTeamId(const FGenericTeamId&)
└─ ETeamAttitude::Type GetTeamAttitudeTowards(const AActor&) const

Lyra 在其上再包一层 ILyraTeamAgentInterface：
├─ 多了「队伍变更委托」——队伍一变就广播
│   FOnLyraTeamIndexChangedDelegate（三参数多播委托）
│   ├─ GetOnTeamIndexChangedDelegate()      ← 派生类重写返回自己那份委托
│   ├─ GetTeamChangedDelegateChecked()     ← 拿到并断言非空
│   └─ ConditionalBroadcastTeamChanged()   ← 新旧队伍不同才广播
└─ 两个 inline 自由函数：FGenericTeamId ↔ int32 互转
```

---

## 二、`LyraTeamAgentInterface.h`（46 行代码 / 75 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致重复定义
#pragma once

// 引入引擎的队伍接口；UGenericTeamAgentInterface / IGenericTeamAgentInterface / FGenericTeamId 都在这里
// ★ 来自 AIModule 模块（引擎自带），Build.cs 的标准依赖已包含
#include "GenericTeamAgentInterface.h"
// 引入 UObject 定义；UObject 在委托参数里用到
#include "UObject/Object.h"

// 引入弱对象指针；本文件其实没直接用 TWeakObjectPtr，源项目原文保留
#include "UObject/WeakObjectPtr.h"
// UHT 生成的反射代码；★ 必须是最后一个 include，名字必须与 .h 同名
#include "LyraTeamAgentInterface.generated.h"

// 前置声明 TScriptInterface 模板；★ 全工程第一次「模板前置声明」
// ★ 为什么能这样写：第 62 行只把 TScriptInterface<ILyraTeamAgentInterface> 当类型名用
// ★ 与 19/20 号不同：那两份是直接 include 带进完整定义的
template <typename InterfaceType> class TScriptInterface;

// 声明一个动态多播委托（三个参数）；★ 全工程第一次用 DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams
// ★ 宏参数：委托类型名 / 参数1类型 / 参数1名 / 参数2类型 / 参数2名 / 参数3类型 / 参数3名
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnLyraTeamIndexChangedDelegate, UObject*, ObjectChangingTeam, int32, OldTeamID, int32, NewTeamID);

// 内联自由函数：把 FGenericTeamId 转成 int32
// ★ 全工程第一次写「文件级 inline 函数」（不是类成员、也不是 static）
inline int32 GenericTeamIdToInteger(FGenericTeamId ID)
{
	// NoTeam 时返回 INDEX_NONE（-1），否则隐式转 uint8 再转 int32
	return (ID == FGenericTeamId::NoTeam) ? INDEX_NONE : (int32)ID;
}

// 内联自由函数：把 int32 转回 FGenericTeamId
inline FGenericTeamId IntegerToGenericTeamId(int32 ID)
{
	// INDEX_NONE 时返回 NoTeam，否则构造 FGenericTeamId（参数是 uint8）
	return (ID == INDEX_NONE) ? FGenericTeamId::NoTeam : FGenericTeamId((uint8)ID);
}

/** 可被关联到队伍的 Actor 的接口 */
// 声明 UINTERFACE；★ 只有 meta 一个说明符，★ meta 的等号两边**没有空格**
// ★ 对比 19/20 号：那两个是 MinimalAPI + `meta = (...)` 带空格
UINTERFACE(meta=(CannotImplementInterfaceInBlueprint))
// U 类：★ 继承引擎的 UGenericTeamAgentInterface；★ 没有 LYRAGAME_API
class ULyraTeamAgentInterface : public UGenericTeamAgentInterface
{
	// ★ 老写法宏（与 15 号一致，不是 19/20 号的 GENERATED_BODY）
	GENERATED_UINTERFACE_BODY()
};

// I 类：★ 带 LYRAGAME_API；★ 继承引擎的 IGenericTeamAgentInterface
class LYRAGAME_API ILyraTeamAgentInterface : public IGenericTeamAgentInterface
{
	// ★ 老写法宏（与 15 号一致）
	GENERATED_IINTERFACE_BODY()

	// 取「队伍变更委托」的指针；派生类重写它返回自己那份委托；默认 nullptr
	virtual FOnLyraTeamIndexChangedDelegate* GetOnTeamIndexChangedDelegate() { return nullptr; }

	// 静态函数：新旧队伍不同才广播变更事件；实现在 .cpp 第 21~37 行
	static void ConditionalBroadcastTeamChanged(TScriptInterface<ILyraTeamAgentInterface> This, FGenericTeamId OldTeamID, FGenericTeamId NewTeamID);
	// ★ 【注意】下一行只有一个 Tab（源项目原文的脏行，不是纯空行）
	
	// 取队伍变更委托并断言非空；开发期拿不到就直接崩溃
	FOnLyraTeamIndexChangedDelegate& GetTeamChangedDelegateChecked()
	{
		// 调虚函数拿到派生类那份委托的指针
		FOnLyraTeamIndexChangedDelegate* Result = GetOnTeamIndexChangedDelegate();
		// check 断言：Result 为空直接崩溃，不带回退
		check(Result);
		// 解引用返回引用
		return *Result;
	}
};
```

---

## 三、`LyraTeamAgentInterface.cpp`（28 行代码 / 38 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "Teams/LyraTeamAgentInterface.h"

// 引入日志频道头文件；UE_LOG(LogLyraTeams, ...) 需要（S00 已建）
#include "LyraLogChannels.h"
// 引入 TScriptInterface 完整定义；GetObject() / GetInterface() 需要
#include "UObject/ScriptInterface.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraTeamAgentInterface)

// U 类构造函数实现（与 15 号同款）；转发给父类 UGenericTeamAgentInterface
ULyraTeamAgentInterface::ULyraTeamAgentInterface(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

// 静态函数实现：只有新旧队伍不同才广播
void ILyraTeamAgentInterface::ConditionalBroadcastTeamChanged(TScriptInterface<ILyraTeamAgentInterface> This, FGenericTeamId OldTeamID, FGenericTeamId NewTeamID)
{
	// 只有队伍真的变了才往下走
	if (OldTeamID != NewTeamID)
	{
		// 【注意】本行行尾有一个空格（源项目原文，别删）
		const int32 OldTeamIndex = GenericTeamIdToInteger(OldTeamID); 
		const int32 NewTeamIndex = GenericTeamIdToInteger(NewTeamID);

		// 取出 TScriptInterface 里的 UObject 指针
		UObject* ThisObj = This.GetObject();
		// Verbose 级别日志：客户端/服务端前缀 + 对象路径 + 新队伍号
		UE_LOG(LogLyraTeams, Verbose, TEXT("[%s] %s assigned team %d"), *GetClientServerContextString(ThisObj), *GetPathNameSafe(ThisObj), NewTeamIndex);

		// 取接口指针 → 取委托并断言非空 → 广播
		This.GetInterface()->GetTeamChangedDelegateChecked().Broadcast(ThisObj, OldTeamIndex, NewTeamIndex);
	}
}
```

---

## 本段新元素

### ① 接口继承另一个接口（`.h` 第 46 / 53 行）

```cpp
class ULyraTeamAgentInterface : public UGenericTeamAgentInterface   // U 类继承引擎 U 类
{
	GENERATED_UINTERFACE_BODY()
};

class LYRAGAME_API ILyraTeamAgentInterface : public IGenericTeamAgentInterface  // I 类继承引擎 I 类
{
	GENERATED_IINTERFACE_BODY()
	...
};
```

```text
★ 全工程第一次「接口继承接口」，也是第一次接口继承类在引擎里（AIModule）

为什么这样写：
├─ 引擎已有 IGenericTeamAgentInterface（AIModule 的 GenericTeamAgentInterface.h）
│   它只提供三个虚函数：SetGenericTeamId / GetGenericTeamId / GetTeamAttitudeTowards
├─ Lyra 不想重造轮子，直接继承它：
│   └─ 实现 ILyraTeamAgentInterface 的类，自动也实现 IGenericTeamAgentInterface
├─ 再在其上多加了「队伍变更委托」这一层 Lyra 自己的功能
└─ 所以两边的继承必须成对：U 继承 U、I 继承 I，不能错配

★ I 类带 LYRAGAME_API，U 类没有：
├─ ILyraTeamAgentInterface 要被别的模块（例如 ShooterCore 的 AI 控制器）用，
│   所以需要导出
├─ U 类只是壳，别人只用 Implements<ULyraTeamAgentInterface>()，不需要导出
└─ 对比 15 号：那两个类都没带 LYRAGAME_API

★ 15 号 vs 22 号接口宏对比：
| 文件 | U 类宏 | I 类宏 |
|---|---|---|
| 15 号 | GENERATED_UINTERFACE_BODY | GENERATED_IINTERFACE_BODY |
| 22 号 本文件 | GENERATED_UINTERFACE_BODY | GENERATED_IINTERFACE_BODY |
| 19/20 号 | GENERATED_BODY | GENERATED_BODY |

★ 本文件回到了「老写法」：与 15 号同批，比 19/20 号更老
```

### ② `UINTERFACE(meta=(CannotImplementInterfaceInBlueprint))` 只有一个说明符（`.h` 44 行）

```cpp
UINTERFACE(meta=(CannotImplementInterfaceInBlueprint))
```

```text
★ 与 19/20 号差两处：

| | 19/20 号 | 22 号（本文件） |
|---|---|---|
| 说明符 | MinimalAPI + meta | **只有 meta** |
| 写法 | `meta = (...)`（等号两边有空格） | `meta=(...)`（**等号两边无空格**） |

为什么这里没有 MinimalAPI：
├─ MinimalAPI 会让其他模块无法继承这个接口
├─ 而 LyraTeamAgentInterface 正是给别的模块（ShooterCore 等）继承用的
│   （I 类还专门加了 LYRAGAME_API 导出）
└─ 所以不能加 MinimalAPI

★ 为什么禁止蓝图实现：
├─ 接口有静态函数（ConditionalBroadcastTeamChanged）和 C++ 引用返回值
│  （GetTeamChangedDelegateChecked 返回委托引用）
├─ 蓝图无法表达 C++ 引用与静态成员
└─ 所以加 CannotImplementInterfaceInBlueprint

★ 等号有无空格：源项目本文件是无空格，照抄
```

### ③ 模板前置声明（`.h` 第 20 行）

```cpp
template <typename InterfaceType> class TScriptInterface;
```

```text
★ 全工程第一次「模板前置声明」

├─ 为什么需要它：第 62 行形参写 TScriptInterface<ILyraTeamAgentInterface>
│   而 TScriptInterface 的完整定义在 UObject/ScriptInterface.h（本文件没 include）
├─ 为什么能编过：TScriptInterface 在这只是「模板类型名」，
│   函数声明里的形参按值传时编译只需要类型名（不需要 sizeof，因为声明阶段）
│   真正用到成员（GetObject / GetInterface）的是 .cpp 第 6 行才 include
├─ 写法注意：模板参数名 InterfaceType 随便起（与真实头文件一致即可）
└─ ★ 对比 19/20 号：那两份依赖 InteractionOption.h 间接带进 TScriptInterface

★ 本文件 include 的 3 个引擎头：
├─ GenericTeamAgentInterface.h（AIModule）
├─ UObject/Object.h
└─ UObject/WeakObjectPtr.h  ← ★ 本文件其实没直接用 TWeakObjectPtr，源项目原文保留
```

### ④ `DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams`（`.h` 第 24 行）

```cpp
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnLyraTeamIndexChangedDelegate, UObject*, ObjectChangingTeam, int32, OldTeamID, int32, NewTeamID);
```

```text
★ 全工程第一次声明「动态多播委托」

它是什么：
├─ 「动态」：可被蓝图绑定（BlueprintAssignable），且参数必须是反射可序列化的类型
├─ 「多播」：一个事件可以绑多个回调（= 事件列表）
└─ 「ThreeParams」：带三个参数

宏的参数格式（7 个）：
├─ 第 1 个：委托类型名            FOnLyraTeamIndexChangedDelegate
├─ 第 2/3 个：参数 1 的类型 + 名字   UObject*, ObjectChangingTeam
├─ 第 4/5 个：参数 2 的类型 + 名字   int32, OldTeamID
└─ 第 6/7 个：参数 3 的类型 + 名字   int32, NewTeamID

★ 参数类型必须是蓝图支持的（UObject* / int32 都是，不能用裸指针到普通结构）

怎么用：
├─ 派生类成员：FOnLyraTeamIndexChangedDelegate OnTeamIndexChangedDelegate;
├─ 重写 GetOnTeamIndexChangedDelegate() 返回 &OnTeamIndexChangedDelegate
├─ 订阅：Delegate.AddUObject(this, &UMyClass::HandleTeamChanged);
└─ 广播：由 ConditionalBroadcastTeamChanged 触发
```

### ⑤ 两个 `inline` 自由函数（`.h` 第 28~32 行 / 35~39 行）

```cpp
inline int32 GenericTeamIdToInteger(FGenericTeamId ID)
{
	return (ID == FGenericTeamId::NoTeam) ? INDEX_NONE : (int32)ID;
}

inline FGenericTeamId IntegerToGenericTeamId(int32 ID)
{
	return (ID == INDEX_NONE) ? FGenericTeamId::NoTeam : FGenericTeamId((uint8)ID);
}
```

```text
★ 全工程第一次写「文件级 inline 自由函数」

├─ 放在 .h 里，每个包含它的编译单元都会各有一份（inline 保证链接不冲突）
├─ 为什么 inline：避免放到 .cpp 后跨模块调用的函数调用开销
│   （这两个转换是高频小函数）

`NoTeam` 是什么：
├─ FGenericTeamId 有个静态常量 NoTeam（TeamID = 255，见引擎头第 32 行 NoTeamId）
└─ 表示「不属于任何队伍」

`INDEX_NONE` 是什么：
├─ int32 的 -1（宏定义在 CoreMinimal）
└─ 为什么不用 0 或 255：int32 转回时用 INDEX_NONE 区分「无队伍」和「0 号队伍」

★ 注意 (int32)ID：FGenericTeamId 有 operator uint8()、有 GetId()，
  这里用强制转换 (int32)ID（隐式转 uint8 再转 int32），源项目原文写法
★ 注意 (uint8)ID：FGenericTeamId 构造函数形参是 uint8（见引擎头第 40 行）
```

### ⑥ `virtual FOnLyraTeamIndexChangedDelegate* GetOnTeamIndexChangedDelegate()`（`.h` 第 59 行）

```cpp
virtual FOnLyraTeamIndexChangedDelegate* GetOnTeamIndexChangedDelegate() { return nullptr; }
```

```text
├─ 返回委托的**指针**，默认 nullptr
├─ 为什么默认给 nullptr 而不是纯虚：
│   让没队伍需求的派生类不写它也能编译（用基类默认）
└─ 为什么返回指针不是引用：
    默认实现要能表达「我没有委托」，指针可以 nullptr；引用不能

★ 派生类重写示例：
    FOnLyraTeamIndexChangedDelegate OnTeamChangedDelegate;
    virtual FOnLyraTeamIndexChangedDelegate* GetOnTeamIndexChangedDelegate() override
    {
        return &OnTeamChangedDelegate;
    }
```

### ⑦ `static void ConditionalBroadcastTeamChanged(...)`（`.h` 第 62 行 / `.cpp` 第 21~38 行）

```cpp
// .h 第 62 行：静态成员函数声明
static void ConditionalBroadcastTeamChanged(TScriptInterface<ILyraTeamAgentInterface> This, FGenericTeamId OldTeamID, FGenericTeamId NewTeamID);

// .cpp 第 21~38 行：实现
void ILyraTeamAgentInterface::ConditionalBroadcastTeamChanged(TScriptInterface<ILyraTeamAgentInterface> This, FGenericTeamId OldTeamID, FGenericTeamId NewTeamID)
{
	if (OldTeamID != NewTeamID)
	{
		const int32 OldTeamIndex = GenericTeamIdToInteger(OldTeamID); 
		const int32 NewTeamIndex = GenericTeamIdToInteger(NewTeamID);

		UObject* ThisObj = This.GetObject();
		UE_LOG(LogLyraTeams, Verbose, TEXT("[%s] %s assigned team %d"), *GetClientServerContextString(ThisObj), *GetPathNameSafe(ThisObj), NewTeamIndex);

		This.GetInterface()->GetTeamChangedDelegateChecked().Broadcast(ThisObj, OldTeamIndex, NewTeamIndex);
	}
}
```

```text
★ 为什么是 static：
├─ 静态函数属于「接口类型本身」，不属于某个实例
├─ 它第一个形参是一个 TScriptInterface（要操作的对象）
│   （若做成普通成员函数，就变成 This->ConditionalBroadcastTeamChanged(...) ，调用者必须先有接口指针）
├─ 做成 static 后调用方写 ILyraTeamAgentInterface::ConditionalBroadcastTeamChanged(This, Old, New)
│   不需要先「有一个 ILyraTeamAgentInterface 对象」
└─ 对比 20 号：那是普通虚函数，因为要派生类自己实现行为

★ 为什么「条件」：
├─ 只有 OldTeamID != NewTeamID 才广播（第 24 行 if）
├─ 不判断的话，同一个队伍重复设值也会触发委托，UI 白刷新
└─ 参数名就叫 ConditionalBroadcastTeamChanged

★ 四个关键调用（.cpp 第 27~36 行）：
├─ GenericTeamIdToInteger(OldTeamID)  → 调用文件级 inline 函数（.h 第 28 行）
├─ GenericTeamIdToInteger(NewTeamID)  → 同上
├─ This.GetObject()                   → TScriptInterface 取 UObject*
├─ This.GetInterface()                → TScriptInterface 取 ILyraTeamAgentInterface*
│   然后 ->GetTeamChangedDelegateChecked() 拿委托引用，再 .Broadcast(ThisObj, OldIndex, NewIndex)

★ UE_LOG 行（第 33 行）：
├─ 通道 LogLyraTeams（S00 的 LyraLogChannels.h 已声明）
├─ 级别 Verbose（-LogCmds="LogLyraTeams Verbose" 才输出）
├─ GetClientServerContextString(ThisObj) → 前缀 "[Server]" / "[Client]"
└─ GetPathNameSafe(ThisObj)              → 对象路径，安全处理 nullptr
```

### ⑧ `GetTeamChangedDelegateChecked()`（`.h` 第 66~74 行）

```cpp
FOnLyraTeamIndexChangedDelegate& GetTeamChangedDelegateChecked()
{
	FOnLyraTeamIndexChangedDelegate* Result = GetOnTeamIndexChangedDelegate();
	check(Result);
	return *Result;
}
```

```text
★ 命名里的 Checked 就是「会断言」的意思

├─ 为什么加这一层：
│   调用方（.cpp 第 36 行）需要拿到委托来 Broadcast，
│   而 GetOnTeamIndexChangedDelegate() 可能返回 nullptr（派生类没重写）
├─ check(Result)：开发期 / 编辑器里如果返回 nullptr 就直接触发断言崩溃
│   而不是调用空指针导致更难查的崩溃
└─ 为什么不判空返回空委托：调用方必须真的能广播，静默失败更难查

★ 返回引用不是指针：
├─ 已经检查过非空，调用方能直接 .Broadcast(...)
│   This.GetInterface()->GetTeamChangedDelegateChecked().Broadcast(...)
└─ 写成指针就要每次都写 -> 和判空

★ check() 和 ensure() 的区别：
├─ check：失败就断点/崩溃（开发期必须修）
└─ ensure：失败打日志继续跑
```

### ⑨ `.h` 第 64 行的脏行 / `.cpp` 第 27 行的行尾空格

```cpp
// .h 第 64 行：只有一个 Tab
	static void ConditionalBroadcastTeamChanged(...);
	                    ← 第 64 行：一个 Tab，不是纯空行
	FOnLyraTeamIndexChangedDelegate& GetTeamChangedDelegateChecked()

// .cpp 第 27 行：行尾有多余空格
		const int32 OldTeamIndex = GenericTeamIdToInteger(OldTeamID); 
		                                                          ↑ 行尾有一个空格
```

```text
★ 两处都是源项目原文的「脏空白」，照抄保留

├─ 第 64 行：与 21 号第 34 行同款（只有 Tab）
├─ 第 27 行：语句结束后多了一个空格（不影响编译）
└─ ★ 敲的时候：分别是「按 Tab 再回车」「分号后按一下空格再回车」
```

### ⑩ `.cpp` 的 `#include "UObject/ScriptInterface.h"`（`.cpp` 第 9 行）

```cpp
#include "Teams/LyraTeamAgentInterface.h"

#include "LyraLogChannels.h"
#include "UObject/ScriptInterface.h"
```

```text
★ 为什么 .h 只前置声明模板，.cpp 却要 include 完整定义

├─ .h 第 62 行只是**函数声明**（形参按值），编译器只需知道类型名
│   → 所以 .h 用 `template <typename InterfaceType> class TScriptInterface;`
├─ .cpp 第 31 / 36 行要**调用成员** GetObject() / GetInterface()
│   → 必须看到完整定义
└─ 所以 .cpp 第 9 行 include "UObject/ScriptInterface.h"

★ 对比 19/20 号：那两份用 TScriptInterface 的地方都在 .h 里只做按值 /
  成员声明，靠 InteractionOption.h 带进完整定义；本文件因为 .h 里
  只有前置声明，必须由 .cpp 补 include
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| 目录 | 新建了 `Source\LyraGame\Teams\`（**一级**） |
| `.h` 行数 | 代码 46 行 / 含注释 75 行 |
| `.cpp` 行数 | 代码 28 行 / 含注释 38 行 |
| `.h` 第 20 行 | `template <typename InterfaceType> class TScriptInterface;` —— **模板前置声明** |
| `.h` 第 24 行 | `DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(...)` —— **七个宏参数** |
| `.h` 第 28 / 35 行 | 两个 `inline` 自由函数 —— **文件级、非成员** |
| `.h` 第 31 / 38 行 | 三目运算符：`?...INDEX_NONE...` / `?...NoTeam...` |
| `.h` 第 44 行 | `UINTERFACE(meta=(CannotImplementInterfaceInBlueprint))` —— **只有 meta，等号无空格** |
| `.h` 第 46 行 | `class ULyraTeamAgentInterface : public UGenericTeamAgentInterface` —— **继承引擎 U 类** |
| `.h` 第 49 行 | `GENERATED_UINTERFACE_BODY()` —— **老写法** |
| `.h` 第 53 行 | `class LYRAGAME_API ILyraTeamAgentInterface : public IGenericTeamAgentInterface` —— **带 LYRAGAME_API + 继承引擎 I 类** |
| `.h` 第 56 行 | `GENERATED_IINTERFACE_BODY()` —— **老写法** |
| `.h` 第 59 行 | `GetOnTeamIndexChangedDelegate()` 返回**指针**，默认 `return nullptr;` |
| `.h` 第 62 行 | `static void ConditionalBroadcastTeamChanged(...)` —— **静态** |
| **`.h` 第 64 行** | **只有一个 Tab 的脏行**（不是纯空行） |
| `.h` 第 66 行 | `GetTeamChangedDelegateChecked()` 返回**引用**，内有 `check(Result);` |
| `.cpp` 第 4 行 | `#include "Teams/LyraTeamAgentInterface.h"` —— **带 Teams/ 路径** |
| `.cpp` 第 7 行 | `#include "LyraLogChannels.h"` —— S00 已建 |
| `.cpp` 第 9 行 | `#include "UObject/ScriptInterface.h"` —— **必须，调 GetObject/GetInterface** |
| `.cpp` 第 15~18 行 | U 类构造函数，`: Super(ObjectInitializer)`，函数体分行空 `{ }` |
| `.cpp` 第 24 行 | `if (OldTeamID != NewTeamID)` —— **条件广播** |
| **`.cpp` 第 27 行** | **行尾有一个空格**（`OldTeamID); ` 后面） |
| `.cpp` 第 33 行 | `UE_LOG(LogLyraTeams, Verbose, TEXT("[%s] %s assigned team %d"), ...)` —— **TEXT 字符串不翻译** |
| `.cpp` 第 36 行 | `This.GetInterface()->GetTeamChangedDelegateChecked().Broadcast(...)` |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\Teams\LyraTeamAgentInterface.h:1-46`（全 46 行实查）
- `E:\ue5\LyraStarterGame\Source\LyraGame\Teams\LyraTeamAgentInterface.cpp:1-28`（全 28 行实查）
- `FGenericTeamId` / `IGenericTeamAgentInterface` / `UGenericTeamAgentInterface`：`D:\ue5\Epic Games\UE_5.6\Engine\Source\Runtime\AIModule\Classes\GenericTeamAgentInterface.h:23-97`
- `LogLyraTeams`：`Source\LyraGame\LyraLogChannels.h:21` + `.cpp:13`（S00 已建）
- `TScriptInterface`：`CoreUObject\Public\UObject\ScriptInterface.h`