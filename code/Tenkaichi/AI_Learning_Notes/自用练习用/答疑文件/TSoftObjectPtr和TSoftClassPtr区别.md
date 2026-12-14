# TSoftObjectPtr 和 TSoftClassPtr 有什么区别

> 疑问来源：
> - `LyraSystemStatics.h:43` `static TSoftObjectPtr<UObject> GetTypedSoftObjectReferenceFromPrimaryAssetId(...)`
> - `LyraGameData.h:45` `TSoftClassPtr<UGameplayEffect> DamageGameplayEffect_SetByCaller;`
>
> **结论先行**：两个都是**软引用**——只存资产路径，不强制加载。区别只有一个：
> - `TSoftObjectPtr<T>` → 指向**一个对象实例**（`.Get()` 返回 `T*`）
> - `TSoftClassPtr<T>` → 指向**一个类**（`.Get()` 返回 `UClass*`），等价于"软版的 `TSubclassOf`"
>
> 你两处的用法正好体现了这个区别：GameData 里存的是**GE 的类**（要用它 `MakeOutgoingSpec` 生成效果），所以是 `TSoftClassPtr`；AssetManager 返回的是**通用资产**（可能是任意对象），所以是 `TSoftObjectPtr`。

---

## 一、先搞懂"软引用"是什么（两者的共同点）

### 1.1 硬引用 vs 软引用

| | 硬引用（`TObjectPtr<T>` / `TSubclassOf<T>`） | 软引用（`TSoftObjectPtr<T>` / `TSoftClassPtr<T>`） |
|---|---|---|
| 存的是什么 | 对象的**实际内存地址**（或已解析句柄） | 资产的**路径字符串**（`FSoftObjectPath`） |
| 引用时资产是否已加载 | **必须已加载**（否则是空） | **不需要加载**也能存路径 |
| 会不会强制打包该资产 | ✅ 会（硬引用 = 强依赖） | ❌ 不会自动打包（要手动管理） |
| 引擎启动时 | 一起加载 | 不加载，用到时才 `Load` |
| 适合 | 一定用得到的小资产 | 按需加载的大资产、配置表里引用的资产 |

### 1.2 引擎注释（`SoftObjectPtr.h`）

`TSoftObjectPtr`（第 111-113 行）：

> "TSoftObjectPtr 是通用 FSoftObjectPtr 的模板化包装，可以用在 UProperty 里"

`TSoftClassPtr`（第 448-450 行）：

> "TSoftClassPtr 是围绕 FSoftObjectPtr 的模板化包装，**像 TSubclassOf 一样工作**，可以用在 UProperty 里给蓝图子类用"

**关键**：两者内部都是 `FSoftObjectPtr`（存路径），只是外面套的壳不同——一个解引用成对象指针，一个解引用成类指针。

---

## 二、TSoftObjectPtr<T> —— 软的"对象指针"

### 2.1 定义与核心方法（`SoftObjectPtr.h:114-115,274-298`）

```cpp
// 通用软对象指针的模板包装，可用于 UProperty
template<class T=UObject>
struct TSoftObjectPtr
{
	// 解引用软指针
	// @return 对象没了或指针为空则返回 nullptr，否则返回有效的 UObject 指针
	T* Get() const;

	T& operator*() const { return *Get(); }
	T* operator->() const { return Get(); }

	// 同步加载（如需要）并返回这个资产指针代表的对象
	T* LoadSynchronous() const
	{
		UObject* Asset = SoftObjectPtr.LoadSynchronous();
		return Cast<T>(Asset);
	}
};
```

**核心**：`.Get()` 返回 **`T*`（对象指针）**。

### 2.2 你文件里的用法（`LyraSystemStatics.h:36-43`）

```cpp
/**
 * 返回与主资产 ID 关联的软对象引用，即使资产没加载也能工作
 */
UFUNCTION(BlueprintPure, Category = "AssetManager", meta=(DeterminesOutputType=ExpectedAssetType))
static TSoftObjectPtr<UObject> GetTypedSoftObjectReferenceFromPrimaryAssetId(
	FPrimaryAssetId PrimaryAssetId, TSubclassOf<UObject> ExpectedAssetType);
```

