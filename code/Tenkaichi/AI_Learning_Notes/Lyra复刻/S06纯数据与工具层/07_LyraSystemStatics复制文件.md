# 07 — `LyraSystemStatics.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\System\LyraSystemStatics.h`（**49 行**）+ `.cpp`（**112 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraSystemStatics.h` + `.cpp`
> **用法**：照着下面代码逐行敲。**注释在每行上方，敲的时候整行 `//` 都不要抄**。
> ⚠️ **`.cpp` 第 18 行 include 的 `LyraUserFacingExperienceDefinition.h` 现在不存在**（S08 才建），照写，本轮编译不过属预期。
> ⚠️ **`.h` 第 15 行是模板类前置声明** `template <typename T> class TSubclassOf;`，不是 `class TSubclassOf;`。

---

## 一、`LyraSystemStatics.h`（49 行代码 / 71 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致类重复定义
#pragma once

// 引入蓝图函数库基类；UBlueprintFunctionLibrary 在这里
#include "Kismet/BlueprintFunctionLibrary.h"
// 引入软引用指针；TSoftObjectPtr 在这里 —— 第 30 行按值返回它，所以必须完整定义
#include "UObject/SoftObjectPtr.h"

// UHT 生成的反射代码；★ 必须是最后一个 include
#include "LyraSystemStatics.generated.h"

// 前置声明模板类 TSubclassOf；★ 模板类的前置声明要带 template 头，写法与普通类不同
template <typename T> class TSubclassOf;

// 前置声明 Actor 基类；第 40/44/48/52 行形参 AActor* TargetActor 用到
class AActor;
// 前置声明组件基类；第 52 行 TSubclassOf<UActorComponent> 与返回值 TArray<UActorComponent*> 用到
class UActorComponent;
// 前置声明 UObject；第 30/33 行形参 TSubclassOf<UObject> 与返回值 TSoftObjectPtr<UObject> 用到
class UObject;
// 前置声明 FFrame；UHT 展开下面七个 UFUNCTION 时生成的 thunk 函数要用它
struct FFrame;

// 声明 UCLASS；空括号表示不额外加说明符，蓝图函数库不需要
UCLASS()
// 系统工具函数库；七个静态函数全部暴露给蓝图
class ULyraSystemStatics : public UBlueprintFunctionLibrary
{
	// UHT 生成的样板代码
	GENERATED_BODY()

public:

	/**
	 * Returns the soft object reference associated with a Primary Asset Id, this works even if the asset is not loaded
	 */
	// 把主资产 ID 转成软引用路径；★ 即使资产没加载也能返回路径
	// ★ DeterminutesOutputType=ExpectedAssetType 让蓝图返回引脚自动变成 TSoftObjectPtr<ExpectedAssetType>
	// ★ BlueprintPure 表示这是纯函数，没有执行引脚
	UFUNCTION(BlueprintPure, Category = "AssetManager", meta=(DeterminesOutputType=ExpectedAssetType))
	static TSoftObjectPtr<UObject> GetTypedSoftObjectReferenceFromPrimaryAssetId(FPrimaryAssetId PrimaryAssetId, TSubclassOf<UObject> ExpectedAssetType);

	// 把「用户可见的体验名」字符串转成主资产 ID；内部拿 ULyraUserFacingExperienceDefinition 的类名当资产类型
	UFUNCTION(BlueprintCallable)
	static FPrimaryAssetId GetPrimaryAssetIdFromUserFacingExperienceName(const FString& AdvertisedExperienceID);

