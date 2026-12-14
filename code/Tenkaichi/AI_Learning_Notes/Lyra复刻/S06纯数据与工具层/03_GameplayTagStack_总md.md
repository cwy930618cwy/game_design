# 03 — `System\GameplayTagStack.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\System\GameplayTagStack.h`（**99 行**）+ `.cpp`（**109 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\GameplayTagStack.h` + `.cpp`
> **⚠️ S06 第 3 个文件**，本阶段第一个「带逻辑的纯 C++ 结构」——没有 UCLASS，全是 USTRUCT。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：这是**「标签计数器」**——给每个 GameplayTag 配一个整数，记录它叠了几层。

```text
普通 FGameplayTagContainer：只有「有 / 没有」
  ├─ Status.Burning        ✔ 有
  └─ Status.Burning 几层？   ✘ 答不出

FGameplayTagStackContainer：有「几层」
  ├─ Status.Burning  × 3   ← 三层燃烧，每层独立计时
  ├─ Status.Slow     × 1
  └─ Status.Haste    × 2
```

**为什么需要层数**：

```text
场景：三个不同来源同时给角色挂「中毒」
├─ 用容器（无计数）：第一个毒施加了，第二个毒再施加 → 没变化，只有一层
└─ 用计数（本文件）：第一个毒 = 1 层，第二个 = 2 层，第三个 = 3 层
   → 每个毒独立计算倒计时，任意一个到期就减一层，全部到期才真正解除
```

**关键设计**：它同时维护两份数据

```text
┌──────────────────────────────────────┐
│ FGameplayTagStackContainer           │
├──────────────────────────────────────┤
│ Stacks : TArray<FGameplayTagStack>   │ ← 网络复制用（列表，支持增量同步）
│ TagToCountMap : TMap<Tag, int32>     │ ← 查询用（O(1) 查层数）
└──────────────────────────────────────┘
        ↓ 两者必须始终一致
  任何增删改都要同时更新两份
```

这就是为什么 `AddStack` / `RemoveStack` 里每个分支都要么同时改两处，要么调用 `MarkItemDirty`。

---

## 二、内部结构全景

```text
GameplayTagStack.h（99 行）
├─ include 区（5~8）
│  ├─ GameplayTagContainer.h
│  ├─ Net/Serialization/FastArraySerializer.h
│  └─ GameplayTagStack.generated.h  ★ 必须最后
├─ 前置声明（10~11）FGameplayTagStackContainer / FNetDeltaSerializeInfo
├─ FGameplayTagStack（13~40）★★ 单个条目：一个标签 + 一个计数
│  ├─ USTRUCT(BlueprintType)（16）
│  ├─ 继承 FFastArraySerializerItem（17）
│  ├─ 默认构造（21~22）
│  ├─ 带参构造（24~28）
│  ├─ GetDebugString()（30）
│  └─ private: Tag / StackCount（32~39）
├─ FGameplayTagStackContainer（42~90）★★ 容器
│  ├─ 继承 FFastArraySerializer（44）
│  ├─ 默认构造（48~51）★ 有一行被注释掉的 Owner
│  ├─ AddStack / RemoveStack（55~58）
│  ├─ GetStackCount / ContainsTag（61~70，内联实现）
│  ├─ 三个复制回调（73~75）
│  ├─ NetDeltaSerialize（78~81，内联实现）
│  └─ private: Stacks / TagToCountMap（85~89）
└─ TStructOpsTypeTraits 特化（92~99）★ 打开增量序列化开关

GameplayTagStack.cpp（109 行）
├─ include（3~7）
├─ GetDebugString 实现（12~15）
├─ AddStack 实现（20~46）
├─ RemoveStack 实现（48~81）
├─ PreReplicatedRemove（83~90）
├─ PostReplicatedAdd（92~99）
└─ PostReplicatedChange（101~108）
```

---

## 三、依赖分析

| 依赖 | 作用 | 源码位置 |
|---|---|---|
| `FGameplayTag` / `FGameplayTagContainer` | 标签 | `GameplayTags\Classes\GameplayTagContainer.h:259` |
| `FFastArraySerializerItem` | 可增量复制的数组元素基类 | `Net\Core\Classes\Net\Serialization\FastArraySerializer.h:288` |
| `FFastArraySerializer` | 增量复制容器基类 | 同文件 `398` |
| `MarkItemDirty` / `MarkArrayDirty` | 标记元素/整体已变更 | 同文件 `431` / `447` |
| `FastArrayDeltaSerialize` | 增量序列化模板 | 同文件 `484`（实现 `1197`） |
| `TStructOpsTypeTraits` | 给 USTRUCT 挂类型特性 | `CoreUObject` |
| `FFrame::KismetExecutionMessage` | 运行时消息（蓝图日志） | `UObject/Stack.h` |

