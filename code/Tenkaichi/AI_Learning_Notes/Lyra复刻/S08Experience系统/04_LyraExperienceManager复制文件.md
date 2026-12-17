# 04 — `GameModes\LyraExperienceManager.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraExperienceManager.h`（**31 行**）+ `.cpp`（**54 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\GameModes\LyraExperienceManager.h` + `.cpp`
> **用法**：照下面逐行敲，**注释行整行 `//` 都不要抄**（`/** */` 块注释已译中文，`/**` `*/` 保留）。
> ⚠️ **S08 第 4 轮**。
> ⚠️ **全工程首次**：`UEngineSubsystem`（引擎子系统）、`MinimalAPI`、`#if WITH_EDITOR ... #else ... #endif` 的「两套声明」写法。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、`LyraExperienceManager.h`（31 行代码 / 48 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次
#pragma once

// 引入引擎子系统头；UEngineSubsystem（本类的父类）在这里
#include "Subsystems/EngineSubsystem.h"
// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "LyraExperienceManager.generated.h"

/**
 * Experience 的管理器 —— 主要用于在多个 PIE 会话之间做仲裁
 */
// 声明为 UCLASS；★ MinimalAPI —— 只导出最少符号（不写 LYRAGAME_API 也能被外部看到部分）
UCLASS(MinimalAPI)
// 继承引擎子系统；★ 没有 LYRAGAME_API（用的是 MinimalAPI）
class ULyraExperienceManager : public UEngineSubsystem
{
	// UHT 生成的样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:
// 编辑器专属条件编译：下面三个函数只在编辑器构建里做实事
#if WITH_EDITOR
	// 编辑器专属：PIE 开始时重置计数表（★ 单独加了 LYRAGAME_API 导出）
	LYRAGAME_API void OnPlayInEditorBegun();

	// 通知「某个插件被激活了一次」（计数 +1）
	static void NotifyOfPluginActivation(const FString PluginURL);
	// 请求「停用某个插件」（计数 -1，归零才允许停）
	static bool RequestToDeactivatePlugin(const FString PluginURL);
// 非编辑器构建：两个静态函数退化为空壳
#else
	// 空壳：什么都不做
	static void NotifyOfPluginActivation(const FString PluginURL) {}
	// 空壳：恒返回 true（允许停用）
	static bool RequestToDeactivatePlugin(const FString PluginURL) { return true; }
// 编辑器条件编译结束
#endif

// 访问修饰符 private
private:
	// 某个 GameFeature 插件的「请求次数」映射表
	// （用于 PIE 期间的「先进后出」激活管理）
	// 字段本体：插件 URL 字符串 → 请求计数
	TMap<FString, int32> GameFeaturePluginRequestCountMap;
};
```

---

## 二、`LyraExperienceManager.cpp`（54 行代码 / 79 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraExperienceManager.h"
// 引入带 GameModes/ 前缀的同名头（★ 源项目原文，重复 include 了同一个头）
#include "GameModes/LyraExperienceManager.h"
// 引入引擎头；GEngine 需要
#include "Engine/Engine.h"
// 引入子系统集合头；子系统注册需要
#include "Subsystems/SubsystemCollection.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraExperienceManager)

// 编辑器专属条件编译：整个 .cpp 的实现都只在编辑器里编译
#if WITH_EDITOR

// 编辑器专属：PIE 开始时重置计数表
void ULyraExperienceManager::OnPlayInEditorBegun()
{
	// 断言表是空的（上一次 PIE 应该已经清干净）
	ensure(GameFeaturePluginRequestCountMap.IsEmpty());
	// 保险起见再清一次
	GameFeaturePluginRequestCountMap.Empty();
}

// 通知「某个插件被激活了一次」
void ULyraExperienceManager::NotifyOfPluginActivation(const FString PluginURL)
{
	// 只在编辑器里生效（游戏运行时不计数）
	if (GIsEditor)
	{
		// 取引擎子系统实例
		ULyraExperienceManager* ExperienceManagerSubsystem = GEngine->GetEngineSubsystem<ULyraExperienceManager>();
		// 必须存在
		check(ExperienceManagerSubsystem);

		// 记录请求这个插件的次数（同一插件可被多次请求，并发请求总是允许的）
		int32& Count = ExperienceManagerSubsystem->GameFeaturePluginRequestCountMap.FindOrAdd(PluginURL);
		// 计数 +1
		++Count;
	}
}

// 请求「停用某个插件」
bool ULyraExperienceManager::RequestToDeactivatePlugin(const FString PluginURL)
{
	// 只在编辑器里生效
	if (GIsEditor)
	{
		// 取引擎子系统实例
		ULyraExperienceManager* ExperienceManagerSubsystem = GEngine->GetEngineSubsystem<ULyraExperienceManager>();
		// 必须存在
		check(ExperienceManagerSubsystem);

		// 只有最后一个请求者才能真的停用插件
		int32& Count = ExperienceManagerSubsystem->GameFeaturePluginRequestCountMap.FindChecked(PluginURL);
		// 计数 -1
		--Count;

		// 归零 → 可以停用
		if (Count == 0)
		{
			// 从映射表里删掉这一项
			ExperienceManagerSubsystem->GameFeaturePluginRequestCountMap.Remove(PluginURL);
			// 允许停用
			return true;
		}

		// 还有别的请求者 → 不允许停用
		return false;
	}

	// 非编辑器 → 总是允许
	return true;
}

// 编辑器专属条件编译结束
#endif
```
---

