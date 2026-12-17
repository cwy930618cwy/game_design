# 什么时候用结构体、什么时候用 class、什么时候用接口（分类举例）

> 疑问来源：`LyraCosmeticAnimationTypes.h:25-40`
> ```cpp
> USTRUCT(BlueprintType)
> struct FLyraAnimLayerSelectionEntry
> {
> 	GENERATED_BODY()
> 	UPROPERTY(EditAnywhere, BlueprintReadWrite)
> 	TSubclassOf<UAnimInstance> Layer;
> 	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(Categories="Cosmetic"))
> 	FGameplayTagContainer RequiredTags;
> };
> ```
>
> **结论先行**：三者不是"哪个更好"，而是**要装的东西性质不同**：
>
> | 你要定义的东西 | 用什么 | 前缀 / 宏 |
> |---|---|---|
> | **一组数据**（配置、参数、一条规则），会被复制、塞进数组、在编辑器里内联展开 | **结构体** | `F` + `USTRUCT` |
> | **一个"活"的对象**（有身份、有生命周期、要被 GC 管、蓝图能引用、能单独存成资产） | **类** | `U`/`A` + `UCLASS` |
> | **一份"能力约定"**（不同类都要提供同一组函数，调用方不关心它是谁） | **接口** | `I` + `UINTERFACE`（U/I 双类） |
> | **一次调用期间的临时帮手**，引擎完全不需要知道它存在 | **纯 C++ 类** | `F` + 无宏 |
>
> 你圈的那段用 `struct`，是因为它只是**一条配置记录**——"什么标签 → 用哪个动画层"，没有任何"对象身份"。

---

## 一、先讲为什么：为什么 UE 里要分这几种

**先看问题场景**：角色要按身上的 Cosmetic 标签挑动画层。

1. 策划要在编辑器里填一张表：每行写"需要哪些标签"+"满足后用哪个动画层"。
2. 这张表要塞进武器资产里，跟着资产一起存盘。
3. 运行时代码要遍历这张表，挑出匹配的那一行。

这里每一行**只是数据**：没有谁要"生成"它、没有生命周期、不需要被 `Cast`、不需要单独存成一个 `.uasset`。它只是**某个对象里的一行配置**。

→ 这种"贴着别人活的一段数据"，就是 `struct` 的活。

反过来，如果定义一个"角色"：它要被生成到场景里、有生死、组件挂在它身上、蓝图要引用它、网络要复制它。**这种有身份的东西**才是 `class`（准确说是 `UCLASS`）。

再反过来：伤害计算想知道"来源打几折"，来源可能是枪、技能、陷阱——它们继承链完全不同，但都要回答同一个问题。**这种"跨继承链的统一约定"**就是接口。

> 🔑 一句话比喻：
> - **struct = 一张表格的一行**（数据、按值拷贝、贴着别人存在）
> - **class = 一个活着的演员**（有身份、有生死、引擎认识它）
> - **接口 = 一份技能证书**（不管你是谁，有证就能干这活）

---

## 二、第一类：结构体 `struct`（你圈的那个）

### 2.1 识别特征

```cpp
USTRUCT(BlueprintType)          // ① 反射宏：引擎才知道这个结构体的存在
struct FLyraAnimLayerSelectionEntry   // ② F 前缀 + struct 关键字
{
	GENERATED_BODY()            // ③ UHT 样板代码
	UPROPERTY(...) ...;          // ④ 字段用 UPROPERTY，编辑器/蓝图可见
};
```

### 2.2 真实例子（都在 `LyraCosmeticAnimationTypes.h`）

| 名字 | 行号 | 装了什么 |
|---|---|---|
| `FLyraAnimLayerSelectionEntry` | 27-40 | **一条规则**：动画层 `Layer` + 条件 `RequiredTags` |
| `FLyraAnimLayerSelectionSet` | 45-61 | **一整张表**：`TArray<...Entry> LayerRules` + 兜底 `DefaultLayer` + 一个选择函数 |
| `FLyraAnimBodyStyleSelectionEntry` | 68-81 | **一条体型规则**：网格体 `Mesh` + 条件 `RequiredTags` |
| `FLyraAnimBodyStyleSelectionSet` | 86-107 | 体型规则表 + 兜底网格 + 强制物理资产 |

另一个例子 `InteractionOption.h:22-97` 的 `FInteractionOption`（一次交互的全部信息：目标、文本、技能、UI 类），它甚至有 `operator==` / `!=` / `<` 三个运算符重载 —— **说明结构体不是"只能装数据"，也能带方法**。

### 2.3 为什么这里必须是 struct（回扣你的疑问）

拿你圈的 `FLyraAnimLayerSelectionEntry` 逐条看：

