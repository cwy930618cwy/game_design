# JS 视角：为什么 UE5 的"方法"都要挂在类上

> 记录时间：2026-12-22
> 你的困惑：①UE5 为什么没有"方法"？②为什么要继承 AActor 而不是别的？③我不想放蓝图。
> 说明：文中的"蓝湖"按上下文理解为"蓝图"。

## 一、先纠正一个误解：UE5 有方法，你一直在写

你之前那个 C++ demo 里：

```cpp
void AGameplayTagsDemoActor::BeginPlay()   // ← 这就是方法
{
    Super::BeginPlay();
    FGameplayTagContainer MyTags;
    MyTags.AddTag(TAG_State_Alive);         // ← 这也是方法调用
    ...
}
```

`BeginPlay()` 是方法，`AddTag()` 是方法调用。你一直在写方法，只是它们**写在类里面**，不像 JS 那样能单独写 `function addTag(){}`。

所以真正的问题不是"UE5 有没有方法"，而是：

> **为什么 UE5 的方法必须写在类里，不能像 JS 那样独立存在？**

## 二、根本区别：谁调用你的函数

这是最关键的一点，用 JS 对比：

### JS 世界（你主动调用）

```javascript
// 你写函数
function addTag(tags, tag) {
    tags.push(tag);
}

// 你决定什么时候调用
const tags = [];
addTag(tags, 'State.Alive');   // ← 你主动调
```

**你写函数，你调用**。函数想放哪放哪，想什么时候调就什么时候调。

### UE 世界（引擎调用你）

```cpp
void AGameplayTagsDemoActor::BeginPlay()   // 你写函数
{
    // ...
}

// 你没有调用 BeginPlay —— 引擎在游戏开始时自动调用它
```

**你写函数，引擎决定什么时候调用**。

这就是核心差异，术语叫"控制反转"（Inversion of Control）：

- JS：你的代码是主动方，你调函数
- UE：引擎是主动方，引擎调你的函数

## 三、为什么"引擎调用你"就必须有类

引擎想调用你的函数，它得先的认识这个函数。怎么认识？

引擎维护着一张"对象表"，表里记录了所有它管理的对象，以及这些对象有哪些函数。游戏开始时，引擎遍历这张表，对每个对象说："该跑 BeginPlay 了"。

```text
引擎的对象表：
┌──────────────────────────┐
│ Actor 实例 A             │
│   ├─ BeginPlay()  ← 引擎调用它
│   └─ Tick()
│ Actor 实例 B             │
│   ├─ BeginPlay()  ← 引擎调用它
│   └─ ...
└──────────────────────────┘
```

如果你写个独立函数 `void addTag(){}`，它**不在这张表里**。引擎根本不知道它存在，永远不会调用它。

想让引擎认识你的函数，就必须：

1. 把函数挂在一个**引擎认识的对象**上（UObject 派生类）
2. 用 `UFUNCTION()` 标记它（告诉 UE 的反射系统"这个函数要登记"）

这就是为什么方法必须写在类里——**不是 C++ 不允许独立函数，而是引擎不认识独立函数**。

## 四、那 C++ 到底能不能写独立函数

能！完全可以：

```cpp
// 普通 C++ 自由函数，合法，能编译
static void AddTagToContainer(FGameplayTagContainer& Container, FGameplayTag Tag)
{
    Container.AddTag(Tag);
}
```

这个函数在 C++ 里能正常调用，和 JS 的 function 一样自由。

但它的局限是：

| 能力 | 独立 C++ 函数 | 类里的 UFUNCTION |
| --- | --- | --- |
| C++ 里调用 | 能 | 能 |
| 引擎自动调用（BeginPlay） | **不能** | 能 |
| 蓝图里调用 | **不能** | 能 |
| 编辑器识别 | **不能** | 能 |
| 网络复制 | **不能** | 能 |
| 序列化/GC 管理 | **不能** | 能 |

所以：

- 纯 C++ 逻辑 → 独立函数随便写
- 要跟引擎/编辑器/蓝图打交道 → 必须挂到 UObject 类上，用 UFUNCTION

## 五、为什么偏偏是 AActor，不是别的

你问"为什么继承 AActor 而不是别的东西"。答案还是那句：**看你想让引擎怎么对待它**。

UE 里所有能被引擎管理的对象都继承自 `UObject`，但 `UObject` 有很多子类，各管一摊：

| 基类 | 引擎怎么用 | 典型场景 |
| --- | --- | --- |
| `UObject` | 纯数据容器，被引擎 GC 管理 | 配置、DataAsset |
| `AActor` | **能放进关卡，有生命周期** | 场景物体、逻辑载体 |
| `APawn` | 能被控制器操纵 | 玩家、NPC |
| `ACharacter` | 带移动/碰撞的角色 | 玩家角色 |
| `UActorComponent` | 挂在 Actor 上的功能模块 | 血条、武器 |
| `UUserWidget` | 能显示 UI、接收点击 | 界面 |