## 本段新元素

### ① `UEngineSubsystem`（`.h` 第 12 行 / `#include "Subsystems/EngineSubsystem.h"`）★

```cpp
class ULyraExperienceManager : public UEngineSubsystem
```

```text
★ 全工程第一次继承 UEngineSubsystem（引擎子系统）

├─ 前三轮（01/02/03）继承的都是 UPrimaryDataAsset（数据资产）
├─ UEngineSubsystem：随引擎创建一个单例，进程存活期间一直在
├─ 取它的方式：GEngine->GetEngineSubsystem<ULyraExperienceManager>()（.cpp 第 22 / 35 行）
├─ ★ 不需要手动创建 —— 引擎启动时自动 new
└─ ★ 对比 UGameInstanceSubsystem（挂在 GameInstance 上）、UWorldSubsystem（挂在 World 上）
```

### ② `UCLASS(MinimalAPI)`（`.h` 第 11 行）★

```cpp
UCLASS(MinimalAPI)
class ULyraExperienceManager : public UEngineSubsystem
```

```text
★ 全工程第一次出现 MinimalAPI

├─ MinimalAPI：UHT 只为这个类导出「最少必需」的符号（构造函数、StaticClass 等）
├─ ★ 对比 LYRAGAME_API（S07 06 号 LyraGameInstance 用过）：那个导出全部成员
├─ ★ 为什么用：类里只有一个需要导出的函数（第 18 行单独加了 LYRAGAME_API）
└─ 写法：MinimalAPI 在 UCLASS(...) 里，不是写在 class 后面
```

### ③ 第 18 行「函数级 LYRAGAME_API」（`.h` 第 18 行）★

```cpp
#if WITH_EDITOR
	LYRAGAME_API void OnPlayInEditorBegun();
```

```text
★ 与 06 号（S07）「类级 LYRAGAME_API」的差别

| 写法 | 位置 |
|---|---|
| `class LYRAGAME_API ULyraGameInstance` | 类前面（S07 06 号） |
| `LYRAGAME_API void OnPlayInEditorBegun();` | **函数前面**（本轮） |

├─ 为什么只有它加：MinimalAPI 默认不导出成员，但 PIE 相关代码（编辑器模块）要调它
├─ ★ 另外两个静态函数（20 / 21 行）没加 —— 它们只在 .cpp 内部用
└─ ★ 照抄：只有第 18 行有 LYRAGAME_API，别的没有
```

