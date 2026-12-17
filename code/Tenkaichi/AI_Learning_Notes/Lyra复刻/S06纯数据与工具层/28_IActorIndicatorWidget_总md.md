# 28 — `UI\IndicatorSystem\IActorIndicatorWidget.h` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\UI\IndicatorSystem\IActorIndicatorWidget.h`（**30 行**，**无 `.cpp`**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\UI\IndicatorSystem\IActorIndicatorWidget.h`
> **⚠️ S06 第 28 个文件 —— S06 最后一轮**。
> **⚠️ 先建两级目录**：`Source\LyraGame\UI\IndicatorSystem\`（目前不存在）。
> **⚠️ 文件名与类名不一致**：文件叫 `IActorIndicatorWidget.h`，类叫 `UIndicatorWidgetInterface` / `IIndicatorWidgetInterface`。
> **⚠️ 全工程第一次 `UFUNCTION(BlueprintNativeEvent, ...)`**。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：这是**屏幕指示器控件（血条 / 名字标签 / 目标箭头）的「接线口」**。

```text
屏幕上的角色头顶有个血条：
├─ 它要「知道自己在显示谁」→ 需要绑定到一个指示器描述符
└─ 它「消失」时 → 需要解除绑定

这就是两个方法：
├─ BindIndicator(UIndicatorDescriptor* Indicator)     ← 绑定
└─ UnbindIndicator(const UIndicatorDescriptor*)       ← 解绑

为什么需要接口：
├─ 指示器系统（S18 UI）不知道具体控件是实现类的什么类型
├─ 它只知道「这东西实现了 IIndicatorWidgetInterface」
└─ 于是可以统一调用 BindIndicator / UnbindIndicator

为什么用 BlueprintNativeEvent：
├─ 血条控件通常是蓝图做的（WBP_Indicator）
├─ 蓝图要能覆写这两个方法 → 必须 BlueprintNativeEvent
└─ C++ 侧给默认实现（XXX_Implementation），不想写也可以
```

---

## 二、九个设计要点

### ① `UFUNCTION(BlueprintNativeEvent, Category = "Indicator")`（第 44 / 49 行）★ 全工程首次

```cpp
UFUNCTION(BlueprintNativeEvent, Category = "Indicator")
void BindIndicator(UIndicatorDescriptor* Indicator);
```

```text
它是什么：
├─ UFUNCTION 说明符，让函数能「被蓝图覆写」
├─ 「Native」= C++ 有一份原生实现（XXX_Implementation）
├─ 「Event」= 蓝图里看起来是一个可 Override 的事件节点

为什么不用 BlueprintImplementableEvent：
├─ 那个只有蓝图实现，C++ 不能给默认实现
└─ BlueprintNativeEvent：C++ 给一份默认实现，蓝图可以不写

★ 声明里**不写 virtual**，也**不写 = 0**：
├─ UHT 会为它生成虚函数，写 virtual 反而报错
├─ 派生类重写的是 `XXX_Implementation`，不是 XXX 本身
└─ 举例：void UMyWidget::BindIndicator_Implementation(UIndicatorDescriptor* Indicator) { ... }
```

### ② `Category = "Indicator"` 等号两边有空格（第 44 / 49 行）

```cpp
UFUNCTION(BlueprintNativeEvent, Category = "Indicator")
```

```text
★ 对比 26 号的 `meta=(...)` 没空格

├─ 本文件：`Category = "Indicator"`，等号两边各一个空格
├─ 26 号：`meta=(Categories="Cosmetic")`，等号两边无空格
├─ 源项目两种风格并存 —— ★ 照抄，不许「统一」
└─ 语义上都能编过（UHT 解析忽略空白）
```

### ③ `LYRAGAME_API` 在 U 类上，不在 I 类上（第 27 / 35 行）★ 与 22 号正好相反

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

| 文件 | U 类 | I 类 |
|---|---|---|
| 15 / 19 / 20 / 23 号 | 无 | 无 |
| 22 号 | 无 | **有** |
| 28 号（本轮） | **有** | 无 |

★ 22 号是 I 类带、28 号是 U 类带 —— 两边正好相反
★ 源项目原文如此，照抄不改
```

### ④ 两个方法的 `const` 不一致（第 46 / 52 行）

```cpp
void BindIndicator(UIndicatorDescriptor* Indicator);            // 非 const 指针
void UnbindIndicator(const UIndicatorDescriptor* Indicator);    // ★ const 指针
```

```text
★ 两个形参只差一个 const —— 源项目原文

├─ BindIndicator：非 const 指针 → 绑定过程会修改 Descriptor
├─ UnbindIndicator：const 指针 → 只解除关联，不改 Descriptor
└─ ★ 照抄，不要「统一」
```

### ⑤ 文件名与类名不一致（第 16 / 27 / 35 行）

```text
文件：IActorIndicatorWidget.h
内含：UIndicatorWidgetInterface / IIndicatorWidgetInterface

★ 文件名不跟类名走（「角色指示器控件」的主题名）
├─ .generated.h 名字跟**文件名**走：IActorIndicatorWidget.generated.h
└─ 与 19/20 号的 IInteractableTarget.h 同名类不同
```

### ⑥ 显式写了 `#include "UObject/ObjectMacros.h"`（第 10 行）

```cpp
#include "CoreMinimal.h"
#include "UObject/ObjectMacros.h"
#include "UObject/Interface.h"
```

```text
├─ 多数文件靠 CoreMinimal 间接带进 UCLASS / UFUNCTION 宏，不单独写
├─ 本文件显式写了 —— 源项目原文，照抄
└─ 因为本文件用 UFUNCTION（宏定义在 ObjectMacros.h）
```

