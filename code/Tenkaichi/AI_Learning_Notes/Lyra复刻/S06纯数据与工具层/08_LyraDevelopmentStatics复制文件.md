# 08 — `LyraDevelopmentStatics.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\System\LyraDevelopmentStatics.h`（**53 行**）+ `.cpp`（**200 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraDevelopmentStatics.h` + `.cpp`
> **用法**：照着下面逐行敲。**中文注释在代码上方，整行 `//` 都不抄**。
> ⚠️ `.cpp` 第 10 行 include 的 `Development/LyraDeveloperSettings.h` 现在不存在（**S21 才建**），照写，本轮编译不过属预期。别学上一轮把它注释掉——要临时注释就记到 `编译通过临时注释\临时注释清单.md`。

---

## 一、`LyraDevelopmentStatics.h`（53 行代码）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致类重复定义
#pragma once

// 引入蓝图函数库基类；UBlueprintFunctionLibrary 在这里
#include "Kismet/BlueprintFunctionLibrary.h"
// 引入类硬引用模板；TSubclassOf 在这里（第 56 行按值返回它，必须完整定义）
#include "Templates/SubclassOf.h"

// UHT 生成的反射代码；★ 必须是最后一个 include
#include "LyraDevelopmentStatics.generated.h"

// 前置声明 UClass；第 49/52 行返回类型与形参用到
class UClass;
// 前置声明 UObject；源项目保留（本文件未直接使用，照抄）
class UObject;
// 前置声明 UWorld；第 48 行返回类型 UWorld* 用到
class UWorld;
// 前置声明 FAssetData；第 63/65 行 TArray<FAssetData> 用到
struct FAssetData;
// 前置声明 FFrame；UHT 展开 UFUNCTION 时生成的 thunk 函数要用它
struct FFrame;

// 声明 UCLASS；空括号表示不额外加说明符
UCLASS()
// 开发工具函数库；五个静态函数 + 两个私有辅助函数
class ULyraDevelopmentStatics : public UBlueprintFunctionLibrary
{
	// UHT 生成的样板代码
	GENERATED_BODY()

public:
	// 游戏逻辑是否应直接跳到玩法；非编辑器恒 false，编辑器里取 bTestFullGameFlowInPIE 的否定
	UFUNCTION(BlueprintCallable, Category="Lyra")
	static bool ShouldSkipDirectlyToGameplay();

	// 是否加载大厅装饰背景；非编辑器恒 true，编辑器里取 bSkipLoadingCosmeticBackgroundsInPIE 的否定
	// ★ ExpandBoolAsExecs="ReturnValue" 让返回值在蓝图里展开成 True/False 两个执行引脚
	UFUNCTION(BlueprintCallable, Category = "Lyra", meta=(ExpandBoolAsExecs="ReturnValue"))
	static bool ShouldLoadCosmeticBackgrounds();

	// 玩家机器人能否攻击；非编辑器恒 true，编辑器里取 bAllowPlayerBotsToAttack
	// ★ 源项目这两行注释误写成「是否加载装饰背景」，与函数名不符，照抄保留这个错误
	UFUNCTION(BlueprintCallable, Category = "Lyra")
	static bool CanPlayerBotsAttack();

	// 找出最适合跑服务端作弊的 PIE 世界；独立运行时任意 PIE 世界都行，专用服务器世界最理想
	static UWorld* FindPlayInEditorAuthorityWorld();

	// 按短名查类；带启发式规则，方便作弊控制台输入
	static UClass* FindClassByShortName(const FString& SearchToken, UClass* DesiredBaseClass, bool bLogFailures = true);

