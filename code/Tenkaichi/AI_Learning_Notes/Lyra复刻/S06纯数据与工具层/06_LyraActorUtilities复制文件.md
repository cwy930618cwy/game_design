# 06 — `LyraActorUtilities.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\System\LyraActorUtilities.h`（**43 行**）+ `.cpp`（**41 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraActorUtilities.h` + `.cpp`
> **用法**：照着下面代码逐行敲。**注释在每行上方，敲的时候整行 `//` 都不要抄**。
> ⚠️ **枚举值上方的英文 `/** */` 文档注释要保留**，中文说明写在它上方。
> ⚠️ **`.cpp` 第 22/30 行 `Cast` 的实参是 `WorldContextObject`，不是 `TestObject`** —— 源项目 bug，照抄。

---

## 一、`LyraActorUtilities.h`（43 行代码 / 61 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致类重复定义
#pragma once

// 引入蓝图函数库基类；UBlueprintFunctionLibrary 在这里
#include "Kismet/BlueprintFunctionLibrary.h"

// UHT 生成的反射代码；★ 必须是最后一个 include
#include "LyraActorUtilities.generated.h"

// 前置声明 UObject；本文件第 60 行形参 const UObject* 用到，只需要类型名
class UObject;
// 前置声明 FFrame；UHT 展开第 59 行 UFUNCTION 时生成的 thunk 函数要用它，本文件不需要完整定义
struct FFrame;

// 声明一个可在蓝图里使用的枚举；不写 UENUM() 蓝图看不到
UENUM()
// 强类型枚举，底层类型必须是 uint8 —— UHT 只支持 uint8
enum class EBlueprintExposedNetMode : uint8
{
	// 单机模式：没有联网，可有一个或多个本地玩家；因为具备全部服务器功能，仍算服务器
	/** Standalone: a game without networking, with one or more local players. Still considered a server because it has all server functionality. */
	Standalone,

	// 专用服务器：没有任何本地玩家
	/** Dedicated server: server with no local players. */
	DedicatedServer,

	// 监听服务器：既是服务器又有本地玩家，本机玩家在玩的同时对外提供服务
	/** Listen server: a server that also has a local player who is hosting the game, available to other players on the network. */
	ListenServer,

	// 网络客户端：连接到远端服务器的客户端
	// ★ 源项目提示：凡是小于本值的模式都是某种服务器，所以 NetMode < NM_Client 就是在判「是不是服务器」
	/**
	 * Network client: client connected to a remote server.
	 * Note that every mode less than this value is a kind of server, so checking NetMode < NM_Client is always some variety of server.
	 */
	Client
};


// 声明 UCLASS；空括号表示不额外加说明符，蓝图函数库不需要
UCLASS()
// 蓝图函数库类；必须继承 UBlueprintFunctionLibrary，否则 static UFUNCTION 不会出现在蓝图节点列表
class ULyraActorUtilities : public UBlueprintFunctionLibrary
{
	// UHT 生成的样板代码
	GENERATED_BODY()

public:
	/**
	 * Get the network mode (dedicated server, client, standalone, etc...) for an actor or component.
	 */
	// 取一个 Actor 或 Component 的网络模式（专用服务器 / 客户端 / 单机等）
	// ★ ExpandEnumAsExecs=ReturnValue 把返回枚举展开成四个执行引脚，这是本行最关键的部分
	// ★ WorldContext=WorldContextObject 让蓝图自动隐藏这个形参，从当前蓝图取 World
	UFUNCTION(BlueprintCallable, Category="Lyra", meta=(WorldContext="WorldContextObject", ExpandEnumAsExecs=ReturnValue))
	static EBlueprintExposedNetMode SwitchOnNetMode(const UObject* WorldContextObject);
};
```

---

## 二、`LyraActorUtilities.cpp`（41 行代码 / 61 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraActorUtilities.h"

// 引入 Actor.h；AActor 与 UActorComponent 的完整定义在这里，Cast 与 GetNetMode 都需要
#include "GameFramework/Actor.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraActorUtilities)

// 实现头文件第 60 行声明的静态函数
EBlueprintExposedNetMode ULyraActorUtilities::SwitchOnNetMode(const UObject* WorldContextObject)
{
	// 局部变量：网络模式先按单机兜底
	ENetMode NetMode = NM_Standalone;
	// 沿 Outer 链往上爬，找一个能拿到网络模式的对象
	// ★ 源项目 bug：下面两个 Cast 用的是 WorldContextObject 而不是 TestObject，照抄
	for (const UObject* TestObject = WorldContextObject; TestObject != nullptr; TestObject = TestObject->GetOuter())
	{
		// 如果是 ActorComponent，就用它自己的网络模式
		if (const UActorComponent* Component = Cast<const UActorComponent>(WorldContextObject))
		{
			// 记下网络模式
			NetMode = Component->GetNetMode();
			// 找到就退出循环
			break;
		}
		// 如果是 Actor，就用它自己的网络模式
		else if (const AActor* Actor = Cast<const AActor>(WorldContextObject))
		{
			// 记下网络模式
			NetMode = Actor->GetNetMode();
			// 找到就退出循环
			break;
		}
	}

	// 把引擎的 ENetMode 翻译成蓝图可见的 EBlueprintExposedNetMode
	switch (NetMode)
	{
	// 网络客户端
	case NM_Client:
		return EBlueprintExposedNetMode::Client;
	// 单机
	case NM_Standalone:
		return EBlueprintExposedNetMode::Standalone;
	// 专用服务器
	case NM_DedicatedServer:
		return EBlueprintExposedNetMode::DedicatedServer;
	// 监听服务器
	case NM_ListenServer:
		return EBlueprintExposedNetMode::ListenServer;
	// 其余情况（理论上不会出现）
	default:
		// 断言失败并打日志，方便开发期发现问题
		ensure(false);
		// 兜底返回单机，避免未定义行为
		return EBlueprintExposedNetMode::Standalone;
	}
}
```

