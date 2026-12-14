# 为什么 GetComponents 的返回值不用、最后 return Components

> 疑问来源：`LyraSystemStatics.cpp:153-167`
> ```cpp
> TArray<UActorComponent*> ULyraSystemStatics::FindComponentsByClass(AActor* TargetActor, TSubclassOf<UActorComponent> ComponentClass, bool bIncludeChildActors)
> {
> 	TArray<UActorComponent*> Components;                    // ① 局部空数组
> 	if (TargetActor != nullptr)
> 	{
> 		TargetActor->GetComponents(ComponentClass, /*out*/ Components, bIncludeChildActors);  // ② 不用返回值
> 	}
> 	return MoveTemp(Components);                           // ③ 为什么是 MoveTemp
> }
> ```
>
> **结论先行**：
> - `GetComponents` **返回 `void`**——它没有返回值可用！结果是通过**引用参数** `Components` 写回来的（"输出参数"模式）。
> - `return MoveTemp(Components)` 是把局部数组的**所有权搬走**，避免拷贝整个数组。

---

## 一、为什么"不用 GetComponents 的返回值"——因为它根本没有返回值

### 1.1 引擎真实签名（`Actor.h:3755-3763`）

```cpp
/**
 * 查找某类组件的所有实例，并把结果填进 OutComponents
 * @param ComponentClass          要查找的组件类
 * @param bIncludeFromChildActors 是否递归查找子 Actor
 */
template<class AllocatorType, class ComponentType>
void GetComponents(TSubclassOf<UActorComponent> ComponentClass,
	TArray<ComponentType*, AllocatorType>& OutComponents,       // ★ 非 const 引用 = 输出参数
	bool bIncludeFromChildActors = false) const
{
	OutComponents.Reset();                                      // ① 先清空传入的数组
	ForEachComponent_Internal<ComponentType>(ComponentClass, bIncludeFromChildActors,
		[&](ComponentType* InComp)
		{
			OutComponents.Add(InComp);                          // ② 把找到的组件加进去
		});
}
```

**注意三点**：

1. 返回类型是 **`void`** —— 不存在"返回值不用"的问题，**它压根没返回值**。
2. 第二参数 `TArray<...>& OutComponents` 是**引用**，指向你传进去的那个 `Components`。
3. 函数内部 `OutComponents.Reset()` 然后 `OutComponents.Add(...)` —— **直接改你的数组**。

### 1.2 调用过程逐帧演示

```cpp
TArray<UActorComponent*> Components;  // 此刻：空数组，假设内部指针 = nullptr
```

调用：

```cpp
TargetActor->GetComponents(ComponentClass, /*out*/ Components, bIncludeChildActors);
```

发生了什么：

```
① 传参：Components 的引用传进函数（不是拷贝！是同一个对象）
       函数里的 OutComponents 和外面 Components 指向同一块内存

② OutComponents.Reset()   → 清空（本来就是空的）

③ ForEachComponent 遍历 Actor 的所有组件
   找到一个匹配 → OutComponents.Add(组件指针)
   再找到一个 → OutComponents.Add(...)
   ...

④ 函数返回 void，但外面的 Components 已经被填满了
```

**类比**：你拿一个空箱子给朋友，说"把你找到的苹果放进这个箱子"。朋友把苹果放进去，不需要"还给你一个箱子"——你手里的箱子已经是满的了。

```cpp
// 错误理解（以为要接返回值）：
auto Result = TargetActor->GetComponents(...);  // ❌ 编译错误：void 不能赋值

// 正确理解（结果在参数里）：
TargetActor->GetComponents(..., Components, ...);  // ✅ Components 已被填充
// 现在 Components 就是结果
```

### 1.3 `/*out*/` 是什么

`/*out*/` 只是个**注释**，不是 C++ 语法。UE 代码习惯用这种注释标记"这个参数是输出用的"，提醒读代码的人。删掉它功能完全一样。

---

## 二、为什么要 `return MoveTemp(Components)` 而不是 `return Components`

### 2.1 `MoveTemp` 的定义（`UnrealTemplate.h:520-535`）

```cpp
/**
 * MoveTemp 把引用强制转换为右值引用。
 * 这是 UE 版的 std::move，但对于右值或 const 对象会编译失败——
 * 因为我们希望在 MoveTemp 无效时得到通知。
 */
template <typename T>
UE_INTRINSIC_CAST FORCEINLINE std::remove_reference_t<T>&& MoveTemp(T&& Obj)
{
	using CastType = std::remove_reference_t<T>;

	// 校验：不能对右值调（多余），不能对 const 调（几乎肯定是错误）
	static_assert(std::is_lvalue_reference_v<T>, "MoveTemp called on an rvalue");
	static_assert(!std::is_same_v<CastType&, const CastType&>, "MoveTemp called on a const object");

	return (CastType&&)Obj;   // 转成右值引用
}
```

**本质**：`MoveTemp` 本身不做任何拷贝/移动，它只是**类型转换**——把 `Components` 从左值变成右值引用，从而让接收方调用 `TArray` 的**移动构造函数**而不是拷贝构造函数。

### 2.2 拷贝 vs 移动的区别

`TArray` 内部大致是：

