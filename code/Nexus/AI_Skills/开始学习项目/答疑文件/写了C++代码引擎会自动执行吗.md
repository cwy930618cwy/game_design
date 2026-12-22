# 写了 C++ 代码，引擎会自动执行吗

> 记录时间：2026-12-22
> 你的原话："我还以为代码都要放到 UE5 引擎里才会跑……默认是不会执行的，只有放到 UE5 的视图界面里才会执行。你意思是这么写就行了？引擎会自动跑到这里，帮我新建两个标签？还会出现打印信息？"
> 对应代码：`GameplayTagsDemoActor.h/.cpp`

## 一、先给结论

你的理解**一半对一半错**：

- 对的部分：**光写完代码，默认确实不会执行**
- 错的部分：不是"要放到 UE5 引擎里"，也不是"放到视图界面里"，而是差**两个具体步骤**

补齐这两步后，引擎**确实会自动跑到你写的 `BeginPlay()` 里**，也**确实会打印信息**。

但有个重要纠正：它**不会"帮你新建两个标签"**——标签是 `AddTag` 塞进容器，不是新建。（第五节详解）

## 二、"放到引擎里"是个误解

你以为要把代码塞进 UE5 引擎安装目录（比如 `D:\ue5\Epic Games\UE_5.6`）才会跑。**不需要。**

真实机制是：

```text
你的项目（Nexus）
   ↓ 编译（UBT）
生成 DLL（游戏模块）
   ↓ 引擎启动时加载
成为游戏的一部分
```

你的项目代码编译后，引擎会**主动加载**它。项目不是"外部代码"，而是引擎运行时的一部分。

所以：

- 不用把代码复制到引擎目录
- 不用改引擎源码
- 代码放在项目的 `Source/` 下就对了（你已经放对了）

## 三、执行的三个条件（缺一不可）

代码要真正跑起来，需要三件事同时成立：

| 条件 | 你做了吗 | 怎么确认 |
| --- | --- | --- |
| ① 编译成功 | 待确认 | VS 里 Build，或 UE 里 Live Coding 无报错 |
| ② Actor 放进关卡 | **大概率没做** | 内容浏览器找 `GameplayTagsDemoActor`，拖进 `Lvl_ThirdPerson` |
| ③ 运行游戏 | 待确认 | 点 Play |

**你缺的最可能是第②步。**

光有编译好的类还不够——引擎不会凭空在场景里创建它。你必须把这个 Actor 的实例放进关卡，它才"存在于游戏世界里"，引擎才会调用它的 `BeginPlay`。

用 JS 类比：

```javascript
// 你写了 class（相当于编译好的 C++ 类）
class GameplayTagsDemoActor {
    beginPlay() { console.log('跑起来了'); }
}

// 但你不 new 它，它的 beginPlay 永远不会执行
const actor = new GameplayTagsDemoActor();  // ← 这一步 = 拖进关卡
actor.beginPlay();                          // ← 这一步 = 引擎在运行游戏时自动调用
```

**"拖进关卡"就是那个 `new`。**

## 四、"视图界面"要区分清楚

你说"放到 UE5 的视图界面里才会执行"，这里混了两个概念：

| 概念 | 是什么 | 你的 demo 需要吗 |
| --- | --- | --- |
| **关卡场景**（3D 视图） | 放 Actor 的 3D 世界，有地板、角色、灯光 | **需要**——把 Actor 拖进这里 |
| **UI 界面**（Widget） | 屏幕上的按钮、文字 | 不需要——你的 demo 不显示 UI |

你要拖进的是**关卡场景**（那个能看到第三人称角色的 3D 视图），不是 UI 界面。

操作：

1. 打开 `Content/ThirdPerson/Lvl_ThirdPerson` 关卡
2. 内容浏览器找到 `GameplayTagsDemoActor`（在 C++ Classes 下）
3. 直接拖进 3D 视图，放在角色旁边
4. 点 Play

## 五、重要纠正：它不会"新建两个标签"

你说的"帮我新建两个标签"——这是个误解，要分清两件事：

### 5.1 `UE_DEFINE_GAMEPLAY_TAG_STATIC` 是"注册标签名字"

```cpp
UE_DEFINE_GAMEPLAY_TAG_STATIC(TAG_State_Alive, "State.Alive");
```

这行在**模块加载时**（游戏启动早期）执行，作用是：

> 告诉引擎："有个标签叫 `State.Alive`，登记一下。"

它注册的是**标签的定义/名字**，让引擎认识这个标签。它不创建"两个标签实例"，也不在你的游戏里放任何东西。

### 5.2 `AddTag` 是"往容器里塞标签"

```cpp
FGameplayTagContainer MyTags;
MyTags.AddTag(TAG_State_Alive);
MyTags.AddTag(TAG_Ability_Fire_Enhanced);
```

这两行在 `BeginPlay` 里执行，作用是：

> 创建一个"标签背包"，往里面塞两个标签。

所以准确说法是：

- `UE_DEFINE_GAMEPLAY_TAG_STATIC`：注册了 **4 个标签名字**（Alive、Dead、Fire、Fire.Enhanced）
- `AddTag`：往容器里塞了 **2 个标签**（Alive、Fire.Enhanced）

**没有任何"新建标签对象"的动作**——标签是数据，不是场景里的物体，你看不到它们。

## 六、打印信息在哪看

会打印。`UE_LOG(LogTemp, Warning, ...)` 会把信息输出到 **Output Log**：

1. 运行游戏（Play）
2. 菜单 **工具（Tools）→ 调试（Debug）→ 输出日志（Output Log）**
   （或窗口 → 开发者工具 → 输出日志）
3. 在日志搜索框输入 `LogTemp` 过滤
4. 会看到 4 行：

```text
LogTemp: Warning: 【1】有 State.Alive 吗？有
LogTemp: Warning: 【2】有 Ability.Fire 吗（层级匹配）？有
LogTemp: Warning: 【3】精确有 Ability.Fire 吗？无
LogTemp: Warning: 【4】移除后还有 State.Alive 吗？无
```

**注意**：日志在 Output Log 窗口里，不在游戏画面上。想显示在屏幕上得用 `GEngine->AddOnScreenDebugMessage`。

## 七、所以完整流程是这样

```text
1. 你写代码（已完成）
        ↓
2. 编译（VS Build / Live Coding）
        ↓
3. 把 GameplayTagsDemoActor 拖进 Lvl_ThirdPerson 关卡   ← 你最可能漏了这步
        ↓
4. 点 Play 运行游戏
        ↓
5. 引擎自动调用 BeginPlay（因为它在场景里）
        ↓
6. 执行 AddTag / HasTag / RemoveTag
        ↓
7. UE_LOG 打印到 Output Log
```

## 八、一句话总结

- 代码放在项目 `Source/` 下就对了，**不用塞进引擎目录**
- **光写代码不会自动跑**，还差：编译 + 拖进关卡 + 运行游戏
- "拖进关卡"＝ JS 里的 `new`，没有它对象不存在，代码永远不执行
- 拖进的是**3D 关卡场景**，不是 UI 界面
- 引擎会自动调用 `BeginPlay()`，日志会打印到 Output Log
- 但**不会"新建两个标签"**——注册的是标签名字，塞进容器的是两个标签数据，都是看不见的纯数据

---

*本文件记录的是 2026-12-22 的概念答疑。*