### ⑦ 两个前置声明（第 19 / 21 行）

```cpp
class AActor;
class UIndicatorDescriptor;
```

```text
├─ `class AActor;` —— ★ 本文件其实没用到（源项目原文保留，同 25 号的冗余前置声明）
├─ `class UIndicatorDescriptor;` —— 第 46 / 52 行形参用到，前置声明足够（只用指针）
```

### ⑧ `UINTERFACE(BlueprintType)` —— 没有 CannotImplementInterfaceInBlueprint（第 24 行）

```cpp
UINTERFACE(BlueprintType)
```

```text
★ 与 23 号同款：只是 BlueprintType

├─ 为什么允许蓝图实现：两个方法都是 BlueprintNativeEvent（C++ 有默认、蓝图可覆写）
├─ 对比 19/20/22 号：那些禁止蓝图实现（形参是 C++ 引用 / Builder 之类）
└─ 本文件与 23 号同属「蓝图友好型」接口
```

### ⑨ 两个 `GENERATED_BODY()` 都是新写法（第 30 / 38 行）

```text
| 文件 | U 类宏 | I 类宏 |
|---|---|---|
| 15 / 22 号 | GENERATED_UINTERFACE_BODY | GENERATED_IINTERFACE_BODY |
| 19 / 20 / 23 / 28 号 | GENERATED_BODY | GENERATED_BODY |
```

### 补充：全文无分隔线、无脏空白

```text
├─ 本文件**没有** `//////` 分隔线（对比 25/26/27 号都有）
├─ **没有** Tab 脏行、没有行尾空格
└─ 是 S06 里最干净的一份接口文件
```

---

## 三、内部结构全景

```text
IActorIndicatorWidget.h（30 行代码 / 53 行含注释）
├─ 版权注释（1）
├─ #pragma once（4）
├─ #include "CoreMinimal.h"（7）
├─ #include "UObject/ObjectMacros.h"（10）★ 显式 include
├─ #include "UObject/Interface.h"（12）
├─ #include "IActorIndicatorWidget.generated.h"（16）★ 跟文件名走
├─ class AActor;（19）★ 冗余前置声明
├─ class UIndicatorDescriptor;（21）★ 形参用到
├─ UINTERFACE(BlueprintType)（24）★ 无 CannotImplement...
├─ class LYRAGAME_API UIndicatorWidgetInterface : public UInterface（27）★ U 类带导出宏
│  └─ GENERATED_BODY()（30）★ 新写法
├─ };（31）
├─ class IIndicatorWidgetInterface（35）★ I 类没带导出宏
│  ├─ GENERATED_BODY()（38）
│  ├─ public:（40）
│  ├─ UFUNCTION(BlueprintNativeEvent, Category = "Indicator")（44）
│  ├─ void BindIndicator(UIndicatorDescriptor* Indicator);（46）★ 非 const 指针
│  ├─ UFUNCTION(BlueprintNativeEvent, Category = "Indicator")（49）
│  └─ void UnbindIndicator(const UIndicatorDescriptor* Indicator);（52）★ const 指针
└─ };（53）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `CoreMinimal.h` | 基础类型 | 引擎 | ✅ |
| `UObject/ObjectMacros.h` | `UFUNCTION` 宏 | 引擎 | ✅ |
| `UObject/Interface.h` | `UInterface` | 引擎 | ✅ |
| `UIndicatorDescriptor` | 第 46 / 52 行形参（指针） | **S18 才建**，前置声明够 | ✅ |

> ✅ **本轮可独立编译**（`UIndicatorDescriptor` 只用前置声明）。
> ★ **S06 最后一轮，28/28 完成**。

---

## 五、怎么教（推进节奏）

1. **只出两件**（总 md + 复制文件 md），无 json。
2. ⚠️ **先建两级目录** `Source\LyraGame\UI\IndicatorSystem\`。
3. ⚠️ **文件名 ≠ 类名**（`IActorIndicatorWidget.h` 里是 `IndicatorWidgetInterface`）。
4. ⚠️ **`UFUNCTION(BlueprintNativeEvent, Category = "Indicator")`** —— 声明里**不写 virtual，没有 = 0**。
5. ⚠️ **两个方法 const 不一致**：Bind 非 const、Unbind const。
6. ⚠️ **`LYRAGAME_API` 在 U 类上**（与 22 号相反）。
7. ⚠️ **`class AActor;` 冗余前置声明** —— 源项目保留。
8. 敲完说「下一步」→ 剔注释逐字比对 → **S06 结束，进入 S07**。

---

## 六、本文件在项目里的位置

```text
现在：一个没人实现的「指示器接线口」
往后：
├─ S18 UI：UIndicatorDescriptor / UIndicatorProjection 通过它调 Bind / Unbind
└─ 控件蓝图（WBP_Indicator）以 BlueprintNativeEvent 覆写两个方法

S06 组⑥ 依赖链（全 7 轮完成）：
  22 LyraTeamAgentInterface          ✅
  23 LyraCameraAssistInterface       ✅
  24 LyraPenetrationAvoidanceFeeler  ✅
  25 LyraCharacterPartTypes          ✅（验收跳过，用户说继续）
  26 LyraCosmeticAnimationTypes      ✅
  27 LyraPerformanceStatTypes        ✅
  28 IActorIndicatorWidget           ← 本轮（S06 最后一轮）
```

---

**下一步**：**S06 完成**。下一阶段 `S07` 的第一个文件按 `S07_阶段总md.md` 的进度表执行。