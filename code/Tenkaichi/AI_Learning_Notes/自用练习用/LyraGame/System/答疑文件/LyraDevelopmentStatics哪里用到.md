# `LyraDevelopmentStatics.h` / `.cpp` 哪里用到

> 这个文件是一个**开发工具函数库**——继承引擎的 `UBlueprintFunctionLibrary`，5 个公开函数（3 个暴露给蓝图）+ 2 个私有辅助函数，全部 `static`。
> 一句话：**C++ 里只有 2 个外部调用点，都在 `Cosmetics\` 目录下**——`LyraCosmeticCheats.cpp:33`（作弊命令按短名找类）和 `LyraCosmeticDeveloperSettings.cpp:62`（PIE 里找服务端世界）；另外 3 个蓝图节点的函数在 C++ 里零调用。

---

## 一、这个文件是什么（快速过）

`System\LyraDevelopmentStatics.h:16-53`：

```cpp
UCLASS()
class ULyraDevelopmentStatics : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Lyra")
	static bool ShouldSkipDirectlyToGameplay();

	UFUNCTION(BlueprintCallable, Category = "Lyra", meta=(ExpandBoolAsExecs="ReturnValue"))
	static bool ShouldLoadCosmeticBackgrounds();

	UFUNCTION(BlueprintCallable, Category = "Lyra")
	static bool CanPlayerBotsAttack();

	static UWorld* FindPlayInEditorAuthorityWorld();

	static UClass* FindClassByShortName(const FString& SearchToken, UClass* DesiredBaseClass, bool bLogFailures = true);

	template <typename DesiredClass>
	static TSubclassOf<DesiredClass> FindClassByShortName(const FString& SearchToken, bool bLogFailures = true)
	{
		return FindClassByShortName(SearchToken, DesiredClass::StaticClass(), bLogFailures);
	}

private:
	static TArray<FAssetData> GetAllBlueprints();
	static UClass* FindBlueprintClass(const FString& TargetNameRaw, UClass* DesiredBaseClass);
};
```

**逐行解释**：

| 函数 | 干嘛的 | 标记 |
|---|---|---|
| `ShouldSkipDirectlyToGameplay` | 是否跳过暖场直接进玩法；非编辑器恒 `false` | `BlueprintCallable` |
| `ShouldLoadCosmeticBackgrounds` | 是否加载大厅装饰背景；非编辑器恒 `true` | `BlueprintCallable` + `ExpandBoolAsExecs`（返回值展开成 True/False 两个执行引脚） |
| `CanPlayerBotsAttack` | 玩家机器人能否攻击；非编辑器恒 `true` | `BlueprintCallable` |
| `FindPlayInEditorAuthorityWorld` | 找最适合跑服务端作弊的 PIE 世界（专用服务器世界最优先） | 纯 C++，没暴露给蓝图 |
| `FindClassByShortName`（非模板） | 按短名查类：先 `UClass::TryFindTypeSlow`，再查 AssetRegistry 里的蓝图 | 纯 C++ |
| `FindClassByShortName<DesiredClass>`（模板） | 转调非模板版，用 `DesiredClass::StaticClass()` 当基类 | 纯 C++，作弊控制台用 |
| `GetAllBlueprints`（私有） | 用 AssetRegistry 取全部 `UBlueprint` 资产 | 纯 C++ 内部 |
| `FindBlueprintClass`（私有） | 在全部蓝图里按名字找生成类，校验 `IsChildOf(DesiredBaseClass)` | 纯 C++ 内部 |

前三个函数内部都读 `ULyraDeveloperSettings` 的开关（`bTestFullGameFlowInPIE` / `bSkipLoadingCosmeticBackgroundsInPIE` / `bAllowPlayerBotsToAttack`）。

---

## 二、哪里用到（C++ 层）

在 `Source\LyraGame`、`Source\LyraEditor`、`Plugins\*` 的 `.h/.cpp/.cs` 里找 `LyraDevelopmentStatics` 及五个公开函数名，全部命中只有：

| 文件 | 位置 | 内容 |
|---|---|---|
| `System\LyraDevelopmentStatics.h` | `:8` / `:17` / `:25,30,35,39,42,45` | generated.h / 类 / 函数声明 |
| `System\LyraDevelopmentStatics.cpp` | `:3` | `#include "LyraDevelopmentStatics.h"` |
| `System\LyraDevelopmentStatics.cpp` | `:16,27,38,50,89,104,130` | 七个函数实现 |
| `Cosmetics\LyraCosmeticCheats.cpp` | `:7` | `#include "System/LyraDevelopmentStatics.h"` |
| `Cosmetics\LyraCosmeticCheats.cpp` | `:33` | `ULyraDevelopmentStatics::FindClassByShortName<AActor>(AssetName)` |
| `Cosmetics\LyraCosmeticDeveloperSettings.cpp` | `:8` | `#include "System/LyraDevelopmentStatics.h"` |
| `Cosmetics\LyraCosmeticDeveloperSettings.cpp` | `:62` | `ULyraDevelopmentStatics::FindPlayInEditorAuthorityWorld()` |