	// 重开下一局；★ 只允许在服务端调用（BlueprintAuthorityOnly），★ 形参是 WorldContext 所以蓝图隐藏该引脚
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category="Lyra", meta = (WorldContext = "WorldContextObject"))
	static void PlayNextGame(const UObject* WorldContextObject);

	// 给 TargetActor 上所有 MeshComponent 的所有材质段设置一个标量参数
	// ★ DefaultToSelf=TargetActor 让蓝图里该引脚默认连到 Self
	UFUNCTION(BlueprintCallable, Category = "Rendering|Material", meta=(DefaultToSelf="TargetActor"))
	static void SetScalarParameterValueOnAllMeshComponents(AActor* TargetActor, const FName ParameterName, const float ParameterValue, bool bIncludeChildActors = true);

	// 给 TargetActor 上所有 MeshComponent 的所有材质段设置一个 Vector 参数
	UFUNCTION(BlueprintCallable, Category = "Rendering|Material", meta=(DefaultToSelf="TargetActor"))
	static void SetVectorParameterValueOnAllMeshComponents(AActor* TargetActor, const FName ParameterName, const FVector ParameterValue, bool bIncludeChildActors = true);

	// 给 TargetActor 上所有 MeshComponent 的所有材质段设置一个颜色参数
	UFUNCTION(BlueprintCallable, Category = "Rendering|Material", meta=(DefaultToSelf="TargetActor"))
	static void SetColorParameterValueOnAllMeshComponents(AActor* TargetActor, const FName ParameterName, const FLinearColor ParameterValue, bool bIncludeChildActors = true);

	// 找出 TargetActor 上所有继承自 ComponentClass 的组件
	// ★ ComponentClass="/Script/Engine.ActorComponent" 给这个引脚一个默认类，蓝图里可以改
	// ★ DeterminesOutputType="ComponentClass" 让返回数组的元素类型跟着 ComponentClass 变
	UFUNCTION(BlueprintCallable, Category = "Actor", meta=(DefaultToSelf="TargetActor", ComponentClass="/Script/Engine.ActorComponent", DeterminesOutputType="ComponentClass"))
	static TArray<UActorComponent*> FindComponentsByClass(AActor* TargetActor, TSubclassOf<UActorComponent> ComponentClass, bool bIncludeChildActors = true);
};
```

---

## 二、`LyraSystemStatics.cpp`（112 行代码 / 166 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraSystemStatics.h"
// 引入资产类型信息；FPrimaryAssetTypeInfo 在这里
#include "Engine/AssetManagerTypes.h"
// 引入引擎单例与工具；GEngine / FWorldContext / EGetWorldErrorMode 在这里
#include "Engine/Engine.h"
// 引入世界类；UWorld::ServerTravel 与 StripPIEPrefixFromPackageName 在这里
#include "Engine/World.h"
// 引入资产管理器；UAssetManager 在这里
#include "Engine/AssetManager.h"
// 引入 Lyra 日志频道；LogLyra 在这里（S00 已建）
#include "LyraLogChannels.h"
// 引入网格组件基类；UMeshComponent 与 SetScalarParameterValueOnMaterials 在这里
#include "Components/MeshComponent.h"
// ★ 引入用户可见体验定义；本文件现在不存在（S08 才建），照写，本轮编译不过属预期
#include "GameModes/LyraUserFacingExperienceDefinition.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraSystemStatics)

// 实现头文件第 30 行的函数：把主资产 ID 转成软引用路径
TSoftObjectPtr<UObject> ULyraSystemStatics::GetTypedSoftObjectReferenceFromPrimaryAssetId(FPrimaryAssetId PrimaryAssetId, TSubclassOf<UObject> ExpectedAssetType)
{
	// 取资产管理器；未初始化时返回 nullptr，所以用 if 包起来
	if (UAssetManager* Manager = UAssetManager::GetIfInitialized())
	{
		// 局部变量：存放该资产类型的信息
		FPrimaryAssetTypeInfo Info;
		// 查到类型信息，且该类型不是「蓝图类」（蓝图类无法提前知道基类）
		if (Manager->GetPrimaryAssetTypeInfo(PrimaryAssetId.PrimaryAssetType, Info) && !Info.bHasBlueprintClasses)
		{
			// 取该类型已加载的资产基类
			if (UClass* AssetClass = Info.AssetBaseClassLoaded)
			{
				// 调用方没指定期望类型，或资产基类不是期望类型的子类 → 直接返回空
				if ((ExpectedAssetType == nullptr) || !AssetClass->IsChildOf(ExpectedAssetType))
				{
					// 类型不匹配，返回空软引用
					return nullptr;
				}
			}
			// 该类型的基类还没加载出来
			else
			{
				// 打警告说明无法校验类型，但仍返回路径
				UE_LOG(LogLyra, Warning, TEXT("GetTypedSoftObjectReferenceFromPrimaryAssetId(%s, %s) - AssetBaseClassLoaded was unset so we couldn't validate it, returning null"),
					// 第一个占位 %s：资产 ID 的字符串形式
					*PrimaryAssetId.ToString(),
					// 第二个占位 %s：期望类型的路径（安全取值，空指针也不崩）
					*GetPathNameSafe(*ExpectedAssetType));
			}

			// 用资产 ID 换出它的包路径，包成软引用返回
			return TSoftObjectPtr<UObject>(Manager->GetPrimaryAssetPath(PrimaryAssetId));
		}
	}
	// 上面任何一步失败都返回空软引用
	return nullptr;
}

// 实现头文件第 33 行的函数：把体验名转成主资产 ID
FPrimaryAssetId ULyraSystemStatics::GetPrimaryAssetIdFromUserFacingExperienceName(const FString& AdvertisedExperienceID)
{
	// 局部常量：资产类型名直接取 ULyraUserFacingExperienceDefinition 的类名
	const FPrimaryAssetType Type(ULyraUserFacingExperienceDefinition::StaticClass()->GetFName());
	// 用「类型 + 名字」拼出主资产 ID
	return FPrimaryAssetId(Type, FName(*AdvertisedExperienceID));
}

// 实现头文件第 36 行的函数：重开下一局
void ULyraSystemStatics::PlayNextGame(const UObject* WorldContextObject)
{
	// 局部变量：从世界上下文对象取出 World；取不到就打日志并返回空
	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull);
	// World 为空说明调用方不在有效世界里，直接退出
	if (World == nullptr)
	{
		// 什么都不做
		return;
	}

	// 局部常量：拿到这个 World 的上下文结构
	const FWorldContext& WorldContext = GEngine->GetWorldContextFromWorldChecked(World);
	// 局部变量：复制上一次的 URL（要在这个基础上改选项）
	FURL LastURL = WorldContext.LastURL;

// 只有编辑器构建才有 PIE（Play In Editor）环境，所以下面这段要包在条件编译里
#if WITH_EDITOR
	// To transition during PIE we need to strip the PIE prefix from maps.
	// 在 PIE 下跳图要先把 PIE 前缀从地图名上剥掉，否则会跳到一个不存在的地图
	LastURL.Map = UWorld::StripPIEPrefixFromPackageName(LastURL.Map, WorldContext.World()->StreamingLevelsPrefix);
// 结束编辑器专用分支
#endif

	// Add seamless travel option as we want to keep clients connected. This will fall back to hard travel if seamless is disabled
	// 加上「无缝跳图」选项，客户端能保持连接；如果项目禁用了无缝跳图，引擎会自动退回普通跳图
	LastURL.AddOption(TEXT("SeamlessTravel"));

	// 局部变量：把 FURL 转成字符串（ServerTravel 要字符串）
	FString URL = LastURL.ToString();
	// If we don't remove the host/port info the server travel will fail.
	// 必须去掉 host:port 前缀，否则 ServerTravel 会失败
	URL.RemoveFromStart(LastURL.GetHostPortString());
	
	// 局部常量：用相对跳图（不覆盖整个 URL）
	const bool bAbsolute = false; // we want to use TRAVEL_Relative
	// 局部常量：跳图时不通知游戏代码（跳过 NotifyGameChanged）
	const bool bShouldSkipGameNotify = false;
	// 执行服务器跳图
	World->ServerTravel(URL, bAbsolute, bShouldSkipGameNotify);
}

// 实现头文件第 40 行的函数：给所有网格组件设置标量材质参数
void ULyraSystemStatics::SetScalarParameterValueOnAllMeshComponents(AActor* TargetActor, const FName ParameterName, const float ParameterValue, bool bIncludeChildActors)
{
	// 目标 Actor 为空时什么都不做
	if (TargetActor != nullptr)
	{
		// 遍历该 Actor 上所有 UMeshComponent，lambda 按值捕获参数
		TargetActor->ForEachComponent<UMeshComponent>(bIncludeChildActors, [=](UMeshComponent* InComponent)
		{
			// 在该组件的所有材质段上设置标量参数
			InComponent->SetScalarParameterValueOnMaterials(ParameterName, ParameterValue);
		});
	}
}

// 实现头文件第 44 行的函数：给所有网格组件设置 Vector 材质参数
void ULyraSystemStatics::SetVectorParameterValueOnAllMeshComponents(AActor* TargetActor, const FName ParameterName, const FVector ParameterValue, bool bIncludeChildActors)
{
	// 目标 Actor 为空时什么都不做
	if (TargetActor != nullptr)
	{
		// 遍历该 Actor 上所有 UMeshComponent
		TargetActor->ForEachComponent<UMeshComponent>(bIncludeChildActors, [=](UMeshComponent* InComponent)
		{
			// 在该组件的所有材质段上设置 Vector 参数
			InComponent->SetVectorParameterValueOnMaterials(ParameterName, ParameterValue);
		});
	}
}

// 实现头文件第 48 行的函数：给所有网格组件设置颜色材质参数
void ULyraSystemStatics::SetColorParameterValueOnAllMeshComponents(AActor* TargetActor, const FName ParameterName, const FLinearColor ParameterValue, bool bIncludeChildActors)
{
	// 颜色本来就是 Vector4，直接转成 FVector 交给上面的 Vector 版本，避免重复写遍历
	SetVectorParameterValueOnAllMeshComponents(TargetActor, ParameterName, FVector(ParameterValue), bIncludeChildActors);
}

// 实现头文件第 52 行的函数：找出 Actor 上所有某类组件
TArray<UActorComponent*> ULyraSystemStatics::FindComponentsByClass(AActor* TargetActor, TSubclassOf<UActorComponent> ComponentClass, bool bIncludeChildActors)
{
	// 局部变量：存放结果
	TArray<UActorComponent*> Components;
	// 目标 Actor 为空时返回空数组
	if (TargetActor != nullptr)
	{
		// 收集所有匹配组件；注释 /*out*/ 提示这是输出参数
		TargetActor->GetComponents(ComponentClass, /*out*/ Components, bIncludeChildActors);

	}
	// 用 MoveTemp 把局部数组的资源搬走，避免深拷贝
	return MoveTemp(Components);
}
```

