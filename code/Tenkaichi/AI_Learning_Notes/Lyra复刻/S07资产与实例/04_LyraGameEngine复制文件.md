# 04 — `System\LyraGameEngine.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\System\LyraGameEngine.h`（**25 行**）+ `.cpp`（**19 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraGameEngine.h` + `.cpp`
> **用法**：照下面逐行敲，**注释行整行 `//` 都不要抄**。
> ⚠️ S07 第 4 轮 —— **最小的一轮**（`.h` 25 + `.cpp` 19 = 44 行），只重写 `Init`。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md）。

---

## 一、`LyraGameEngine.h`（25 行代码 / 46 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次
#pragma once

// 引入游戏引擎头；UGameEngine（本类的父类）在这里
#include "Engine/GameEngine.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "LyraGameEngine.generated.h"

// 前置声明引擎主循环接口；第 24 行的 Init 形参类型
class IEngineLoop;
// 前置声明 UObject；★ 本文件其实用不到（源项目原文，照抄）
class UObject;


// 声明为 UCLASS；★ 空括号（对比 03 号的 UCLASS(Config = Game)）
UCLASS()
// 继承引擎游戏引擎；★ 没有 LYRAGAME_API
class ULyraGameEngine : public UGameEngine
{
	// UHT 生成的样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:

	// 构造函数声明；★ 形参带默认值 = FObjectInitializer::Get()
	ULyraGameEngine(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

// 访问修饰符 protected
protected:

	// 覆写：引擎初始化（父类做它的初始化）
	virtual void Init(IEngineLoop* InEngineLoop) override;
};
```

## 二、`LyraGameEngine.cpp`（19 行代码 / 23 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraGameEngine.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraGameEngine)

// 前置声明引擎主循环接口（.h 里已经声明过，这里重复一次 —— 源项目原文）
class IEngineLoop;


// 构造函数：转发 ObjectInitializer 给父类
ULyraGameEngine::ULyraGameEngine(const FObjectInitializer& ObjectInitializer)
	// 初始化列表：转发给父类 UGameEngine
	: Super(ObjectInitializer)
{
}

// 覆写 Init：只调父类
void ULyraGameEngine::Init(IEngineLoop* InEngineLoop)
{
	// 把主循环接口原样传给父类
	Super::Init(InEngineLoop);
}
```
---

## 本段新元素

### ① `UCLASS()` 空括号（`.h` 第 13 行）

```cpp
UCLASS()
class ULyraGameEngine : public UGameEngine
```

```text
★ 对比 03 号：`UCLASS(Config = Game)` 带说明符；这里是**空括号** `UCLASS()`

├─ 空括号 = 没有任何说明符（不进 ini 配置、不进蓝图）
├─ ★ 括号不能省 —— 省了就不是 UCLASS，UHT 不生成反射
└─ 全工程出现过的三种 UCLASS 写法：
   ├─ UCLASS()                       ← 本轮（空括号）
   ├─ UCLASS(Config = Game)          ← 03 号
   └─ UCLASS(BlueprintType, ...)     ← S06 里那些
```

### ② 构造函数默认实参 `= FObjectInitializer::Get()`（`.h` 第 20 行）

```cpp
ULyraGameEngine(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
```

```text
★ 与 02 号（LyraGameplayCueManager.h）同款写法

├─ 声明处给默认值 → 调用方写 ULyraGameEngine 不传参也能构造
├─ 实现处（.cpp 第 10 行）**不再重复写默认值**
└─ FObjectInitializer::Get() 是 UE 的「全局默认初始化器」
```

### ③ `.cpp` 第 7 行重复前置声明 `class IEngineLoop;`

```cpp
// .h 第 9 行已有
class IEngineLoop;
// .cpp 第 7 行又写一次
class IEngineLoop;
```

```text
★ 源项目原文：.h 已经前置声明过，.cpp 又写一遍

├─ C++ 允许多次重复的前向声明（不报错）
├─ ★ 为什么写：Epic 的习惯（.cpp 不依赖 .h 带进来的声明，显式写清楚）
└─ ★ 照抄，不要删（铁律：不删不跳）
```

### ④ `Super::Init(InEngineLoop);`（`.cpp` 第 17 行）

```text
├─ 本类只做一件事：把 InEngineLoop 原样传给父类 UGameEngine::Init
├─ ★ 没有自己加任何逻辑 —— 源项目里这个覆写目前是「占位」
└─ 以后加游戏专属的引擎初始化逻辑就写在这里
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| 目录 | `Source\LyraGame\System\`（已存在） |
| `.h` 行数 | 代码 25 行 / 含注释 37 行 |
| `.cpp` 行数 | 代码 19 行 / 含注释 25 行 |
| `.h` 第 13 行 | `UCLASS()` —— **空括号** |
| `.h` 第 20 行 | `ULyraGameEngine(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());` —— **有默认值** |
| `.h` 第 24 行 | `virtual void Init(IEngineLoop* InEngineLoop) override;` |
| `.cpp` 第 7 行 | `class IEngineLoop;` —— **重复前置声明，照抄** |
| `.cpp` 第 12~13 行 | `{` 与 `}` 各占一行（空函数体） |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\System\LyraGameEngine.h:1-25`
- `E:\ue5\LyraStarterGame\Source\LyraGame\System\LyraGameEngine.cpp:1-19`
- `UGameEngine`：`Engine/GameEngine.h`