# 12 — `Messages\LyraVerbMessageReplication.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Messages\LyraVerbMessageReplication.h`（**87 行**）+ `.cpp`（**60 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Messages\LyraVerbMessageReplication.h` + `.cpp`
> **⚠️ S06 第 12 个文件**，第二个 FastArray 增量复制结构体（第一个是 03 号 `GameplayTagStack`）。
> **⚠️ 本轮 `.cpp` 第 39~43 行有 5 行被注释掉的死代码**，源项目原文，照抄不删。
> ✅ **`GameplayMessageRuntime` 已在 `Build.cs` 第 129 行声明**，插件 `Plugins\GameplayMessageRouter` 也已存在。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：这是 **verb message 的「快递车队」**——服务端把消息塞进车厢（`CurrentMessages`），网络增量复制把新车厢送到客户端，客户端收到后**再往本地广播一次**，让客户端的游戏逻辑也能听到。

```text
为什么需要它（GAS 的消息不跨网络）：

├─ 服务端广播 Lyra.Verb.Kill
│   └─ 只服务端本地能听到（GameplayMessageSubsystem 是进程内的）
├─ 客户端完全不知道
└─ 但表现层（击杀特效、播报）跑在客户端！

解决方式：
├─ 服务端：AddMessage() 把消息塞进 CurrentMessages（FastArray）
├─ 网络：FastArray 增量复制，只发新增的那一条
└─ 客户端：PostReplicatedAdd 回调 → RebroadcastMessage() → 本地再广播一次
    → 客户端的表现层终于听到了
```

**两个结构体的分工**：

| 结构体 | 基类 | 职责 |
|---|---|---|
| `FLyraVerbMessageReplicationEntry` | `FFastArraySerializerItem` | 单条记录，包一个 `FLyraVerbMessage` |
| `FLyraVerbMessageReplication` | `FFastArraySerializer` | 容器，持有 `TArray<Entry>` + 三个复制回调 + `NetDeltaSerialize` |

> 🔑 **与 03 号 `GameplayTagStack` 的对比**：
> - 03 号：`FGameplayTagStack`（条目）+ `FGameplayTagStackContainer`（容器）
> - 12 号：`FLyraVerbMessageReplicationEntry`（条目）+ `FLyraVerbMessageReplication`（容器）
> 两者结构几乎一致，但 12 号**多了一个 `Owner` 字段**（因为要往本地广播，需要知道在哪个 World 广播）。

---

## 二、八个设计要点

### ① 条目结构体的两个构造函数（第 34~41 行）

```cpp
FLyraVerbMessageReplicationEntry()
{}

FLyraVerbMessageReplicationEntry(const FLyraVerbMessage& InMessage)
	: Message(InMessage)
{
}
```

```text
├─ 第一个：默认构造，空体 {} 与函数体分成两行（★ 与 03 号写在同一行不同）
├─ 第二个：带参构造，用初始化列表把消息拷进成员
├─ 为什么需要带参构造：.cpp 第 31 行 Emplace_GetRef(Message) 会把它直接转发
└─ 为什么需要默认构造：TArray 扩容、FastArray 反序列化都要求元素可默认构造
```

### ② `FString GetDebugString() const;`（第 44 行）

```text
├─ 声明在 .h 第 44 行，实现在 .cpp 第 18~22 行
├─ 实现只有一行：return Message.ToString();
├─ ★ 它转调 09 号的 ToString()（实现又在 11 号的 .cpp 里）
└─ 三层链：Entry.GetDebugString → FLyraVerbMessage::ToString → 反射 ExportText
```

### ③ `private: friend FLyraVerbMessageReplication;`（第 46 / 48 行）

```cpp
private:
	friend FLyraVerbMessageReplication;

	UPROPERTY()
	FLyraVerbMessage Message;
```

```text
├─ 为什么 Message 是 private：
│   外部不该直接改消息内容（改了也不会 MarkItemDirty，网络就不同步）
├─ 为什么需要 friend：
│   cpp 第 53/66 行 PostReplicatedAdd/Change 要读 Entry.Message 去广播
└─ 与 03 号同款设计（GameplayTagStack 的 Tag/StackCount 也是 private + friend）
```

### ④ 容器结构体的 `SetOwner`（第 70 行，内联）

```cpp
void SetOwner(UObject* InOwner) { Owner = InOwner; }
```

