# `UCLASS / UINTERFACE / UFUNCTION` 这些 U 系列宏的分类（举例）

> 疑问来源：`IActorIndicatorWidget.h:8-9`
> ```cpp
> // 引入 UObject 宏头文件；UCLASS / UINTERFACE / UFUNCTION 等宏定义在这里
> // ★ 源项目显式写了这一行（多数文件靠 CoreMinimal 间接带进，不单独写）
> ```
>
> **结论先行**：`ObjectMacros.h` 里这些 `U` 开头的宏，**全都是给 UHT（Unreal Header Tool）看的标记**——C++ 编译器基本把它们当空气（宏展开成空），UHT 读到它们才生成反射代码、蓝图支持、GC 信息。
>
> 按**贴在哪里、管什么**分成 4 类：

| 分类 | 宏 | 贴在什么前面 |
|---|---|---|
| ① 声明"类型" | `UCLASS` `USTRUCT` `UINTERFACE` `UENUM` | `class` / `struct` / `enum` 前面 |
| ② 声明"成员" | `UPROPERTY` `UFUNCTION` `UDELEGATE` | 成员变量 / 函数 / 委托声明前面 |
| ③ 修饰"细节" | `UMETA` `UPARAM` | 括号里或参数前面（元信息） |
| ④ UHT 生成代码占位 | `GENERATED_BODY` 系列、`VINTERFACES` | 类体内部第一行 |

---

## 一、先讲为什么：为什么 C++ 编译器"看不见"这些宏

引擎 `ObjectMacros.h:721-729`：

```cpp
// These macros wrap metadata parsed by the Unreal Header Tool, and are otherwise
// ignored when code containing them is compiled by the C++ compiler
#define UPROPERTY(...)
#define UFUNCTION(...)
#define USTRUCT(...)
#define UMETA(...)
#define UPARAM(...)
#define UENUM(...)
#define UDELEGATE(...)
```

**关键点**：这些宏定义是**空的**（`#define UPROPERTY(...)` 后面什么都没有）。C++ 编译器看到 `UPROPERTY(EditAnywhere)` 会直接展开成空白，不影响编译。

但 **UHT** 是一个独立的扫描器，它在 C++ 编译**之前**读源码文本，看到这些宏就把括号里的内容记下来，生成 `.gen.cpp` 里的反射代码。所以：

- 写 `UPROPERTY` → 编辑器面板能看到这个字段、蓝图能读、GC 能追踪
- 不写 → UHT 不认识它，它就只是个普通 C++ 成员

> 这就是你圈的那句注释的意思：`#include "UObject/ObjectMacros.h"` 把这一整套宏的定义引进来了，你才能在代码里写 `UCLASS` / `UFUNCTION` 而且不报"未识别的标识符"。

---

## 二、分类①：声明"类型"的宏 —— 四个到底有什么区别

**一句话区别：你要定义的东西是什么，就贴什么宏。** 它们不是四种技术，是同一个动作（跟 UHT 说"登记一下"）用在四种不同的东西上。

| 宏 | 贴在什么前面 | 定义出什么 | 最关键的区别 |
|---|---|---|---|
| `UCLASS` | `class` | 对象类 | **有身份**：GC 管它的生死、能被 `Cast`、能当蓝图父类、能存成资产 |
| `USTRUCT` | `struct` | 结构体 | **没身份**：按值拷贝的一包数据，贴着别人活 |
| `UINTERFACE` | `class`（U 壳） | 接口 | **要写两个类**：U 壳给反射系统，I 本体放函数，只约定"能做什么" |
| `UENUM` | `enum class` | 枚举 | 一组命名常量，让蓝图下拉框能选到 |

### 2.1 `UCLASS` vs `USTRUCT` —— 区别就在"有没有身份"

同一个工程里两个真实东西放一起看：

```cpp
// ① 结构体：一行配置，没身份，按值塞进数组
// LyraCosmeticAnimationTypes.h:25
USTRUCT(BlueprintType)
struct FLyraAnimLayerSelectionEntry { ... };

// ② 类：场景里的一个实体，有身份，能生成/销毁/Cast
// LyraTaggedActor.h:21
UCLASS()
class ALyraTaggedActor : public AActor { ... };
```

- 用 `UCLASS` → 你能 `Cast<ALyraTaggedActor>`、蓝图能继承它、GC 会追踪它、能摆到关卡里
- 用 `USTRUCT` → 只能按值复制它，不能 `Cast`、不能当蓝图父类，它只是别人身上的一个字段

