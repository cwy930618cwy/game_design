# UPROPERTY 成员变量和普通成员变量有什么区别、为什么还要 .gen.cpp

> 疑问来源：`PhysicalMaterialWithTags.h:38-41`
> ```cpp
> // 本物理材质的标签容器；游戏代码用它判断「这是什么材质」
> // 可在编辑器任意处编辑，蓝图只读
> UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=PhysicalProperties)
> FGameplayTagContainer Tags;
> ```
> 你说："这不就是定义了一个参数吗？为什么还要写 .gen.cpp？"
>
> **结论先行**：**如果去掉 `UPROPERTY()`，它就是普通 C++ 成员，什么都不用加，也不用 .gen.cpp。** 正因为加了 `UPROPERTY()`，它变成了"**引擎能看见的反射属性**"——编辑器能显示、蓝图能读、存档能保存、GC 能追踪。这些能力需要额外的 C++ 代码，那些代码就是 `.gen.cpp` 生成的。

---

## 一、你说得对：去掉 UPROPERTY 就只是普通成员

### 1.1 普通成员写法（不需要任何 UE 机制）

```cpp
class UPhysicalMaterialWithTags : public UPhysicalMaterial
{
public:
	// 普通 C++ 成员，就是一块内存，编译器自己管
	FGameplayTagContainer Tags;
};
```

这样写：

| 能力 | 有没有 |
|---|---|
| C++ 里能读写 `Tags` | ✅ 能 |
| 需要 `.gen.cpp` | ❌ 不需要 |
| 编辑器里能看到/编辑 | ❌ 不能 |
| 蓝图能读 | ❌ 不能 |
| 存盘/读盘自动保存 | ❌ 不能 |
| GC 知道它引用了对象 | ❌ 不知道 |

**关键事实**：`UPROPERTY()` 这个宏本身在 C++ 编译器眼里是**空的**（`ObjectMacros.h:708-710`）：

```csharp
// 这些宏包裹的是给 UnrealHeaderTool 解析的元数据，
// 在 C++ 编译器编译时会被忽略
#define UPROPERTY(...)
#define UFUNCTION(...)
#define UCLASS(...)
```

**编译器直接把 `UPROPERTY(EditAnywhere, ...)` 这一行删掉**，只剩 `FGameplayTagContainer Tags;`。所以从纯 C++ 角度看，你写的确实是"定义了一个参数"。

---

## 二、那 UPROPERTY 到底多做了什么

### 2.1 它给 UHT 下了一条命令

`UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=PhysicalProperties)` 不是给编译器看的，是给 **UHT（UnrealHeaderTool）** 看的。UHT 读到它，就知道：

> "这个 `Tags` 成员要变成反射属性，标记为可在编辑器任意处编辑、蓝图只读、归类到 PhysicalProperties。"

于是 UHT 在 `.gen.cpp` 里**自动生成一段"描述这个属性"的 C++ 代码**。

### 2.2 真实例子：看 UHT 为 UPROPERTY 成员生成了什么

你工程里有现成的生成文件 `Plugins\GameSettings\Intermediate\...\UHT\GameSetting.gen.cpp:390-395`。它的头文件里有个普通 UPROPERTY 成员 `LocalPlayer`，UHT 生成的是：

```cpp
// UHT 生成的属性描述对象
const UECodeGen_Private::FObjectPropertyParams
Z_Construct_UClass_UGameSetting_Statics::NewProp_LocalPlayer =
{
	"LocalPlayer",                                    // 属性名（字符串）
	nullptr,
	(EPropertyFlags)0x0124080000002000,               // 属性标志（EditAnywhere/BlueprintReadOnly 等）
	UECodeGen_Private::EPropertyGenFlags::Object,     // 属性类型（对象指针）
	RF_Public | RF_Transient | RF_MarkAsNative,       // 反射标志
	nullptr, nullptr,
	1,
	STRUCT_OFFSET(UGameSetting, LocalPlayer),         // ★ 属性在类内存里的字节偏移
	Z_Construct_UClass_ULocalPlayer_NoRegister,       // 属性类型信息的构造函数
	METADATA_PARAMS(...)
};

// 把所有属性的描述串成列表
const UECodeGen_Private::FPropertyParamsBase* const
Z_Construct_UClass_UGameSetting_Statics::PropPointers[] =
{
	&...NewProp_LocalPlayer,
	&...NewProp_SettingParent,
	...
};
```

