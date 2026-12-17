# 07 — `GameModes\LyraWorldSettings.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraWorldSettings.h`（**43 行**）+ `.cpp`（**54 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\GameModes\LyraWorldSettings.h` + `.cpp`
> **用法**：照下面逐行敲，**注释行整行 `//` 都不要抄**（`/** */` 块注释已译中文，`/**` `*/` 保留）。
> ⚠️ **S08 第 7 轮**。
> ⚠️ **全工程首次**：`AWorldSettings` 子类、`FMessageLog` / `FUObjectToken` / `TActorIterator`。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、`LyraWorldSettings.h`（43 行代码 / 62 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次
#pragma once

// 引入世界设置头；AWorldSettings（本类的父类）在这里
#include "GameFramework/WorldSettings.h"
// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "LyraWorldSettings.generated.h"

// 前置声明 Experience 定义；第 33 行的 TSoftClassPtr 模板实参
class ULyraExperienceDefinition;

/**
 * 默认的世界设置对象，主要用来设置「在这张地图上玩时默认用哪个玩法 Experience」
 */
// 声明为 UCLASS；★ 空括号
UCLASS()
// 继承世界设置；★ 带 LYRAGAME_API（对比 S07 06 号的 ULyraGameInstance 也是带宏）
class LYRAGAME_API ALyraWorldSettings : public AWorldSettings
{
	// UHT 生成的样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:

	// 构造函数声明；★ 只有形参没有默认值（对比其它轮的 = FObjectInitializer::Get()）
	ALyraWorldSettings(const FObjectInitializer& ObjectInitializer);

// 编辑器专属条件编译（CheckForErrors 只在编辑器有）
#if WITH_EDITOR
	// 覆写：编辑器里检查地图错误（找没用 Lyra 版 PlayerStart 的情况）
	virtual void CheckForErrors() override;
// 编辑器专属条件编译结束
#endif

// 访问修饰符 public（第二次出现 —— 源项目原文）
public:
	// 返回服务器打开本图时默认要用的 Experience（若没被面向用户的 Experience 覆盖）
	FPrimaryAssetId GetDefaultGameplayExperience() const;

// 访问修饰符 protected
protected:
	// 服务器打开本图时默认要用的 Experience（若没被面向用户的 Experience 覆盖）
	UPROPERTY(EditDefaultsOnly, Category=GameMode)
	// 字段本体：Experience 类的软类指针（延迟加载）
	TSoftClassPtr<ULyraExperienceDefinition> DefaultGameplayExperience;

// 访问修饰符 public（第三次出现 —— 源项目原文）
public:

// 仅编辑器数据条件编译（ForceStandaloneNetMode 只在编辑器数据里）
#if WITH_EDITORONLY_DATA
	// 本关卡是否属于前端或其它独立体验？
	// 打开时，编辑器里点 Play 会把网络模式强制成 Standalone
	UPROPERTY(EditDefaultsOnly, Category=PIE)
	// 字段本体：默认 false
	bool ForceStandaloneNetMode = false;
// 仅编辑器数据条件编译结束
#endif
};
```

---

## 二、`LyraWorldSettings.cpp`（54 行代码 / 83 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraWorldSettings.h"
// 引入 PlayerStart 头；APlayerStart 在这里
#include "GameFramework/PlayerStart.h"
// 引入引擎遍历工具；TActorIterator 在这里
#include "EngineUtils.h"
// 引入 UObjectToken 头；FUObjectToken 在这里
#include "Misc/UObjectToken.h"
// 引入消息日志头；FMessageLog 在这里
#include "Logging/MessageLog.h"
// 引入日志频道头；LogLyraExperience 在这里
#include "LyraLogChannels.h"
// 引入资产管理器头；UAssetManager 在这里
#include "Engine/AssetManager.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraWorldSettings)

// 构造函数：转发 ObjectInitializer 给父类
ALyraWorldSettings::ALyraWorldSettings(const FObjectInitializer& ObjectInitializer)
	// 初始化列表：转发给父类 AWorldSettings
	: Super(ObjectInitializer)
{
}

// 取默认 Experience：把软类指针解析成主资产 ID
FPrimaryAssetId ALyraWorldSettings::GetDefaultGameplayExperience() const
{
	// 结果 ID（默认无效）
	FPrimaryAssetId Result;
	// 软类指针非空才解析
	if (!DefaultGameplayExperience.IsNull())
	{
		// 把软类指针转软路径，再问 AssetManager 要主资产 ID
		Result = UAssetManager::Get().GetPrimaryAssetIdForPath(DefaultGameplayExperience.ToSoftObjectPath());

		// 解析失败
		if (!Result.IsValid())
		{
			// 打错误日志（长文本，源项目原文照抄）
			UE_LOG(LogLyraExperience, Error, TEXT("%s.DefaultGameplayExperience is %s but that failed to resolve into an asset ID (you might need to add a path to the Asset Rules in your game feature plugin or project settings"),
				// 实参：本对象路径、软类指针的字符串
				*GetPathNameSafe(this), *DefaultGameplayExperience.ToString());
		}
	}
	// 返回结果（可能无效）
	return Result;
}

// 编辑器专属条件编译
#if WITH_EDITOR
// 覆写 CheckForErrors：检查地图里的 PlayerStart 是否用了 Lyra 版
void ALyraWorldSettings::CheckForErrors()
{
	// 先调父类
	Super::CheckForErrors();

	// 消息日志，分类名为 MapCheck
	FMessageLog MapCheck("MapCheck");

	// 遍历地图里所有 APlayerStart
	for (TActorIterator<APlayerStart> PlayerStartIt(GetWorld()); PlayerStartIt; ++PlayerStartIt)
	{
		// 取当前迭代到的 PlayerStart
		APlayerStart* PlayerStart = *PlayerStartIt;
		// 有效且类就是引擎原生 APlayerStart（不是子类）
		if (IsValid(PlayerStart) && PlayerStart->GetClass() == APlayerStart::StaticClass())
		{
			// 加一条警告，带对象链接与文本
			MapCheck.Warning()
				// 第 1 个 token：对象引用
				->AddToken(FUObjectToken::Create(PlayerStart))
				// 第 2 个 token：说明文本
				->AddToken(FTextToken::Create(FText::FromString("is a normal APlayerStart, replace with ALyraPlayerStart.")));
		}
	}

	//@TODO: 确保这个软对象路径真的能转成主资产 ID（比如不要指向未扫描目录里的 Experience）
}
// 编辑器专属条件编译结束
#endif
```
---

