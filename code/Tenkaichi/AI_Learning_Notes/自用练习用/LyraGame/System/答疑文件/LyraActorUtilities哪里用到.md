# `LyraActorUtilities.h` 哪里用到

> 问题：这个头文件在项目里被谁用。
> 一句话：**C++ 里只有它自己的 `.cpp` 用**（实现 `SwitchOnNetMode`），**没有任何别的 C++ 文件 include 或调用它**。
> 它是 `UBlueprintFunctionLibrary` 子类 + `static` 函数——蓝图里**不用继承、不用实例**就能调；但蓝图层到底有没有人用，代码里证明不了。

---

## 一、文件本身是什么（快速过）

| 符号 | 位置（源项目） | 作用 |
|---|---|---|
| `EBlueprintExposedNetMode` | `.h:12-29` | 4 个枚举值：`Standalone` / `DedicatedServer` / `ListenServer` / `Client`，给蓝图用的网络模式 |
| `ULyraActorUtilities` | `.h:32-43` | 蓝图函数库类，继承 `UBlueprintFunctionLibrary` |
| `SwitchOnNetMode` | `.h:41-42` | 唯一的函数：取 Actor/Component 的网络模式，翻译成上面的枚举 |

```cpp
UFUNCTION(BlueprintCallable, Category="Lyra", meta=(WorldContext="WorldContextObject", ExpandEnumAsExecs=ReturnValue))
static EBlueprintExposedNetMode SwitchOnNetMode(const UObject* WorldContextObject);
```

**逐行解释**：

| 部分 | 解释 |
|---|---|
| `UFUNCTION(BlueprintCallable)` | 暴露给蓝图，节点列表里能搜到 |
| `Category="Lyra"` | 蓝图右键菜单里归在 `Lyra` 分类下 |
| `WorldContext="WorldContextObject"` | 蓝图节点自动隐藏这个入参，从当前蓝图取 World |
| `ExpandEnumAsExecs=ReturnValue` | 返回值展开成 4 个执行引脚（对应 4 个枚举值） |
| `static` | 静态函数，调它不需要对象实例 |

---

## 二、哪里用到（C++ 层）

在 `Source\LyraGame`、`Source\LyraEditor`、`Plugins\*` 的 `.h/.cpp/.cs` 里找 `LyraActorUtilities` / `SwitchOnNetMode` / `EBlueprintExposedNetMode`，全部命中只有：

| 文件 | 位置 | 内容 |
|---|---|---|
| `System\LyraActorUtilities.h` | `:12-29` / `:41-42` | 枚举声明 / `SwitchOnNetMode` 声明 |
| `System\LyraActorUtilities.cpp` | `:3` | `#include "LyraActorUtilities.h"` —— **唯一的 include** |
| `System\LyraActorUtilities.cpp` | `:9-40` | `SwitchOnNetMode` 实现 |

**别处**：`Source\LyraEditor`、`Source\LyraGame` 其余文件、`Plugins\*` 全部 0 命中。
还原工程 `Tenkaichi\Source` 同款——只有 `LyraActorUtilities.cpp:4` include 它（`Cosmetics\LyraCharacterPartTypes.h:28` 只是中文注释里提了一句，不算引用）。

---

## 三、为什么 C++ 里没人调用它——蓝图函数库机制

关键疑问：**没人继承 `ULyraActorUtilities`，C++ 里也没有它的变量，蓝图凭什么能调 `SwitchOnNetMode`？**

答案就在 `static` + `UBlueprintFunctionLibrary` 这两点：

### 1. `UBlueprintFunctionLibrary` 子类 = 蓝图函数库

引擎头文件 `BlueprintFunctionLibrary.h:12-15` 原话：

> This class is a base class for any function libraries exposed to blueprints. Methods in subclasses are expected to be static

- 这个类只当「函数命名空间」用，**永远不实例化**（基类本身还是 `UCLASS(Abstract)`）
- 蓝图调的是「类上的 UFunction」，不是「某个对象上的方法」——所以**不需要继承它，也不需要它的变量**

### 2. `UFUNCTION(BlueprintCallable)` = 把静态函数注册进蓝图可调用列表

```
蓝图 Graph 右键 → 搜节点名 Switch on Net Mode（Category: Lyra）
  → 拖出节点
  → 没有 Target 引脚（因为 static），只连执行线
  → 运行时蓝图字节码直接指向 ULyraActorUtilities::SwitchOnNetMode 这个 UFunction
```