**这就是 `UPROPERTY` 换来的一堆代码**：一个描述对象 + 一个列表，告诉引擎：

| 生成的字段 | 干什么 |
|---|---|
| `"LocalPlayer"` | 属性叫什么名字（编辑器显示用） |
| `EPropertyFlags` | 有什么权限（能不能编辑、蓝图能不能读） |
| `EPropertyGenFlags::Object` | 是什么类型 |
| `STRUCT_OFFSET(...)` | **在对象内存里的第几个字节**（引擎靠它读写值） |
| `Z_Construct_UClass_...` | 类型信息从哪拿 |

**没有这段代码，引擎根本不知道 `Tags` 这个成员存在**——它只是一块普通内存。

### 2.3 换成你的 `Tags`，UHT 会生成类似的东西

```cpp
// UHT 会为你的 Tags 生成（伪代码，展示原理）
const UECodeGen_Private::FPropertyParams ...NewProp_Tags =
{
	"Tags",                                           // 名字
	(EPropertyFlags)EditAnywhere | BlueprintReadOnly, // 你写的那两个标记
	EPropertyGenFlags::Struct,                        // FGameplayTagContainer 是结构体
	STRUCT_OFFSET(UPhysicalMaterialWithTags, Tags),   // Tags 在对象里的偏移
	Z_Construct_UScriptStruct_FGameplayTagContainer,  // 类型信息
	...
};
```

**你写一行 `UPROPERTY(...)`，UHT 帮你写这么一大坨。**

---

## 三、为什么需要"偏移"（STRUCT_OFFSET）

这是最核心的一点，解释了为什么光有 C++ 成员不够。

```
一个 UPhysicalMaterialWithTags 对象在内存里长这样：

地址 0x0000  ┌─────────────────────┐
             │ UObject 基类数据     │  （很多字段）
             ├─────────────────────┤
             │ UPhysicalMaterial   │  （物理材质数据）
             │ ...                 │
             ├─────────────────────┤
             │ Tags  ← 在第 0x??   │  ← 引擎必须知道这个偏移
             │ （FGameplayTagContainer）│    才能找到并读写它
             └─────────────────────┘
```

C++ 编译器知道 `Tags` 在哪（编译期算好），但**引擎是运行时的**——它拿到一个 `UObject*`，不知道具体是什么类，怎么找到 `Tags`？

**答案**：靠 UHT 生成的 `STRUCT_OFFSET(UPhysicalMaterialWithTags, Tags)`——这个数字记在反射数据里，引擎运行时查表就知道"哦，Tags 在这个对象的第 N 个字节"。

编辑器面板里显示 `Tags` 这一栏、蓝图里读到它、存档时保存它，全靠这个偏移。

---

## 四、完整因果链（回答你的问题）

```
你写：UPROPERTY(EditAnywhere, BlueprintReadOnly, ...) FGameplayTagContainer Tags;
   ↓
① C++ 编译器：把 UPROPERTY(...) 当空宏删掉，只看到普通成员
   ↓
② UHT（先于 C++ 编译运行）：看到 UPROPERTY，生成：
   - Tags 的属性描述对象（名字/类型/标志/内存偏移）
   - 加入类的属性列表
   - 都在 PhysicalMaterialWithTags.gen.cpp 里
   ↓
③ 你在 .cpp 写 #include UE_INLINE_GENERATED_CPP_BY_NAME(PhysicalMaterialWithTags)
   → 把 ② 生成的代码接进编译
   ↓
④ 引擎启动时：读这些反射数据，注册 UPhysicalMaterialWithTags 类和它的 Tags 属性
   ↓
⑤ 结果：
   - 编辑器里能看到 Tags 并编辑       ← EditAnywhere
   - 蓝图里能读 Tags                  ← BlueprintReadOnly
   - 存档能自动保存                   ← UPROPERTY 默认
   - GC 知道 Tags 里引用的对象        ← UPROPERTY 默认
```