### ④ `#if WITH_EDITOR ... #else ... #endif` 的「两套声明」（`.h` 第 17~25 行）★

```cpp
#if WITH_EDITOR
	LYRAGAME_API void OnPlayInEditorBegun();

	static void NotifyOfPluginActivation(const FString PluginURL);
	static bool RequestToDeactivatePlugin(const FString PluginURL);
#else
	static void NotifyOfPluginActivation(const FString PluginURL) {}
	static bool RequestToDeactivatePlugin(const FString PluginURL) { return true; }
#endif
```

```text
★ 全工程第一次见到「#else 分支里直接给函数体」的写法：

├─ 编辑器构建：三个函数在这里**只有声明**，实现在 .cpp 的 `#if WITH_EDITOR` 里
├─ 非编辑器（游戏包）：两个静态函数在**头文件里直接给空实现**
│   ├─ NotifyOfPluginActivation：`{}` 空体（什么都不做）
│   └─ RequestToDeactivatePlugin：`{ return true; }`（总是允许）
├─ ★ 为什么这么写：非编辑器构建不编译 .cpp 里那段（整段在 #if WITH_EDITOR 里），
│   但调用方仍要能链接到这两个静态函数 → 只能在头里给内联空实现
├─ ★ 注意：`#else` 里的两个函数**没有分号结尾**（因为已有 `{}` 函数体）
└─ ★ 注意：`OnPlayInEditorBegun` 在 #else 里**完全没有**（编辑器专属）
```

### ⑤ `.cpp` 第 3~4 行：同一个头 include 两次 ★

```cpp
#include "LyraExperienceManager.h"
#include "GameModes/LyraExperienceManager.h"
```

```text
★ 源项目原文：第 4 行带 `GameModes/` 前缀，重复 include 了同一个头

├─ C++ 允许多次 include（有 #pragma once 保护）
├─ ★ Epic 的习惯写法（有人写相对路径、有人写带目录的）
└─ ★ 照抄，别合并成一行
```

### ⑥ `.cpp` 整段包在 `#if WITH_EDITOR` 里（`.cpp` 第 10~54 行）

```cpp
#if WITH_EDITOR

void ULyraExperienceManager::OnPlayInEditorBegun() { ... }
void ULyraExperienceManager::NotifyOfPluginActivation(...) { ... }
bool ULyraExperienceManager::RequestToDeactivatePlugin(...) { ... }

#endif
```

- 整个 `.cpp` 的实现只在编辑器构建里编译
- 非编辑器构建时，`.h` 里的 `#else` 内联空实现顶上 —— 两边必须配套

### ⑦ `GEngine->GetEngineSubsystem<T>()`（`.cpp` 第 22 / 35 行）

```cpp
ULyraExperienceManager* ExperienceManagerSubsystem = GEngine->GetEngineSubsystem<ULyraExperienceManager>();
check(ExperienceManagerSubsystem);
```

```text
├─ 取引擎子系统的模板方法（对比 S07 06 号的 `GetSubsystem<T>(this)` —— 那个是 GameInstance 的）
├─ check 断言非空
└─ 取到后直接访问它的 private 成员 `GameFeaturePluginRequestCountMap` ——
   ★ 可以，因为这是同一个类的成员函数（private 对本类函数可见）
```

### ⑧ `FindOrAdd` / `FindChecked` / `Remove`（`.cpp` 第 26 / 39 / 44 行）

```cpp
int32& Count = ...FindOrAdd(PluginURL);     // 找不到就插入默认值 0，返回引用
++Count;

int32& Count = ...FindChecked(PluginURL);   // 找不到会断言崩溃，返回引用
--Count;
if (Count == 0) { ...Remove(PluginURL); return true; }
```

