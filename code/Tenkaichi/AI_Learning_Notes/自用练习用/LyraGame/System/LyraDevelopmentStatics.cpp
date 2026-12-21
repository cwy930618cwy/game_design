// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraDevelopmentStatics.h"
// 引入资产过滤器；FARFilter 在这里
#include "AssetRegistry/ARFilter.h"
// 引入资产数据；FAssetData 在这里
#include "AssetRegistry/AssetData.h"
// ★ 引入开发者设置；ULyraDeveloperSettings 在这里（S21 才建，本轮编译不过属预期）
// #include "Development/LyraDeveloperSettings.h"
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
		// return !GetDefault<ULyraDeveloperSettings>()->bTestFullGameFlowInPIE;
        return false;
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
		// return !GetDefault<ULyraDeveloperSettings>()->bSkipLoadingCosmeticBackgroundsInPIE;
        return true;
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
		// return GetDefault<ULyraDeveloperSettings>()->bAllowPlayerBotsToAttack;
        return true;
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