# 03 — `GameModes\LyraUserFacingExperienceDefinition.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraUserFacingExperienceDefinition.h`（**75 行**）+ `.cpp`（**50 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\GameModes\LyraUserFacingExperienceDefinition.h` + `.cpp`
> **用法**：照下面逐行敲，**注释行整行 `//` 都不要抄**（`/** */` 块注释已译中文，`/**` `*/` 保留）。
> ⚠️ **S08 第 3 轮**（目录 `Source\LyraGame\GameModes\` 已存在）。
> ⚠️ **全工程首次**：`meta=(AllowedTypes="...")`、`UFUNCTION(BlueprintCallable, BlueprintPure=false, meta = (WorldContext = ...))`。
> ⚠️ **`.cpp` 第 21 行是一个 Tab 的空行**（`'\t'`）—— 源项目原文。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、`LyraUserFacingExperienceDefinition.h`（75 行代码 / 104 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次
#pragma once

// 引入数据资产头；UPrimaryDataAsset（本类的父类）在这里
#include "Engine/DataAsset.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "LyraUserFacingExperienceDefinition.generated.h"

// 前置声明 FString；第 33 行的 TMap 键值类型
class FString;
// 前置声明公共会话主机请求；第 74 行的返回类型
class UCommonSession_HostSessionRequest;
// 前置声明 UObject；第 74 行的形参类型
class UObject;
// 前置声明 2D 纹理；第 49 行的 TObjectPtr 模板实参
class UTexture2D;
// 前置声明用户控件；第 53 行的 TSoftClassPtr 模板实参
class UUserWidget;
// 前置结构 FFrame；★ 本文件其实用不到（源项目原文，照抄）
struct FFrame;

/** 用于在 UI 中展示 Experience、并据此开启新会话的设置描述 */
// 声明为 UCLASS；★ BlueprintType（对比 01/02 号，这里没有 Const）
UCLASS(BlueprintType)
// 继承主数据资产；★ 没有 LYRAGAME_API
class ULyraUserFacingExperienceDefinition : public UPrimaryDataAsset
{
	// UHT 生成的样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:
	/** 要加载的具体地图 */
	// BlueprintReadWrite 可读可写；EditAnywhere 到处可编辑；meta 限制允许的资产类型
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=Experience, meta=(AllowedTypes="Map"))
	// 字段本体：地图的主资产 ID
	FPrimaryAssetId MapID;

	/** 要加载的玩法 Experience */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=Experience, meta=(AllowedTypes="LyraExperienceDefinition"))
	// 字段本体：Experience 的主资产 ID
	FPrimaryAssetId ExperienceID;

	/** 以 URL 选项形式传给游戏的额外参数 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=Experience)
	// 字段本体：额外参数字典（键 → 值）
	TMap<FString, FString> ExtraArgs;

	/** UI 上的主标题 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=Experience)
	// 字段本体：主标题文本
	FText TileTitle;

	/** 副标题 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=Experience)
	// 字段本体：副标题文本
	FText TileSubTitle;

	/** 完整描述 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=Experience)
	// 字段本体：描述文本
	FText TileDescription;

	/** UI 上用的图标 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=Experience)
	// 字段本体：2D 纹理指针
	TObjectPtr<UTexture2D> TileIcon;

	/** 加载进入（或退出）该 Experience 时显示的加载界面控件 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=LoadingScreen)
	// 字段本体：用户控件的软类指针
	TSoftClassPtr<UUserWidget> LoadingScreenWidget;

	/** 为真时，这是默认 Experience，用于快速游戏并在 UI 里优先展示 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=Experience)
	// 字段本体：默认 false
	bool bIsDefaultExperience = false;

	/** 为真时，它会显示在前端的 Experience 列表里 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=Experience)
	// 字段本体：默认 true
	bool bShowInFrontEnd = true;

	/** 为真时，这局游戏会被录制回放 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=Experience)
	// 字段本体：默认 false
	bool bRecordReplay = false;

	/** 这个会话最多允许的玩家数 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=Experience)
	// 字段本体：默认 16 人
	int32 MaxPlayerCount = 16;

// 访问修饰符 public（第二次出现 —— 源项目原文）
public:
	/** 创建一个用于真正开启会话的请求对象（带上这里的设置） */
	// BlueprintCallable 可蓝图调用；BlueprintPure=false 说明它有副作用不是纯函数
	UFUNCTION(BlueprintCallable, BlueprintPure=false, meta = (WorldContext = "WorldContextObject"))
	// 返回主机请求对象；形参是世界上下文
	UCommonSession_HostSessionRequest* CreateHostingRequest(const UObject* WorldContextObject) const;
};
```