---

## 本段新元素

### ① `template <typename T> class TSubclassOf;`（`.h` 第 15 行）

```text
★ 模板类的前置声明，写法与普通类不同：

普通类前置声明：
    class AActor;

模板类前置声明：
    template <typename T> class TSubclassOf;

┌─ 为什么不能写 class TSubclassOf;：
│   编译器会认为 TSubclassOf 是个普通类，
│   后面遇到 TSubclassOf<UObject> 就报「TSubclassOf 不是模板」
├─ 与本文件第 9 行的对比：
│   ├─ TSoftObjectPtr → 按值返回 → 必须 #include
│   └─ TSubclassOf    → 只当形参类型 → 前置声明够
└─ 为什么本文件能这么省：
    形参是「按值传递」，编译器只需要知道「有这么个模板类」，
    真正复制发生在调用方，调用方一定已经 include 了完整定义
```

### ② `meta=(DeterminesOutputType=ExpectedAssetType)`（`.h` 第 42 行）

```text
┌─ 作用：让返回值的泛型参数由某个形参决定
├─ 本文件效果：
│   ├─ C++ 里固定返回 TSoftObjectPtr<UObject>
│   ├─ 蓝图里传入 TSubclassOf<ULyraPawnData> → 返回引脚变成 TSoftObjectPtr<ULyraPawnData>
│   └─ 传入 TSubclassOf<UTexture2D>          → 返回引脚变成 TSoftObjectPtr<UTexture2D>
├─ 为什么需要：
│   没有它，蓝图拿到的是 TSoftObjectPtr<UObject>，想用具体类型还得再 Cast
├─ 与第 52 行的区别：
│   ├─ 第 42 行：返回值不是数组 → DeterminesOutputType=Xxx
│   └─ 第 69 行：返回值是 TArray → DeterminesOutputType="ComponentClass"（带引号）
└─ 约束：字符串必须是某个形参名
```