	// 模板重载：用 DesiredClass::StaticClass() 当基类，转调上面的非模板版本
	template <typename DesiredClass>
	static TSubclassOf<DesiredClass> FindClassByShortName(const FString& SearchToken, bool bLogFailures = true)
	{
		return FindClassByShortName(SearchToken, DesiredClass::StaticClass(), bLogFailures);
	}

private:
	// 用 AssetRegistry 取全部蓝图资产
	static TArray<FAssetData> GetAllBlueprints();
	// 按名字在全部蓝图里找生成类，并校验是否是 DesiredBaseClass 的子类
	static UClass* FindBlueprintClass(const FString& TargetNameRaw, UClass* DesiredBaseClass);
};
```

---

## 二、`LyraDevelopmentStatics.cpp`（200 行代码）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraDevelopmentStatics.h"
// 引入资产过滤器；FARFilter 在这里
#include "AssetRegistry/ARFilter.h"
// 引入资产数据；FAssetData 在这里
#include "AssetRegistry/AssetData.h"
// ★ 引入开发者设置；ULyraDeveloperSettings 在这里（S21 才建，本轮编译不过属预期）
#include "Development/LyraDeveloperSettings.h"
// 引入蓝图类；UBlueprint 在这里
#include "Engine/Blueprint.h"
// 引入引擎单例与全局开关；GIsEditor / GEngine 在这里
#include "Engine/Engine.h"
// 引入资产注册表模块；FAssetRegistryModule 在这里
#include "AssetRegistry/AssetRegistryModule.h"
// 引入世界类；FWorldContext / EWorldType / UWorld 在这里
#include "Engine/World.h"
// 引入包名工具；FPackageName 在这里
#include "Misc/PackageName.h"
// 引入模块管理；FModuleManager 在这里
#include "Modules/ModuleManager.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraDevelopmentStatics)

// 实现：游戏逻辑是否应直接跳到玩法
bool ULyraDevelopmentStatics::ShouldSkipDirectlyToGameplay()
{
// 只有编辑器构建才有开发者设置，所以包在条件编译里
#if WITH_EDITOR
	// 仅在编辑器环境生效
	if (GIsEditor)
	{
		// 取开发者设置；bTestFullGameFlowInPIE 为 true 表示走完整流程，所以取反
		return !GetDefault<ULyraDeveloperSettings>()->bTestFullGameFlowInPIE;
	}
// 结束编辑器专用分支
#endif
	// 非编辑器或 GIsEditor 为假时，恒为 false
	return false;
}

// 实现：是否加载大厅装饰背景
bool ULyraDevelopmentStatics::ShouldLoadCosmeticBackgrounds()
{
// 只有编辑器构建才有开发者设置
#if WITH_EDITOR
	// 仅在编辑器环境生效
	if (GIsEditor)
	{
		// bSkipLoadingCosmeticBackgroundsInPIE 为 true 表示跳过，所以取反
		return !GetDefault<ULyraDeveloperSettings>()->bSkipLoadingCosmeticBackgroundsInPIE;
	}
// 结束编辑器专用分支
#endif
	// 非编辑器恒为 true
	return true;
}

// 实现：玩家机器人能否攻击
bool ULyraDevelopmentStatics::CanPlayerBotsAttack()
{
// 只有编辑器构建才有开发者设置
#if WITH_EDITOR
	// 仅在编辑器环境生效
	if (GIsEditor)
	{
		// 直接取开发者设置的 bAllowPlayerBotsToAttack
		return GetDefault<ULyraDeveloperSettings>()->bAllowPlayerBotsToAttack;
	}
// 结束编辑器专用分支
#endif
	// 非编辑器恒为 true
	return true;
}

// 源码原有的 TODO：作者本想改成接收 lambda，在大多数情况下对所有权威世界执行；中文转述保留
// 实现：找出最适合跑服务端作弊的 PIE 世界
UWorld* ULyraDevelopmentStatics::FindPlayInEditorAuthorityWorld()
{
	// 断言引擎单例存在；不存在直接停住（开发环境前提）
	check(GEngine);

	// 局部变量：候选服务端世界；独立运行时任意 PIE 世界都行，专用服务器世界最理想
	UWorld* ServerWorld = nullptr;
// 只有编辑器构建才有 PIE 环境
#if WITH_EDITOR
	// 遍历引擎当前所有世界上下文
	for (const FWorldContext& WorldContext : GEngine->GetWorldContexts())
	{
		// 只关心 PIE 类型的世界
		if (WorldContext.WorldType == EWorldType::PIE)
		{
			// 取出世界指针；为空则跳过
			if (UWorld* TestWorld = WorldContext.World())
			{
				// 专用服务器世界：最理想，直接选中并跳出
				if (WorldContext.RunAsDedicated)
				{
					// 理想情况
					ServerWorld = TestWorld;
					break;
				}
				// 已有候选时，看当前这个是不是第一个
				else if (ServerWorld == nullptr)
				{
					// 记下第一个候选世界
					ServerWorld = TestWorld;
				}
				// 已有候选，比较谁「更好」
				else
				{
					// NetMode 数值越小越靠近服务端
					if (TestWorld->GetNetMode() < ServerWorld->GetNetMode())
					{
						// ★ 源项目这里返回的是旧候选 ServerWorld，不是 TestWorld，照抄保留
						return ServerWorld;
					}
				}
			}
		}
	}
// 结束编辑器专用分支
#endif

	// 返回找到的候选世界；编辑器外始终是 nullptr
	return ServerWorld;
}

// 实现（私有）：用 AssetRegistry 取全部蓝图资产
TArray<FAssetData> ULyraDevelopmentStatics::GetAllBlueprints()
{
	// 加载 AssetRegistry 模块；LoadModuleChecked 保证模块存在
	FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>(TEXT("AssetRegistry"));

	// ★ 源项目声明了这个局部变量但从未使用，照抄保留
	FName PluginAssetPath;

	// 局部变量：存放查询结果的数组
	TArray<FAssetData> BlueprintList;
	// 局部变量：过滤器
	FARFilter Filter;
	// 只要 UBlueprint 这一类；ClassPaths 是 5.4 的写法
	Filter.ClassPaths.Add(UBlueprint::StaticClass()->GetClassPathName());
	// 递归搜索所有子目录
	Filter.bRecursivePaths = true;
	// 执行查询，结果填进 BlueprintList
	AssetRegistryModule.Get().GetAssets(Filter, BlueprintList);

	// 返回全部蓝图
	return BlueprintList;
}

// 实现（私有）：按名字在全部蓝图里找生成类
UClass* ULyraDevelopmentStatics::FindBlueprintClass(const FString& TargetNameRaw, UClass* DesiredBaseClass)
{
	// 局部变量：拷贝目标名，准备去掉 _C 后缀
	FString TargetName = TargetNameRaw;
	// 去掉蓝图生成类常见的 _C 后缀；大小写敏感
	TargetName.RemoveFromEnd(TEXT("_C"), ESearchCase::CaseSensitive);

	// 取全部蓝图资产
	TArray<FAssetData> BlueprintList = ULyraDevelopmentStatics::GetAllBlueprints();
	// 逐个比对
	for (const FAssetData& AssetData : BlueprintList)
	{
		// 资产名或完整对象路径只要有一个等于目标名就算命中
		if ((AssetData.AssetName.ToString() == TargetName) || (AssetData.GetObjectPathString() == TargetName))
		{
			// 转成 UBlueprint；不是蓝图则跳过
			if (UBlueprint* BP = Cast<UBlueprint>(AssetData.GetAsset()))
			{
				// 取蓝图生成的类
				if (UClass* GeneratedClass = BP->GeneratedClass)
				{
					// 必须是目标基类的子类
					if (GeneratedClass->IsChildOf(DesiredBaseClass))
					{
						return GeneratedClass;
					}
				}
			}
		}
	}

	// 没找到返回空
	return nullptr;
}

// 实现：按短名查类（作弊控制台友好）
UClass* ULyraDevelopmentStatics::FindClassByShortName(const FString& SearchToken, UClass* DesiredBaseClass, bool bLogFailures)
{
	// 断言目标基类存在
	check(DesiredBaseClass);

	// 局部变量：拷贝搜索词
	FString TargetName = SearchToken;

	// 先查原生类和已加载资产，查不到再动用 AssetRegistry
	bool bIsValidClassName = true;
	// 空串或含空格 → 不是合法类名
	if (TargetName.IsEmpty() || TargetName.Contains(TEXT(" ")))
	{
		bIsValidClassName = false;
	}
	// 不是短包名时，检查是不是完整路径写法
	else if (!FPackageName::IsShortPackageName(TargetName))
	{
		// 含点号 → 可能是 type'path' 形式
		if (TargetName.Contains(TEXT(".")))
		{
			// 把 type'path' 转成纯路径（没有引号时原样返回）
			TargetName = FPackageName::ExportTextPathToObjectPath(TargetName);

			// 拆成包名与对象名
			FString PackageName;
			FString ObjectName;
			TargetName.Split(TEXT("."), &PackageName, &ObjectName);

			// 允许只读根
			const bool bIncludeReadOnlyRoots = true;
			// 接收合法性校验失败原因
			FText Reason;
			// 校验包名，不合法则标记为无效类名
			if (!FPackageName::IsValidLongPackageName(PackageName, bIncludeReadOnlyRoots, &Reason))
			{
				bIsValidClassName = false;
			}
		}
		// 不含点号又不是短包名 → 非法
		else
		{
			bIsValidClassName = false;
		}
	}

	// 局部变量：最终查到的类
	UClass* ResultClass = nullptr;
	// 类名合法才去查
	if (bIsValidClassName)
	{
		// 引擎的慢速查找；模板参数指定要 UClass
		ResultClass = UClass::TryFindTypeSlow<UClass>(TargetName);
	}

	// 还没查到 → 去 AssetRegistry 里找同名蓝图
	if (ResultClass == nullptr)
	{
		ResultClass = FindBlueprintClass(TargetName, DesiredBaseClass);
	}

	// 查到了就校验类型
	if (ResultClass != nullptr)
	{
		// 不是目标基类的子类 → 作废
		if (!ResultClass->IsChildOf(DesiredBaseClass))
		{
			// 允许时打警告
			if (bLogFailures)
			{
				// 字符串字面量保留英文原文
				UE_LOG(LogConsoleResponse, Warning, TEXT("Found an asset %s but it wasn't of type %s"), *ResultClass->GetPathName(), *DesiredBaseClass->GetName());
			}
			ResultClass = nullptr;
		}
	}
	// 完全没查到
	else
	{
		// 允许时打警告
		if (bLogFailures)
		{
			// 字符串字面量保留英文原文
			UE_LOG(LogConsoleResponse, Warning, TEXT("Failed to find class of type %s named %s"), *DesiredBaseClass->GetName(), *SearchToken);
		}
	}

	// 返回结果（可能为 nullptr）
	return ResultClass;
}
```

