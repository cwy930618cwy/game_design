# 02 · 在同一盏灯里加上电源 Power

[学习目录](./学习目录.md)

[上一步 · 安装点光源](./01_先创建一盏关着的灯.md) · [从头开始](./00_从这里开始_先写出AInitStateLamp.md)

打开 `Source/LyraGame/Tests/InitStateLamp.cpp`。上一步的构造函数里有一句 `Light->SetVisibility(false);`，说明灯已经装了点光源。今天给它加一个记录供电情况的组件。

```text
AInitStateLamp  整盏灯
    ├── Light  → 点光源，负责照明
    └── Power  → 电源，记住有没有电
                    └── bHasPower = false
```

今天继续写原来的两个文件，不用新建文件。

## 1. 头文件顶部，加一个 include

打开 `InitStateLamp.h`，在 `#include "CoreMinimal.h"` 下方加一行。让 `InitStateLamp.generated.h` 继续留在所有 include 的最后。

```cpp
// 引入普通组件的父类。电源只需要记住有没有电。
#include "Components/ActorComponent.h"
```

## 2. 在灯类外面，定义电源类

找到 `class UPointLightComponent;`，在它下面、灯类原来的 `UCLASS()` 上面插入下面这一整段。

```cpp
// 定义电源组件。它不需要单独的位置或朝向。
UCLASS()
class LYRAGAME_API ULampPowerComponent : public UActorComponent
{
    // 接入 UE 为电源类生成的代码。
    GENERATED_BODY()

private:
    // 每个电源各记一份供电情况，默认没电。
    bool bHasPower = false;
};
```

这次你自己定义了一个新类型 `ULampPowerComponent`。它和上一课 UE 自带的 `UPointLightComponent` 一样，都可以用来创建组件。

电源的 `};` 结束后，下方依然是你在第 00 步写的 `AInitStateLamp`。两个类在同一个文件里，各自有一对大括号。

## 3. 在灯类里面，加一个变量保存电源

往下找到 `class LYRAGAME_API AInitStateLamp : public AActor`。在**这个类的** `private:` 下方、保存 `Light` 的注释上面加三行。

```cpp
// 保存这盏灯的电源组件，由灯的构造函数赋值。
UPROPERTY(VisibleAnywhere, Category = "Lamp")
TObjectPtr<ULampPowerComponent> Power;
```

`Power` 能让灯找到自己的电源。`bHasPower` 是电源里面的布尔变量，用来记录有没有电。它们分别属于两个类。

## 4. 在灯的构造函数里，创建电源

打开 `InitStateLamp.cpp`。在 `Light->SetVisibility(false);` 下面，构造函数末尾的 `}` 上面，写入下面这句。

```cpp
// 为这盏灯创建名叫 Power 的电源组件，把返回的指针保存到 Power。
Power = CreateDefaultSubobject<ULampPowerComponent>(TEXT("Power"));
```

传进去的 `TEXT("Power")` 是组件名字，尖括号里的类型是第 2 小节自己定义的。返回的组件指针交给第 3 小节声明的变量。

**已经装好了电源，为什么灯还是关着？** 电源里的 `bHasPower` 还是 `false`。而且目前还没有任何代码根据它去开灯。接下来才轮到组件管理器。

[对照两个类各自的位置](./Source/LyraGame/Tests/InitStateLamp.h.md) · [对照构造函数](./Source/LyraGame/Tests/InitStateLamp.cpp.md)

---

[下一步 03 · 电源向管理器报什么名字？](./03_让电源接入初始化接口_取名LampPower.md)