---

## 二、`LyraUserFacingExperienceDefinition.cpp`（50 行代码 / 78 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraUserFacingExperienceDefinition.h"
// 引入公共会话子系统头；UCommonSessionSubsystem 与 UCommonSession_HostSessionRequest 在这里
#include "CommonSessionSubsystem.h"
// 引入字符串容器头；FString 需要
#include "Containers/UnrealString.h"
// 引入名字类型头；FPrimaryAssetName 等需要
#include "UObject/NameTypes.h"
// 引入游戏实例头；UGameInstance 需要
#include "Engine/GameInstance.h"
// 引入引擎头；GEngine 需要
#include "Engine/Engine.h"
// 引入回放子系统头；ULyraReplaySubsystem 在这里
#include "Replays/LyraReplaySubsystem.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraUserFacingExperienceDefinition)

// 创建主机会话请求：把本资产的配置填进 UCommonSession_HostSessionRequest
UCommonSession_HostSessionRequest* ULyraUserFacingExperienceDefinition::CreateHostingRequest(const UObject* WorldContextObject) const
{
	// 取 Experience 的主资产名（转成字符串）
	const FString ExperienceName = ExperienceID.PrimaryAssetName.ToString();
	// 取本资产自己的主资产名（转成字符串）
	const FString UserFacingExperienceName = GetPrimaryAssetId().PrimaryAssetName.ToString();

	// 从世界上下文取世界（失败返回 nullptr）
	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::ReturnNull);
	// 世界有效才取游戏实例，否则空
	UGameInstance* GameInstance = World ? World->GetGameInstance() : nullptr;
	// 结果请求对象，默认空
	UCommonSession_HostSessionRequest* Result = nullptr;
// 空行里保留一个 Tab（源项目原文）
	
	// 游戏实例有效且能取到会话子系统时才走子系统
	if (UCommonSessionSubsystem* Subsystem = GameInstance ? GameInstance->GetSubsystem<UCommonSessionSubsystem>() : nullptr)
	{
		// 让子系统创建在线主机会话请求
		Result = Subsystem->CreateOnlineHostSessionRequest();
	}

	// 子系统没拿到结果
	if (!Result)
	{
		// 没法用子系统就自己造一个
		Result = NewObject<UCommonSession_HostSessionRequest>();
		// 在线模式设为 Online
		Result->OnlineMode = ECommonSessionOnlineMode::Online;
		// 使用大厅
		Result->bUseLobbies = true;
	}
	// 把地图 ID 填进去
	Result->MapID = MapID;
	// 把对外广告用的模式名填成 UserFacingExperienceName
	Result->ModeNameForAdvertisement = UserFacingExperienceName;
	// 把额外参数拷过去
	Result->ExtraArgs = ExtraArgs;
	// 额外参数里再加一项 Experience → ExperienceName
	Result->ExtraArgs.Add(TEXT("Experience"), ExperienceName);
	// 填入最大玩家数
	Result->MaxPlayerCount = MaxPlayerCount;

	// 平台支持回放时才考虑录制
	if (ULyraReplaySubsystem::DoesPlatformSupportReplays())
	{
		// 本资产要求录制
		if (bRecordReplay)
		{
			// ExtraArgs 加一项 DemoRec（值为空字符串）
			Result->ExtraArgs.Add(TEXT("DemoRec"), FString());
		}
	}

	// 返回请求对象
	return Result;
}
```
---

## 本段新元素

### ① `meta=(AllowedTypes="Map")`（`.h` 第 24 / 28 行）★

```cpp
UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=Experience, meta=(AllowedTypes="Map"))
FPrimaryAssetId MapID;

UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=Experience, meta=(AllowedTypes="LyraExperienceDefinition"))
FPrimaryAssetId ExperienceID;
```

```text
★ 全工程第一次出现 `meta=(...)` 元数据说明符

