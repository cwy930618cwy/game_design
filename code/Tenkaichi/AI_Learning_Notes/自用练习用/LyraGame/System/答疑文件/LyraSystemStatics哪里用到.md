# `LyraSystemStatics.h` 哪里用到

> 这个文件是一个**系统工具函数库**——继承引擎的 `UBlueprintFunctionLibrary`，里面 7 个 `static` 函数全部暴露给蓝图。
> 一句话：**C++ 里只被两个地方用到——它自己的 `.cpp`（实现）和 `Player\LyraCheatManager.cpp`（include + 调了 `PlayNextGame`）**；其余 6 个函数在 C++ 里没有任何调用点。
> 和 `LyraActorUtilities.h` 一样，它们是「蓝图函数库」：`static` + `UFUNCTION`，**不需要继承、不需要实例**，蓝图里右键搜节点名就能用。

---

## 一、这个文件是什么（快速过）

`System\LyraSystemStatics.h:18-49`：

```cpp
UCLASS()
class ULyraSystemStatics : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure, Category = "AssetManager", meta=(DeterminesOutputType=ExpectedAssetType))
	static TSoftObjectPtr<UObject> GetTypedSoftObjectReferenceFromPrimaryAssetId(FPrimaryAssetId PrimaryAssetId, TSubclassOf<UObject> ExpectedAssetType);

	UFUNCTION(BlueprintCallable)
	static FPrimaryAssetId GetPrimaryAssetIdFromUserFacingExperienceName(const FString& AdvertisedExperienceID);

	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category="Lyra", meta = (WorldContext = "WorldContextObject"))
	static void PlayNextGame(const UObject* WorldContextObject);

	UFUNCTION(BlueprintCallable, Category = "Rendering|Material", meta=(DefaultToSelf="TargetActor"))
	static void SetScalarParameterValueOnAllMeshComponents(AActor* TargetActor, const FName ParameterName, const float ParameterValue, bool bIncludeChildActors = true);

	UFUNCTION(BlueprintCallable, Category = "Rendering|Material", meta=(DefaultToSelf="TargetActor"))
	static void SetVectorParameterValueOnAllMeshComponents(AActor* TargetActor, const FName ParameterName, const FVector ParameterValue, bool bIncludeChildActors = true);

	UFUNCTION(BlueprintCallable, Category = "Rendering|Material", meta=(DefaultToSelf="TargetActor"))
	static void SetColorParameterValueOnAllMeshComponents(AActor* TargetActor, const FName ParameterName, const FLinearColor ParameterValue, bool bIncludeChildActors = true);

	UFUNCTION(BlueprintCallable, Category = "Actor", meta=(DefaultToSelf="TargetActor", ComponentClass="/Script/Engine.ActorComponent", DeterminesOutputType="ComponentClass"))
	static TArray<UActorComponent*> FindComponentsByClass(AActor* TargetActor, TSubclassOf<UActorComponent> ComponentClass, bool bIncludeChildActors = true);
};
```

**逐行解释**：

| 函数 | 干嘛的 | 蓝图节点上的关键标记 |
|---|---|---|
| `GetTypedSoftObjectReferenceFromPrimaryAssetId` | 主资产 ID → 软引用路径（资产没加载也能返回路径） | `BlueprintPure` + `DeterminesOutputType`（返回类型跟着 `ExpectedAssetType` 变） |
| `GetPrimaryAssetIdFromUserFacingExperienceName` | 「用户可见体验名」字符串 → 主资产 ID | `BlueprintCallable` |
| `PlayNextGame` | 重开下一局 | `BlueprintAuthorityOnly`（只能服务端调）+ `WorldContext`（隐藏入参） |
| `SetScalarParameterValueOnAllMeshComponents` | 给 Actor 上所有 MeshComponent 的材质设标量参数 | `DefaultToSelf`（`TargetActor` 默认连 Self） |
| `SetVectorParameterValueOnAllMeshComponents` | 同上，Vector 参数 | 同上 |
| `SetColorParameterValueOnAllMeshComponents` | 同上，颜色参数 | 同上 |
| `FindComponentsByClass` | 找出 Actor 上所有继承自某类的组件 | `DefaultToSelf` + `ComponentClass` 默认值 + `DeterminesOutputType` |

---

## 二、哪里用到（C++ 层）

在 `Source\LyraGame`、`Source\LyraEditor`、`Plugins\*` 的 `.h/.cpp/.cs` 里找 `LyraSystemStatics` / `ULyraSystemStatics` 及七个函数名，全部命中只有：

| 文件 | 位置 | 内容 |
|---|---|---|
| `System\LyraSystemStatics.h` | `:18` / `:25-26,28-29,31-32,35-36,39-40,43-44,47-48` | 类声明 + 七个函数声明 |
| `System\LyraSystemStatics.cpp` | `:3` | `#include "LyraSystemStatics.h"` |
| `System\LyraSystemStatics.cpp` | `:14,41,47,75,86,97,102` | 七个函数实现 |
| `Player\LyraCheatManager.cpp` | `:18` | `#include "System/LyraSystemStatics.h"` |
| `Player\LyraCheatManager.cpp` | `:106` | `ULyraSystemStatics::PlayNextGame(this);` |

### 唯一的 C++ 外部调用：`PlayNextGame`

`Player\LyraCheatManager.cpp:104-107`：