## 本段新元素

### ① `AWorldSettings` 子类（`.h` 第 14 行 / `#include "GameFramework/WorldSettings.h"`）★

```cpp
class LYRAGAME_API ALyraWorldSettings : public AWorldSettings
```

```text
★ 全工程第一次继承 AWorldSettings —— 「地图自带的那份设置对象」

├─ 每张地图都有一个 WorldSettings（引擎自动创建）
├─ 在编辑器里：World Settings 面板 → World Settings Class 可以选子类
├─ 本类把子类换成 ALyraWorldSettings，于是地图上多出两个字段：
│   ├─ DefaultGameplayExperience（默认玩法 Experience）
│   └─ ForceStandaloneNetMode（仅编辑器数据）
├─ ★ 注意 A 前缀（AActor 派生，与 05/06 号的 A 类同款）
└─ ★ 带 `LYRAGAME_API`（对比 S07 06 号 ULyraGameInstance 也是带宏）
```

### ② 构造函数没有默认值（`.h` 第 20 行）★

```cpp
ALyraWorldSettings(const FObjectInitializer& ObjectInitializer);
```

```text
★ 对比之前所有轮次：

| 轮 | 构造函数声明 |
|---|---|
| S07 02 / 03 / 06、S08 05 / 06 | `= FObjectInitializer::Get()` |
| **本轮（07）** | **没有默认值** |

├─ 为什么这里不需要默认值：WorldSettings 是引擎自己 new 的（不会由调用方手动构造）
├─ .cpp 第 13~16 行给定义，转发 Super(ObjectInitializer)
└─ ★ 照抄，别加默认值
```

### ③ 三处 `public:`（`.h` 第 18 / 26 / 35 行）★

```cpp
public:        // 18 行
public:        // 26 行
protected:     // 30 行
public:        // 35 行
```

```text
★ 全工程第一次出现「同一类里 public: 出现三次」

├─ 第 18 行：构造函数 + CheckForErrors
├─ 第 26 行：GetDefaultGameplayExperience()
├─ 第 30 行 protected:：DefaultGameplayExperience 字段
└─ 第 35 行 public:：ForceStandaloneNetMode 字段（在 #if WITH_EDITORONLY_DATA 里）

★ 源项目原文（因为中间插了 protected:，所以又切回 public:）
```

### ④ `GetDefaultGameplayExperience()` 把软类指针转主资产 ID（`.cpp` 18~32）★

```cpp
FPrimaryAssetId Result;
if (!DefaultGameplayExperience.IsNull())
{
	Result = UAssetManager::Get().GetPrimaryAssetIdForPath(DefaultGameplayExperience.ToSoftObjectPath());
	if (!Result.IsValid())
	{
		UE_LOG(LogLyraExperience, Error, TEXT("..."), *GetPathNameSafe(this), *DefaultGameplayExperience.ToString());
	}
}
return Result;
```

```text
├─ 第 21 行 `IsNull()` 判软类指针是否为空（不是 IsValid）
├─ 第 23 行 `UAssetManager::Get().GetPrimaryAssetIdForPath(软路径)` —— 把路径换主资产 ID
├─ 第 25 行 `!Result.IsValid()` 换不到 → 打错误日志
├─ ★ 第 27 行的日志文本**括号没闭合**（源项目原文的字符串，照抄别补括号）
└─ ★ 第 28 行是 UE_LOG 的续行（两个实参写在下一行）
```

### ⑤ `FMessageLog` + `FUObjectToken` + `TActorIterator`（`.cpp` 39~50）★ 全工程首次