---

## 本段新元素

### ① `UENUM()`（第 18 行）

```text
┌─ 是什么：UHT 标记宏，把紧跟的 enum 纳入反射系统
├─ 作用：让蓝图认识这个枚举类型，能当变量类型、能当函数返回值
├─ 与 UCLASS / USTRUCT 的关系：
│   ├─ UCLASS()   → 管 class
│   ├─ USTRUCT()  → 管 struct
│   └─ UENUM()    → 管 enum
└─ 括号空着：不额外暴露说明符（一般枚举也不需要）
```

### ② `enum class ... : uint8`（第 20 行）

```text
三个部分逐个拆：
├─ enum class
│   强类型枚举（C++11 起）：
│   ├─ 值不会隐式转成 int     → 想转要写 static_cast<int>(x)
│   └─ 枚举名不污染外层作用域 → 所以本文件叫 Standalone 也不会撞名
├─ EBlueprintExposedNetMode
│   E 前缀表示 enum，UE 命名习惯
└─ : uint8
    ★ 必须写！UHT 只支持 uint8 作为蓝图枚举的底层类型
    不写 → 默认继承 int（4 字节），UHT 会报「枚举底层类型必须是 uint8」
```

### ③ `UCLASS()` 空括号（第 45 行）

```text
为什么不写 BlueprintType / Blueprintable：
├─ BlueprintType     → 让类能当蓝图变量类型；函数库不需要
├─ Blueprintable     → 让类能被蓝图继承；函数库不需要
└─ 只需要 UFUNCTION 能被扫到 → 空括号足够

对比第 04/05 号文件的 UCLASS：
├─ UCLASS(BlueprintType, Const, Meta = (...))   ← 数据资产，要当变量类型且只读
└─ UCLASS()                                     ← 函数库，什么都不需要
```

### ④ `UBlueprintFunctionLibrary`（第 47 行）

```text
┌─ 是什么：引擎提供的蓝图函数库基类，继承 UObject
├─ 硬要求：只有它的子类里的 static UFUNCTION 才会出现在蓝图节点面板
├─ 为什么必须 static：
│   函数库没有实例，调用形式是 ULyraActorUtilities::SwitchOnNetMode(...)
└─ 命名习惯：Lyra 用 ULyraXxx + Utilities / Statics / Helpers 三个后缀
    本文件是 Utilities，下一个 07 号是 Statics
```

### ⑤ `meta=(WorldContext="WorldContextObject")`（第 41 行）

```text
┌─ 作用：告诉蓝图编辑器「这个形参是世界上下文」
├─ 效果：蓝图节点上不显示这个引脚，自动从当前蓝图所在的 World 取
├─ 为什么需要：
│   函数体里要拿 World（GetNetMode 依赖 World 的 NetDriver）
│   但让蓝图用户手动连一个 World 太反人类
└─ 约定：形参名与 meta 里的字符串必须一字不差
```

### ⑥ `meta=(ExpandEnumAsExecs=ReturnValue)`（第 41 行）

