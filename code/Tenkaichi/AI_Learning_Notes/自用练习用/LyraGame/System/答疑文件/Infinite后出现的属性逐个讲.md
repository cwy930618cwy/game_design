# 选 `Infinite` 后出现的属性，逐个讲

> 只讲一件事：把 `Duration Policy` 选成 `Infinite` 之后，你在面板上**能看到、能填的属性**，一个一个说清楚是什么、干嘛的、要不要动。
> 不扯别的。

---

## `Duration` 分类下

### 1. `Duration Policy`（持续时间策略）

- **你现在填的是**：`Infinite`
- **是什么**：决定这个 GE 施加到角色身上后，活多久
- **Infinite 的意思**：永久挂着，不手动移除就一直在
- **要动吗**：不用，这就是你选的

---

### 2. `Period`（周期）

- **是什么**：每隔多少秒，把这个 GE 重新执行一次
- **默认 0**：0 = 不周期，就是普通永久挂着
- **什么时候填**：你想做"每 2 秒掉一次血""每 5 秒回一次蓝"这种**重复触发**的效果时，填成 2、5 这样的数字
- **要动吗**：普通 buff / 状态标记不动，保持 0

**举例**：

```
Period = 0   → 永久 buff，挂上就一直生效，什么都不重复
Period = 2   → 每 2 秒触发一次（配合 Modifiers 扣血 = 持续掉血 DOT）
```

---

### 3. `Execute Periodic Effect On Application`（挂上时立刻执行一次）

- **什么时候出现**：当你把上面的 `Period` 填成 > 0 时，它才出现
- **是什么**：GE 刚挂到角色身上的那一刻，要不要立刻触发一次周期效果
- **打勾**：挂上马上触发一次，然后每隔 Period 秒触发
- **不打勾**：等第一个 Period 秒过去才第一次触发
- **要动吗**：做 DOT 时通常**打勾**（一挂上就掉第一次血）

**举例**：Period=2 + 打勾 → 挂上立刻扣血，之后每 2 秒扣一次。

---

### 4. `Periodic Inhibition Policy`（周期被抑制后的处理）

- **什么时候出现**：同样，`Period > 0` 时才出现
- **是什么**：如果这个 GE 的周期效果中途被"压制"了（比如角色暂时免疫），压制解除后怎么处理接下来的周期
- **三个选项**：
  - `Never Reset`：不重置，压制多久就跳过多久，按原节奏继续
  - `Reset Period`：重置，压制解除后重新等一个完整周期才触发
  - `Execute And Reset Period`：立刻触发一次，然后重置周期
- **要动吗**：绝大多数情况**默认即可**，这是很边界的情况

---

## 一句话总结这几个的关系

```
Duration Policy = Infinite   （永久挂着）
  └─ Period = 0              （不重复，普通永久 buff）
       └─ Period > 0 时，下面两个才出现：
            ├─ Execute Periodic Effect On Application  （挂上是否立刻触发一次）
            └─ Periodic Inhibition Policy             （周期被压制后怎么办）
```

**普通情况（永久 buff / 状态标记）**：只填 `Duration Policy = Infinite`，`Period` 保持 0，后面两个根本不出现，完事。

**做持续掉血（DOT）**：`Period` 填 2，`Execute Periodic Effect On Application` 打勾，剩下默认。

---

## 依据清单

- 引擎 5.6 `GameplayEffect.h:2225-2243` —— `DurationPolicy` / `Period` / `bExecutePeriodicEffectOnApplication` / `PeriodicInhibitionPolicy` 字段
- 引擎 5.6 `GameplayEffect.h:711-721` —— `EGameplayEffectPeriodInhibitionRemovedPolicy` 三个枚举值
- 引擎 5.6 `GameplayEffectDetails.cpp:54-60` —— `Period > 0` 时显示后两个字段

**相关**：`选Infinite后GE面板属性都是干嘛的.md`（其他分类的属性）、`GE的DurationPolicy三个选项讲清楚.md`（为什么选 Infinite）
