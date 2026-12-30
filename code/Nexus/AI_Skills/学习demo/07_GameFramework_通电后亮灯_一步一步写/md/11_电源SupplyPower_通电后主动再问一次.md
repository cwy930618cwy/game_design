# 11 · 电源有电后，谁让它再检查一次？

[学习目录](./学习目录.md) · [上一步 10](./10_灯的BeginPlay_向管理器订阅通知.md)

电源已经能判断有没有电，灯也已经订阅了通知。现在只差有人把电送到。今天先写好**电源收到电以后要做的两件事**。

## 1. 在电源类的 public 区域声明方法

打开 `InitStateLamp.h`，回到上面的 `ULampPowerComponent`。在 `CheckDefaultInitialization() override;` 下方、`protected:` 之前加上。

```cpp
    // 一次性计时器到点后调用。无参数，无返回值。
    void SupplyPower();
```

`SupplyPower` 是我们自己写的普通 C++ 方法。第 12 步要从灯类中把这个方法交给计时器，所以把它放在 `public:`。它没有重写接口中的方法，无需 `override`。

## 2. 在 .cpp 写两行逻辑

打开 `InitStateLamp.cpp`，在灯的 `BeginPlay` 结束后、`OnPowerReady` 的注释之前加入这个方法。

```cpp
// 计时器到点后调用。无参数，无返回值。
void ULampPowerComponent::SupplyPower()
{
    // 改完条件以后，还要主动再问一次。管理器不会轮询这个变量。
    bHasPower = true;
    CheckDefaultInitialization();
}
```

第一句修改电源自己的成员。第二句调用你第 08 步写的方法。**顺序不能颠倒。** 如果先检查、后赋值，检查那一刻读到的还是 `false`。

## 3. 为什么两句都要写？

假设过一会儿有人调用了一次 `SupplyPower()`。我们把执行过程放慢。

| 执行到哪儿 | `bHasPower` | 管理器里的阶段 | 灯 |
|---|---|---|---|
| 刚进入方法 | `false` | `Spawned` | 灭 |
| 只执行完第 1 句 | `true` | `Spawned` | 灭 |
| 第 2 句检查通过，管理器记录并通知后 | `true` | `DataAvailable` | 亮 |

第 2 句会回到原来那条路。

```text
CheckDefaultInitialization()
  → ContinueInitStateChain(...)
    → CanChangeInitState(...) 再次执行 return bHasPower
      → 这次返回 true
        → 管理器更新阶段，执行灯登记的回调
          → OnPowerReady 收到通知，开灯
```

电源组件没有拿灯泡指针，也没有直接调用 `OnPowerReady`。是第 10 步登记的订阅把两边接了起来。

**现在写完还没有人调用 `SupplyPower`。** 下一步让灯安排一次两秒后的调用。

对照 [06 的 SupplyPower](../../06_GameFramework_通电后亮灯/Source/LyraGame/Tests/InitStateLamp.cpp#L111)。在 [原版 Lyra 的 OnRep_PawnData](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L100) 中，客户端收到角色数据后，也会主动调用一次 `CheckDefaultInitialization()`。

---

[下一步 12 · 谁在两秒后调用 SupplyPower？](./12_设置两秒计时器_谁来调用SupplyPower.md)