**判断口诀**：这个东西需要"是某一个"吗（要生成、要销毁、要辨认是谁）？需要 → `UCLASS`；只是一组值 → `USTRUCT`。

### 2.2 `UINTERFACE` 的特殊之处 —— 只有它要写两个类

另外三个宏，贴一个声明就完事；**只有接口必须写两个类**：

```cpp
// ① U 壳：空壳，只给反射系统用 —— 你圈的 IActorIndicatorWidget.h:24-31
UINTERFACE(BlueprintType)
class UIndicatorWidgetInterface : public UInterface { GENERATED_BODY() };

// ② I 本体：真正的接口，放函数 —— 同文件 :35-52
class IIndicatorWidgetInterface { GENERATED_BODY() /* + 两个 UFUNCTION */ };
```

引擎 `ObjectMacros.h:758` 写着 `#define UINTERFACE(...) UCLASS()`——**所以 UINTERFACE 本质就是个 UCLASS**，只是多了"接口"这层意思，强制你配一个 I 类来放纯虚函数/蓝图事件。

**判断口诀**：好几个不同的类都要提供同一组函数、调用方不关心它具体是谁 → `UINTERFACE`。

### 2.3 `UENUM` —— 最简单的，只管让蓝图下拉框能选

```cpp
// LyraPerformanceStatTypes.h:18
UENUM(BlueprintType)
enum class ELyraStatDisplayMode : uint8 { Hidden, TextOnly, GraphOnly };
```

不写 `UENUM`，这个枚举在蓝图里就看不到、选不了。其余三个宏的区别（身份/拷贝/两个类）它都没有。

### 2.4 前缀也是区别（引擎约定，看名字就知道是哪类）

| 宏 | 前缀 | 例子 |
|---|---|---|
| `UCLASS` | `U` / `A`（Actor） | `ULyraGameData`、`ALyraTaggedActor` |
| `USTRUCT` | `F` | `FLyraAnimLayerSelectionEntry` |
| `UINTERFACE` | `U`（壳）/ `I`（本体） | `UIndicatorWidgetInterface` / `IIndicatorWidgetInterface` |
| `UENUM` | `E` | `ELyraStatDisplayMode` |

前缀不是语法强制，但引擎和 Lyra 全部遵守——扫一眼名字就知道它是哪一类。

**和上一份答疑的分工**：`结构体class接口什么时候用_分类举例.md` 讲的是"该选 struct / class / 接口哪一个"（选类型）；这一节讲的是"选定之后前面贴哪个宏"（贴标签）。

---

## 三、分类②：声明"成员"的宏

贴在类体内部的成员前面，告诉 UHT"这个成员要暴露给引擎"。

### 3.1 `UPROPERTY` —— 成员变量

真实例子（你圈的工程）：`Cosmetics/LyraCosmeticAnimationTypes.h:33-34`

```cpp
UPROPERTY(EditAnywhere, BlueprintReadWrite)
TSubclassOf<UAnimInstance> Layer;
```

### 3.2 `UFUNCTION` —— 成员函数

真实例子：**就在你圈的文件里** `IActorIndicatorWidget.h:44`

```cpp
UFUNCTION(BlueprintNativeEvent, Category = "Indicator")
void BindIndicator(UIndicatorDescriptor* Indicator);
```

同文件第 49 行还有一个 `UFUNCTION(BlueprintNativeEvent, ...)`。

### 3.3 `UDELEGATE` —— 委托签名

真实例子：引擎 `Engine/Classes/GameFramework/Controller.h:17` — `UDELEGATE(BlueprintAuthorityOnly)`

Lyra 里的委托声明用的是 `DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams`（`Teams/LyraTeamAgentInterface.h:24`），这系列宏本身已经自带反射标记，不需要额外写 `UDELEGATE`。

**这一组的判断标准**：你在类里声明的是**变量 / 函数 / 委托**，就用对应的宏。

---

## 四、分类③：修饰"细节"的宏

不给类型或成员做声明，而是**补充元信息**——改蓝图里的显示方式、参数传递方式。

### 4.1 `UMETA` —— 给单个值加元数据

真实例子：`Performance/LyraPerformanceStatTypes.h:91`

```cpp
Count UMETA(Hidden)
```

作用：枚举值 `Count` 在蓝图下拉列表里**隐藏**。

### 4.2 `UPARAM` —— 给函数参数加元数据

真实例子：引擎 `AnimGraphRuntime/Public/KismetAnimationLibrary.h:162`

```cpp
UPARAM(ref) FPositionHistory& History
```