**为什么用 `TSoftObjectPtr<UObject>`**：这个函数只是**把主资产 ID 转成路径**（`.cpp:35` 返回 `TSoftObjectPtr<UObject>(Manager->GetPrimaryAssetPath(PrimaryAssetId))`），**根本不加载资产**。它可能是地图、DataAsset、任何对象——所以用最通用的 `UObject` 类型。

蓝图里配合 `meta=(DeterminesOutputType=ExpectedAssetType)`，返回引脚会自动变成 `TSoftObjectPtr<你期望的类型>`。

---

## 三、TSoftClassPtr<T> —— 软的"类指针"（软版 TSubclassOf）

### 3.1 定义与核心方法（`SoftObjectPtr.h:448-452,549-562,649-659`）

```cpp
/**
 * TSoftClassPtr 是围绕 FSoftObjectPtr 的模板包装，
 * 像 TSubclassOf 一样工作，可用于 UProperty 给蓝图子类用
 */
template<class TClass=UObject>
class TSoftClassPtr
{
	// 解引用软指针
	// @return 对象没了或软指针为空则返回 nullptr，否则返回有效的 UClass 指针
	FORCEINLINE UClass* Get() const
	{
		UClass* Class = dynamic_cast<UClass*>(SoftObjectPtr.Get());
		if (!Class || !Class->IsChildOf(TClass::StaticClass()))  // ★ 类型检查
		{
			return nullptr;
		}
		return Class;
	}

	// 同步加载（如需要）并返回这个类
	UClass* LoadSynchronous() const
	{
		UObject* Asset = SoftObjectPtr.LoadSynchronous();
		UClass* Class = dynamic_cast<UClass*>(Asset);
		if (!Class || !Class->IsChildOf(TClass::StaticClass()))
			return nullptr;
		return Class;
	}
};
```

**核心**：`.Get()` 返回 **`UClass*`（类指针）**，而且带类型检查 (`IsChildOf`)。

### 3.2 你文件里的用法（`LyraGameData.h:43-45`）

```cpp
// 施加伤害用的 GE；用 SetByCaller 传递伤害数值
UPROPERTY(EditDefaultsOnly, Category = "Default Gameplay Effects", meta = (DisplayName = "Damage Gameplay Effect (SetByCaller)"))
TSoftClassPtr<UGameplayEffect> DamageGameplayEffect_SetByCaller;
```

**为什么是 `TSoftClassPtr<UGameplayEffect>`**：

- GameData 是**全局配置**，在游戏启动时就被读取——但**不该为了读配置就把所有 GE 资产加载进内存**（浪费）
- 存**GE 的类路径**就够了，真正要施加伤害时再加载
- GE 是**类**（`UGameplayEffect` 的子类资产），所以用 `TSoftClassPtr` 而不是 `TSoftObjectPtr`

### 3.3 真实使用链路（`LyraHealthComponent.cpp:279-290`）

```cpp
void ULyraHealthComponent::DamageSelfDestruct(bool bFellOutOfWorld)
{
	if ((DeathState == ELyraDeathState::NotDead) && AbilitySystemComponent)
	{
		// 软类指针 → 加载成 TSubclassOf<UGameplayEffect>
		const TSubclassOf<UGameplayEffect> DamageGE =
			ULyraAssetManager::GetSubclass(ULyraGameData::Get().DamageGameplayEffect_SetByCaller);
		if (!DamageGE) { /* 报错返回 */ }

		// 用这个类创建 GE 规格并施加
		FGameplayEffectSpecHandle SpecHandle =
			AbilitySystemComponent->MakeOutgoingSpec(DamageGE, 1.0f, AbilitySystemComponent->MakeEffectContext());
		...
	}
}
```

`ULyraAssetManager::GetSubclass` 的实现（`LyraAssetManager.cpp:149-162`）：

```cpp
template<typename AssetType>
TSubclassOf<AssetType> ULyraAssetManager::GetSubclass(const TSoftClassPtr<AssetType>& AssetPointer, bool bKeepInMemory)
{
	TSubclassOf<AssetType> LoadedSubclass;
	const FSoftObjectPath& AssetPath = AssetPointer.ToSoftObjectPath();

	if (AssetPath.IsValid())
	{
		LoadedSubclass = AssetPointer.Get();                        // 已加载就直接拿
		if (!LoadedSubclass)
		{
			LoadedSubclass = Cast<UClass>(SynchronousLoadAsset(AssetPath));  // 没加载就同步加载
		}
		...
	}
	return LoadedSubclass;
}
```

