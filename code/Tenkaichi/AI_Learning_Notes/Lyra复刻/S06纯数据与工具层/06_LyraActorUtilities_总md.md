# 06 — `System\LyraActorUtilities.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\System\LyraActorUtilities.h`（**43 行**）+ `.cpp`（**41 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraActorUtilities.h` + `.cpp`
> **⚠️ S06 第 6 个文件**，第一个「蓝图函数库 + UENUM」。
> **⚠️ 本轮 `.cpp` 第 22/30 行有一个源项目 bug（`Cast` 用的是 `WorldContextObject` 而不是 `TestObject`），必须原样保留。**

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：这是**蓝图里那个「按网络模式分叉」节点的后端**——蓝图画一个节点，自动长出 Standalone / DedicatedServer / ListenServer / Client 四个执行引脚。

```text
如果没有它：
├─ 蓝图想判断「我现在是服务器还是客户端」
│   → 得写一串 Get Game Mode → Cast → 比字符串，或者干脆自己写 C++
└─ 每个蓝图都重复一遍

有了它：
├─ 蓝图里拖一个 Switch on Net Mode 节点，接上任意 Actor / Component
└─ 四条执行线直接拉出来，一条对应一种网络模式
```

**为什么需要 `EBlueprintExposedNetMode` 这个新枚举**：

```text
引擎自带的 ENetMode（Engine/EngineTypes.h）：
├─ 是普通 enum（非 enum class），值 NM_Standalone = 0 起
├─ 没有 UENUM() 标记 → 蓝图完全看不到
└─ 所以不能直接在 UFUNCTION 返回值里用

Lyra 的做法：
└─ 自己定义一个 UENUM() enum class EBlueprintExposedNetMode : uint8
   → 蓝图可见，且能配合 ExpandEnumAsExecs 变成多执行引脚
```

---

## 二、四个设计要点

### ① `UENUM()` + `enum class ... : uint8`（第 18 / 20 行）

```cpp
UENUM()
enum class EBlueprintExposedNetMode : uint8
```

```text
三个要素缺一不可：
├─ UENUM()
│   让 UHT 生成反射信息，蓝图才认这个类型
├─ enum class
│   强类型枚举 → 值不会隐式转成 int，也不会污染全局命名空间
│   （引擎自带的 ENetMode 是普通 enum，所以有 NM_ 前缀防冲突）
└─ : uint8
    ★ 必须显式指定底层类型为 uint8
    UHT 只支持 uint8 作为蓝图枚举的底层类型，写 int32 会直接报错
```

### ② `UCLASS()` 空括号 + 继承 `UBlueprintFunctionLibrary`（第 45 / 47 行）

```cpp
UCLASS()
class ULyraActorUtilities : public UBlueprintFunctionLibrary
```

```text
为什么 UCLASS 括号空着：
├─ 蓝图函数库不需要被蓝图继承 → 不写 Blueprintable
├─ 不需要当变量类型 → 不写 BlueprintType
└─ 只需要「能被 UHT 扫描到 UFUNCTION」→ 空括号就够

为什么必须继承 UBlueprintFunctionLibrary：
└─ 这是 UE 的硬要求：只有它的子类里的 static UFUNCTION 才会出现在蓝图节点列表
   继承 UObject 不行，继承 UBlueprintAsyncActionBase 也不行
```

### ③ `meta=(WorldContext="WorldContextObject", ExpandEnumAsExecs=ReturnValue)`（第 59 行）

```text
两个 meta 各有大用处：
├─ WorldContext="WorldContextObject"
│   告诉蓝图编辑器：这个形参是「世界上下文」，不用连
│   → 蓝图里自动隐藏该引脚，从当前蓝图自身取 World
├─ ExpandEnumAsExecs=ReturnValue
│   ★ 本文件最关键的元数据
│   → 把「返回枚举值」展开成「多个执行输出引脚」
│   → 蓝图节点变成：┌ Standalone ─┐
│                    ├ DedicatedServer ─┤
│                    ├ ListenServer ─┤
│                    └ Client ─┘
│   没有它 → 只是一个普通返回枚举的函数，蓝图要自己接 Switch
└─ Category="Lyra"
    蓝图节点右键菜单里的分类路径
```

### ④ `.cpp` 里的源项目 bug（第 22 / 30 行）

```cpp
for (const UObject* TestObject = WorldContextObject; TestObject != nullptr; TestObject = TestObject->GetOuter())
{
	if (const UActorComponent* Component = Cast<const UActorComponent>(WorldContextObject))   // ← 用的是 WorldContextObject
	else if (const AActor* Actor = Cast<const AActor>(WorldContextObject))                    // ← 也是 WorldContextObject
```

