# 为什么 Demo 类要继承 AActor

> 记录时间：2026-12-22
> 对应代码：`GameplayTagsDemoActor.h:8-9`
> `UCLASS()` / `class NEXUS_API AGameplayTagsDemoActor : public AActor`

## 一、先澄清一个误解

**GameplayTag（标签）本身没有继承任何东西。**

`FGameplayTag` 是一个普通 C++ 结构体，它就代表一个名字（比如 `State.Alive`），跟 Actor 没有任何继承关系。

继承 `AActor` 的是 **DemoActor 这个类**——它只是个"壳"，作用是把标签演示代码装进去、让代码能在游戏里跑起来。

两者的关系可以这样理解：

```text
FGameplayTag（标签，数据）     →  被装进 FGameplayTagContainer（背包）
AGameplayTagsDemoActor（壳）   →  提供运行环境，在 BeginPlay 里演示上面的背包
```

标签是"货"，Actor 是"运货的车"。车跟货没有血缘关系。

## 二、为什么要"继承"——UE 的规矩

在 UE 里，你想让一段 C++ 代码具备下面这些能力，就必须继承自某个 UE 的类：

- 被编辑器识别、能拖进关卡
- 有生命周期函数（如 `BeginPlay`）自动被调用
- 被反射系统管理（能用 `UCLASS()`、`UPROPERTY`）

UE 所有这类对象的老祖宗是 `UObject`，但你一般不会直接继承它，而是继承它的某个"专用子类"。`AActor` 就是最适合"放进关卡里跑逻辑"的那个子类。

## 三、为什么选 AActor，而不是别的

| 候选 | 能不能放进关卡 | 自带什么 | 适不适合这个 demo |
| --- | --- | --- | --- |
| `AActor` | 能 | 位置、生命周期、网络、Tick 开关 | **最合适**，刚好够用 |
| `ACharacter` | 能 | 胶囊体、移动组件、骨骼网格、跳跃…… | 太重，demo 用不到 |
| `APawn` | 能 | 可被玩家/AI 控制 | 用不到控制 |
| `UObject` | **不能**直接放关卡 | 只有反射和 GC | 没有 BeginPlay，跑不了 |
| `UActorComponent` | 不能独立放关卡 | 要挂在 Actor 身上 | 需要宿主，更麻烦 |

结论：**`AActor` 是"能放进关卡、能自动跑 BeginPlay"的最轻量选择**。

## 四、AActor 具体给了我们什么

继承 `AActor` 后，demo 免费获得：

1. **能放进关卡**：编译后可以在内容浏览器里找到类，拖进地图
2. **生命周期**：`BeginPlay()` 在游戏开始时被引擎自动调用——demo 逻辑就写在这里
3. **构造时机**：`AGameplayTagsDemoActor()` 在对象创建时调用，我们在里面关掉了 Tick
4. **Transform**：有位置/旋转/缩放，能在场景里摆放（虽然 demo 不关心）
5. **反射支持**：配合 `UCLASS()` 和 `GENERATED_BODY()`，编辑器能识别

如果换成继承 `UObject`，以上 1、2、3、4 全没了——`BeginPlay` 不会被调用，日志永远不会打印。

## 五、为什么不直接用 ACharacter

`ACharacter` 是 `AActor` 的"加强版"，专为可操控角色设计，自带：

- `UCapsuleComponent`（碰撞胶囊）
- `UCharacterMovementComponent`（移动）
- `USkeletalMeshComponent`（骨骼模型）
- 跳跃、蹲伏等逻辑

我们这个 demo 只是想在游戏开始时打印几行日志，完全不需要移动和模型。继承 `ACharacter` 等于"为了送一封信去买了一辆卡车"——能到，但浪费。

**什么时候该用 ACharacter**：做玩家角色、NPC、需要移动和碰撞的物体时。

## 六、那标签到底存在哪

在这个 demo 里，标签存在 `BeginPlay` 函数内部的局部变量 `FGameplayTagContainer MyTags` 中：

```cpp
void AGameplayTagsDemoActor::BeginPlay()
{
    Super::BeginPlay();
    FGameplayTagContainer MyTags;   // 局部变量，函数结束就没了
    MyTags.AddTag(TAG_State_Alive);
    ...
}
```

注意：这个容器是**局部变量**，Actor 只是提供"运行这段代码的地方"，并不持有标签。

如果想让标签真正成为 Actor 的状态（比如角色身上一直带着"中毒"标签），应该把容器做成 `UPROPERTY` 成员变量：

```cpp
UPROPERTY()
FGameplayTagContainer OwnedTags;
```

这样标签就归 Actor 所有，可以被查询、复制、保存——那才是 GAS 里常见的用法。

## 七、一句话总结

- **标签（`FGameplayTag`）不继承任何东西**，它是纯数据
- **DemoActor 继承 `AActor`**，是因为 AActor 是"能放进关卡、能自动跑 BeginPlay"的最轻量载体
- 选 AActor 不选 ACharacter，是因为 demo 不需要角色的移动/碰撞/模型
- Actor 只是"壳"，标签是"货"；想让货真正属于壳，就把容器做成 `UPROPERTY` 成员变量

---

*本文件记录的是 2026-12-22 的概念答疑。*