你的 demo 需求是："游戏开始后自动跑一段代码，打印日志"。

要满足这个需求，对象必须：

1. **能放进关卡**（否则游戏里不存在它）
2. **有 BeginPlay 生命周期**（否则引擎不知道何时调你的代码）

同时满足这两条的最小选择就是 `AActor`。

- 选 `UObject`：引擎不会给它 BeginPlay，代码不跑
- 选 `ACharacter`：满足需求，但附带一堆你用不到的移动/碰撞/模型
- 选 `UActorComponent`：不能单独放进关卡，得先有个 Actor

**AActor 是"刚好够用"的最小载体。**

## 六、你不想放蓝图——完全可以

这点要明确：**你完全可以不用蓝图，纯 C++ 写。**

前面那个 `GameplayTagsDemoActor` 就是纯 C++，没碰蓝图。流程是：

1. 写 `.h` / `.cpp`（继承 AActor）
2. 编译
3. 把编译出来的类拖进关卡
4. Play → 引擎调用 BeginPlay → 日志打印

蓝图只是"创建对象的另一种方式"，不是必须的：

| 方式 | 怎么造对象 | 适合谁 |
| --- | --- | --- |
| 纯 C++ | 写 class，编译 | 喜欢写代码的人（你） |
| 蓝图 | 可视化拖拽、连线 | 想快速看效果、做 UI 的人 |

你之前说"我要有按钮可以点"，按钮是 UI，所以教程推荐了蓝图 Widget——因为可视化做 UI 最直观。但如果你坚持纯 C++，也能做：`UUserWidget` 子类 + 代码里创建按钮 + 绑定事件，只是麻烦些。

## 七、用 JS 思维做一个对照

把 UE 的概念翻译成你能懂的 JS 说法：

| UE 概念 | JS 类比 |
| --- | --- |
| `UObject` 派生类 | 一个 class |
| `UFUNCTION()` 方法 | class 里的方法（但额外登记到引擎） |
| `AActor` | 一个"能被框架挂载"的 class，框架管它的生命周期 |
| `BeginPlay()` | 框架约定好的生命周期钩子，类似 React 的 `useEffect` / Vue 的 `mounted` |
| 蓝图 | 用可视化方式生成一个 class（相当于拖拽生成 JS class） |
| 把 Actor 拖进关卡 | `new MyClass()` 并加入场景 |
| 引擎调用 BeginPlay | 框架在合适时机自动调你的钩子 |

**最关键的类比**：`BeginPlay` 就像 React 的 `useEffect(() => {...}, [])` 或 Vue 的 `mounted()`。

你写 React 组件时，也不会写个独立函数然后指望框架调用它——你把逻辑写在组件里，框架识别组件生命周期钩子后调用。UE 的 Actor 就是这个道理。

## 八、如果就想写"JS 风格的独立函数"

可以，推荐这种混合写法：

```cpp
// 1. 独立函数：纯逻辑，随便写，JS 风格
static void AddTestTags(FGameplayTagContainer& Container)
{
    Container.AddTag(FGameplayTag::RequestGameplayTag(FName("State.Alive")));
}

// 2. 类方法：只做"跟引擎对接"的事
void AGameplayTagsDemoActor::BeginPlay()
{
    Super::BeginPlay();
    FGameplayTagContainer MyTags;
    AddTestTags(MyTags);          // ← 调用独立函数
    UE_LOG(LogTemp, Warning, TEXT("标签数：%d"), MyTags.Num());
}
```

这样：

- 业务逻辑写在独立函数里（你喜欢的 JS 风格）
- 类方法只负责"被引擎调用的入口"（薄薄一层壳）

这是 UE 里很常见的写法：**引擎入口薄，业务逻辑独立**。

## 九、一句话总结

- UE5 **有**方法，你一直在写，只是它们必须写在类里
- 原因不是 C++ 不允许独立函数，而是**引擎只认识登记过的类里的方法**
- JS 是你调函数，UE 是引擎调你——所以你的函数必须挂在引擎认识的对象上
- 继承 `AActor` 是因为它恰好提供"能放进关卡 + 有 BeginPlay"这两个能力，且最轻量
- 你不用蓝图，纯 C++ 完全可行；蓝图只是造对象的另一种方式
- 想保持 JS 风格：把业务逻辑写成独立函数，类里只留"被引擎调用"的薄入口

---

*本文件记录的是 2026-12-22 的概念答疑。*
