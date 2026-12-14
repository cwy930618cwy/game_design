# TSubclassOf / TArray / TObjectPtr 都长啥样、有什么区别

> 疑问来源：`LyraPawnData.h:49-68`
> ```cpp
> TSubclassOf<APawn> PawnClass;
> TArray<TObjectPtr<ULyraAbilitySet>> AbilitySets;
> TObjectPtr<ULyraAbilityTagRelationshipMapping> TagRelationshipMapping;
> TObjectPtr<ULyraInputConfig> InputConfig;
> TSubclassOf<ULyraCameraMode> DefaultCameraMode;
> ```
>
> **结论先行**：三个都是 UE 的**模板容器类型**，装的东西不一样：
> - `TSubclassOf<T>` = 装**一个类**（不是对象）——"要生成哪个类"
> - `TObjectPtr<T>` = 装**一个对象指针**——"指向哪个资产/对象"
> - `TArray<E>` = 装**一串 E**——"多个 E 排成列表"
>
> 它们可以**嵌套**：`TArray<TObjectPtr<ULyraAbilitySet>>` = "一串指向能力集资产的指针"。

---

## 一、一眼看懂：三个类型分别装什么

| 类型 | 装的是什么 | 你文件里的例子 | 中文意思 |
|---|---|---|---|
| `TSubclassOf<APawn>` | 一个 **UClass**（类的引用） | `PawnClass` | "要生成哪个 Pawn 类" |
| `TObjectPtr<ULyraInputConfig>` | 一个 **UObject 实例指针** | `InputConfig` | "指向那份输入配置资产" |
| `TArray<TObjectPtr<ULyraAbilitySet>>` | **多个**对象指针组成的数组 | `AbilitySets` | "一组能力集资产" |

**类比**：

| 类型 | 生活类比 |
|---|---|
| `TSubclassOf<APawn>` | **图纸**（"照这个图纸造一个 Pawn"） |
| `TObjectPtr<ULyraInputConfig>` | **一张具体的图纸文件**（已经造好的资产） |
| `TArray<...>` | **一摞**（多个图纸/文件排在一起） |

---

## 二、TSubclassOf<T> —— 装"类"，不是"对象"

### 2.1 引擎定义（`SubclassOf.h:25-30`）

```cpp
/**
 * 模板：让 UClass 类型能类型安全地传递
 */
template <typename T>
class TSubclassOf
{
private:
	UClass* Class;   // 内部就是一个 UClass 指针
	...
};
```

**本质**：内部就一个 `UClass*`，外面套了一层**类型检查**。

### 2.2 类型安全体现在哪（`SubclassOf.h:108-134`）

```cpp
// 解引用回 UClass*，做运行时类型检查
FORCEINLINE UClass* operator*() const
{
	if (!Class || !Class->IsChildOf(T::StaticClass()))   // ★ 检查是不是 T 的子类
	{
		return nullptr;   // 不是就返回空
	}
	return Class;
}

FORCEINLINE UClass* Get() const { return **this; }
FORCEINLINE UClass* operator->() const { return **this; }
FORCEINLINE operator UClass*() const { return **this; }   // 隐式转 UClass*
```

关键在 `Class->IsChildOf(T::StaticClass())`：**确保你塞进来的类必须是 `T` 或其子类**。

你的 `TSubclassOf<APawn> PawnClass` 就只能填 `APawn` 的子类（如 `ALyraCharacter`），填 `AActor` 或 `ULyraInputConfig` 不允许。

### 2.3 实际怎么用（Lyra 真实代码）

`LyraGameMode.cpp:333-339`：

```cpp
if (const ULyraPawnData* PawnData = GetPawnDataForController(InController))
{
	if (PawnData->PawnClass)               // 检查有没有配
	{
		return PawnData->PawnClass;        // 直接当 UClass* 用
	}
}
```

GameMode 拿到这个"类"，然后 `SpawnActor` 生成它。**注意**：拿到的是类，不是已经存在的对象。

---

## 三、TObjectPtr<T> —— 装"对象指针"

### 3.1 引擎定义（`ObjectPtr.h:420-441`）

