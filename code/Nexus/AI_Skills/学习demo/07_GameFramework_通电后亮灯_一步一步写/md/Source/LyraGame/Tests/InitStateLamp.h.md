# InitStateLamp.h · 每次写在哪里

[从空文件开始](../../../00_从这里开始_先写出AInitStateLamp.md) · [第 01 步](../../../01_先创建一盏关着的灯.md) · [第 02 步](../../../02_给灯装上Power电源组件.md)

你手写的头文件在 `07_GameFramework_通电后亮灯_一步一步写/Source/LyraGame/Tests/InitStateLamp.h`。这里是分步对照页。

## 第 00 步结束时

只需要一个头文件。`AInitStateLamp` 是文件里面的类名。最后两行应该是 `GENERATED_BODY()` 和 `};`。这时没有成员变量，也没有你自己声明的构造函数。

## 第 01 步结束时

```text
InitStateLamp.h
├── 所有 include，最后一个是 InitStateLamp.generated.h
├── class UPointLightComponent;                  前置声明
└── AInitStateLamp : public AActor               定义灯类
    ├── public      AInitStateLamp()             构造函数声明
    └── private     Light                        点光源指针
```

## 第 02 步结束时

```text
InitStateLamp.h
├── 所有 include，增加 Components/ActorComponent.h
├── class UPointLightComponent;
├── ULampPowerComponent : public UActorComponent
│   └── private     bHasPower                    初始值为 false
└── AInitStateLamp : public AActor
    ├── public      AInitStateLamp()
    └── private
        ├── Power                                电源指针
        └── Light                                点光源指针
```

头文件里只有一个灯类，`Power` 和 `Light` 都放在它里面。第 02 步添加的电源类单独定义在灯类上面。

[看这两个指针在哪里赋值](./InitStateLamp.cpp.md)

## 第 03～13 步 · 最终声明的位置

先看类名，再找 `public:`、`protected:` 或 `private:`。成员右边的数字表示教程编号。方法名后省略了参数，写代码时请打开对应课程。

```text
ULampPowerComponent    继承 UActorComponent 和 IGameFrameworkInitStateInterface
├── public
│   ├── GetFeatureName              03
│   ├── CanChangeInitState          05 声明，07 只改实现
│   ├── CheckDefaultInitialization  08
│   └── SupplyPower                 11
├── protected
│   ├── OnRegister                  04
│   ├── BeginPlay                   06
│   └── EndPlay                     13
└── private
    └── bHasPower                   02

AInitStateLamp         继承 AActor
├── public
│   └── AInitStateLamp              01 构造函数
├── protected
│   ├── BeginPlay                   10
│   └── EndPlay                     13
└── private
    ├── OnPowerReady                09
    ├── Power                       02
    ├── Light                       01
    ├── PowerChangedHandle          10
    └── PowerTimer                  12
```

上面两个类各自保留一份 `UCLASS()` 和 `GENERATED_BODY()`。整个头文件只需要一个 `InitStateLamp.generated.h`，放在所有 include 的最后。

| 什么时候添加 | 头文件里的 include |
|---|---|
| 00 | `CoreMinimal.h`、`GameFramework/Actor.h` 和 `InitStateLamp.generated.h` |
| 02 | `Components/ActorComponent.h` |
| 03 | `Components/GameFrameworkInitStateInterface.h` |
| 12 | `Engine/TimerHandle.h` |

[对照 06 完整头文件](../../../../../06_GameFramework_通电后亮灯/Source/LyraGame/Tests/InitStateLamp.h) · [学习目录](../../../学习目录.md)