| 证据 | 行号 | 说明 |
|---|---|---|
| 被塞进 `TArray<FLyraAnimLayerSelectionEntry> LayerRules` | `LyraCosmeticAnimationTypes.h:53` | 数组元素是**按值存储**的，天生适合 struct；UObject 只能放指针 |
| 作为 `EquippedAnimSet` 的一个字段内联显示 | `LyraWeaponInstance.h:45-46`（真实 Lyra） | 编辑器里展开成一行行配置，不需要单独资产 |
| 全文没人 `Cast<FLyraAnimLayerSelectionEntry>` | —— | 它没有"身份"，没人需要认出"是哪一条规则对象" |
| 字段只有两个：`TSubclassOf` + `FGameplayTagContainer` | 34、39 | 纯描述性数据，没有行为状态机 |

**如果改成 UCLASS 会怎样**：你得 `NewObject` 创建它、持有指针、操心 GC、在内容浏览器里存成一个个资产——为了一行配置，杀鸡用牛刀。

### 2.4 什么时候用 struct（判断清单）

满足任意多条就该用 struct：

- [ ] 它描述的是**一条数据 / 一份配置 / 一组参数**
- [ ] 它会被**按值复制**或作为数组元素（`TArray<FXxx>`）
- [ ] 它是别的类的**一个字段**，不独立存在
- [ ] 编辑器里希望**内联展开**（点开父属性就看到它的子字段）
- [ ] 不需要"这是哪一个实例"的身份概念
- [ ] 不涉及网络复制/GC 生命周期（自己不持有需要独立追踪的 UObject）

> ⚠️ 结构体里放 UObject 指针是允许的（`Layer`、`Mesh` 都是），但**GC 追踪靠的是外层那个 UObject 的 UPROPERTY 链**，不是结构体自己。所以外层字段必须写 `UPROPERTY`。

---

## 三、第二类：类 `class`（UCLASS 对象）

### 3.1 识别特征

```cpp
UCLASS(BlueprintType, Const, ...)     // ① 反射宏
class ULyraGameData : public UPrimaryDataAsset   // ② U 前缀（Actor 用 A 前缀）
{
	GENERATED_BODY()
	UPROPERTY(...) ...;
	UFUNCTION(...) ...;               // ③ 可以有函数、继承、虚函数
};
```

### 3.2 真实例子

| 名字 | 文件:行号 | 为什么是 class |
|---|---|---|
| `ULyraGameData : UPrimaryDataAsset` | `LyraGameData.h:26-54` | 是**一个资产**，要单独存成 `.uasset`，编辑器里能创建、选择、被 AssetManager 加载 |
| `ALyraTaggedActor : AActor` | `LyraTaggedActor.h:18-49` | 是**场景里的一个 Actor**，会被 Spawn/Destroy，有变换、组件、生命周期 |
| `FInteractionOptionBuilder` | `IInteractableTarget.h:26-56` | ⚠️ 特例：`F` 前缀、**没有 UCLASS** —— 纯 C++ 临时帮手，只活在一次 `GatherInteractionOptions` 调用期间，引擎不需要知道它 |

### 3.3 什么时候用 class

- [ ] 它需要**被生成 / 销毁**，有明确生命周期（Actor、Component）
- [ ] 它需要**独立的身份**：能被 `Cast`、能被指针引用、能被 `FindObject` 找到
- [ ] 它要**单独存成一个资产**（DataAsset、Blueprint 类）
- [ ] 它要**参与引擎系统**：GC、网络复制、定时器、组件树、蓝图继承
- [ ] 它需要**虚函数多态**和**继承体系**

反例对照——同样是"标签"，为什么一个是 struct 一个是 class：

```
FLyraAnimLayerSelectionEntry::RequiredTags   ← struct 里的一个字段（数据）
ALyraTaggedActor                              ← 场景里的一个 Actor（活对象）
```
前者是"规则里的一串标签"，后者是"一个带标签的东西"。**数据 vs 对象**，这就是分界线。

---

## 四、第三类：接口 `interface`（UINTERFACE 双类）

### 4.1 识别特征：UE 接口永远是两个类

```cpp
UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class UInteractableTarget : public UInterface   // U 壳：空壳，给 UHT 用
{
	GENERATED_BODY()
};

class IInteractableTarget                        // I 本体：真正的接口，放虚函数
{
	GENERATED_BODY()
public:
	virtual void GatherInteractionOptions(...) = 0;   // 纯虚：必须实现
	virtual void CustomizeInteractionEventData(...) { } // 有体：可选重写
};
```

> U/I 双类的完整解释见同目录 `UINTERFACE双类是什么谁用了它.md`，这里只讲**什么时候用接口**。

### 4.2 真实例子（Lyra 里 5 个接口）

| 接口 | 文件 | 回答什么问题 |
|---|---|---|
| `IInteractableTarget` | `IInteractableTarget.h:61-89` | "你能提供哪些交互选项？" |
| `IInteractionInstigator` | `IInteractionInstigator.h:22` | "谁发起的交互？" |
| `ILyraTeamAgentInterface` | `LyraTeamAgentInterface.h:44-74` | "你属于哪个队？队伍变了广播一下" |
| `ILyraCameraAssistInterface` | `LyraCameraAssistInterface.h:19` | "相机要不要避开你？" |
| `ILyraAbilitySourceInterface` | `LyraAbilitySourceInterface.h:27` | "作为伤害来源，距离/材质打几折？" |