```cpp
/**
 * TObjectPtr 是一个语义加强的指针：
 * 它存储的是被引用对象的地址，或在编辑器构建里存储对象句柄表中的索引
 * （用来表示尚未加载的对象）。
 * 它的序列化方式与 UObject 裸指针完全相同。
 * 解析后，它参与垃圾回收的方式也与 UObject 裸指针完全相同。
 *
 * 它用于自动替换裸指针，以支持高级的 cook 期依赖追踪和编辑器期懒加载。
 */
template <typename T>
struct TObjectPtr
{
	static_assert(..., "TObjectPtr<T> can only be used with types derived from UObject");
	// 内部是 FObjectPtr（一个句柄）
	...
};
```

**本质**：UE5 用来**替代裸指针 `T*`** 的新类型。功能上等价于 `T*`，但多了两个能力：

| 能力 | 说明 |
|---|---|
| **Cook 期依赖追踪** | 打包时能分析"这个资产引用了谁"，正确决定打包范围 |
| **编辑器懒加载** | 编辑器里可以只存句柄，用到时才加载对象 |

**静态断言**：`TObjectPtr<T>` 的 `T` 必须是 UObject 派生类——`TObjectPtr<int>` 直接编译失败（`ObjectPtr.h:438`）。

### 3.2 为什么 UE5 要用它替代 `T*`

|  | `T*`（裸指针） | `TObjectPtr<T>` |
|---|---|---|
| 运行时行为 | 一样 | 一样（解析后就是 T*） |
| GC 参与 | 一样 | 一样 |
| 序列化 | 一样 | 一样 |
| Cook 依赖分析 | 看不出来 | **能追踪** |
| 编辑器懒加载 | 不支持 | **支持** |

UE5 官方推出了自动替换工具（`UnrealObjectPtrTool`，注释 `:427` 提到），把老代码里的 `UObject*` 批量换成 `TObjectPtr<UObject>`。

### 3.3 实际怎么用（Lyra 真实代码）

`LyraHeroComponent.cpp:247-253`：

```cpp
if (const ULyraPawnData* PawnData = PawnExtComp->GetPawnData<ULyraPawnData>())
{
	if (const ULyraInputConfig* InputConfig = PawnData->InputConfig)   // 隐式转成 const ULyraInputConfig*
	{
		for (const FInputMappingContextAndPriority& Mapping : DefaultInputMappings)
		...
```

`PawnData->InputConfig` 是 `TObjectPtr<ULyraInputConfig>`，但用起来**和普通指针一样**——`if (指针)` 判空、箭头访问成员都支持（靠 `operator T*` 或 `operator->`）。

---

## 四、TArray<E> —— 装一串 E

### 4.1 引擎定义（`Array.h:362-370`）

```cpp
// 动态数组模板
template<typename InElementType, typename InAllocatorType>
class TArray
{
public:
	typedef InElementType ElementType;      // 元素类型
	typedef InAllocatorType AllocatorType;  // 内存分配器
	...
};
```

**本质**：UE 版的 `std::vector`——一段连续内存，可以增删元素、自动扩容。

### 4.2 嵌套：`TArray<TObjectPtr<ULyraAbilitySet>>`

拆开看：

```
TArray<  TObjectPtr<ULyraAbilitySet>  >
   │            │            │
   │            │            └─ 元素指向的对象类型：能力集
   │            └─ 每个元素是一个"对象指针"
   └─ 这是一串（数组）
```

**中文**：一串指向 `ULyraAbilitySet` 资产的指针。

### 4.3 实际怎么用（Lyra 真实代码）

`LyraPlayerState.cpp:203-206`：

```cpp
// 遍历数组，每个元素都是 TObjectPtr<ULyraAbilitySet>
for (const ULyraAbilitySet* AbilitySet : PawnData->AbilitySets)
{
	if (AbilitySet)   // 判空
	{
		// 用这个能力集授予能力
	}
}
```

范围 for 循环里元素类型写 `const ULyraAbilitySet*` 就行——`TObjectPtr` 自动转换成裸指针。

---

## 五、三者对照表