### ③ `meta=(DefaultToSelf="TargetActor")`（`.h` 第 55/59/63/69 行）

```text
┌─ 作用：蓝图节点上该引脚默认连到「当前蓝图的 Self」
├─ 效果：
│   ├─ 引脚**仍然显示**（用户可以改成别的 Actor）
│   └─ 但默认已经连好，不用手动拖
├─ 与 WorldContext 的核心区别：
│   ├─ WorldContext   → 引脚**隐藏**
│   └─ DefaultToSelf  → 引脚**显示但默认连好**
├─ 为什么这四个函数用 DefaultToSelf：
│   它们是「给这个 Actor 的材质改参数」，90% 场景是对自己操作，所以默认连 Self 最省事
└─ 约束：字符串必须是某个形参名
```

### ④ `meta=(ComponentClass="/Script/Engine.ActorComponent")`（`.h` 第 69 行）

```text
┌─ 作用：给 TSubclassOf 形参一个默认类
├─ 效果：
│   ├─ 蓝图节点上 ComponentClass 引脚默认是 ActorComponent（最宽基类）
│   └─ 用户改成 StaticMeshComponent / SkeletalMeshComponent 等
├─ 字符串为什么是路径形式：
│   蓝图层没有 C++ 类型引用，只能用资产路径指类
│   /Script/Engine.ActorComponent = 引擎模块 Engine 里的 UActorComponent
└─ 与 DeterminesOutputType 配合：
    改了 ComponentClass，返回数组的元素类型跟着变
```

