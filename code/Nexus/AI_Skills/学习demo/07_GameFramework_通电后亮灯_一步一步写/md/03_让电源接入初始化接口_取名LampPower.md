# 03 · 电源向管理器报什么名字？

[学习目录](./学习目录.md) · [上一步 02](./02_给灯装上Power电源组件.md)

上一步写完，灯里的 `Power` 已经指向一个电源组件。假设灯要告诉管理器“我想等我的电源准备好”，管理器怎么知道你说的是哪个功能？

这一步先给电源一个能被查询的名字，叫 `LampPower`。

## 1. 让电源接入 UE 的初始化接口

打开 `Source/LyraGame/Tests/InitStateLamp.h`。在 `#include "Components/ActorComponent.h"` 下面添加一行，继续让 `InitStateLamp.generated.h` 留在所有 include 的最后。

```cpp
// 引入 UE 现有的初始化接口，电源将使用它登记和切换阶段。
#include "Components/GameFrameworkInitStateInterface.h"
```

找到 `class LYRAGAME_API ULampPowerComponent : public UActorComponent`，**只替换这一行**，保留它上面的 `UCLASS()` 和下面的大括号。

```cpp
// 电源仍是一个普通组件，同时接入 UE 的初始化接口。
class LYRAGAME_API ULampPowerComponent : public UActorComponent, public IGameFrameworkInitStateInterface
```

逗号左边的 `UActorComponent` 让电源能挂在灯上。右边的 `IGameFrameworkInitStateInterface` 提供后面要用的 `RegisterInitStateFeature()` 等方法。文件名以 `GameFramework` 开头，C++ 接口名以大写字母 `I` 开头。

## 2. 在电源类里声明一个方法

还在 `InitStateLamp.h`，找到**电源类**的 `GENERATED_BODY()`。在它下面、保存 `bHasPower` 的 `private:` 上面写入这段。

```cpp
public:
    // 管理器和灯都用这个名称找到电源。无入参，返回功能名。
    virtual FName GetFeatureName() const override;
```

`FName` 是返回值类型，适合用来比较名字。空括号表示调用时不用传参数。`const` 表示查询名字时不修改组件。`override` 表示重写 [UE 接口里已有的 GetFeatureName](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/GameFrameworkInitStateInterface.h#L36)，它默认会返回空名字。

## 3. 给这个方法填上答案

打开 `InitStateLamp.cpp`，找到灯构造函数末尾的 `}`，在它**外面**另起一行。

```cpp
// 接口在登记和查询时调用。无参数，返回电源的功能名。
FName ULampPowerComponent::GetFeatureName() const
{
    // 所有灯共用这个名字，管理器还会按所属 Actor 区分每一盏灯。
    static const FName NAME_ActorFeatureName(TEXT("LampPower"));
    return NAME_ActorFeatureName;
}
```

`static` 让这份名字只初始化一次，`const` 表示它不会再被改掉。以后只要调用 `Power->GetFeatureName()`，就能得到 `LampPower`。

| 名字 | 你写在哪儿 | 它代表什么 |
|---|---|---|
| `ULampPowerComponent` | 电源类的定义 | 创建什么类型的组件 |
| `Power` | 灯的成员变量 | 这盏灯自己的电源对象指针 |
| `LampPower` | 刚才的返回值 | 管理器按哪个功能名查记录 |

**写到这里，管理器还没收到登记。** 我们只是准备好了它会问到的名字。下一步才会用它。

对照 06 的 [接口和声明](../../06_GameFramework_通电后亮灯/Source/LyraGame/Tests/InitStateLamp.h#L15)、[名字的实现](../../06_GameFramework_通电后亮灯/Source/LyraGame/Tests/InitStateLamp.cpp#L32)。

---

[下一步 04 · 谁把电源登记到管理器里？](./04_电源OnRegister_向管理器登记.md)
