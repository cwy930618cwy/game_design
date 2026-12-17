# 28 — `UI\IndicatorSystem\IActorIndicatorWidget.h` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\UI\IndicatorSystem\IActorIndicatorWidget.h`（**30 行**，**无 `.cpp`**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\UI\IndicatorSystem\IActorIndicatorWidget.h`
> **用法**：照着下面代码逐行敲。**注释在每行上方，敲的时候整行 `//` 都不要抄**。
>
> ⚠️ **S06 最后一轮** —— **先建两级目录**：`Source\LyraGame\UI\IndicatorSystem\`。
> ⚠️ **文件名与类名不一致**：文件叫 `IActorIndicatorWidget.h`，里面两个类叫 `UIndicatorWidgetInterface` / `IIndicatorWidgetInterface` → 源项目原文，照抄。
> ⚠️ **全工程第一次 `UFUNCTION(BlueprintNativeEvent, ...)`** —— 函数声明**不写 `virtual`**，也**没有 `= 0`**。
> ⚠️ **两个方法都要在 `.cpp` 里写 `_Implementation`**（本文件没有 `.cpp`，那是以后的事）。
> ⚠️ **`Category = "Indicator"` 等号两边有空格**（对比 26 号的 `meta=(...)` 无空格）。

---

## 一、`IActorIndicatorWidget.h`（30 行代码 / 51 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致重复定义
#pragma once

// 引入引擎基础类型
#include "CoreMinimal.h"
// 引入 UObject 宏头文件；UCLASS / UINTERFACE / UFUNCTION 等宏定义在这里
// ★ 源项目显式写了这一行（多数文件靠 CoreMinimal 间接带进，不单独写）
#include "UObject/ObjectMacros.h"
// 引入接口基础设施；UInterface 与两个 GENERATED_BODY 的接口语义在这里
#include "UObject/Interface.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字必须与 .h 同名
// ★ 注意生成名用的是**文件名** IActorIndicatorWidget，不是类名
#include "IActorIndicatorWidget.generated.h"

// 前置声明 Actor；本文件其实没用到它，源项目原文保留
class AActor;
// 前置声明指示器描述符；第 42 / 46 行形参 UIndicatorDescriptor* 只用指针，前置声明够
class UIndicatorDescriptor;

// 声明 UINTERFACE 并带 BlueprintType；★ 与 23 号同款说明符（蓝图可用这个接口）
UINTERFACE(BlueprintType)
// U 类（壳）；★ 带 LYRAGAME_API 导出宏 —— 全工程第一次 U 类带导出宏（22 号是 I 类带）
// ★ 继承 UInterface（不继承任何引擎接口）
class LYRAGAME_API UIndicatorWidgetInterface : public UInterface
{
	// ★ 新写法宏（与 19/20/23 号一致）
	GENERATED_BODY()
};

// I 类（本体）；★ 不继承任何东西；★ 没有 LYRAGAME_API
// ★ 类名与上面的 U 类只差首字母，其余必须一致
class IIndicatorWidgetInterface
{
	// ★ 新写法宏（与 19/20/23 号一致）；★ 注意 I 类**没有** LYRAGAME_API
	GENERATED_BODY()

public:
	// 声明为蓝图可重写的原生事件；★ Category = "Indicator"（等号两边有空格）
	// ★ BlueprintNativeEvent = C++ 提供 _Implementation 默认实现，蓝图可以覆写它
	// ★ 注意声明里**不写 virtual**（UFUNCTION 宏自己会生成虚函数）
	UFUNCTION(BlueprintNativeEvent, Category = "Indicator")
	// 把指示器描述符绑定到这个控件上；形参是**非 const** 指针
	void BindIndicator(UIndicatorDescriptor* Indicator);

	// 第二个蓝图可重写事件；★ 声明符与上面逐字相同
	UFUNCTION(BlueprintNativeEvent, Category = "Indicator")
	// 解除绑定；★ 形参是 **const** 指针（与上面那个不同）
	// ★ 同样不写 virtual，同样没有 = 0
	void UnbindIndicator(const UIndicatorDescriptor* Indicator);
};
```

---

## 本段新元素

### ① `UFUNCTION(BlueprintNativeEvent, Category = "Indicator")`（第 44 / 49 行）