### 3. `ExpandEnumAsExecs=ReturnValue` = 把返回值「翻译」成执行引脚

| | 普通节点 | 加了这个 meta 的节点 |
|---|---|---|
| 形态 | 调用完拿到一个枚举返回值 | **1 个入口 + 4 个执行引脚** |
| 怎么用 | 再自己 Branch / Switch 判断 | 执行流直接走对应分支 |
| 入参 | 要手动传 `WorldContextObject` | 被 `WorldContext` 隐藏，自动取 World |

对比一下就清楚：

| 类型 | 蓝图里 | 例子 |
|---|---|---|
| 普通成员函数 | 需要有一个目标才能调（有 Target 引脚） | `AActor::K2_GetActorLocation` |
| 函数库静态函数 | **全局工具**，搜名字直接用，不吃目标 | `UGameplayStatics::GetPlayerController`、`SwitchOnNetMode` |

> `BlueprintCallable` 只说明「节点在蓝图里能搜到」，**证明不了**蓝图里真的画了它；要确认蓝图层有没有用，光看 `.h/.cpp` 代码是看不出来的。

---

## 四、顺带记住的两点

### 1. 还原工程照抄了源项目的 bug

`.cpp:12-24` 的 `for` 循环：

```cpp
for (const UObject* TestObject = WorldContextObject; TestObject != nullptr; TestObject = TestObject->GetOuter())
{
    if (const UActorComponent* Component = Cast<const UActorComponent>(WorldContextObject))
    {
        NetMode = Component->GetNetMode();
        break;
    }
    else if (const AActor* Actor = Cast<const AActor>(WorldContextObject))
    {
        NetMode = Actor->GetNetMode();
        break;
    }
}
```

**逐行解释**：

| 段 | 解释 |
|---|---|
| `for (... TestObject ... GetOuter())` | 本意是沿 Outer 链往上爬找能拿网络模式的对象 |
| `Cast<...>(WorldContextObject)` × 2 | 两个 `Cast` 用的是 `WorldContextObject`，**不是 `TestObject`** —— 源项目原文如此 |
| 实际行为 | 每次迭代都在 Cast 同一个对象：是 Actor/Component 就第一次 break；不是就一直爬到 null 都 Cast 失败 |
| 结果 | `NetMode` 保持初始值 `NM_Standalone` 兜底 |

**源项目原文如此，一字不改。**

### 2. 为什么还要 `EBlueprintExposedNetMode` 这个枚举

引擎的 `ENetMode` 没有 `UENUM()`，蓝图看不到；所以 Lyra 复制了一份 4 值的枚举给蓝图用。`Cosmetics\LyraCharacterPartTypes.h:28` 的注释提到它（"06 号 EBlueprintExposedNetMode 同款写法"）——同款 = `UENUM()` + `enum class : uint8`。

---

## 五、一句话记住

> `LyraActorUtilities.h` 在 C++ 里**只被自己的 `.cpp` include**，没有任何 C++ 调用点；
> 它是 `UBlueprintFunctionLibrary` 子类 + `static` + `UFUNCTION(BlueprintCallable)`——蓝图里**不用继承、不用实例**，右键搜节点名就能调；
> 但蓝图层有没有人用过，代码里证明不了。

---

## 依据清单

- 引擎 5.6 `Runtime\Engine\Classes\Kismet\BlueprintFunctionLibrary.h:12-15` —— 函数库基类注释（子类方法必须 static；`UCLASS(Abstract, MinimalAPI)`）
- 权威源 `Source\LyraGame\System\LyraActorUtilities.h:12-29`、`:41-42` —— 枚举声明 + `SwitchOnNetMode` 声明
- 权威源 `Source\LyraGame\System\LyraActorUtilities.cpp:3,9-40` —— 唯一 include + 实现
- 还原工程 `Source\LyraGame\System\LyraActorUtilities.h:59-60`、`.cpp:4,13` —— 同款
- 全量扫描结果：`Source\LyraGame`、`Source\LyraEditor`、`Plugins` 中除本文件对以外 0 命中
- `Cosmetics\LyraCharacterPartTypes.h:28` —— 还原工程中文注释里提到，非引用

**相关**：`AddStack哪里触发怎么查.md`（蓝图函数库函数调用方在蓝图层这一模式）、`LyraSystemStatics哪里用到.md`（同款函数库类）