| 对比项 | `TSubclassOf<T>` | `TObjectPtr<T>` | `TArray<E>` |
|---|---|---|---|
| 装什么 | **类**（UClass） | **对象指针**（实例） | **一串 E** |
| 内部本质 | `UClass*` + 类型检查 | 对象句柄（语义等同 T*） | 连续内存数组 |
| 能装几个 | 1 个类 | 1 个对象 | 多个 |
| 典型用途 | 要生成哪个类、用哪个模式类 | 指向配置资产、引用对象 | 列表、集合 |
| 空值判断 | `if (PawnClass)` | `if (InputConfig)` | `Arr.Num() > 0` / `!Arr.IsEmpty()` |
| 类型安全 | ✅ 限定必须是 T 的子类 | ✅ 限定必须是 UObject 派生类 | 由元素类型 E 决定 |
| 能嵌套吗 | 少见 | 常见（`TArray<TObjectPtr<T>>`） | 能（`TArray<TArray<int>>`） |
| UE5 新特性 | 一直有 | **UE5 新替代裸指针** | 一直有 |

---

## 六、为什么这三个字段用不同类型（结合你的文件）

| 字段 | 类型 | 为什么这么选 |
|---|---|---|
| `PawnClass` | `TSubclassOf<APawn>` | GameMode 要**生成一个新的 Pawn**——需要"类"当图纸，而不是已有的对象 |
| `AbilitySets` | `TArray<TObjectPtr<ULyraAbilitySet>>` | 要**多个**已存在的能力集资产（每个都是配好的 DataAsset）——数组 + 对象指针 |
| `TagRelationshipMapping` | `TObjectPtr<ULyraAbilityTagRelationshipMapping>` | 指向**一个**已配好的映射资产 |
| `InputConfig` | `TObjectPtr<ULyraInputConfig>` | 指向**一个**已配好的输入配置资产 |
| `DefaultCameraMode` | `TSubclassOf<ULyraCameraMode>` | 相机模式是**要创建的类**（CameraMode 是运行时实例化的），所以用类引用 |

**判断方法**：

```
要的是"照着它造一个新的" → TSubclassOf（类）
要的是"用现成的那个资产" → TObjectPtr（对象指针）
要的是"多个"           → 外面套 TArray
```

---

## 七、普通 C++ 对照（帮你理解）

如果你熟悉标准 C++，可以这样对应：

| UE 类型 | 标准 C++ 近似 | 差异 |
|---|---|---|
| `TObjectPtr<T>` | `T*` | 多了 Cook 追踪、编辑器懒加载、GC 元数据 |
| `TSubclassOf<T>` | 没有直接对应（类似 `std::type_index` + 类型约束） | UE 反射系统专属 |
| `TArray<E>` | `std::vector<E>` | 多了 UE 序列化、反射、GC 支持 |

---

## 八、几个要记住的点

1. **`TSubclassOf<T>` 装类不装对象**：内部是 `UClass*`，限定必须是 T 的子类；用于"生成哪个类"。
2. **`TObjectPtr<T>` 是 UE5 的新指针**：等价于 `T*`，但支持 Cook 依赖追踪和编辑器懒加载；T 必须是 UObject 派生类。
3. **`TArray<E>` 是一串 E**：可以嵌套其他类型。
4. **嵌套读法从里到外**：`TArray<TObjectPtr<ULyraAbilitySet>>` = 一串指向能力集资产的指针。
5. **用起来和普通 C++ 几乎一样**：判空、箭头访问、范围 for 都能用（隐式转换）。
6. **选择标准**：要"造新的"用 `TSubclassOf`；要"用现成的"用 `TObjectPtr`；要"多个"套 `TArray`。

---

## 依据清单

**你的文件**
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Character\LyraPawnData.h:49-68`（疑问处）

**Lyra 真实源码**
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Character\LyraPawnData.h:35-53`
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\GameModes\LyraGameMode.cpp:333-339`（PawnClass 用法）
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Character\LyraHeroComponent.cpp:247-253`（InputConfig 用法）
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Player\LyraPlayerState.cpp:203-206`（AbilitySets 用法）

**引擎源码（5.4，与项目关联版本一致）**
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Runtime\CoreUObject\Public\Templates\SubclassOf.h:25-30,45-134` —— `TSubclassOf` 定义、类型检查、`operator*`/`Get`
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Runtime\CoreUObject\Public\UObject\ObjectPtr.h:420-441` —— `TObjectPtr` 定义、注释、静态断言
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Runtime\Core\Public\Containers\Array.h:362-370` —— `TArray` 定义