```cpp
UFUNCTION(BlueprintNativeEvent, Category = "Indicator")
void BindIndicator(UIndicatorDescriptor* Indicator);
```

```text
★ 全工程第一次出现 BlueprintNativeEvent

它是什么：
├─ UFUNCTION 的说明符，让这个函数能「被蓝图覆写」
├─ 「Native」= C++ 有一份原生实现（叫 _Implementation 的那个）
├─ 「Event」= 蓝图里看起来是一个可 Override 的事件节点

为什么用它（而不是 BlueprintImplementableEvent）：
├─ BlueprintImplementableEvent：只有蓝图实现，C++ 不能给默认实现
├─ BlueprintNativeEvent：C++ 给一份默认实现（XXX_Implementation），蓝图可以不写
│   → 派生类既可以 C++ 写，也可以蓝图写

★ 声明里**不写 virtual**，也**不写 = 0**：
├─ UHT 会为它生成虚函数，所以写 virtual 反而报错
├─ 派生类要重写的是 `XXX_Implementation`，不是 XXX 本身
└─ 举例：
    void UMyWidget::BindIndicator_Implementation(UIndicatorDescriptor* Indicator) { ... }
    （派生类里写成 _Implementation 后缀）
```

### ② `Category = "Indicator"` 等号两边有空格（第 44 / 49 行）

```cpp
UFUNCTION(BlueprintNativeEvent, Category = "Indicator")
```

```text
★ 对比 26 号的 `meta=(...)` 没有空格

├─ 本文件：`Category = "Indicator"`，等号两边各一个空格
├─ 26 号：`meta=(Categories="Cosmetic")`，等号两边无空格
├─ 源项目里两种风格并存 —— ★ 照抄，不许「统一」
└─ 语义上两种都能编过（UHT 解析忽略空白）

★ 为什么要 Category：在编辑器里给这个函数分类（蓝图右键菜单 / 细节面板归类）
```

### ③ `LYRAGAME_API` 在 U 类上，不在 I 类上（第 27 / 35 行）★ 与 22 号相反

```cpp
class LYRAGAME_API UIndicatorWidgetInterface : public UInterface   // ★ U 类带导出宏
{
	GENERATED_BODY()
};

class IIndicatorWidgetInterface                                     // ★ I 类没带
{
	GENERATED_BODY()
	...
};
```

```text
★ 全工程第一次「U 类带 LYRAGAME_API」

对比前面四份接口文件：
| 文件 | U 类 | I 类 |
|---|---|---|
| 15 号 | 无 | 无 |
| 19 号 | 无 | 无 |
| 20 号 | 无 | 无 |
| 22 号 | 无 | **有** LYRAGAME_API |
| 23 号 | 无 | 无 |
| 28 号（本轮） | **有** LYRAGAME_API | 无 |

★ 22 号是 I 类带、28 号是 U 类带 —— 两边正好相反
★ 源项目原文如此，照抄不改

为什么 U 类带导出宏：
├─ UHT 会为 U 类生成 StaticClass() 等导出函数
├─ 本接口的 U 类要被「其他模块」用来 Implements<UIndicatorWidgetInterface>()
│   （UI 模块 / 其他 GameFeature）
└─ 所以 U 类需要导出
```

### ④ 两个方法的 `const` 不一致（第 46 / 52 行）

```cpp
void BindIndicator(UIndicatorDescriptor* Indicator);              // 非 const 指针
void UnbindIndicator(const UIndicatorDescriptor* Indicator);      // ★ const 指针
```

```text
★ 两个形参只差一个 const —— 源项目原文

├─ BindIndicator：**非 const** 指针 → 说明绑定过程会修改 Descriptor（比如设置它的 Owner 之类）
├─ UnbindIndicator：**const** 指针 → 只是解除关联，不改 Descriptor
└─ ★ 照抄，不要「统一」成一样
```

### ⑤ 文件名与类名不一致（第 16 / 27 / 35 行）

```text
文件：IActorIndicatorWidget.h
内含：UIndicatorWidgetInterface / IIndicatorWidgetInterface

★ 文件名不跟类名走，而是「角色指示器控件」的主题名
├─ .generated.h 的名字跟**文件名**走：IActorIndicatorWidget.generated.h
└─ 与 19/20 号的 IInteractableTarget.h 同名类不同（那里文件与类同名）
```

### ⑥ 显式写了 `#include "UObject/ObjectMacros.h"`（第 10 行）