### ⑤ `BlueprintPure` vs `BlueprintCallable`（`.h` 第 42 / 46 行）

```text
┌─ BlueprintPure
│   ├─ 节点**没有**执行引脚（上方白色三角）
│   ├─ 只能在数据流里用（像取值函数）
│   └─ 适合：纯计算、无副作用的查询
├─ BlueprintCallable
│   ├─ 节点**有**执行引脚
│   ├─ 能插在蓝图流程中间
│   └─ 适合：有副作用的操作（改材质、跳图、写数据）
└─ 本文件的分工：
    ├─ 第 42 行 GetTypedSoftObjectReferenceFromPrimaryAssetId → Pure（只读查询）
    ├─ 第 46 行 GetPrimaryAssetIdFromUserFacingExperienceName → 却是 Callable（★ 源项目就是 Callable，不改成 Pure）
    └─ 其余全部 Callable
```

### ⑥ `BlueprintAuthorityOnly`（`.h` 第 50 行）

```text
┌─ 作用：只在「有权限的一端」能调
├─ 权限判定：
│   ├─ 单机 / 监听服务器 → 本机有权限 ✅
│   ├─ 专用服务器 → 有权限 ✅
│   └─ 网络客户端 → 无权限 ❌ 蓝图节点直接灰掉
├─ 为什么 PlayNextGame 要它：
│   ServerTravel 只能在服务端调，客户端调没用（客户端不控制跳图）
└─ 对比：WorldContext 管「形参引脚隐藏」，AuthorityOnly 管「谁能调」
```

### ⑦ `UAssetManager::GetIfInitialized()`（`.cpp` 第 27 行）

