# 22 — `Teams\LyraTeamAgentInterface.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Teams\LyraTeamAgentInterface.h`（**46 行**）+ `.cpp`（**28 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Teams\LyraTeamAgentInterface.h` + `.cpp`
> **⚠️ S06 第 22 个文件**，组⑥ 零散类型定义第 1 轮。
> **⚠️ 全工程第一个「带 `.cpp` 的接口」** —— 15/19/20 号接口都只有 `.h`。
> **⚠️ 全工程第一次「接口继承接口」** —— `ILyraTeamAgentInterface : public IGenericTeamAgentInterface`。
> **⚠️ 回到老写法宏**：`GENERATED_UINTERFACE_BODY()` / `GENERATED_IINTERFACE_BODY()`，**不是** 19/20 号的 `GENERATED_BODY()`。
> **⚠️ 两处脏空白**：`.h` 第 64 行只有 Tab、`.cpp` 27 行行尾有空格 —— 源项目原文，都要保留。
> ✅ **本轮可独立编译**：`LogLyraTeams` 在 S00 的 `LyraLogChannels` 中已声明。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：在引擎的「队伍身份证」上贴一层 Lyra 的「变更通知器」。

```text
引擎已有 IGenericTeamAgentInterface（AIModule）：
├─ GetGenericTeamId()      你是谁队的（返回 FGenericTeamId）
├─ SetGenericTeamId(...)   设置队伍
└─ GetTeamAttitudeTowards  对某个 Actor 的态度（友/中立/敌）

但「队伍变了要通知别人」这件事，引擎接口没有。

Lyra 在它上面加了 ILyraTeamAgentInterface：
├─ 新增一个委托（多播事件）：FOnLyraTeamIndexChangedDelegate
│   三个参数：谁变了（UObject*）/ 旧队伍号（int32）/ 新队伍号（int32）
├─ 派生类重写 GetOnTeamIndexChangedDelegate() 返回自己那份委托
├─ 调用 ConditionalBroadcastTeamChanged(This, Old, New) 广播
└─ 加两个转换函数：FGenericTeamId ↔ int32
```

**典型用法**：

```text
玩家从红队换到蓝队：
├─ GameMode 调 ConditionalBroadcastTeamChanged(PlayerAgent, Red, Blue)
├─ 内部判断 Old != New → 广播委托
├─ 订阅者（UI / AI / 击杀播报）收到：
│   └─ OnTeamIndexChanged(PlayerAgent, Red, Blue)
└─ UI 刷新玩家颜色 / AI 重算敌我关系
```

---

## 二、十个设计要点

### ① 接口继承接口（`.h` 第 46 / 53 行）★ 全工程首次

```cpp
class ULyraTeamAgentInterface : public UGenericTeamAgentInterface   // U 继承 U
{
	GENERATED_UINTERFACE_BODY()
};

class LYRAGAME_API ILyraTeamAgentInterface : public IGenericTeamAgentInterface  // I 继承 I
{
	GENERATED_IINTERFACE_BODY()
	...
};
```

```text
★ 第一次「接口继承另一个接口」—— 而且继承的是引擎 AIModule 的接口

为什么继承：
├─ 引擎已有 IGenericTeamAgentInterface（三个虚函数：Set/Get/GetTeamAttitudeTowards）
├─ Lyra 不想重造轮子，直接继承它
│   └─ 实现 ILyraTeamAgentInterface 的类自动也实现 IGenericTeamAgentInterface
├─ 再在其上多加了 Lyra 自己的「队伍变更委托」这一层
└─ 两边必须成对：U 继承 U、I 继承 I，不能错配

★ I 类带 LYRAGAME_API，U 类没有：
├─ I 类要被别的模块（例如 ShooterCore 的 AI 控制器）用，必须导出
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
├─ 而本接口正是给别的模块继承用的（I 类还专门加了 LYRAGAME_API）
└─ 所以不能加 MinimalAPI

★ 为什么禁止蓝图实现：
├─ 接口有静态函数（ConditionalBroadcastTeamChanged）和 C++ 引用返回值
│  （GetTeamChangedDelegateChecked）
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

├─ 为什么需要：第 62 行形参写 TScriptInterface<ILyraTeamAgentInterface>，
│   而 TScriptInterface 的完整定义在 ScriptInterface.h（本 .h 没 include）
├─ 为什么能编过：那只是「函数声明」，编译器只需知道类型名
├─ 真正用到成员（GetObject / GetInterface）的是 .cpp 第 6 行才 include
├─ 模板参数名 InterfaceType 随便起（与真实头文件一致即可）
└─ ★ 对比 19/20 号：那两份靠 InteractionOption.h 间接带进 TScriptInterface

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
├─ 「动态」：可被蓝图绑定，参数必须反射可序列化
├─ 「多播」：一个事件可以绑多个回调（事件列表）
└─ 「ThreeParams」：带三个参数

宏参数格式（7 个）：
├─ 第 1 个：委托类型名            FOnLyraTeamIndexChangedDelegate
├─ 第 2/3 个：参数 1 的类型 + 名字   UObject*, ObjectChangingTeam
├─ 第 4/5 个：参数 2 的类型 + 名字   int32, OldTeamID
└─ 第 6/7 个：参数 3 的类型 + 名字   int32, NewTeamID

★ 参数类型必须是蓝图支持的（UObject* / int32 都是）

怎么用：
├─ 派生类成员：FOnLyraTeamIndexChangedDelegate OnTeamIndexChangedDelegate;
├─ 重写 GetOnTeamIndexChangedDelegate() 返回 &OnTeamIndexChangedDelegate
├─ 订阅：Delegate.AddUObject(this, &UMyClass::HandleTeamChanged);
└─ 广播：由 ConditionalBroadcastTeamChanged 触发
```