> ★ 注意：`FastArraySerializer.h` 在 **Net\Core** 模块，不是 Engine 模块。但 `Engine` 会转发，所以 `LyraGame.Build.cs` 只依赖 `Engine` 就能编译。

---

## 四、FastArraySerializer 是什么（本文件核心）

这是 UE 的**网络增量复制**框架。理解它，本文件就通了：

```text
不用 FastArray（普通 TArray + Replicated）：
  服务端改了第 500 个元素 → 整个数组 500 个元素全部重新发一遍

用 FastArray：
  服务端改了第 500 个元素 → 只发「索引 500 变了，新值 = X」
  → 带宽从 O(n) 降到 O(1)

代价：你必须手动告诉框架「我改了什么」
  ├─ MarkItemDirty(Stack)   → 某个元素变了
  ├─ MarkArrayDirty()       → 整体结构变了（增删）
  └─ 三个回调              → 客户端收到变化时同步维护本地派生数据
```

三个回调的职责（本文件的 `TagToCountMap` 就是「派生数据」）：

| 回调 | 何时调用 | 本文件做什么 |
|---|---|---|
| `PreReplicatedRemove` | 客户端收到「某元素被删除」 | 从 `TagToCountMap` 移除该标签 |
| `PostReplicatedAdd` | 客户端收到「新增某元素」 | 往 `TagToCountMap` 加入标签与层数 |
| `PostReplicatedChange` | 客户端收到「某元素值变了」 | 更新 `TagToCountMap` 里该标签的层数 |

```text
为什么必须用 FastArraySerializerItem 当基类？
├─ 它内部有两个 int32：ReplicationID 和 ReplicationKey
├─ 框架靠这两个值判断「这个元素是新加的 / 已存在的 / 删掉的」
└─ 不继承它 → FastArrayDeltaSerialize 模板编译不过
```

---

## 五、四处必须原样照抄的「怪东西」

### ① 被注释掉的 `: Owner(nullptr)`（第 49 行）

```cpp
FGameplayTagStackContainer()
//	: Owner(nullptr)
{
}
```

```text
源项目里保留了一个被注释掉的初始化列表。
★ 铁律：被注释掉的代码也要抄
原因推测：早期版本可能有个 Owner 指针用于调试，后来删了但注释留着
```

### ② 第 56 行的 `//@TODO:` 注释

```cpp
//@TODO: Should we error if you try to remove a stack that doesn't exist or has a smaller count?
```

```text
Epic 自己留的待办事项。
★ 原样保留：这是「源项目细节」，也是理解 RemoveStack 容错行为的关键
```

### ③ 第 87 行的行尾空白

```cpp
	TArray<FGameplayTagStack> Stacks;
	← 这一行末尾有一个 Tab + 一个空行
```

```text
源项目细节，剔注释比对时空白差异会被视为差异，照抄
```

### ④ `TStructOpsTypeTraits` 特化（第 92~99 行）

```cpp
template<>
struct TStructOpsTypeTraits<FGameplayTagStackContainer> : public TStructOpsTypeTraitsBase2<FGameplayTagStackContainer>
{
	enum
	{
		WithNetDeltaSerializer = true,
	};
};
```

```text
这个特化是「给 USTRUCT 贴开关」：
├─ 告诉引擎「本类型实现了自己的 NetDeltaSerialize」
├─ 不写它 → 引擎会用默认的全量序列化，FastArray 白写
└─ 这是 UE 的模板特化技巧，必须写在全局作用域（不能放进 namespace）
```

---

## 六、怎么教（推进节奏）

1. 本轮教**两个文件**：总 md + 复制文件 md + 2 个参数列表 json。
2. 先建 `Source\LyraGame\System\` 目录，再建 `.h` 和 `.cpp`。
3. ⚠️ **本文件的 `if` / `for` / 结构体缩进全是 Tab**，逐行照抄别改用空格。
4. ⚠️ 第 49 行注释掉的 `//	: Owner(nullptr)` 和第 56 行 `//@TODO:` **必须抄**。
5. 敲完说「下一步」→ 剔注释逐字比对 → 通过才发 04 `LyraGameData.h/.cpp`。

---

## 七、本文件在项目里的位置

```text
现在：纯数据结构，没有任何使用者
往后：
├─ S07 LyraGameplayAbility 用它记录「技能层数」
├─ S10 GAS 用它做「状态叠层」（中毒 / 加速 / 护盾）
└─ S16 武器系统用它记录弹药类型计数
```

它之所以排在这么前面，是因为**后面的组件初始化系统（S07）要用它当成员变量**，必须先在。

---

**下一步**：第 4 个文件 `Source\LyraGame\System\LyraGameData.h` + `.cpp`（全局游戏数据单例）。