### 调用点 1：`LyraCosmeticCheats.cpp:33` —— 作弊命令按短名找类

```cpp
void ULyraCosmeticCheats::AddCharacterPart(const FString& AssetName, bool bSuppressNaturalParts)
{
#if UE_WITH_CHEAT_MANAGER
	if (ULyraControllerComponent_CharacterParts* CosmeticComponent = GetCosmeticComponent())
	{
		TSubclassOf<AActor> PartClass = ULyraDevelopmentStatics::FindClassByShortName<AActor>(AssetName);
		if (PartClass != nullptr)
		{
			FLyraCharacterPart Part;
			Part.PartClass = PartClass;

			CosmeticComponent->AddCheatPart(Part, bSuppressNaturalParts);
		}
	}
#endif
}
```

**逐行解释**：

| 行 | 解释 |
|---|---|
| 入口 | `ULyraCosmeticCheats::AddCharacterPart` 是控制台作弊命令（`LyraCosmeticCheats.h:23-24`，`UFUNCTION(Exec, BlueprintAuthorityOnly)`） |
| `:33` | 把玩家输入的名字（`AssetName`）交给 `FindClassByShortName<AActor>` —— 模板版，用 `AActor::StaticClass()` 当基类、`bLogFailures=true` |
| 内部链路 | `FindClassByShortName` → `UClass::TryFindTypeSlow<UClass>` → 找不到再 `FindBlueprintClass` → `GetAllBlueprints`（AssetRegistry 扫全部蓝图） |
| 结果 | 拿到 `AActor` 子类，塞进 `FLyraCharacterPart` 给角色部件组件 |

### 调用点 2：`LyraCosmeticDeveloperSettings.cpp:62` —— PIE 里找服务端世界

```cpp
void ULyraCosmeticDeveloperSettings::ReapplyLoadoutIfInPIE()
{
#if WITH_SERVER_CODE
	// Update the loadout on all players
	UWorld* ServerWorld = ULyraDevelopmentStatics::FindPlayInEditorAuthorityWorld();
	if (ServerWorld != nullptr)
	{
		ServerWorld->GetTimerManager().SetTimerForNextTick(FTimerDelegate::CreateLambda([=]()
			{
				for (TActorIterator<APlayerController> PCIterator(ServerWorld); PCIterator; ++PCIterator)
				{
					...
				}
			}));
	}
#endif
}
```

**逐行解释**：

| 行 | 解释 |
|---|---|
| 入口 | `ReapplyLoadoutIfInPIE` 在编辑器里改 `ULyraCosmeticDeveloperSettings` 的配置项时被调（`PostEditChangeProperty` / `PostReloadConfig` / `PostInitProperties` → `ApplySettings`） |
| `:62` | 调 `FindPlayInEditorAuthorityWorld()` 拿一个服务端世界的 `UWorld*` |
| 内部链路 | 遍历 `GEngine->GetWorldContexts()` 里所有 `EWorldType::PIE` 世界：遇到 `RunAsDedicated` 直接选中；否则先记第一个；已有候选时比较 `GetNetMode()` 数值（越小越靠近服务端） |
| 拿到后 | 下一帧遍历这个世界的所有 `APlayerController`，调 `CosmeticComponent->ApplyDeveloperSettings()` |

### 一个类内部互调链

`FindClassByShortName`（公开，`.cpp:130`）→ `FindBlueprintClass`（私有，`.cpp:104`）→ `GetAllBlueprints`（私有，`.cpp:89`）。这条链只在 `.cpp` 内部，没有外部引用。

### 五个函数逐个看：C++ 里谁调了

| 函数 | 源项目 `.h` 声明 | 源项目 `.cpp` 实现 | C++ 调用者 |
|---|---|---|---|
| `ShouldSkipDirectlyToGameplay` | `.h:24-25` | `.cpp:16-25` | 无 |
| `ShouldLoadCosmeticBackgrounds` | `.h:29-30` | `.cpp:27-36` | 无 |
| `CanPlayerBotsAttack` | `.h:34-35` | `.cpp:38-47` | 无 |
| `FindPlayInEditorAuthorityWorld` | `.h:39` | `.cpp:50-87` | **`LyraCosmeticDeveloperSettings.cpp:62`** |
| `FindClassByShortName`（非模板） | `.h:42` | `.cpp:130-199` | 模板版里转调（`.h:47`） |
| `FindClassByShortName<T>`（模板） | `.h:44-48` | `.h:45-48`（模板内联） | **`LyraCosmeticCheats.cpp:33`** |
| `GetAllBlueprints`（私有） | `.h:51` | `.cpp:89-102` | `FindBlueprintClass`（`.cpp:109`） |
| `FindBlueprintClass`（私有） | `.h:52` | `.cpp:104-128` | `FindClassByShortName`（`.cpp:175`） |

还原工程 `Tenkaichi\Source`：只有 `System\LyraDevelopmentStatics.cpp:4` include 它（`LyraAssetManager.h:79` 只是中文注释里提了它的模板函数名，不算引用）；`Cosmetics\LyraCosmeticCheats.cpp`、`Cosmetics\LyraCosmeticDeveloperSettings.cpp` 还没复刻进来。