├─ AllowedTypes="Map"：编辑器里这个 FPrimaryAssetId 字段的下拉框只允许选「Map」类型的主资产
├─ AllowedTypes="LyraExperienceDefinition"：只允许选 Experience 资产
├─ meta 的位置：写在 UPROPERTY(...) 里最后一个参数
├─ ★ 第 24 行 `meta=(AllowedTypes=...)`（= 前后没空格）；第 73 行 `meta = (WorldContext = ...)`（都有空格）—— 源项目原文两种风格并存，照抄
└─ 这是编辑器提示 / 校验用的，不影响运行时逻辑
```

### ② `UFUNCTION(BlueprintCallable, BlueprintPure=false, meta = (...))`（`.h` 第 73 行）★

```cpp
UFUNCTION(BlueprintCallable, BlueprintPure=false, meta = (WorldContext = "WorldContextObject"))
UCommonSession_HostSessionRequest* CreateHostingRequest(const UObject* WorldContextObject) const;
```

```text
★ 全工程第一次出现 UFUNCTION 带三个参数

├─ BlueprintCallable：蓝图里可以调用
├─ BlueprintPure=false：显式声明「不是纯函数」（有副作用，蓝图里会画成带执行引脚）
├─ meta = (WorldContext = "WorldContextObject")：告诉蓝图系统形参是「世界上下文」
│   —— 蓝图里不用手动连这个引脚（自动从当前蓝图取世界）
├─ ★ 函数末尾有 const（承诺不改本对象）
└─ ★ 第 73 行的 meta 括号内等号两边都有空格（对比第 24 行 meta=(...) 无空格）
```

### ③ `FPrimaryAssetId` 字段（`.h` 第 25 / 29 行）★

```cpp
FPrimaryAssetId MapID;
FPrimaryAssetId ExperienceID;
```

```text
★ 全工程第一次用 FPrimaryAssetId 作为 UPROPERTY 字段类型

├─ FPrimaryAssetId = 「主资产类型 + 名字」二元组
├─ S07 03 号（LyraAssetManager.cpp 第 607 行）用过它构造，本轮第一次当字段
├─ 作用：这里存的不是对象指针，而是「指向哪个资产」的 ID（延迟解析）
└─ ★ 注意：它不需要 UPROPERTY 的 meta 也能存，加了 AllowedTypes 只是编辑器筛选
```

### ④ 十个字段一览（`.h` 第 23~69 行）

| 行 | 字段 | 类型 | 默认值 |
|---|---|---|---|
| 25 | `MapID` | `FPrimaryAssetId` | — |
| 29 | `ExperienceID` | `FPrimaryAssetId` | — |
| 33 | `ExtraArgs` | `TMap<FString, FString>` | — |
| 37 | `TileTitle` | `FText` | — |
| 41 | `TileSubTitle` | `FText` | — |
| 45 | `TileDescription` | `FText` | — |
| 49 | `TileIcon` | `TObjectPtr<UTexture2D>` | — |
| 53 | `LoadingScreenWidget` | `TSoftClassPtr<UUserWidget>` | — |
| 57 | `bIsDefaultExperience` | `bool` | **`false`**（源码里显式写） |
| 61 | `bShowInFrontEnd` | `bool` | **`true`** |
| 65 | `bRecordReplay` | `bool` | **`false`** |
| 69 | `MaxPlayerCount` | `int32` | **`16`** |

★ 注意 `bShowInFrontEnd` 的默认值是 `true`（唯一一个 true）—— 别写反。

### ⑤ 前置声明里有个「用不到」的 `class FString;` / `struct FFrame;`（`.h` 第 9 / 14 行）

```cpp
class FString;    // ★ FString 其实是类，前置声明写成 class 是源项目原文
class UObject;
...
struct FFrame;    // ★ FFrame 本文件完全用不到
```

```text
├─ `class FString;`（FString 是引擎类型，这里写 class 前置声明 —— 源项目原文）
├─ `struct FFrame;` —— 本文件根本没用过 FFrame（Epic 模板残留）
└─ ★ 照抄别删（铁律：不删不跳）
```

### ⑥ `.cpp` 第 9 行 `#include "Replays/LyraReplaySubsystem.h"` —— 悬空依赖

```cpp
#include "Replays/LyraReplaySubsystem.h"
...
if (ULyraReplaySubsystem::DoesPlatformSupportReplays())
```

```text
⚠️ 当前工程里还没有 `Replays\LyraReplaySubsystem.h`（S21 System 进阶才建）
├─ 这个 include 是**无条件 include**（不在 #if 里）
├─ → 本轮 `.cpp` 现在编不过（报 C1083「无法打开包括文件」）
└─ ★ 属路线刻意安排的渐进式偏差，等 S21 补齐即可；先照抄
```