---

## 本段新元素

| 元素 | 位置 | 干什么 |
|---|---|---|
| `meta=(ExpandBoolAsExecs="ReturnValue")` | `.h` 第 40 行 | bool 返回值在蓝图里分成 True/False 两个执行引脚 |
| `GetDefault<ULyraDeveloperSettings>()` | `.cpp` 第 36/53/70 行 | 取类的默认对象（CDO），读配置值；S21 的类，本轮悬空 |
| `UWorld::GetNetMode()` | `.cpp` 第 116 行 | 返回 NM_Standalone / NM_ListenServer / NM_DedicatedServer 等，数值越小越靠服务端 |
| `FModuleManager::LoadModuleChecked<T>()` | `.cpp` 第 135 行 | 加载并校验模块，返回模块实例；找不到直接断言 |
| `FARFilter::ClassPaths` | `.cpp` 第 145 行 | 5.4 的写法（5.5+ 改用 ClassPath）；只收 UBlueprint |
| `FPackageName::IsShortPackageName` | `.cpp` 第 208 行 | 判断是不是短包名（不含点号、不含路径） |
| `FPackageName::ExportTextPathToObjectPath` | `.cpp` 第 214 行 | 把 `type'path'` 转成纯对象路径 |
| `UClass::TryFindTypeSlow<T>` | `.cpp` 第 244 行 | 按名字全局查类，慢但不用手动遍历 |
| `Cast<UBlueprint>(AssetData.GetAsset())` | `.cpp` 第 172 行 | 从资产数据加载对象并转型 |

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| `.h` 代码行数 | 53 行（注释行数浮动，**只比代码行**） |
| `.cpp` 代码行数 | 200 行 |
| `.h` 第 24/29/34 行 | 三处 `UFUNCTION`，注意第 24 行是 `Category="Lyra"`（**等号两边无空格**，源码如此） |
| `.h` 第 44 行 | CanPlayerBotsAttack 上方注释**确实写错成装饰背景**，照抄保留 |
| `.h` 第 55 行 | 模板重载 `FindClassByShortName`，体内只有一行转调 |
| `.cpp` 第 10 行 | `#include "Development/LyraDeveloperSettings.h"` 照写（S21 才建，编译不过属预期） |
| `.cpp` 第 118 行 | `return ServerWorld;`（**不是 TestWorld**），照抄保留 |
| `.cpp` 第 138 行 | `FName PluginAssetPath;` 声明了没用，照抄保留 |
| `.cpp` 第 186/275 行 | 两处 UE_LOG 英文字符串**不翻译** |
| 注释全中文 | 零英文注释、零行尾注释 |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\System\LyraDevelopmentStatics.h:1-53`
- `E:\ue5\LyraStarterGame\Source\LyraGame\System\LyraDevelopmentStatics.cpp:1-200`
- `ULyraDeveloperSettings`：`E:\ue5\LyraStarterGame\Source\LyraGame\Development\LyraDeveloperSettings.h`（S21）