```text
正确写法应该是 Cast<...>(TestObject)

后果：
├─ TestObject 沿 Outer 链往上爬了，但 Cast 一直看最开始的 WorldContextObject
└─ → 循环实际上只有第一轮有意义，后面几轮结果完全一样（都是对同一个对象 Cast）

为什么还「能用」：
├─ 调用方传进来的通常是 Actor 或 ActorComponent 本身
└─ 第一轮就 Cast 成功并 break，所以日常使用看不出问题

★ 铁律：源项目 bug 原样保留，不许「顺手修正」
```

### ⑤ `GameFramework/Actor.h` 带来两个类型（第 7 行）

```text
同一个头文件同时定义了两个并列基类：
├─ AActor
│   └─ 关卡里的实体，GetNetMode() 会去查 World->GetNetDriver()
└─ UActorComponent
    └─ 挂在 Actor 身上的组件，GetNetMode() 内部转发给 Owner

为什么本文件需要它：
├─ 第 22 行 Cast<const UActorComponent> 要完整定义（Cast 内部访问 UClass 元信息）
└─ 第 30 行 Cast<const AActor> 同理
```

---

## 三、内部结构全景

```text
LyraActorUtilities.h（43 行代码 / 61 行含注释）
├─ 版权注释（1）
├─ #pragma once（4）
├─ #include "Kismet/BlueprintFunctionLibrary.h"（7）
├─ #include "LyraActorUtilities.generated.h"（10）★ 必须最后
├─ 前置声明（13 / 15）UObject / FFrame
├─ UENUM()（18）
├─ enum class EBlueprintExposedNetMode : uint8（20）
│  ├─ Standalone（24）
│  ├─ DedicatedServer（28）
│  ├─ ListenServer（32）
│  └─ Client（40）
├─ };（41）
├─ UCLASS()（45）
├─ class ULyraActorUtilities : public UBlueprintFunctionLibrary（47）
│  ├─ GENERATED_BODY()（50）
│  ├─ public:（52）
│  ├─ 块注释（53~55）
│  ├─ UFUNCTION(...)（59）
│  └─ static SwitchOnNetMode(...)（60）
└─ };（61）

LyraActorUtilities.cpp（41 行代码 / 61 行含注释）
├─ 版权注释（1）
├─ #include "LyraActorUtilities.h"（4）
├─ #include "GameFramework/Actor.h"（7）
├─ #include UE_INLINE_GENERATED_CPP_BY_NAME（10）
├─ SwitchOnNetMode 实现（13~61）
│  ├─ ENetMode NetMode = NM_Standalone;（16）
│  ├─ for 沿 Outer 链爬（19~37）★ 第 22/30 行 bug
│  ├─ switch (NetMode)（40~60）
│  └─ default: ensure(false) + 兜底返回（55~59）
└─ }（61）
```

---

## 四、依赖分析

| 依赖 | 作用 | 源码位置 |
|---|---|---|
| `UBlueprintFunctionLibrary` | 蓝图函数库基类 | `Engine\Classes\Kismet\BlueprintFunctionLibrary.h:19` |
| `UObject` | 仅前置声明，形参类型 | `CoreUObject` |
| `FFrame` | 仅前置声明，UHT 展开 `UFUNCTION` 时用到 | `CoreUObject\Public\UObject\Stack.h` |
| `AActor` / `UActorComponent` | `.cpp` 里 `Cast` 与 `GetNetMode()` | `GameFramework\Actor.h`、`Components\ActorComponent.h` |
| `ENetMode` | 引擎的网络模式枚举 | `Engine\Classes\Engine\EngineBaseTypes.h` |

> ✅ **本轮可独立编译**：`.h` 只依赖 `BlueprintFunctionLibrary.h`，`.cpp` 只多一个 `Actor.h`，两个都是引擎现成头文件。

---

## 五、怎么教（推进节奏）

1. 本轮教 `.h` + `.cpp` 两个文件：总 md + 复制文件 md + 2 个 json。
2. ⚠️ 枚举值上方的英文 `/** */` 文档注释要**保留**，中文说明写在它**上方**（与 04/05 号文件的块注释处理方式一致）。
3. ⚠️ `.cpp` 第 22/30 行的 `Cast` 参数是 `WorldContextObject`，**不是** `TestObject`，照抄。
4. 敲完说「下一步」→ 剔注释逐字比对 → 通过才发 07 `System\LyraSystemStatics.h/.cpp`。

---

## 六、本文件在项目里的位置

```text
现在：一个还没人调的蓝图节点
往后：
├─ S07 之后，任何蓝图想知道「我是服务器还是客户端」都拖这个节点
├─ C++ 侧也可写 ULyraActorUtilities::SwitchOnNetMode(this) 代替手写 GetNetMode 判断
└─ 是 Lyra 给蓝图暴露的第一批「基础设施型节点」之一
```

---

**下一步**：第 7 个文件 `Source\LyraGame\System\LyraSystemStatics.h` + `.cpp`（系统级静态工具函数，零依赖）。