```text
★ 三个 TMap 查找函数的层次：

| 函数 | 找不到时 |
|---|---|
| `FindOrAdd(Key)` | 插入默认值，返回引用 |
| `FindChecked(Key)` | **断言崩溃** |
| `Find(Key)` | 返回 nullptr |

├─ 第 26 行用 FindOrAdd：第一次激活一个插件时计数从 0 开始
├─ 第 39 行用 FindChecked：认为「停用请求必有对应激活请求」
├─ 第 42 行 `if (Count == 0)` 归零才真正删掉这一项
└─ ★ 返回的是 `int32&` 引用 —— 直接 `++Count` 改的是表里的值
```

### ⑨ `ensure(GameFeaturePluginRequestCountMap.IsEmpty())`（`.cpp` 第 14~15 行）

```cpp
ensure(GameFeaturePluginRequestCountMap.IsEmpty());
GameFeaturePluginRequestCountMap.Empty();
```

```text
├─ ensure：条件为假打日志（不崩）
├─ 第一行：断言表是空的（上一次 PIE 应该已经清干净）
├─ 第二行：保险起见再清一次
└─ ★ 与 03 号（S07）`ensureAlways` 的差别：ensure 只会报一次（限频），ensureAlways 每次都报
```

### ⑩ 计数语义（`NotifyOfPluginActivation` ↔ `RequestToDeactivatePlugin`）

```text
游戏内（GIsEditor == false）：
├─ NotifyOfPluginActivation(...)  → if (GIsEditor) 不成立 → 什么都不做
└─ RequestToDeactivatePlugin(...) → if (GIsEditor) 不成立 → 第 51 行 return true

编辑器内（GIsEditor == true）：
├─ NotifyOfPluginActivation(url) → 计数 +1（FindOrAdd）
└─ RequestToDeactivatePlugin(url) → 计数 -1（FindChecked）
    ├─ 归零 → Remove + return true（允许停用）
    └─ 还有余 → return false（不允许）
```

★ 两个静态函数在编辑器里的 `if (GIsEditor)` 是**运行时判断**（不是 `#if`）；  
★ 而整个函数体本身被 `#if WITH_EDITOR` 包着 —— **两层开关叠加**（编译期 + 运行期）。

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| `.h` 行数 | 代码 31 行 / 含注释 48 行 |
| `.cpp` 行数 | 代码 54 行 / 含注释 79 行 |
| `.h` 第 11 行 | `UCLASS(MinimalAPI)` ★ 全工程首次 |
| `.h` 第 12 行 | `class ULyraExperienceManager : public UEngineSubsystem` |
| `.h` 第 18 行 | `LYRAGAME_API void OnPlayInEditorBegun();` —— **只有这一行带 LYRAGAME_API** |
| `.h` 第 20~21 行 | 编辑器里只有声明 |
| `.h` 第 23~24 行 | `#else` 里直接给空实现（**函数体不带分号**） |
| `.h` 第 11 行 | `UCLASS(MinimalAPI)` 在 UCLASS 里，不是 class 前面 |
| `.cpp` 第 3~4 行 | 同一个头 include 两次（`"LyraExperienceManager.h"` + `"GameModes/LyraExperienceManager.h"`）★ 照抄 |
| `.cpp` 第 10 / 54 行 | `#if WITH_EDITOR` / `#endif`（★ 顶格） |
| `.cpp` 第 14 行 | `ensure(GameFeaturePluginRequestCountMap.IsEmpty());` |
| `.cpp` 第 26 行 | `FindOrAdd(PluginURL)` |
| `.cpp` 第 39 行 | `FindChecked(PluginURL)` |
| `.cpp` 第 20 / 33 行 | `if (GIsEditor)` —— 运行时判断 |
| `.cpp` 第 51 行 | `return true;`（非编辑器/非 editor 分支兜底） |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraExperienceManager.h:1-31`
- `E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraExperienceManager.cpp:1-54`
- `UEngineSubsystem`：`Subsystems/EngineSubsystem.h`
- `GEngine->GetEngineSubsystem<T>()`：引擎子系统取用方式
- `ensure` / `check` / `FindOrAdd` / `FindChecked`：引擎核心