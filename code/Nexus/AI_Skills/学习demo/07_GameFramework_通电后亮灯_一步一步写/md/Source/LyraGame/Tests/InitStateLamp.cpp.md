# InitStateLamp.cpp · 构造函数里每一行的来历

[第 00 步](../../../00_从这里开始_先写出AInitStateLamp.md) · [第 01 步](../../../01_先创建一盏关着的灯.md) · [第 02 步](../../../02_给灯装上Power电源组件.md)

**第 00 步没有这个文件。** 到第 01 步才在 `Source/LyraGame/Tests` 里新建 `InitStateLamp.cpp`，和 `InitStateLamp.h` 放在一起。

## 第 01 步结束时，构造函数里有四句

| 顺序 | 代码里的方法 | 它拿到什么，完成什么 |
|---|---|---|
| 1 | `CreateDefaultSubobject<UPointLightComponent>` | 传入名字 `Light`，返回点光源指针，保存到灯类的 `Light` 变量。 |
| 2 | `SetRootComponent` | 把上面创建的点光源设为根组件，返回是否成功。 |
| 3 | `SetMobility` | 传入 `Movable`，让光源支持动态变化，无返回值。 |
| 4 | `SetVisibility` | 传入 `false`，先关灯，无返回值。 |

## 第 02 步结束时，构造函数里多了第五句

第五句使用 `CreateDefaultSubobject<ULampPowerComponent>` 创建电源。组件名为 `Power`，返回的指针保存到灯类的 `Power` 变量。

```text
UE 构造一盏灯
    └── AInitStateLamp::AInitStateLamp()
        ├── 第 1～4 句   创建点光源，先关灯
        └── 第 5 句     创建电源，初始没电
```

[回头文件看 Light、Power 和 bHasPower 分别属于谁](./InitStateLamp.h.md)

## 第 03～13 步 · 实现文件最终怎么排

下面按 06 完整版的**文件顺序**列出。点课程编号回到手写位置。方法运行的先后顺序请看 [第 14 步](../../../14_从开局到亮灯_完整调用图与返回值.md)。

| `::` 左边是谁 | `::` 右边的方法 | 哪一步写 |
|---|---|---|
| `AInitStateLamp` | `AInitStateLamp` 构造函数 | [01](../../../01_先创建一盏关着的灯.md) 创建点光源，[02](../../../02_给灯装上Power电源组件.md) 新增电源 |
| `ULampPowerComponent` | `OnRegister` | [04](../../../04_电源OnRegister_向管理器登记.md) 登记功能 |
| `ULampPowerComponent` | `GetFeatureName` | [03](../../../03_让电源接入初始化接口_取名LampPower.md) 返回 `LampPower` |
| `ULampPowerComponent` | `BeginPlay` | [06](../../../06_电源BeginPlay_谁发起第一次检查.md) 进入 Spawned，[08](../../../08_把两个阶段连起来_开局为什么停住.md) 追加一次检查 |
| `ULampPowerComponent` | `CheckDefaultInitialization` | [08](../../../08_把两个阶段连起来_开局为什么停住.md) 沿两个阶段推进 |
| `ULampPowerComponent` | `CanChangeInitState` | [05](../../../05_第一次写CanChangeInitState_能进入Spawned吗.md) 写第一条规则，[07](../../../07_补上第二个判断_现在有电吗.md) 补第二条 |
| `AInitStateLamp` | `BeginPlay` | [10](../../../10_灯的BeginPlay_向管理器订阅通知.md) 订阅，[12](../../../12_设置两秒计时器_谁来调用SupplyPower.md) 在订阅后安排计时 |
| `ULampPowerComponent` | `SupplyPower` | [11](../../../11_电源SupplyPower_通电后主动再问一次.md) 改成有电并重新检查 |
| `AInitStateLamp` | `OnPowerReady` | [09](../../../09_灯收到通知要做什么_OnPowerReady.md) 打开点光源 |
| `AInitStateLamp` | `EndPlay` | [13](../../../13_离场清理_停止计时取消监听和注销电源.md) 清除计时器和订阅 |
| `ULampPowerComponent` | `EndPlay` | [13](../../../13_离场清理_停止计时取消监听和注销电源.md) 注销电源记录 |

**最容易重复写的三处。** 第 07 步是在电源的判断方法里加一个 `if`。第 08 步是在电源的 `BeginPlay` 里加一句调用。第 12 步是在灯的 `BeginPlay` 里加一句计时。这三处都要回到已有的方法里写。

`.cpp` 顶部依次用到了自己的头文件、组件管理器、状态变化参数、点光源、Lyra 标签和计时器。可以对照 [06 的 include 列表](../../../../../06_GameFramework_通电后亮灯/Source/LyraGame/Tests/InitStateLamp.cpp#L1)。

[完整实现](../../../../../06_GameFramework_通电后亮灯/Source/LyraGame/Tests/InitStateLamp.cpp) · [学习目录](../../../学习目录.md)