**完整链路**：

```
GameData 里存路径（TSoftClassPtr，不加载）
   ↓ 用到时
AssetManager::GetSubclass → Get() 或 SynchronousLoadAsset → 加载 GE 类
   ↓
返回 TSubclassOf<UGameplayEffect>（硬引用，已加载）
   ↓
MakeOutgoingSpec(DamageGE) → 创建 GE 规格 → 施加伤害
```

---

## 四、两者对照表

| 对比项 | `TSoftObjectPtr<T>` | `TSoftClassPtr<T>` |
|---|---|---|
| 指向什么 | **对象实例** | **类（UClass）** |
| `.Get()` 返回 | `T*`（对象指针） | `UClass*`（类指针） |
| 类型检查 | 无额外检查（Cast<T>） | `IsChildOf(T::StaticClass())` |
| 相当于 | 软版 `TObjectPtr<T>` | 软版 `TSubclassOf<T>` |
| 典型用途 | 通用资产引用、按需加载的地图/纹理/DataAsset | GE 类、Ability 类、Pawn 类 |
| 加载方法 | `.LoadSynchronous()` → `T*` | `.LoadSynchronous()` → `UClass*` |
| 你文件里的例子 | `GetTypedSoftObjectReferenceFromPrimaryAssetId` 返回通用资产 | `DamageGameplayEffect_SetByCaller` 存 GE 类 |

---

## 五、怎么选（和之前答疑连起来）

| 需求 | 用什么 |
|---|---|
| 指向**已加载**的对象实例 | `TObjectPtr<T>`（硬引用） |
| 指向**已加载**的类 | `TSubclassOf<T>`（硬引用） |
| 存**可能未加载**的对象路径 | `TSoftObjectPtr<T>` |
| 存**可能未加载**的类路径 | `TSoftClassPtr<T>` |

**记忆口诀**：

```
软/硬 = 要不要强制加载
对象/类 = 指向实例还是图纸
```

四个组合：

|  | 对象 | 类 |
|---|---|---|
| **硬**（已加载） | `TObjectPtr<T>` | `TSubclassOf<T>` |
| **软**（不强制加载） | `TSoftObjectPtr<T>` | `TSoftClassPtr<T>` |

---

## 六、几个要记住的点

1. **共同点**：都是软引用，内部存**路径字符串**，不强制加载资产。
2. **唯一区别**：`TSoftObjectPtr::Get()` 返回 `T*`（对象），`TSoftClassPtr::Get()` 返回 `UClass*`（类）。
3. **`TSoftClassPtr` = 软版 `TSubclassOf`**：引擎注释明说"works like a TSubclassOf"，还带 `IsChildOf` 类型检查。
4. **你的 `DamageGameplayEffect_SetByCaller` 用软类指针**：因为 GE 是类、且不该在游戏启动时就加载所有 GE。
5. **加载时机**：`GetTypedSoftObjectReferenceFromPrimaryAssetId` 只转路径不加载；`AssetManager::GetSubclass` 用到时才 `SynchronousLoadAsset`。
6. **四象限**：硬/软 × 对象/类，四种指针各占一格。

---

## 依据清单

**你的文件**
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraSystemStatics.h:36-43`
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraGameData.h:43-45`

**Lyra 真实源码**
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\System\LyraSystemStatics.h:24-26`、`.cpp:14-35`（返回软路径不加载）
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\System\LyraGameData.h:33-35`
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\System\LyraAssetManager.h:42-48`、`.cpp:149-162`（GetSubclass 加载）
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Character\LyraHealthComponent.cpp:279-290`（使用链路）

**引擎源码（5.4，与项目关联版本一致）**
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Runtime\CoreUObject\Public\UObject\SoftObjectPtr.h`
  - 111-115 —— `TSoftObjectPtr` 定义与注释
  - 274-298 —— `Get()` / `operator->` / `LoadSynchronous()`
  - 448-452 —— `TSoftClassPtr` 定义与注释（"works like a TSubclassOf"）
  - 549-562,649-659 —— `Get()` / `LoadSynchronous()` 与 `IsChildOf` 类型检查