```text
├─ 一行内联函数，直接写函数体（不是分号结尾的声明）
├─ 为什么需要 Owner：
│   cpp 第 78 行 UGameplayMessageSubsystem::Get(Owner) 需要 World 上下文
│   → 从 Owner 反查它所在的 World
├─ 谁调用它：持有本容器的 Actor / Component 在 BeginPlay 里调
└─ 为什么用 UObject 而不是 AActor：最宽类型，Component 也能当 Owner
```

### ⑤ `//~FFastArraySerializer 接口契约` 波浪线注释（第 75 / 79 行）

```cpp
//~FFastArraySerializer 接口契约开始
void PreReplicatedRemove(...);
void PostReplicatedAdd(...);
void PostReplicatedChange(...);
//~FFastArraySerializer 接口契约结束
```

```text
├─ `//~` 是 UE 代码里「章节标记」的习惯写法（波浪线表示这不是普通注释）
├─ 效果：Visual Studio 的大纲视图会把这段折叠起来
├─ 含义：这三个函数是引擎约定的回调，签名一个字都不能改（源项目英文原文是 FFastArraySerializer contract）
└─ ★ 源项目原文，照抄不简写
```

### ⑥ `NetDeltaSerialize` 的两个模板参数（第 85 行）

```cpp
return FFastArraySerializer::FastArrayDeltaSerialize<FLyraVerbMessageReplicationEntry, FLyraVerbMessageReplication>(CurrentMessages, DeltaParms, *this);
```

```text
├─ 第 85 行第一个模板参数：FLyraVerbMessageReplicationEntry（条目类型）
├─ 第 85 行第二个模板参数：FLyraVerbMessageReplication（容器自身类型）
├─ 三个实参：CurrentMessages（第 98 行定义）、DeltaParms、*this
└─ 与 03 号完全同构，只是类型名不同
```

### ⑦ `.cpp` 第 39~43 行的死代码（源项目原文）

```cpp
void FLyraVerbMessageReplication::PreReplicatedRemove(const TArrayView<int32> RemovedIndices, int32 FinalSize)
{
// 	for (int32 Index : RemovedIndices)
// 	{
// 		const FGameplayTag Tag = CurrentMessages[Index].Tag;
// 		TagToCountMap.Remove(Tag);
// 	}
}
```

```text
★ 这是从 03 号 GameplayTagStack 复制粘贴过来、忘了删的代码（.cpp 第 39~43 行）

├─ 里面引用的 CurrentMessages[Index].Tag 与 TagToCountMap 在本文件都不存在
├─ 但因为整段被注释，所以能编译
├─ 作者为什么注释掉而不是删掉：可能想着「以后要清理客户端缓存」但没实现
└─ ★ 铁律：被注释掉的代码原样保留

后果：函数体是空的（删除消息时客户端什么都不做）
└─ ★ 注意：注释里写的是 `// 	`（两个斜线 + 一个 Tab），源项目原文
```

### ⑧ `.cpp` 的分隔线 + 双层标题（第 14~15 / 24~25 行）

```cpp
//////////////////////////////////////////////////////////////////////
// FLyraVerbMessageReplicationEntry
...
//////////////////////////////////////////////////////////////////////
// FLyraVerbMessageReplication
```

```text
├─ 与 11 号的分隔线同款（70 个斜线）
├─ ★ 但这里两条都有真标题（11 号第二条是空的）
└─ 说明下面这组代码属于哪个结构体
```

---

## 三、内部结构全景

```text
LyraVerbMessageReplication.h（87 行代码 / 112 行含注释）
├─ 版权注释（1）
├─ #pragma once（4）
├─ #include "GameplayTagContainer.h"（7）
├─ #include "LyraVerbMessage.h"（9）★ 同目录，无前缀
├─ #include "Net/Serialization/FastArraySerializer.h"（11）
├─ #include "LyraVerbMessageReplication.generated.h"（14）★ 必须最后
├─ class UObject;（17）
├─ struct FLyraVerbMessageReplication;（19）
├─ struct FNetDeltaSerializeInfo;（21）
├─ 块注释（23~25）
├─ USTRUCT(BlueprintType)（27）
├─ struct FLyraVerbMessageReplicationEntry : public FFastArraySerializerItem（28）
│  ├─ GENERATED_BODY()（31）
│  ├─ 默认构造（34~35）
│  ├─ 带参构造（38~41）
│  ├─ GetDebugString()（44）
│  ├─ private:（46）
│  ├─ friend FLyraVerbMessageReplication;（48）
│  └─ Message（51~52）
└─ };（53）
├─ 块注释（55）
├─ USTRUCT(BlueprintType)（57）
├─ struct FLyraVerbMessageReplication : public FFastArraySerializer（58）
│  ├─ GENERATED_BODY()（61）
│  ├─ 默认构造（64~66）
│  ├─ public:（68）
│  ├─ SetOwner（70）
│  ├─ AddMessage 声明（73）
│  ├─ //~FFastArraySerializer 接口契约开始（75）
│  ├─ PreReplicatedRemove（76）
│  ├─ PostReplicatedAdd（77）
│  ├─ PostReplicatedChange（78）
│  ├─ //~接口契约结束（79）
│  ├─ NetDeltaSerialize（82~86）
│  ├─ private:（88）
│  ├─ RebroadcastMessage 声明（90）
│  ├─ private:（92）
│  ├─ CurrentMessages（94~95）
│  └─ Owner（98~99）
└─ };（100）
├─ template<>（103）
├─ struct TStructOpsTypeTraits<FLyraVerbMessageReplication>（104~112）
│  ├─ enum（107）
│  ├─ WithNetDeltaSerializer = true,（110）
│  └─ };（111）
└─ };（112）

