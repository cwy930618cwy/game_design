# 05 — `System\LyraGameSession.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\System\LyraGameSession.h`（**28 行**）+ `.cpp`（**28 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraGameSession.h` + `.cpp`
> **用法**：照下面逐行敲，**注释行整行 `//` 都不要抄**（`/** */` 块注释已译中文，`/**` `*/` 保留）。
> ⚠️ S07 第 5 轮 —— **第二个 A 前缀类**（`AActor` 派生，不是 `UObject` 派生）。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、`LyraGameSession.h`（28 行代码 / 40 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次
#pragma once

// 引入游戏会话头；AGameSession（本类的父类）在这里
#include "GameFramework/GameSession.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "LyraGameSession.generated.h"

// 前置声明 UObject；★ 本文件其实用不到（源项目原文，照抄）
class UObject;


// 声明为 UCLASS 并允许从 Game.ini 读配置；★ Config = Game（与 03 号同款）
UCLASS(Config = Game)
// 继承引擎游戏会话；★ 注意前缀是 A（AActor 派生），不是 U
class ALyraGameSession : public AGameSession
{
	// UHT 生成的样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:

	// 构造函数声明；形参带默认值 = FObjectInitializer::Get()
	ALyraGameSession(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

// 访问修饰符 protected
protected:

	/** 覆写以禁用默认的自动登录行为 */
	virtual bool ProcessAutoLogin() override;

	// 覆写：比赛开始时的回调
	virtual void HandleMatchHasStarted() override;
	// 覆写：比赛结束时的回调
	virtual void HandleMatchHasEnded() override;
};
```

---

## 二、`LyraGameSession.cpp`（28 行代码 / 36 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraGameSession.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraGameSession)


// 构造函数：转发 ObjectInitializer 给父类
ALyraGameSession::ALyraGameSession(const FObjectInitializer& ObjectInitializer)
	// 初始化列表：转发给父类 AGameSession
	: Super(ObjectInitializer)
{
}

// 覆写 ProcessAutoLogin：直接返回 true（登录交给 GameMode 做）
bool ALyraGameSession::ProcessAutoLogin()
{
	// 这其实是在 LyraGameMode::TryDedicatedServerLogin 里处理的
	return true;
}

// 覆写 HandleMatchHasStarted：只调父类
void ALyraGameSession::HandleMatchHasStarted()
{
	// 调父类的同名函数
	Super::HandleMatchHasStarted();
}

// 覆写 HandleMatchHasEnded：只调父类
void ALyraGameSession::HandleMatchHasEnded()
{
	// 调父类的同名函数
	Super::HandleMatchHasEnded();
}
```

---

## 本段新元素

### ① 第一个 `A` 前缀类：`ALyraGameSession`（`.h` 第 13 行）★

```cpp
class ALyraGameSession : public AGameSession
```

```text
★ S07 前 4 轮全是 U 前缀（UObject 派生）；本轮第一次出现 A 前缀

├─ 命名约定：U = UObject 派生，A = AActor 派生
├─ 父类 AGameSession 是引擎的「游戏会话」（管理登录 / 玩家连接 / 比赛状态）
├─ ★ 所以本类的 UCLASS 不加任何 BlueprintType / Config？
│   → 加了 Config = Game（与 03 号同款）
└─ ★ AActor 派生类有 BeginPlay / Tick / 生命周期 —— 但本类的会话由 GameMode 创建
```

### ② `UCLASS(Config = Game)`（`.h` 第 12 行）

```text
├─ 与 03 号 ULyraAssetManager 同款写法（等号两边有空格）
├─ 但本类里**没有 UPROPERTY(Config) 字段** —— 源项目原文（配了但暂时没字段用）
└─ ★ 照抄别删
```

### ③ `class UObject;` 前置声明（`.h` 第 9 行）

```text
├─ ★ 本文件其实完全用不到 UObject（没有 UPROPERTY 引用它）
├─ 源项目原文（Epic 的 .h 习惯：每个文件都前置声明 UObject）
└─ ★ 照抄别删（铁律：不删不跳）
```

### ④ `/** */` 块注释（`.h` 第 23 行）

```cpp
/** Override to disable the default behavior */
virtual bool ProcessAutoLogin() override;
```

```text
├─ 源项目原文是一行 Doxygen 块注释
├─ ★ 已译成中文：`/** 覆写以禁用默认的自动登录行为 */`
├─ 块注释保留 `/**` `*/` 形态（铁律：块注释必须全译，不许中英混写）
└─ 只此一处（本文件没有多行块注释）
```

### ⑤ `ProcessAutoLogin()` 返回 `true`（`.cpp` 第 13~17 行）★

```cpp
bool ALyraGameSession::ProcessAutoLogin()
{
	// This is actually handled in LyraGameMode::TryDedicatedServerLogin
	return true;
}
```

```text
├─ 覆写父类的「自动登录」—— 默认逻辑是自动接受登录
├─ 本类直接 return true（表示「已处理」），真正登录交给 LyraGameMode 做
├─ ★ 第 15 行原本是英文注释，已译中文（TEXT 里不译，注释要译）
└─ ★ 注释里点名的 LyraGameMode::TryDedicatedServerLogin 是后面 S08 的内容
```

### ⑥ `HandleMatchHasStarted` / `HandleMatchHasEnded`（`.cpp` 第 19~27 行）

```cpp
void ALyraGameSession::HandleMatchHasStarted()
{
	Super::HandleMatchHasStarted();
}
void ALyraGameSession::HandleMatchHasEnded()
{
	Super::HandleMatchHasEnded();
}
```

```text
★ 两个一模一样的覆写：只调父类，占位用

├─ 父类 AGameSession 在这两个时刻做它的记账
├─ 本类当前没加任何逻辑 —— Epic 留的扩展点
└─ ★ 注意这两个函数之间**没有空行之外的分隔注释**？不对，
   `.h` 里第 26/27 行连续两行声明无空行；`.cpp` 里两个定义之间有空行
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| 目录 | `Source\LyraGame\System\`（已存在） |
| `.h` 行数 | 代码 28 行 / 含注释 40 行 |
| `.cpp` 行数 | 代码 28 行 / 含注释 36 行 |
| `.h` 第 12 行 | `UCLASS(Config = Game)` |
| `.h` 第 13 行 | `class ALyraGameSession : public AGameSession` —— **A 前缀** |
| `.h` 第 19 行 | 构造函数带默认值 `= FObjectInitializer::Get()` |
| `.h` **第 23 行** | `/** Override to disable the default behavior */` → 已译中文 |
| `.h` 第 26~27 行 | 两个 `virtual ... override;` **连续两行、中间无空行** |
| `.cpp` 第 15 行 | 注释已译中文（源项目原文的 `// This is actually handled in ...`） |
| `.cpp` 第 16 行 | `return true;` |
| `.cpp` 第 11 行 | `}` 紧跟第 10 行 `{`（空函数体，无第 12 行空行）—— 照抄 |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\System\LyraGameSession.h:1-28`
- `E:\ue5\LyraStarterGame\Source\LyraGame\System\LyraGameSession.cpp:1-28`
- `AGameSession`：`GameFramework/GameSession.h`
- `LyraGameMode::TryDedicatedServerLogin`：`.cpp` 第 15 行注释点名（S08 内容）