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