LyraVerbMessageReplication.cpp（60 行代码 / 81 行含注释）
├─ 版权注释（1）
├─ #include 自己（4）
├─ #include "GameFramework/GameplayMessageSubsystem.h"（7）★ S01 插件
├─ #include "Messages/LyraVerbMessage.h"（9）
├─ #include UE_INLINE_GENERATED_CPP_BY_NAME（12）
├─ 分隔线 + Entry 标题（14~15）
├─ GetDebugString 实现（18~22）
├─ 分隔线 + Container 标题（24~25）
├─ AddMessage（28~34）
├─ PreReplicatedRemove（37~44）★ 内含 5 行死代码
├─ PostReplicatedAdd（47~57）
├─ PostReplicatedChange（60~70）
└─ RebroadcastMessage（73~81）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `FGameplayTagContainer` | `FLyraVerbMessage` 的字段类型 | `GameplayTags` | ✅ |
| `FLyraVerbMessage` | 条目里包的消息（09 号） | **S06 第 9 轮** | ✅ 已还原 |
| `FFastArraySerializerItem` / `FFastArraySerializer` | 增量复制基类 | 引擎 | ✅ |
| `TArrayView<int32>` | 三个回调的形参 | 引擎 | ✅ |
| `TStructOpsTypeTraitsBase2` | 类型特性基类 | 引擎 | ✅ |
| `UGameplayMessageSubsystem` | 本地广播 | **S01 插件 `GameplayMessageRuntime`** | ✅ 插件已存在 |
| `FLyraVerbMessage::ToString()` | `GetDebugString` 转调它 | **11 号 .cpp** | ✅ 已还原 |
| `GameplayMessageRuntime` 模块 | 链接需要 | `LyraGame.Build.cs:129` | ✅ 已声明 |

> ✅ **本轮零悬空依赖** —— 上一轮把 `ToString()` 补上后，这里才能编过。

---

## 五、怎么教（推进节奏）

1. 本轮教 `.h` + `.cpp`：总 md + 复制文件 md + 2 个 json。
2. ⚠️ **`.h` 第 9 行 include 无前缀**（`"LyraVerbMessage.h"`），而 `.cpp` 第 9 行**带前缀**（`"Messages/LyraVerbMessage.h"`）—— 源项目两种写法并存，照抄。
3. ⚠️ **`.cpp` 第 39~43 行是 5 行死代码**（`// 	` 两个斜线 + Tab），照抄不删。
4. ⚠️ **`.h` 第 75 / 79 行的 `//~` 波浪线注释**，照抄不简写。
5. ⚠️ **`.h` 第 34~35 行默认构造的 `{}` 单独一行**（与 03 号写在同一行不同）。
6. 敲完说「下一步」→ 剔注释逐字比对 → 通过才发 13 `Messages\GameplayMessageProcessor.h/.cpp`。

---

## 六、本文件在项目里的位置

```text
现在：一个还没人用的复制容器
往后：
├─ 13 号 GameplayMessageProcessor：组件基类，内部持有一个本容器
├─ S10 ASC 所在的 PlayerState / GameState 会挂它
└─ 完整链路：
    服务端 AddMessage → FastArray 增量复制 → 客户端 PostReplicatedAdd
    → RebroadcastMessage → GameplayMessageSubsystem 本地广播
    → UI / 表现层订阅者收到
```

---

**下一步**：第 13 个文件 `Source\LyraGame\Messages\GameplayMessageProcessor.h` + `.cpp`（43 + 57 行，第一个 `UActorComponent` 子类，Messages 组的收尾）。