### ⑤ 两个 `inline` 自由函数（`.h` 第 28~32 / 35~39 行）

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

├─ 放在 .h 里，每个包含它的编译单元各有一份（inline 保证链接不冲突）
├─ 为什么 inline：两个转换是高频小函数，避免函数调用开销

`NoTeam` 是什么：
├─ FGenericTeamId 的静态常量（TeamID = 255，见引擎头第 32 行 NoTeamId）
└─ 表示「不属于任何队伍」

`INDEX_NONE` 是什么：
├─ int32 的 -1（宏定义在 CoreMinimal）
└─ 为什么不用 0 或 255：用 -1 区分「无队伍」和「0 号队伍」

★ 注意 (int32)ID：(FGenericTeamId 有 operator uint8()) 隐式转 uint8 再转 int32
★ 注意 (uint8)ID：FGenericTeamId 构造函数形参是 uint8
```

### ⑥ `virtual FOnLyraTeamIndexChangedDelegate* GetOnTeamIndexChangedDelegate()`（`.h` 第 59 行）

```cpp
virtual FOnLyraTeamIndexChangedDelegate* GetOnTeamIndexChangedDelegate() { return nullptr; }
```

```text
├─ 返回委托的**指针**，默认 nullptr
├─ 为什么默认给 nullptr 而不是纯虚：让没队伍需求的派生类不写它也能编译
└─ 为什么返回指针不是引用：默认实现要能表达「我没有委托」

★ 派生类重写示例：
    FOnLyraTeamIndexChangedDelegate OnTeamChangedDelegate;
    virtual FOnLyraTeamIndexChangedDelegate* GetOnTeamIndexChangedDelegate() override
    {
        return &OnTeamChangedDelegate;
    }
```

### ⑦ `static void ConditionalBroadcastTeamChanged(...)`（`.h` 第 62 行 / `.cpp` 第 21~38 行）

```cpp
// .h：静态成员函数声明
static void ConditionalBroadcastTeamChanged(TScriptInterface<ILyraTeamAgentInterface> This, FGenericTeamId OldTeamID, FGenericTeamId NewTeamID);

// .cpp：实现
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
├─ 静态函数属于「接口类型本身」，不属于某实例
├─ 它第一个形参就是 TScriptInterface（要操作的对象）
├─ 做成 static 后调用方写 ILyraTeamAgentInterface::ConditionalBroadcastTeamChanged(This, Old, New)
│   不需要先「有一个 ILyraTeamAgentInterface 对象」
└─ 对比 20 号：那是普通虚函数，因为要派生类自己实现行为

★ 为什么「条件」：
├─ 只有 OldTeamID != NewTeamID 才广播（第 24 行 if）
├─ 不判断的话，同一队伍重复设值也会触发委托，UI 白刷新
└─ 所以叫 ConditionalBroadcastTeamChanged

★ 四个关键调用（.cpp 第 27~36 行）：
├─ GenericTeamIdToInteger(OldTeamID)  → 文件级 inline（.h 第 28 行）
├─ GenericTeamIdToInteger(NewTeamID)  → 同上
├─ This.GetObject()                   → TScriptInterface 取 UObject*
├─ This.GetInterface()                → TScriptInterface 取接口指针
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
│   .cpp 第 36 行要拿委托来 Broadcast，
│   而 GetOnTeamIndexChangedDelegate() 可能返回 nullptr（派生类没重写）
├─ check(Result)：开发期若为 nullptr 直接断言崩溃，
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

### ⑨ 两处脏空白（`.h` 第 64 行 / `.cpp` 第 27 行）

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
│   → 所以 .h 用 template <typename InterfaceType> class TScriptInterface;
├─ .cpp 第 31 / 36 行要**调用成员** GetObject() / GetInterface()
│   → 必须看到完整定义
└─ 所以 .cpp 第 9 行 include "UObject/ScriptInterface.h"

★ 对比 19/20 号：那两份的 TScriptInterface 靠 InteractionOption.h 带进完整定义；
  本文件 .h 只有前置声明，必须由 .cpp 补 include