```text
★ 本文件最关键的一行

┌─ 作用：把「返回枚举」变成「多执行引脚」
├─ 对比：
│   ├─ 没有它 → 蓝图节点只有一个返回值引脚，用户要自己接 Switch on Enum
│   └─ 有它   → 节点上直接长出 4 条执行线，一条一个枚举值
├─ 命名规则：
│   ReturnValue 是「返回值的固定名字」，不能改成别的
│   如果展开的是形参，则写该形参名，如 ExpandEnumAsExecs=NetModeParam
└─ 限制：被展开的枚举必须正好覆盖所有分支，有 default 时蓝图上只显示枚举里的值
```

### ⑦ `static` + `const UObject*`（第 60 行）

```text
├─ static
│   函数库无实例，必须 static
├─ const UObject*
│   └─ 只要读，不要写 → 加 const
│   └─ 用 UObject* 而不是 AActor*：
│       既能接 Actor 也能接 Component，函数体里自己 Cast 区分
└─ 返回 EBlueprintExposedNetMode（值传递，4 字节以内，不用引用）
```

### ⑧ `.cpp` 的 `for` 循环 + `GetOuter()` 链（第 19 行）

```cpp
for (const UObject* TestObject = WorldContextObject; TestObject != nullptr; TestObject = TestObject->GetOuter())
```

```text
┌─ 意图：从传入对象开始，沿 Outer 链一路往上找 Actor 或 Component
├─ GetOuter()：返回「谁创建了我」
│   ├─ ActorComponent->GetOuter()  → 通常是它的 AActor
│   ├─ AActor->GetOuter()          → 通常是 ULevel
│   └─ ULevel->GetOuter()          → UWorld
├─ 为什么沿 Outer 爬：调用方可能传 Component 的内层对象，实际能拿 NetMode 的在外层
└─ ★ 但第 14/19 行 Cast 用的是 WorldContextObject（bug）：
     导致后续每轮都对着同一个对象 Cast，循环实际只有第一轮有效
     源项目原文如此，不许修
```

### ⑨ `ensure(false)`（第 57 行）

```text
┌─ 是什么：UE 的断言宏，条件为 false 时触发断点并打调用栈
├─ 与 check() 的区别：
│   ├─ check()       → Shipping 包里被编译掉，什么都没有
│   ├─ ensure()      → Shipping 里也还在（打日志不崩），编辑器里会断点
│   └─ ensureMsgf()  → 同 ensure 但可带格式化消息
├─ 为什么这里用 ensure 不用 check：
│   这是「不该发生但发生了也要继续跑」的分支，用 ensure 更合适
└─ 后面紧跟 return 兜底，保证函数总有返回值
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| `.h` 行数 | 代码 43 行 / 含注释 60 行 |
| `.cpp` 行数 | 代码 41 行 / 含注释 59 行 |
| `.h` 第 18~20 行 | `UENUM()` 下一行是 `enum class EBlueprintExposedNetMode : uint8` |
| `.h` 第 20 行 | **有 `: uint8`**（漏了 UHT 报错） |
| `.h` 枚举 4 个值 | `Standalone` / `DedicatedServer` / `ListenServer` / `Client`（**顺序不能换**） |
| `.h` 第 59 行 | `};` 枚举结束**带分号** |
| `.h` 第 45 行 | `UCLASS()` **空括号** |
| `.h` 第 59 行 | meta 里**两样都有**：`WorldContext` + `ExpandEnumAsExecs=ReturnValue` |
| `.h` 第 60 行 | `static` 开头 |
| `.cpp` 第 16 行 | `NM_Standalone`（不是 `EBlueprintExposedNetMode::Standalone`） |
| `.cpp` 第 22/30 行 | `Cast<...>(WorldContextObject)` —— **不是 `TestObject`**（源项目 bug） |
| `.cpp` 第 40~60 行 | 4 个 `case` + `default`，default 里有 `ensure(false)` 与兜底 return |
| 目录 | `Source\LyraGame\System\` 已存在（04 号文件已建） |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\System\LyraActorUtilities.h:1-43`
- `E:\ue5\LyraStarterGame\Source\LyraGame\System\LyraActorUtilities.cpp:1-41`
- `UBlueprintFunctionLibrary`：`Engine\Classes\Kismet\BlueprintFunctionLibrary.h:19`
- `ENetMode`：`Engine\Classes\Engine\EngineBaseTypes.h`
- `ExpandEnumAsExecs`：`Engine\Source\Programs\UnrealBuildTool`（UHT 元数据白名单）