```text
┌─ 是什么：取资产管理器单例，未初始化时返回 nullptr
├─ 与 Get() 的区别：
│   ├─ UAssetManager::Get()           → 未初始化时 **断言崩溃**
│   └─ UAssetManager::GetIfInitialized() → 未初始化时返回 nullptr，可以 if 判断
├─ 为什么本文件用 GetIfInitialized：
│   这个蓝图函数可能在任何时机被调（包括资产管理器还没起的早期），不能崩
└─ 本文件第 27 行的 if 就是为它准备的
```

### ⑧ `Info.bHasBlueprintClasses`（`.cpp` 第 32 行）

```text
┌─ 是什么：该资产类型里是否包含「蓝图生成的类」
├─ 背景：
│   引擎的 PrimaryAsset 系统在扫描资产时，C++ 类能提前知道基类，
│   但蓝图类（BP_XXX）需要加载才能知道继承自谁
├─ 本文件为什么跳过蓝图类：
│   下面第 38 行要用 AssetBaseClassLoaded 做 IsChildOf 校验，
│   而蓝图类的基类信息此时拿不到，校验不了就不敢保证类型正确
└─ 跳过 = 直接返回 nullptr，让调用方自己去加载
```

### ⑨ `#if WITH_EDITOR` + `StripPIEPrefixFromPackageName`（`.cpp` 第 90~95 行）

```text
┌─ 背景：PIE（Play In Editor）时，引擎会把地图包名加上前缀
│        如 /Game/Maps/L_Lyra → UEDPIE_0_L_Lyra
├─ 为什么必须剥掉：
│   跳图时拿着带 PIE 前缀的名字去跳 → 找不到地图
├─ 为什么包在 #if WITH_EDITOR：
│   打包出的游戏没有 PIE 概念，这段代码不该编进去
├─ StreamingLevelsPrefix：
│   这个 World 当前的 PIE 前缀字符串，直接传给引擎函数
└─ 这是「同一个函数在编辑器与打包版行为不同」的典型写法
```

### ⑩ `LastURL.AddOption(TEXT("SeamlessTravel"))`（`.cpp` 第 99 行）

```text
┌─ 作用：给 URL 加一个旅行选项「无缝跳图」
├─ 无缝跳图（Seamless Travel）：
│   ├─ 客户端保持连接，只是加载新地图
│   └─ 常用于「一局结束 → 下一局」这种不踢人的场景
├─ 普通跳图（Hard Travel）：
│   └─ 所有客户端断开重连，会看到加载画面
├─ 为什么 Lyra 要加它：
│   结算界面「再来一局」不该踢人
└─ 兜底：项目若关了无缝跳图，引擎自动退回 Hard Travel（注释里写的）
```

### ⑪ `URL.RemoveFromStart(LastURL.GetHostPortString())`（`.cpp` 第 105 行）

```text
┌─ 背景：FURL 转字符串会带上 host:port，如 127.0.0.1:7777/Game/Maps/X
├─ 为什么必须去掉：
│   ServerTravel 要的是「地图路径 + 选项」，带上 host:port 会解析失败
├─ RemoveFromStart 的行为：
│   ├─ 若字符串以该前缀开头 → 去掉前缀
│   └─ 否则原样不动（安全）
└─ 这是 Lyra 踩过的坑，注释里明确写了「If we don't remove ... will fail」
```

### ⑫ `ForEachComponent<UMeshComponent>` + lambda（`.cpp` 第 122 / 137 行）

```cpp
TargetActor->ForEachComponent<UMeshComponent>(bIncludeChildActors, [=](UMeshComponent* InComponent)
{
    InComponent->SetScalarParameterValueOnMaterials(ParameterName, ParameterValue);
});
```

```text
┌─ ForEachComponent<T>：引擎提供的模板方法，遍历所有 T 或其子类组件
├─ 第二个实参是 lambda，引擎对每个匹配组件调一次
├─ [=] 按值捕获：
│   ├─ ParameterName、ParameterValue 都是小对象，按值捕获最安全
│   └─ 若用 [&] 引用捕获，lambda 可能在原变量销毁后才执行（异步场景）
├─ bIncludeChildActors：
│   ├─ true  → 连子 Actor 上的组件一起遍历
│   └─ false → 只遍历本 Actor
└─ SetScalarParameterValueOnMaterials：引擎的「给所有材质段设参数」便捷函数，内部自己遍历 MaterialSlot
```