**所以不是"定义参数就要 .gen.cpp"，而是"你用 UPROPERTY 让这个参数有了超能力，超能力的实现代码在 .gen.cpp"。**

---

## 五、写 vs 不写 UPROPERTY 对照

```cpp
// 写法 A：普通成员（不要 .gen.cpp，也没有编辑器/蓝图能力）
FGameplayTagContainer Tags;

// 写法 B：反射属性（要 .gen.cpp，换来一堆引擎能力）
UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=PhysicalProperties)
FGameplayTagContainer Tags;
```

| 对比项 | 写法 A（普通成员） | 写法 B（UPROPERTY） |
|---|---|---|
| C++ 里读写 | ✅ | ✅ |
| 代码行数 | 1 行 | 2 行（宏 + 成员） |
| 需要 .gen.cpp | ❌ 不需要 | ✅ 需要（UHT 生成属性描述） |
| 编辑器里显示 | ❌ | ✅（EditAnywhere） |
| 蓝图里读 | ❌ | ✅（BlueprintReadOnly） |
| 自动序列化/存档 | ❌ | ✅ |
| GC 追踪 | ❌ | ✅ |
| 运行时按名字找属性 | ❌ | ✅ |

---

## 六、几个要记住的点

1. **你说得对**：单看 C++，`UPROPERTY` 成员就是"定义了一个参数"；`UPROPERTY()` 宏本身是空的（`ObjectMacros.h:710`）。
2. **区别在 UHT**：`UPROPERTY` 是给 UHT 看的标记，让它生成"属性描述代码"（名字/类型/标志/**内存偏移**）。
3. **`.gen.cpp` 装的就是这些描述代码**：真实样本 `GameSetting.gen.cpp:390-395` 可以看到 `FObjectPropertyParams` + `STRUCT_OFFSET`。
4. **为什么必须生成**：C++ 编译器知道成员偏移，但引擎运行时不知道；UHT 把偏移写进反射数据，引擎查表才能读写。
5. **普通成员不需要 .gen.cpp**：如果你只在 C++ 内部用 `Tags`，去掉 `UPROPERTY` 就什么都不用加。
6. **这行的价值**：用一行 `UPROPERTY(...)` 换来编辑器、蓝图、存档、GC 四大能力——代价就是 UHT 生成 + include .gen.cpp。

---

## 依据清单

**你的文件**
- `E:\ue5\game_design\code\Tenkaichi\AI_Learning_Notes\自用练习用\LyraGame\Physics\PhysicalMaterialWithTags.h:38-41`（疑问处）
- 同目录 `PhysicalMaterialWithTags.cpp:6-8`（include .gen.cpp）

**引擎真实生成代码（你工程里就有）**
- `E:\ue5\game_design\code\Tenkaichi\Plugins\GameSettings\Intermediate\Build\Win64\UnrealEditor\Inc\GameSettings\UHT\GameSetting.gen.cpp:390-395` —— UPROPERTY 成员生成的属性描述对象与 `STRUCT_OFFSET`

**引擎源码（5.4，与项目关联版本一致）**
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Runtime\CoreUObject\Public\UObject\ObjectMacros.h:708-715` —— `UPROPERTY` 等宏为空
- `ObjectMacros.h:1766-1781` —— `GENERATED_BODY` 里的 `StaticClass`/`GetPrivateStaticClass`