```cpp
#include "CoreMinimal.h"
#include "UObject/ObjectMacros.h"
#include "UObject/Interface.h"
```

```text
├─ 多数文件靠 CoreMinimal 间接带进 UCLASS / UFUNCTION 等宏，不单独写
├─ 本文件显式写了 ObjectMacros.h —— 源项目原文，照抄
└─ 为什么：本文件用 UFUNCTION（宏定义在 ObjectMacros.h）
```

### ⑦ 两个前置声明（第 19 / 21 行）

```cpp
class AActor;
class UIndicatorDescriptor;
```

```text
├─ `class AActor;` —— ★ 本文件其实没用到它，源项目原文保留（同 25 号的冗余前置声明）
├─ `class UIndicatorDescriptor;` —— 第 46 / 52 行形参用到，前置声明足够（只用指针）
└─ ★ 为什么不用 include：形参只是指针，不需要完整定义
```

### ⑧ UINTERFACE 没有 `meta=(CannotImplementInterfaceInBlueprint)`（第 24 行）

```cpp
UINTERFACE(BlueprintType)
```

```text
★ 与 23 号同款 —— 只是 BlueprintType，没有「禁止蓝图实现」的 meta

├─ 为什么允许蓝图实现：两个方法都是 BlueprintNativeEvent
│   （C++ 有默认实现，蓝图可以覆写），蓝图实现完全合理
├─ 对比 19/20/22 号：那些禁止蓝图实现（因为形参是 C++ 引用 / Builder 之类）
└─ 本文件与 23 号一样属于「蓝图友好型」接口
```

### ⑨ 两个 `GENERATED_BODY()` 都是新写法（第 30 / 38 行）

```text
| 文件 | U 类宏 | I 类宏 |
|---|---|---|
| 15 / 22 号 | GENERATED_UINTERFACE_BODY | GENERATED_IINTERFACE_BODY |
| 19 / 20 / 23 / 28 号（本轮） | GENERATED_BODY | GENERATED_BODY |

★ 本文件与 19/20/23 号同批（新写法）
```

### ⑩ 无 `//////` 分隔线、无脏空白（全文）

```text
├─ 本文件**没有**分隔线（对比 25/26/27 号都有）
├─ **没有** Tab 脏行、没有行尾空格
└─ 是 S06 里「最干净」的一份接口文件
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| 目录 | 新建**两级**：`Source\LyraGame\UI\IndicatorSystem\` |
| 行数 | 代码 30 行 / 含注释 53 行 |
| 文件数 | 只有 `.h`，**没有 `.cpp`** |
| 第 10 行 | `#include "UObject/ObjectMacros.h"` —— 显式 include（多数文件不写） |
| 第 16 行 | `#include "IActorIndicatorWidget.generated.h"` —— **跟文件名走** |
| 第 19 行 | `class AActor;` —— 冗余前置声明，源项目保留 |
| 第 21 行 | `class UIndicatorDescriptor;` —— 第 46 / 52 行形参用到 |
| 第 24 行 | `UINTERFACE(BlueprintType)` —— 无 CannotImplementInterfaceInBlueprint |
| 第 27 行 | `class LYRAGAME_API UIndicatorWidgetInterface : public UInterface` —— **U 类带导出宏** |
| 第 30 / 38 行 | 两个 `GENERATED_BODY()` —— **新写法** |
| 第 35 行 | `class IIndicatorWidgetInterface` —— **I 类没带 LYRAGAME_API** |
| 第 44 / 49 行 | `UFUNCTION(BlueprintNativeEvent, Category = "Indicator")` —— **等号两边有空格** |
| 第 46 行 | `void BindIndicator(UIndicatorDescriptor* Indicator);` —— **非 const 指针，不写 virtual** |
| 52 行 | `void UnbindIndicator(const UIndicatorDescriptor* Indicator);` —— **const 指针** |
| 文件与类名 | 文件名 `IActorIndicatorWidget` ≠ 类名 `IndicatorWidgetInterface` —— 源项目原文 |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\UI\IndicatorSystem\IActorIndicatorWidget.h:1-30`（全 30 行实查）
- `UInterface` / `GENERATED_BODY` 接口语义：`UObject\Interface.h`
- `UFUNCTION(BlueprintNativeEvent)`：`UObject\ObjectMacros.h`