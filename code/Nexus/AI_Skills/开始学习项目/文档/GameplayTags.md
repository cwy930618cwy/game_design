# GameplayTags 常用 API

UE 5.6.1 · C++　`[入]` 表示调用方传入的值。带默认值的参数可省略。`void` 表示无返回值。本页查询接口直接返回结果，没有输出参数。

## FGameplayTag · 单个标签

`GameplayTagContainer.h` · 下文的“当前标签”指调用成员函数的那个标签。

### 按名称查询

```cpp
// 69  从已注册的标签字典查找标签。查询不会注册新标签。
static FGameplayTag RequestGameplayTag(
    const FName& TagName,         // [入] 要查找的完整标签名，包含各级名称。
    bool ErrorIfNotFound = true   // [入] 未找到时是否报告诊断。false 允许静默查找。
);
```

**返回值**　找到时返回对应的 `FGameplayTag`。未找到时返回无效标签，`IsValid()` 为 `false`。`ErrorIfNotFound` 只控制缺失诊断。

### 匹配与读取

| 接口 | 入参说明 | 返回值说明 |
| --- | --- | --- |
| `bool MatchesTag(const FGameplayTag& TagToCheck) const` · 103 | `TagToCheck` 是要匹配的条件标签。 | 当前标签与条件相同，或当前标签是条件的子孙标签时返回 `true`。反向不成立。 |
| `bool MatchesTagExact(const FGameplayTag& TagToCheck) const` · 112 | `TagToCheck` 是要精确比较的标签。 | 条件有效且完整名称相同才返回 `true`。仅有父子关系时返回 `false`。 |
| `bool IsValid() const` · 150 | 无 | 内部名称不等于 `NAME_None` 时返回 `true`。此函数不重新查询注册字典。 |
| `FName GetTagName() const` · 192 | 无 | 以 `FName` 返回当前标签的完整名称。 |
| `FString ToString() const` · 186 | 无 | 以 `FString` 返回完整名称的字符串形式。 |

## FGameplayTagContainer · 标签容器

`GameplayTagContainer.h` · **显式标签**是直接存入容器的标签。层级查询还会检查这些标签的父级。父级仅参与匹配时，不计入显式标签数量。

### 增加、移除与清空

```cpp
// 508  加入一个显式标签。无效标签会被忽略，相同标签不会重复添加。
void AddTag(
    const FGameplayTag& TagToAdd  // [入] 要加入容器的有效标签。
);

// 534  精确移除一个显式标签。实际移除返回 true，未找到返回 false。
bool RemoveTag(
    const FGameplayTag& TagToRemove,  // [入] 要移除的完整标签，仅匹配到父级时不会删除子标签。
    bool bDeferParentTags = false     // [入] false 立即重建父标签缓存，true 延后重建。
);

// 544  清空显式标签和父标签缓存。
void Reset(
    int32 Slack = 0  // [入] 清空后希望预留的元素容量。默认 0，不额外要求预留空间。
);
```

`bDeferParentTags` 为 `true` 时，父标签缓存可能暂时保留旧值。再次进行层级匹配前，可通过 `FillParentTags()` 重新计算父标签缓存。

### 存在性与数量

| 接口 | 入参说明 | 返回值说明 |
| --- | --- | --- |
| `bool HasTag(const FGameplayTag& TagToCheck) const` · 313 | `TagToCheck` 是需要满足的标签条件。 | 显式标签或其祖先包含该条件时返回 `true`。条件无效时返回 `false`。 |
| `bool HasTagExact(const FGameplayTag& TagToCheck) const` · 330 | `TagToCheck` 是要精确查找的标签。 | 只有容器显式持有该有效标签才返回 `true`。 |
| `bool HasAny(const FGameplayTagContainer& ContainerToCheck) const` · 347 | `ContainerToCheck` 是候选条件集合。 | 至少满足一项返回 `true`，支持父级匹配。传入空集合返回 `false`。 |
| `bool HasAll(const FGameplayTagContainer& ContainerToCheck) const` · 393 | `ContainerToCheck` 是全部必需条件的集合。 | 全部满足返回 `true`，支持父级匹配。传入空集合返回 `true`。 |
| `int32 Num() const` · 433 | 无 | 返回显式标签的数量。 |
| `bool IsEmpty() const` · 445 | 无 | 显式标签数量为 0 时返回 `true`。 |

## 原生标签宏

`NativeGameplayTags.h` · 宏参数 `TagName` 是 C++ 变量名，`Tag` 是注册到标签字典的完整名称字符串。宏展开为声明或定义，没有函数返回值。

| 宏签名 | 声明或定义 |
| --- | --- |
| `UE_DECLARE_GAMEPLAY_TAG_EXTERN(TagName)` · 31 | 在头文件声明外部变量 `TagName`，类型为 `FNativeGameplayTag`。 |
| `UE_DEFINE_GAMEPLAY_TAG(TagName, Tag)` · 41 | 在源文件定义同名变量，并注册 `Tag` 指定的标签。 |
| `UE_DEFINE_GAMEPLAY_TAG_STATIC(TagName, Tag)` · 46 | 在源文件定义并注册标签，变量 `TagName` 仅在当前编译单元内可见。 |

## 最简单的使用例子 · 添加并检查存活标签

假设项目已注册 `State.Alive`。

```cpp
// 从项目的标签字典中取得存活标签。
const FGameplayTag Alive = FGameplayTag::RequestGameplayTag(TEXT("State.Alive"));

// 创建一个空容器，把存活标签加进去。
FGameplayTagContainer Tags;
Tags.AddTag(Alive);

// 容器里已经有这个标签，所以 bIsAlive 为 true。
const bool bIsAlive = Tags.HasTagExact(Alive);
```