```cpp
FMessageLog MapCheck("MapCheck");

for (TActorIterator<APlayerStart> PlayerStartIt(GetWorld()); PlayerStartIt; ++PlayerStartIt)
{
	APlayerStart* PlayerStart = *PlayerStartIt;
	if (IsValid(PlayerStart) && PlayerStart->GetClass() == APlayerStart::StaticClass())
	{
		MapCheck.Warning()
			->AddToken(FUObjectToken::Create(PlayerStart))
			->AddToken(FTextToken::Create(FText::FromString("is a normal APlayerStart, replace with ALyraPlayerStart.")));
	}
}
```

```text
★ 三个全新工具：

| 工具 | 作用 |
|---|---|
| `FMessageLog MapCheck("MapCheck")` | 消息日志对象，分类 "MapCheck"（编辑器「消息日志」面板） |
| `TActorIterator<APlayerStart>(GetWorld())` | 遍历世界里的所有 APlayerStart |
| `FUObjectToken::Create(PlayerStart)` | 往日志里加一个「对象链接」token（点了能跳过去） |
| `FTextToken::Create(FText::FromString(...))` | 加一段纯文本 token |

├─ `MapCheck.Warning()->AddToken(...)->AddToken(...)` —— 链式调用（返回指针）
├─ 第 44 行：`PlayerStart->GetClass() == APlayerStart::StaticClass()` —— **精确类比较**
│   子类（ALyraPlayerStart）不算 → 只对「引擎原生 APlayerStart」报警
└─ ★ 注释里点名的 `ALyraPlayerStart` 是后面 S12 才建的类（目前工程里还没有）
```

### ⑥ `ForceStandaloneNetMode`（`.h` 37~42）

```cpp
#if WITH_EDITORONLY_DATA
	UPROPERTY(EditDefaultsOnly, Category=PIE)
	bool ForceStandaloneNetMode = false;
#endif
```

```text
├─ 只在编辑器数据里存在（`#if WITH_EDITORONLY_DATA`）
├─ 打开后，编辑器里点 Play 会强制单机模式（Standalone）
├─ ★ `Category=PIE`（无空格，源项目原文）
└─ 整个字段（含 UPROPERTY）都包在条件编译里
```

### ⑦ `CheckForErrors` 覆写（`.h` 23 / `.cpp` 35~53）

```cpp
#if WITH_EDITOR
	virtual void CheckForErrors() override;
#endif
```

- 父类 `AWorldSettings` 的编辑器校验钩子
- 本类实现：遍历玩家出生点，发现不是 Lyra 版就报一条 MapCheck 警告

### ⑧ `.cpp` 第 52 行 `//@TODO:` 已译中文

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| `.h` 行数 | 代码 43 行 / 含注释 62 行 |
| `.cpp` 行数 | 代码 54 行 / 含注释 83 行 |
| `.h` 第 13 行 | `UCLASS()` —— 空括号 |
| `.h` 第 14 行 | `class LYRAGAME_API ALyraWorldSettings : public AWorldSettings` |
| `.h` 第 20 行 | `ALyraWorldSettings(const FObjectInitializer& ObjectInitializer);` —— **无默认值** |
| `.h` 第 18 / 26 / 35 行 | `public:` **出现三次** |
| `.h` 第 30 行 | `protected:` |
| `.h` 第 32 行 | `UPROPERTY(EditDefaultsOnly, Category=GameMode)` |
| `.h` 第 33 行 | `TSoftClassPtr<ULyraExperienceDefinition> DefaultGameplayExperience;` |
| `.h` 第 37 / 42 行 | `#if WITH_EDITORONLY_DATA` / `#endif`（顶格） |
| `.h` 第 40 行 | `UPROPERTY(EditDefaultsOnly, Category=PIE)` |
| `.h` 第 22 / 24 行 | `#if WITH_EDITOR` / `#endif` |
| `.cpp` 第 21 行 | `DefaultGameplayExperience.IsNull()` |
| `.cpp` 第 23 行 | `UAssetManager::Get().GetPrimaryAssetIdForPath(DefaultGameplayExperience.ToSoftObjectPath());` |
| `.cpp` 第 27 行 | `UE_LOG` 文本**括号未闭合**（源项目原文，照抄别补） |
| `.cpp` 第 39 行 | `FMessageLog MapCheck("MapCheck");` |
| `.cpp` 第 41 行 | `TActorIterator<APlayerStart> PlayerStartIt(GetWorld())` |
| `.cpp` 第 44 行 | `PlayerStart->GetClass() == APlayerStart::StaticClass()` |
| `.cpp` 第 52 行 | `//@TODO:` 已译中文 |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraWorldSettings.h:1-43`
- `E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraWorldSettings.cpp:1-54`
- `AWorldSettings`：`GameFramework/WorldSettings.h`
- `TActorIterator`：`EngineUtils.h`
- `FMessageLog` / `FUObjectToken` / `FTextToken`：`Logging/MessageLog.h` / `Misc/UObjectToken.h`
- `ALyraPlayerStart`：注释里点名（**S12 才建**）