### 4.3 什么时候用接口（核心判据）

**判据：调用方只想问"你能不能干这件事"，不想知道"你是什么类"。**

看 `LyraTaggedActor.h:21` 这个真实例子：

```cpp
class ALyraTaggedActor : public AActor, public IGameplayTagAssetInterface
```

它主基类是 `AActor`，同时又实现了 `IGameplayTagAssetInterface`。为什么不用继承？因为**带标签的东西不止 Actor**：技能、属性、GE 上下文都可能带标签，它们的基类各不相同。用接口，查询方只需：

```cpp
if (IGameplayTagAssetInterface* Tags = Cast<IGameplayTagAssetInterface>(Obj))
{
	Tags->GetOwnedGameplayTags(OutTags);   // 只问"你有标签吗"，不关心你是谁
}
```

**如果不用接口**：就得 `if (Actor) ... else if (Ability) ... else if (...) ...`，每加一种新类型都要回来改一遍——这就是接口要消灭的东西。

### 4.4 接口 vs 父类，怎么选

| 问题 | 选什么 |
|---|---|
| "Is-A" 关系，且共享实现（所有武器都是 Weapon） | **父类** |
| "Can-Do" 关系，跨不同继承链（Actor 和 Ability 都能带标签） | **接口** |
| 只需要一个静态工具函数（如 `ULyraSystemStatics`） | **静态函数库 class**，都不是 |

---

## 五、一眼判定流程图

```
要定义的这个东西，本质是什么？
│
├─ 只是「一段数据 / 一条配置 / 一组参数」
│    ├─ 要塞进 TArray、按值拷贝、编辑器内联展开 → ★ struct（USTRUCT + F 前缀）
│    └─ 只是函数内一次性的临时帮手、引擎不用知道 → ★ 纯 C++ class（F 前缀、无宏）
│
├─ 是「一个活的对象」
│    ├─ 场景里的实体 → ★ A 前缀 class（UCLASS + AActor 派生）
│    ├─ 资产 / 组件 / 数据容器 → ★ U 前缀 class（UCLASS + UObject 派生）
│    └─ 静态工具函数集合 → ★ U 前缀 class（UBlueprintFunctionLibrary）
│
└─ 是「一份能力约定」：不同类都要提供同一组函数
     └─ ★ 接口（UINTERFACE 双类，I 前缀写虚函数）
```

---

## 六、四个放一起对照（同一份源码里的四种形态）

| 写法 | 真实名字 | 文件:行号 | 本质 |
|---|---|---|---|
| `USTRUCT` + `struct F` | `FLyraAnimLayerSelectionEntry` | `LyraCosmeticAnimationTypes.h:27-40` | 一条动画层选择**规则**（数据） |
| `UCLASS` + `class U` | `ULyraGameData` | `LyraGameData.h:28-54` | 一个全局游戏数据**资产**（对象） |
| `UCLASS` + `class A` | `ALyraTaggedActor` | `LyraTaggedActor.h:21-49` | 场景里一个带标签的 **Actor**（对象） |
| `UINTERFACE` + `class I` | `IInteractableTarget` | `IInteractableTarget.h:71-89` | "能被交互"这份**能力约定** |
| 纯 C++ `class F`（无宏） | `FInteractionOptionBuilder` | `IInteractableTarget.h:26-56` | 一次调用期间的**临时帮手** |

---

## 七、你圈的那段，一句话回答

> `FLyraAnimLayerSelectionEntry` 用 `struct`，是因为它**只是一行配置数据**（标签条件 → 动画层），要被按值塞进 `TArray`、要在编辑器里内联填表；它不需要身份、不需要生命周期、不需要被 `Cast`。
>
> 如果它要变成"场景里能被生成、能被蓝图持有、能被销毁的活物"，才轮到 `class`；如果它要表达"任何东西只要能回答这个问题就行"，才轮到 `interface`。

---

## 依据清单

**你的还原工程**
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Cosmetics\LyraCosmeticAnimationTypes.h:25-107` —— 疑问处 + 四个 USTRUCT
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Interaction\InteractionOption.h:22-97` —— 带运算符重载的 USTRUCT
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Interaction\IInteractableTarget.h:26-89` —— 纯 C++ class + UINTERFACE 双类
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraGameData.h:26-54` —— UCLASS 数据资产
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\AbilitySystem\LyraTaggedActor.h:18-49` —— UCLASS Actor + 实现接口
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Teams\LyraTeamAgentInterface.h:44-74` —— 接口 + 静态函数

**真实 Lyra**
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Weapons\LyraWeaponInstance.h:45-46` —— `FLyraAnimLayerSelectionSet` 作为 UPROPERTY 字段

**相关答疑**
- `UINTERFACE双类是什么谁用了它.md` —— 接口的 U/I 双类机制与完整调用链
- `什么时候用UPROPERTY举例.md` —— 字段为什么要写 UPROPERTY
