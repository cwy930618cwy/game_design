# `LyraActorUtilities.h` 和 `LyraSystemStatics.h` 有什么区别、为什么不合并

> 问题：这两个文件看着都是「蓝图函数库」，为什么分两份写、不合到一起。
> 一句话：**两者写法同款（都是 `UBlueprintFunctionLibrary` 子类 + `static` + `UFUNCTION`），但职责完全不同——一个专做「把网络模式暴露给蓝图」的单点桥接（自带枚举），一个收拢「资产 ID、重开下一局、批量改材质、找组件」一堆系统小工具；UE 的惯例是按职责分库，而且源项目本身就是两个独立文件，照着复刻不能合并。**

---

## 一、对比总表

| 对比项 | `LyraActorUtilities.h` | `LyraSystemStatics.h` |
|---|---|---|
| 类名 | `ULyraActorUtilities` | `ULyraSystemStatics` |
| 基类 | `UBlueprintFunctionLibrary` | `UBlueprintFunctionLibrary` |
| 自定义枚举 | **有** `EBlueprintExposedNetMode`（4 个值） | 无 |
| 函数个数 | **1 个** | **7 个** |
| 函数 | `SwitchOnNetMode` | `GetTypedSoftObjectReferenceFromPrimaryAssetId`、`GetPrimaryAssetIdFromUserFacingExperienceName`、`PlayNextGame`、三个 `Set*ParameterValueOnAllMeshComponents`、`FindComponentsByClass` |
| 额外 include | 无（只有 `BlueprintFunctionLibrary.h` + generated） | `UObject/SoftObjectPtr.h`（返回值 `TSoftObjectPtr<UObject>` 需要） |
| UFUNCTION 关键 meta | `WorldContext`、`ExpandEnumAsExecs=ReturnValue` | `DefaultToSelf`、`DeterminesOutputType`、`ComponentClass` 默认类、`BlueprintAuthorityOnly`、`BlueprintPure` |
| 实现文件大小 | `.cpp` 41 行 | `.cpp` 112 行 |
| C++ 里被谁 include | 只有自己的 `.cpp` | 自己的 `.cpp` + `Player\LyraCheatManager.cpp:18` |
| C++ 调用点 | 无 | 1 处：`LyraCheatManager.cpp:106` 调 `PlayNextGame` |
| 定位 | 单点：网络模式判断节点 | 杂项工具集合 |

---

## 二、`LyraActorUtilities.h`：一个枚举 + 一个函数

`System\LyraActorUtilities.h:12-43`：

```cpp
UENUM()
enum class EBlueprintExposedNetMode : uint8
{
	Standalone,
	DedicatedServer,
	ListenServer,
	Client
};

UCLASS()
class ULyraActorUtilities : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Lyra", meta=(WorldContext="WorldContextObject", ExpandEnumAsExecs=ReturnValue))
	static EBlueprintExposedNetMode SwitchOnNetMode(const UObject* WorldContextObject);
};
```

**逐行解释**：

| 部分 | 解释 |
|---|---|
| `enum class EBlueprintExposedNetMode : uint8` | 引擎的 `ENetMode` 没有 `UENUM()`，蓝图看不到；复制一份 4 值的枚举给蓝图 |
| `ExpandEnumAsExecs=ReturnValue` | 返回值展开成 1 入口 + 4 执行引脚，蓝图里直接按网络模式分流 |
| `WorldContext` | 蓝图隐藏这个入参，从当前蓝图取 World |
| 文件里没有别的东西 | 整个文件 43 行，只服务「网络模式」这一件事 |

---

## 三、`LyraSystemStatics.h`：七个系统小工具

`System\LyraSystemStatics.h:17-49`：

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

**逐段解释**：

| 分段 | 函数 | 干嘛的 |
|---|---|---|
| 资产 ID | `GetTypedSoftObjectReferenceFromPrimaryAssetId` / `GetPrimaryAssetIdFromUserFacingExperienceName` | 主资产 ID ↔ 软引用路径 / 体验名 → 主资产 ID |
| 流程 | `PlayNextGame` | 重开下一局（`ServerTravel`，只能服务端调） |
| 渲染 | 三个 `Set*ParameterValueOnAllMeshComponents` | 给 Actor 上所有 MeshComponent 的材质段批量设参数 |
| 查找 | `FindComponentsByClass` | 找出 Actor 上所有继承自某类的组件 |

---

## 四、为什么不合到一起

### 1. 职责不同：一个是「单点桥接」，一个是「杂项工具包」

- `LyraActorUtilities` 只有 1 个函数，配一个专属枚举——它是**为了把 `ENetMode` 翻译成蓝图可见枚举而存在**的。枚举和函数绑在一起，自带自足。
- `LyraSystemStatics` 是 7 个互不相关的工具：资产 ID、重开、材质、找组件。它更像「系统杂项抽屉」。