### ⑦ `GEngine->GetWorldFromContextObject(...)`（`.cpp` 第 18 行）

```cpp
UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::ReturnNull);
```

```text
├─ 从「世界上下文对象」反查出所在的世界
├─ 第 2 个实参 EGetWorldErrorMode::ReturnNull：取不到就返回 nullptr（不打警告）
├─ ★ 与第 73 行的 `WorldContext` meta 呼应：蓝图传进来的上下文可能不是 World
└─ 第 19 行 `World ? World->GetGameInstance() : nullptr` 三目兜底
```

### ⑧ 第 22 行三目 + 初始化语句（C++17）

```cpp
if (UCommonSessionSubsystem* Subsystem = GameInstance ? GameInstance->GetSubsystem<UCommonSessionSubsystem>() : nullptr)
```

```text
├─ 嵌套三目：GameInstance 有效 → 取子系统；否则 nullptr
├─ if 初始化语句同时声明 Subsystem 并在条件里判空
└─ 取到 → 第 24 行 Subsystem->CreateOnlineHostSessionRequest()
```

### ⑨ 兜底 `NewObject`（`.cpp` 第 27~33 行）

```cpp
if (!Result)
{
	Result = NewObject<UCommonSession_HostSessionRequest>();
	Result->OnlineMode = ECommonSessionOnlineMode::Online;
	Result->bUseLobbies = true;
}
```

```text
├─ 子系统没给到请求时，自己 NewObject 造一个
├─ 手动填两个默认值：OnlineMode = Online、bUseLobbies = true
└─ 之后第 34~38 行统一填 MapID / 模式名 / ExtraArgs / 最大人数
```

### ⑩ `ExtraArgs.Add(TEXT("Experience"), ExperienceName)`（`.cpp` 第 37 / 44 行）

```cpp
Result->ExtraArgs.Add(TEXT("Experience"), ExperienceName);
...
Result->ExtraArgs.Add(TEXT("DemoRec"), FString());
```

```text
├─ 第 37 行：把 Experience 名加进 URL 参数（键 "Experience"）
├─ 第 44 行：需要录制时加键 "DemoRec"、值为空字符串
├─ 第 40 行先判平台是否支持回放（ULyraReplaySubsystem::DoesPlatformSupportReplays()）
└─ ★ 字符串保留英文（TEXT() 里不翻译）
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| `.h` 行数 | 代码 75 行 / 含注释 104 行 |
| `.cpp` 行数 | 代码 50 行 / 含注释 78 行 |
| `.h` 第 17 行 | `UCLASS(BlueprintType)` —— 只有 BlueprintType |
| `.h` 第 18 行 | `class ULyraUserFacingExperienceDefinition : public UPrimaryDataAsset` |
| `.h` 第 14 行 | `struct FFrame;` —— 用不到但照抄 |
| `.h` 第 24 行 | `meta=(AllowedTypes="Map")` ★ 等号前后无空格 |
| `.h` 第 28 行 | `meta=(AllowedTypes="LyraExperienceDefinition")` |
| `.h` 第 52 行 | `Category=LoadingScreen` —— 与其它 9 个字段的 `Experience` 不同 |
| `.h` 第 57 / 61 / 65 行 | 三个 bool 默认值：`false` / **`true`** / `false` |
| `.h` 第 69 行 | `int32 MaxPlayerCount = 16;` |
| `.h` 第 71 行 | `public:` 第二次出现 |
| `.h` 第 73 行 | `UFUNCTION(BlueprintCallable, BlueprintPure=false, meta = (WorldContext = "WorldContextObject"))` |
| `.cpp` **第 21 行** | **一个 Tab 的空行**（`'\t'`） |
| `.cpp` 第 9 行 | `#include "Replays/LyraReplaySubsystem.h"` ← **悬空依赖，等 S21** |
| `.cpp` 第 18 行 | `GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::ReturnNull)` |
| `.cpp` 第 44 行 | `Result->ExtraArgs.Add(TEXT("DemoRec"), FString());` |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraUserFacingExperienceDefinition.h:1-75`
- `E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraUserFacingExperienceDefinition.cpp:1-50`
- `UCommonSession_HostSessionRequest` / `UCommonSessionSubsystem`：CommonSession 插件
- `ULyraReplaySubsystem`：`Replays/LyraReplaySubsystem.h`（**S21 才建**）
- `FPrimaryAssetId`：`Engine/AssetManager.h`