---

## 三、三个蓝图函数为什么 C++ 里没人调

`ShouldSkipDirectlyToGameplay` / `ShouldLoadCosmeticBackgrounds` / `CanPlayerBotsAttack` 都只标了 `UFUNCTION(BlueprintCallable)`，没有 `static` 之外的用法：

| 标记 | 含义 |
|---|---|
| `BlueprintCallable` | 蓝图节点列表里能搜到 |
| `ExpandBoolAsExecs="ReturnValue"`（只有 `ShouldLoadCosmeticBackgrounds`） | 返回值在蓝图里展开成 True / False 两个执行引脚 |

它们是给蓝图游戏逻辑判断用的（比如「是否跳过暖场」「是否加载大厅背景」「机器人能不能攻击」）。`BlueprintCallable` 只说明「节点在蓝图里能搜到」，**证明不了**蓝图里真的画了它；蓝图层有没有人用，光看 `.h/.cpp` 代码看不出来。

另外两个（`FindPlayInEditorAuthorityWorld` / `FindClassByShortName`）**没有 `UFUNCTION`**，是纯 C++ 函数，所以它们才必须在 C++ 里被调用——上面两个调用点就是全部。

---

## 四、顺带看到的细节

### 1. 头文件里两行注释挂错了函数（源项目原文）

`LyraDevelopmentStatics.h:32-35` 的 `CanPlayerBotsAttack` 上方注释写的是「Should game logic load cosmetic backgrounds in the editor?」——和上一个函数 `ShouldLoadCosmeticBackgrounds` 的注释一模一样，与函数名 `CanPlayerBotsAttack` 不符。源项目原文如此，还原工程照抄。

### 2. 还原工程当前与源项目的差异

- **`.cpp:10`**：`#include "Development/LyraDeveloperSettings.h"` 被注释掉，三个 `ULyraDeveloperSettings` 调用处换成了写死的 `return false;` / `return true;` / `return true;`（说明里写了「S21 才建，本轮编译不过属预期」）——源项目里是真读 `GetDefault<ULyraDeveloperSettings>()->...`
- **`.cpp:120-121`**：`FindPlayInEditorAuthorityWorld` 里的 `if (TestWorld->GetNetMode() < ServerWorld->GetNetMode()) return ServerWorld;` ——返回的是旧候选 `ServerWorld` 而不是 `TestWorld`，源项目原文如此，不是复刻错误

### 3. `FindPlayInEditorAuthorityWorld` 的一个逻辑怪点（源项目原文）

`.cpp:76-79` 比较 `TestWorld` 和 `ServerWorld` 谁更靠近服务端，结果 `return ServerWorld`（旧的）——所以它永远返回第一个 PIE 世界或专用服务器世界，后面的比较等于白做。照抄。

---

## 五、一句话记住

> `LyraDevelopmentStatics.h/.cpp` 在 C++ 里只有 2 个外部调用点，都在 `Cosmetics\`：
> ① `LyraCosmeticCheats.cpp:33` —— 作弊命令 `AddCharacterPart` 用 `FindClassByShortName<AActor>` 按短名找角色部件类
> ② `LyraCosmeticDeveloperSettings.cpp:62` —— 编辑器改配置时用 `FindPlayInEditorAuthorityWorld()` 找服务端 PIE 世界
> 另外 3 个 `BlueprintCallable` 函数（`ShouldSkipDirectlyToGameplay` / `ShouldLoadCosmeticBackgrounds` / `CanPlayerBotsAttack`）在 C++ 里零调用，是给蓝图用的。

---

## 依据清单

- 权威源 `Source\LyraGame\System\LyraDevelopmentStatics.h:16-53` —— 类 + 五个公开函数 + 两个私有函数
- 权威源 `Source\LyraGame\System\LyraDevelopmentStatics.cpp:16,27,38,50,89,104,130` —— 七个函数实现
- 权威源 `Source\LyraGame\Cosmetics\LyraCosmeticCheats.cpp:7,28-43` —— 调用点 1（`FindClassByShortName<AActor>`）
- 权威源 `Source\LyraGame\Cosmetics\LyraCosmeticCheats.h:23-24` —— 控制台命令入口
- 权威源 `Source\LyraGame\Cosmetics\LyraCosmeticDeveloperSettings.cpp:8,58-80` —— 调用点 2（`FindPlayInEditorAuthorityWorld`）
- 引擎 5.6 `Runtime\Engine\Classes\Kismet\BlueprintFunctionLibrary.h:12-15` —— 函数库基类说明
- 还原工程 `Source\LyraGame\System\LyraDevelopmentStatics.h:26-66`、`.cpp:4,10,28,46,64,83,135,159,195` —— 同款（含两处当前阶段差异）

**相关**：`LyraActorUtilities哪里用到.md`、`LyraSystemStatics哪里用到.md`（同款蓝图函数库）、`AddStack哪里触发怎么查.md`（蓝图函数库函数调用方在蓝图层这一模式）