### ⑬ `SetColorParameterValueOnAllMeshComponents` 转调（`.cpp` 第 149 行）

```text
┌─ 实现只有一行：把 FLinearColor 转成 FVector 交给 Vector 版本
├─ 为什么能这么省：
│   FLinearColor 内部就是 RGBA 四个 float，
│   FVector(ParameterValue) 走的是 FLinearColor → FVector 的隐式转换构造函数
├─ 为什么不用宏或模板合并成一个函数：
│   蓝图节点是按 UFUNCTION 签名区分的，三个不同类型的参数必须是三个函数
└─ 好处：遍历逻辑只写两遍（Scalar 一遍、Vector 一遍），Color 复用 Vector
```

### ⑭ `GetComponents` + `/*out*/` 注释（`.cpp` 第 161 行）

```cpp
TargetActor->GetComponents(ComponentClass, /*out*/ Components, bIncludeChildActors);
```

```text
┌─ GetComponents 是引擎的成员函数，第二个参数是**输出参数**（填进这个数组）
├─ /*out*/ 是「行内块注释」，纯给人看：
│   提示读代码的人「这个参数会被写」
├─ 为什么这里允许行内注释：
│   ★ 这是源项目原文，属于「被注释掉的标记」而非「教学注释」
│   铁律要求原样保留
└─ MoveTemp 返回：
    把局部数组的资源指针搬给返回值，避免一次深拷贝（数组可能很大）
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| `.h` 行数 | 代码 49 行 / 含注释 71 行 |
| `.cpp` 行数 | 代码 112 行 / 含注释 166 行 |
| `.h` 第 15 行 | `template <typename T> class TSubclassOf;`（**模板前置声明**） |
| `.h` 第 9 行 | 有 `#include "UObject/SoftObjectPtr.h"`（**必须 include，不能只前置声明**） |
| `.h` 共 7 个 `UFUNCTION` | 第 42 / 46 / 50 / 55 / 59 / 63 / 69 行 |
| `.h` 第 42 行 | `BlueprintPure`（不是 Callable） |
| `.h` 第 50 行 | 有 `BlueprintAuthorityOnly` |
| `.h` 第 69 行 | meta 里**三样**：`DefaultToSelf` + `ComponentClass` + `DeterminesOutputType` |
| `.cpp` 第 18 行 | include 了不存在的 `LyraUserFacingExperienceDefinition.h`（**照写**） |
| `.cpp` 第 90~95 行 | `#if WITH_EDITOR` … `#endif` 包住 PIE 前缀剥离 |
| `.cpp` 第 99 行 | `AddOption(TEXT("SeamlessTravel"))` |
| `.cpp` 第 105 行 | `RemoveFromStart(LastURL.GetHostPortString())` |
| `.cpp` 第 149 行 | Color 版本只有一行，转调 Vector 版本 |
| `.cpp` 第 161 行 | 保留 `/*out*/` 行内注释 |
| 目录 | `Source\LyraGame\System\` 已存在 |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\System\LyraSystemStatics.h:1-49`
- `E:\ue5\LyraStarterGame\Source\LyraGame\System\LyraSystemStatics.cpp:1-112`
- `TSoftObjectPtr`：`CoreUObject\Public\UObject\SoftObjectPtr.h:762`
- `TSubclassOf`：`CoreUObject\Public\Templates\SubclassOf.h`
- `FPrimaryAssetTypeInfo`：`Engine\Classes\Engine\AssetManagerTypes.h`
- `UWorld::ServerTravel`：`Engine\Classes\Engine\World.h`
- `UMeshComponent::SetScalarParameterValueOnMaterials`：`Engine\Classes\Components\MeshComponent.h`