UE 里自己也是这么分的：`UGameplayStatics`（玩法）、`UKismetMathLibrary`（数学）、`UKismetSystemLibrary`（系统）、`UKismetStringLibrary`（字符串）……**按职责拆成不同的 `UBlueprintFunctionLibrary` 子类**，不是全塞进一个 `UUtilities`。

### 2. 蓝图节点列表靠「类名」分组

蓝图右键搜节点时，节点会按所属的类归类：

```
LyraActorUtilities
  └─ Switch on Net Mode

LyraSystemStatics
  ├─ Play Next Game
  ├─ Set Scalar Parameter Value On All Mesh Components
  ├─ Set Vector Parameter Value On All Mesh Components
  ├─ Set Color Parameter Value On All Mesh Components
  └─ Find Components By Class
```

如果合并，`SwitchOnNetMode` 会混进 `LyraSystemStatics` 的节点列表里，从名字上完全看不出它是「网络模式」专属；分开后职责一眼能看出。

### 3. 依赖和编译单元各自独立

- `LyraSystemStatics.h` 要 `#include "UObject/SoftObjectPtr.h"`（返回值 `TSoftObjectPtr<UObject>`）
- `LyraActorUtilities.h` 不需要它，只需要 `BlueprintFunctionLibrary.h`

合并的话，任何 include `LyraActorUtilities.h` 的地方都会被塞进 `SoftObjectPtr.h`。分开后：改哪个 `.cpp` 只重编哪个。看 `.cpp` 的 include 也能看出归属：

| 文件 | 额外 include |
|---|---|
| `LyraActorUtilities.cpp` | `GameFramework/Actor.h`（就这一个） |
| `LyraSystemStatics.cpp` | `AssetManagerTypes.h`、`Engine.h`、`World.h`、`AssetManager.h`、`LyraLogChannels.h`、`MeshComponent.h`、`LyraUserFacingExperienceDefinition.h` |

### 4. 铁律：一比一复刻，源项目就是两个文件

源项目 `E:\ue5\LyraStarterGame\Source\LyraGame\System\` 下**本来就同时存在**这两个文件，类名、文件名、函数分属都是 Epic 的原样设计。复刻路线要求**零改名、一比一、不删不跳不自己加代码**——合并等于改结构，违反铁律。

---

## 五、共同点（为什么看着像）

| 共同点 | 说明 |
|---|---|
| 都继承 `UBlueprintFunctionLibrary` | 都是蓝图函数库，只当「函数命名空间」，不实例化 |
| 函数都是 `static` | 蓝图里不需要 Target 引脚、不需要继承、不需要实例 |
| 都用 `UFUNCTION(...)` 暴露给蓝图 | 蓝图右键搜节点名直接拖 |
| 都没有 `LYRAGAME_API` 导出宏 | 只在 `LyraGame` 模块内可见 |
| C++ 里基本没人调用 | `ActorUtilities` 0 调用；`SystemStatics` 仅 1 处（`PlayNextGame`，CheatManager 控制台命令） |

---

## 六、一句话记住

> 写法同款，职责不同：`LyraActorUtilities` = 网络模式单点桥接（带专属枚举 `EBlueprintExposedNetMode`），`LyraSystemStatics` = 7 个系统杂项工具（资产 / 重开 / 材质 / 组件）。
> 不合并的原因：UE 按职责分库、蓝图节点靠类名分组、依赖各自独立，而且源项目本来就是两个文件，复刻不能改结构。

---

## 依据清单

- 权威源 `Source\LyraGame\System\LyraActorUtilities.h:12-43` —— 枚举 + 1 个函数
- 权威源 `Source\LyraGame\System\LyraActorUtilities.cpp:3-40` —— 仅 include 自己 + `Actor.h`，实现 `SwitchOnNetMode`
- 权威源 `Source\LyraGame\System\LyraSystemStatics.h:17-49` —— 7 个函数
- 权威源 `Source\LyraGame\System\LyraSystemStatics.cpp:3-111` —— 仅 include 自己 + 7 个引擎/项目头，7 个实现
- 权威源 `Source\LyraGame\Player\LyraCheatManager.cpp:18,106` —— 唯一外部 include + 调用
- 引擎 5.6 `Runtime\Engine\Classes\Kismet\BlueprintFunctionLibrary.h:12-15` —— 函数库基类注释（子类方法必须 static、`UCLASS(Abstract, MinimalAPI)`）
- 还原工程 `Source\LyraGame\System\LyraActorUtilities.h`、`LyraSystemStatics.h` —— 同款

**相关**：`LyraActorUtilities哪里用到.md`（ActorUtilities 的使用点）、`LyraSystemStatics哪里用到.md`（SystemStatics 的使用点）