```cpp
// 简化示意
TArray
{
	ElementType* Data;   // 指向堆内存的一块数据
	int32 Num;
	int32 Capacity;
};
```

**`return Components`（拷贝）**：

```
局部 Components:  Data ──→ [组件1, 组件2, 组件3...]（堆内存）
                                    ↓ 拷贝每个元素到新内存
返回值:           Data ──→ [组件1, 组件2, 组件3...]（另一块堆内存）
                                    
局部 Components 析构 → 释放原来的堆内存
```

代价：**分配新内存 + 逐个复制所有元素 + 释放旧内存**。

**`return MoveTemp(Components)`（移动）**：

```
局部 Components:  Data ──→ [组件1, 组件2, 组件3...]（堆内存）
                            ↓ 直接把指针"偷"过来
返回值:           Data ──→ [同一块堆内存]（零拷贝！）

局部 Components 变成空壳（Data=nullptr），析构时没什么可释放
```

代价：**几乎为零**（只复制一个指针和几个整数）。

### 2.3 有个细节：现代 C++ 编译器通常会自动优化

在 C++11+ 里，`return 局部变量` 会触发 **NRVO（具名返回值优化）**，编译器**可能**自动避免拷贝。那为什么还写 `MoveTemp`？

| 原因 | 说明 |
|---|---|
| **保证不拷贝** | NRVO 是"可能"，`MoveTemp` 是"一定"——UE 代码保守，明确写出来 |
| **语义清晰** | 明确告诉读者"这个局部变量的资源被交出去了，之后不再用" |
| **UE 传统** | UE4 时代编译器优化没现在好，这个写法是历史惯例，沿用至今 |
| **防止意外** | 如果函数有多个 return 分支，NRVO 可能失效；`MoveTemp` 不受影响 |

Lyra 原文用的也是 `MoveTemp(Components)`（`LyraSystemStatics.cpp:110`），照抄即可。

---

## 三、完整流程图

```
FindComponentsByClass(Actor, 组件类, 是否含子Actor)
   │
   ├─ ① TArray<UActorComponent*> Components;    ← 造一个空箱子
   │
   ├─ ② if (TargetActor != nullptr)
   │      TargetActor->GetComponents(ComponentClass, /*out*/ Components, ...);
   │      └─ void 函数 → 直接往你的箱子里塞组件指针
   │         （ComponentClass 决定找哪类组件，比如 UMeshComponent）
   │
   └─ ③ return MoveTemp(Components);
          └─ 把箱子的内容"搬"给返回值（不复制）
              局部 Components 变空壳，函数结束析构，无额外开销
```

---

## 四、如果 TargetActor 是 nullptr 会怎样

```cpp
if (TargetActor != nullptr)
{
	TargetActor->GetComponents(...);
}
return MoveTemp(Components);
```

- `Components` 一开始就是**空的**
- 如果 Actor 为空，跳过 `GetComponents`，`Components` 保持空
- `return MoveTemp(空数组)` → 返回空数组

**调用方拿到空数组**，不会崩。这就是那个 `if` 的意义——**防御性检查**，避免空指针解引用。

---

## 五、写 vs 不写 MoveTemp 对照

```cpp
// 写法 A：直接返回（可能拷贝，依赖编译器 NRVO 优化）
return Components;

// 写法 B：移动返回（明确不拷贝，Lyra 的写法）
return MoveTemp(Components);
```

| 对比项 | 写法 A | 写法 B |
|---|---|---|
| 语义 | 返回副本（编译器可能优化掉） | 明确转移所有权 |
| 性能 | 通常一样（NRVO），但不保证 | 保证零拷贝 |
| 局部变量之后能用吗 | 能（因为可能拷贝了） | 不该用（资源已搬走） |
| Lyra 用哪个 | ❌ | ✅ |

---

## 六、几个要记住的点

1. **`GetComponents` 返回 `void`**：结果通过引用参数 `OutComponents` 写回——"输出参数"模式。
2. **`/*out*/` 只是注释**：标记"这个参数是输出用的"，删掉不影响功能。
3. **传的是引用不是拷贝**：函数里的 `OutComponents` 和外面的 `Components` 是同一个对象。
4. **`MoveTemp` 是零拷贝**：把局部数组的内部数据指针"偷"给返回值，避免复制所有元素。
5. **`MoveTemp` 只是类型转换**：本身不移动任何东西，是 `std::move` 的 UE 版本，把左值变右值以触发移动构造。
6. **`if (TargetActor != nullptr)` 是防御**：Actor 为空就返回空数组，不崩。
7. **照 Lyra 抄**：`MoveTemp(Components)` 是 UE 惯例，放心用。

---

## 依据清单

**你的文件**
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraSystemStatics.cpp:153-167`（疑问处）

**Lyra 真实源码**
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\System\LyraSystemStatics.cpp:102-111`（完全相同的写法）

**引擎源码（5.4，与项目关联版本一致）**
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Runtime\Engine\Classes\GameFramework\Actor.h:3752-3763` —— `GetComponents` 签名（void + 引用输出参数）与实现
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Runtime\Core\Public\Templates\UnrealTemplate.h:520-535` —— `MoveTemp` 定义与注释