```cpp
void ULyraCheatManager::PlayNextGame()
{
	ULyraSystemStatics::PlayNextGame(this);
}
```

**逐行解释**：
- `ULyraCheatManager::PlayNextGame` 是控制台命令入口（`LyraCheatManager.h:46-47`，`UFUNCTION(Exec, BlueprintAuthorityOnly)`）
- 函数体只有一句：把 `this`（`ULyraCheatManager`，一个 UObject）传给 `ULyraSystemStatics::PlayNextGame` 的 `WorldContextObject` 形参
- `PlayNextGame` 内部用 `GEngine->GetWorldFromContextObject(WorldContextObject, ...)` 拿 World，再 `ServerTravel` 下一局（`.cpp:47-73`）

### 七个函数的 C++ 调用情况

| 函数 | 源项目 `.h` 声明 | 源项目 `.cpp` 实现 | C++ 调用者 |
|---|---|---|---|
| `GetTypedSoftObjectReferenceFromPrimaryAssetId` | `.h:25-26` | `.cpp:14-39` | 无 |
| `GetPrimaryAssetIdFromUserFacingExperienceName` | `.h:28-29` | `.cpp:41-45` | 无 |
| `PlayNextGame` | `.h:31-32` | `.cpp:47-73` | **`LyraCheatManager.cpp:106`** |
| `SetScalarParameterValueOnAllMeshComponents` | `.h:35-36` | `.cpp:75-84` | 无 |
| `SetVectorParameterValueOnAllMeshComponents` | `.h:39-40` | `.cpp:86-95` | 无 |
| `SetColorParameterValueOnAllMeshComponents` | `.h:43-44` | `.cpp:97-100` | 无 |
| `FindComponentsByClass` | `.h:47-48` | `.cpp:102-111` | 无 |

**注**：`SetColorParameterValueOnAllMeshComponents` 内部调了 `SetVectorParameterValueOnAllMeshComponents`（源项目 `.cpp:99`），这是类内部互调，不算外部使用。

还原工程 `Tenkaichi\Source`：只有 `System\LyraSystemStatics.cpp:4` include 它，没有别的 C++ 文件引用（`LyraCheatManager.cpp` 还没复刻进还原工程）。

---

## 三、其余六个为什么 C++ 里没人调

和 `LyraActorUtilities.h` 一样，这 6 个也全是 `UBlueprintFunctionLibrary` 子类里的 `static` + `UFUNCTION`：

| 标记 | 含义 |
|---|---|
| `BlueprintPure` | 纯函数节点，没有执行引脚 |
| `BlueprintCallable` | 蓝图可调用节点（有执行引脚） |
| `BlueprintAuthorityOnly` | 只能在服务器调 |
| `meta=(DeterminesOutputType=...)` | 返回类型/元素类型跟着入参的类变 |
| `meta=(DefaultToSelf="TargetActor")` | 蓝图里 `TargetActor` 引脚默认连 Self |
| `meta=(WorldContext="WorldContextObject")` | 蓝图里隐藏这个入参，从当前蓝图取 World |

`BlueprintCallable` 只说明「节点在蓝图里能搜到」，**证明不了**蓝图里真画了它；蓝图层有没有人用，光看 `.h/.cpp` 代码证明不了。

---

## 四、顺带看到的细节

### 还原工程与源项目的一处差异

- **源项目**：`GetPrimaryAssetIdFromUserFacingExperienceName` 是正常启用的——`.h:28-29` 有 `UFUNCTION(BlueprintCallable)` + 声明，`.cpp:41-45` 有实现（内部用 `ULyraUserFacingExperienceDefinition` 的类名当资产类型）
- **还原工程**：`Source\LyraGame\System\LyraSystemStatics.h:46-47` 的声明、`.cpp:64-70` 的实现都被注释掉了（对应的 `LyraUserFacingExperienceDefinition` 这一轮还没复刻进来）
- 写讲义时注意别把还原工程的状态当成源项目的 bug

---

## 五、一句话记住

> `LyraSystemStatics.h` 在 C++ 里只有两处引用：
> ① `LyraSystemStatics.cpp`（实现）
> ② `Player\LyraCheatManager.cpp`（`:18` include，`:106` 调 `PlayNextGame`）
> 其余六个函数全部零 C++ 调用——它们是蓝图函数库静态函数（`BlueprintPure` / `BlueprintCallable`），蓝图层有没有人用，光看代码证明不了。

---

## 依据清单

- 权威源 `Source\LyraGame\System\LyraSystemStatics.h:18,25-26,28-29,31-32,35-36,39-40,43-44,47-48` —— 类 + 七个函数声明
- 权威源 `Source\LyraGame\System\LyraSystemStatics.cpp:3,14,41,47,75,86,97,102` —— include + 七个实现
- 权威源 `Source\LyraGame\Player\LyraCheatManager.cpp:18,104-107`、`.h:46-47` —— 唯一外部调用 + 控制台命令入口
- 引擎 5.6 `Runtime\Engine\Classes\Kismet\BlueprintFunctionLibrary.h:12-15` —— 函数库基类说明
- 还原工程 `Source\LyraGame\System\LyraSystemStatics.h:12,29,43,51,56,60,64,70`、`.cpp:4,24,64,70,73,116,131,146,153` —— 同款

**相关**：`LyraActorUtilities哪里用到.md`（同款蓝图函数库）、`AddStack哪里触发怎么查.md`（蓝图函数库函数调用方在蓝图层这一模式）