作用：告诉蓝图这个参数是**引用传递**（蓝图节点上会显示成可改写的引脚）。

**这一组的判断标准**：你不是要声明新东西，只是想**改某个东西在编辑器/蓝图里的表现**，就用这类。

---

## 五、分类④：UHT 生成代码的占位宏

引擎 `ObjectMacros.h:742-748`：

```cpp
#define GENERATED_BODY_LEGACY(...) BODY_MACRO_COMBINE(CURRENT_FILE_ID,_,__LINE__,_GENERATED_BODY_LEGACY);
#define GENERATED_BODY(...) BODY_MACRO_COMBINE(CURRENT_FILE_ID,_,__LINE__,_GENERATED_BODY);

#define GENERATED_USTRUCT_BODY(...) GENERATED_BODY()
#define GENERATED_UCLASS_BODY(...) GENERATED_BODY_LEGACY()
#define GENERATED_UINTERFACE_BODY(...) GENERATED_BODY_LEGACY()
#define GENERATED_IINTERFACE_BODY(...) GENERATED_BODY_LEGACY()
```

它们贴在**类体第一行**，会被替换成 `BODY_MACRO_COMBINE` 拼出来的名字（由文件名+行号组成），最终展开成 UHT 为这个类生成的代码——构造函数声明、接口 thunk 等。

真实例子（你圈的文件）：`IActorIndicatorWidget.h:30`（U 壳）和 `:38`（I 本体）都是 `GENERATED_BODY()`。

还有 `VINTERFACES(...)`（引擎 `ObjectMacros.h:752/755`），用于声明接口实现，Lyra 里没直接用，引擎里配合旧式接口宏。

**这一组的判断标准**：只要写了 `UCLASS` / `USTRUCT` / `UINTERFACE`，类体第一行**必须**写其中一个，否则编译报"缺少 GENERATED_BODY"。

---

## 六、一眼记全的分类图

```
ObjectMacros.h 里的 U 系列宏
│
├─ ① 声明「类型」→ 决定"这是什么"
│    UCLASS / USTRUCT / UINTERFACE / UENUM
│
├─ ② 声明「成员」→ 决定"里面有什么"
│    UPROPERTY / UFUNCTION / UDELEGATE
│
├─ ③ 修饰「细节」→ 决定"怎么显示/传递"
│    UMETA / UPARAM
│
└─ ④ 生成代码占位 → 决定"UHT 生成的代码塞哪"
     GENERATED_BODY / GENERATED_USTRUCT_BODY /
     GENERATED_UCLASS_BODY / GENERATED_UINTERFACE_BODY /
     GENERATED_IINTERFACE_BODY / VINTERFACES
```

**和上一份答疑的关系**：上一份讲的是"什么时候用 struct / class / interface"（选类型）；这一份讲的是"选中之后，前面该贴哪个宏、成员该贴哪个宏"（贴标记）。

---

## 七、依据清单

**你的还原工程**
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\UI\IndicatorSystem\IActorIndicatorWidget.h:8-9` —— 疑问处（注释列出宏）
- 同文件 `:24` UINTERFACE、`:30/:38` GENERATED_BODY、`:44/:49` UFUNCTION
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraGameData.h:26-28` —— UCLASS
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Cosmetics\LyraCosmeticAnimationTypes.h:25-34` —— USTRUCT + UPROPERTY
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Performance\LyraPerformanceStatTypes.h:18,91` —— UENUM + UMETA
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\AbilitySystem\LyraTaggedActor.h:18,21,47` —— UCLASS + UPROPERTY
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Teams\LyraTeamAgentInterface.h:24` —— 动态多播委托

**引擎源码（5.6，workspace 已配置）**
- `D:\ue5\Epic Games\UE_5.6\Engine\Source\Runtime\CoreUObject\Public\UObject\ObjectMacros.h:721-729` —— 8 个空宏定义 + "wraps metadata parsed by UHT" 注释
- 同文件 `:742-748` —— GENERATED 系列
- 同文件 `:750-758` —— UCLASS / VINTERFACES / UINTERFACE（展开成 `UCLASS()`）
- `D:\ue5\Epic Games\UE_5.6\Engine\Source\Runtime\AnimGraphRuntime\Public\KismetAnimationLibrary.h:162` —— UPARAM(ref)
- `D:\ue5\Epic Games\UE_5.6\Engine\Source\Runtime\Engine\Classes\GameFramework\Controller.h:17` —— UDELEGATE

**相关答疑**
- `结构体class接口什么时候用_分类举例.md` —— 选类型：什么时候用 struct / class / interface