```

---

## 三、内部结构全景

```text
LyraTeamAgentInterface.h（46 行代码 / 75 行含注释）
├─ 版权注释（1）
├─ #pragma once（4）
├─ #include "GenericTeamAgentInterface.h"（8）★ AIModule
├─ #include "UObject/Object.h"（10）
├─ #include "UObject/WeakObjectPtr.h"（13）★ 不用但照抄
├─ #include "LyraTeamAgentInterface.generated.h"（15）★ 必须最后
├─ template <typename InterfaceType> class TScriptInterface;（20）★ 模板前置声明
├─ DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(...)（24）★ 七个宏参数
├─ inline int32 GenericTeamIdToInteger(...)（28~32）★ 文件级 inline
├─ inline FGenericTeamId IntegerToGenericTeamId(...)（35~39）
├─ /** 可被关联到队伍的 Actor 的接口 */（41）★ 单行块注释已译
├─ UINTERFACE(meta=(CannotImplementInterfaceInBlueprint))（44）★ 只有 meta
├─ class ULyraTeamAgentInterface : public UGenericTeamAgentInterface（46）
│  └─ GENERATED_UINTERFACE_BODY()（49）★ 老写法
├─ };（50）
├─ class LYRAGAME_API ILyraTeamAgentInterface : public IGenericTeamAgentInterface（53）★ 带 LYRAGAME_API
│  ├─ GENERATED_IINTERFACE_BODY()（56）★ 老写法
│  ├─ GetOnTeamIndexChangedDelegate（59）★ 返回指针，默认 nullptr
│  ├─ static ConditionalBroadcastTeamChanged（62）★ 静态
│  ├─ 【Tab 脏行】（64）★ 源项目原文
│  └─ GetTeamChangedDelegateChecked（66~74）★ 返回引用 + check
└─ };（75）

LyraTeamAgentInterface.cpp（28 行代码 / 38 行含注释）
├─ 版权注释（1）
├─ #include "Teams/LyraTeamAgentInterface.h"（4）★ 带 Teams/ 路径
├─ #include "LyraLogChannels.h"（7）★ S00 已建
├─ #include "UObject/ScriptInterface.h"（9）★ 必须
├─ #include UE_INLINE_GENERATED_CPP_BY_NAME（12）
├─ U 类构造函数（15~18）：: Super(ObjectInitializer) { }
├─ ConditionalBroadcastTeamChanged 实现（21~38）
│  ├─ if (OldTeamID != NewTeamID)（24）
│  ├─ OldTeamIndex（27）★ 行尾有空格
│  ├─ NewTeamIndex（28）
│  ├─ This.GetObject()（31）
│  ├─ UE_LOG（33）★ TEXT 字符串不翻译
│  └─ Broadcast（36）
└─ （38 行 } 收尾）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `GenericTeamAgentInterface.h` | `FGenericTeamId` / `IGenericTeamAgentInterface` / `UGenericTeamAgentInterface` | 引擎 AIModule | ✅ |
| `UObject/Object.h` | `UObject`（委托参数） | 引擎 | ✅ |
| `TScriptInterface`（模板前置声明） | 第 62 行形参类型 | 引擎（.cpp 第 9 行才 include 完整定义） | ✅ |
| `LogLyraTeams` | `UE_LOG` 通道 | **S00 `LyraLogChannels.h`** | ✅ |
| `INDEX_NONE` | 无队伍标记 | CoreMinimal | ✅ |

> ✅ **本轮可独立编译** —— `LogLyraTeams` 在 S00 已声明。

---

## 五、怎么教（推进节奏）

1. 本轮教 `.h` + `.cpp`：总 md + 复制文件 md + 2 个 json。
2. ⚠️ **先建目录** `Source\LyraGame\Teams\`。
3. ⚠️ **接口继承接口** —— 全工程首次，`ILyraTeamAgentInterface : public IGenericTeamAgentInterface`。
4. ⚠️ **回到老写法宏** —— `GENERATED_UINTERFACE_BODY` / `GENERATED_IINTERFACE_BODY`，不是 19/20 号那两个。
5. ⚠️ **`UINTERFACE(meta=(...))` 只有 meta，等号无空格** —— 与 19/20 号的 `MinimalAPI, meta = (...)` 不同。
6. ⚠️ **`DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams` 七个宏参数**。
7. ⚠️ **两个 `inline` 自由函数** —— 全工程第一次。
8. ⚠️ **两处脏空白**：`.h` 第 64 行只有 Tab、`.cpp` 第 27 行行尾有空格。
9. 敲完说「下一步」→ 剔注释逐字比对 → 通过才发 23 号。

---

## 六、本文件在项目里的位置

```text
现在：一张没人贴的「队伍身份证 + 变更通知器」
往后：
├─ S14 玩法：ALyraTeamAgentInterface 派生类（角色 / 控制器）实现它
├─ S18 UI：订阅队伍变更委托刷新颜色
└─ 组⑥ 依赖链（22 → 23 → ... → 28）：
    22 LyraTeamAgentInterface（本轮）
     ↓
    23 LyraTeamDisplayAsset（队伍颜色 / 图标的展示资产）
     ↓
    ...
```

---

**下一步**：第 23 轮 `Source\LyraGame\Teams\LyraTeamDisplayAsset.h` + `.cpp`（队伍展示资产 —— 颜色 / 图标 / 名字）。