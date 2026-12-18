# S06 逐文件 05：`LyraPawnData.h/.cpp`

> 文件：`Source\LyraGame\Character\LyraPawnData.h`（52 行）+ `.cpp`（14 行）

---

## 这个文件就干一件事

**一张"这个英雄出厂配什么"的配置表：生成哪个 Pawn 类、给哪些能力集、用哪套输入、用哪个相机。**

换英雄不用改代码，新建一个数据资产在编辑器里勾五个字段就行。

---

## 代码（核心就 3 块）

**① 一张表五个字段**：

```cpp
UCLASS(BlueprintType, Const, Meta = (DisplayName = "Lyra Pawn Data", ...))
class LYRAGAME_API ULyraPawnData : public UPrimaryDataAsset   // ★ 带 LYRAGAME_API
{
    GENERATED_BODY()

    ULyraPawnData(const FObjectInitializer& ObjectInitializer);   // 带参构造

    TSubclassOf<APawn> PawnClass;              // 生成哪个 Pawn 类
    TArray<TObjectPtr<ULyraAbilitySet>> AbilitySets;   // 哪些能力集
    TObjectPtr<ULyraAbilityTagRelationshipMapping> TagRelationshipMapping;
    TObjectPtr<ULyraInputConfig> InputConfig;          // 哪套输入
    TSubclassOf<ULyraCameraMode> DefaultCameraMode;    // 哪个相机模式
};
```

**② 六个前置声明（第 9~14 行）**：`APawn` / `ULyraAbilitySet` / `ULyraAbilityTagRelationshipMapping` / `ULyraCameraMode` / `ULyraInputConfig` / `UObject`——全是模板参数，只需要类型名，所以不用 `#include`。

**③ `.cpp` 构造函数只置空 3 个（第 10~12 行）**：

```cpp
ULyraPawnData::ULyraPawnData(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)      // 带参构造要把初始化器交给父类
{
    PawnClass = nullptr;
    InputConfig = nullptr;
    DefaultCameraMode = nullptr;
}
```

`AbilitySets` 是 `TArray`（默认就是空数组），`TagRelationshipMapping` 是 `TObjectPtr`（默认就是空指针），所以不写。

---

## 最简单的例子（这个文件怎么用）

```cpp
// 拿到这个英雄的配置表
const ULyraPawnData* Data = ...;

// ① 生成时问它用哪个类
UClass* PawnClass = Data->PawnClass;

// ② 发能力时拿它的能力集
for (const ULyraAbilitySet* Set : Data->AbilitySets)
{
    // 交给 ASC 授予能力
}
```

**没这个文件**：想换英雄就得改 C++ 成员，重新编译——策划完全插不上手。

---

## 这个文件教的知识点

| 知识点 | 在这文件里体现在哪 |
|---|---|
| `LYRAGAME_API` | 第 23 行——模块导出宏，前 4 个文件都没有，别漏 |
| `TSubclassOf` vs `TObjectPtr` | 第 35/51 行是「类」，第 39/43/47 行是「对象指针」 |
| `TArray<TObjectPtr<T>>` | 第 39 行——数组 + UE5 对象指针，GC 能追踪每个元素 |
| 带 `ObjectInitializer` 的构造函数 | 第 29 行——`Super(ObjectInitializer)` 沿继承链上传初始化器 |
| 六个前置声明 | 第 9~14 行——模板参数只需类型名，省掉 `#include` |
| 三个 `public:` 分组 | 第 27/31 行——构造函数一组、数据一组（原样保留两个） |
| `.cpp` 只有 3 个 `= nullptr` | 第 10~12 行——不是 5 个，不要补全 |
| Category 嵌套 `"Lyra\|Pawn"` | 第 34/38/42/46/50 行——竖线是分组嵌套语法 |

---

## 一句话记住

> **这个文件 = 英雄的出厂规格表**：五个字段写死「生成谁、给什么能力、用什么输入、用什么相机」，换英雄换一张表，不动代码。

---

**下一个**：06 `LyraActorUtilities.h/.cpp`（Actor 工具函数集）