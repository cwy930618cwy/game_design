# 什么时候用 UPROPERTY、什么时候不用（举例子）

> 疑问来源：`PhysicalMaterialWithTags.h:38-41`
>
> **结论先行**：判断标准不是"这个参数重不重要"，而是 **"引擎需不需要知道它"**。
> - 引擎要知道（编辑器显示 / 蓝图读 / 存档 / GC 追踪 / 网络复制）→ 写 `UPROPERTY`
> - 纯 C++ 内部自己用（临时值 / 缓存 / 计时器）→ 不写
>
> 最好的例子在 Lyra 真实源码里：**同一个类里两种都有**。

---

## 一、最佳例子：`LyraWeaponInstance.h`（同一个类里对照）

`E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Weapons\LyraWeaponInstance.h`

### 1.1 写了 UPROPERTY 的成员

```cpp
// 第 45-46 行：编辑器能调，蓝图能读，归类到 Animation
UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Animation)
FLyraAnimLayerSelectionSet EquippedAnimSet;

// 第 85-86 行：不存档、不显示，但要让 GC 认识它
UPROPERTY(Transient)
TSet<FInputDevicePropertyHandle> DevicePropertyHandles;
```

### 1.2 没写 UPROPERTY 的成员（就在同一类里，紧挨着）

```cpp
// 第 88-89 行：纯 C++ 计时器，没有任何标记
double TimeLastEquipped = 0.0;
double TimeLastFired = 0.0;
```

### 1.3 为什么这 4 个成员待遇不同

| 成员 | 写了吗 | 理由 |
|---|---|---|
| `EquippedAnimSet` | ✅ `EditAnywhere, BlueprintReadOnly` | 美术要在编辑器里配动画层；蓝图要读它选动画——**引擎必须知道** |
| `DevicePropertyHandles` | ✅ `Transient` | 是运行时创建的设备属性句柄，不存盘、不显示；但里面可能有 UObject 引用，**GC 必须看见**否则被误回收 |
| `TimeLastEquipped` | ❌ 不写 | 只是 C++ 里算时间的 `double`，编辑器/蓝图/存档/GC 都不关心——**引擎不需要知道** |
| `TimeLastFired` | ❌ 不写 | 同上 |

**关键**：`TimeLastEquipped` 和 `EquippedAnimSet` 都是"成员参数"，区别只在于**谁需要看见它**。

---

## 二、判断清单（六问法）

问自己：这个成员需要下面任何一项吗？

| 需求 | 对应标记 | 例子 |
|---|---|---|
| ① 在编辑器面板里能调 | `EditAnywhere` / `EditDefaultsOnly` | 动画层配置、颜色、速度 |
| ② 蓝图里能读（或写） | `BlueprintReadOnly` / `BlueprintReadWrite` | UI 要显示的状态值 |
| ③ 存档 / 场景序列化要保存 | 默认就会保存（或 `SaveGame`） | 玩家血量、关卡数据 |
| ④ GC 要追踪里面的 UObject 引用 | `UPROPERTY()` 本身就够了 | 对象指针、对象数组 |
| ⑤ 网络复制 | `Replicated` / `ReplicatedUsing=...` | 服务器同步给客户端的状态 |
| ⑥ 编辑器能搜索/引用 | `UPROPERTY` 本身 | 任何需要在引擎工具里出现的 |

**只要有任意一个 ✅ → 写 UPROPERTY；全部 ❌ → 不写。**

---

## 三、Lyra 里更多真实例子

### 3.1 网络复制型（`LyraEquipmentInstance.h:69-73`）

```cpp
// 复制给客户端，复制完成后调 OnRep_Instigator 回调
UPROPERTY(ReplicatedUsing=OnRep_Instigator)
TObjectPtr<UObject> Instigator;

// 复制给客户端，不需要回调
UPROPERTY(Replicated)
TArray<TObjectPtr<AActor>> SpawnedActors;
```

**为什么写**：多人游戏里客户端需要知道这些信息，引擎的网络复制系统靠 UPROPERTY 标记来决定复制哪些字段。不写 → 客户端永远收不到。

### 3.2 你的例子（编辑器 + 蓝图）

```cpp
// 你的 PhysicalMaterialWithTags.h:38-41
UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=PhysicalProperties)
FGameplayTagContainer Tags;
```

**为什么写**：注释说得很清楚——"可在编辑器任意处编辑，蓝图只读"。物理材质是资产，美术要在编辑器里给不同材质配不同标签；游戏代码（含蓝图）要读它判断材质类型。**引擎必须知道** → 写。

### 3.3 `Transient` 的微妙之处（最容易搞错）

`UPROPERTY(Transient)` 看起来"什么都没开"，为什么还要写？

因为**光是 UPROPERTY 这一个标记，就自动给了两个能力**：

1. **GC 追踪**：`TSet<FInputDevicePropertyHandle>` 里如果有 UObject 指针，GC 看到 UPROPERTY 就知道"这是活引用，别回收"。不写 UPROPERTY，GC 看不见，对象可能被误删。
2. **反射系统的元数据**：编辑器、蓝图、工具链能识别这个字段。

`Transient` 只是**额外声明"不要存盘"**，不是"不用 UPROPERTY 了"。

---

## 四、不写 UPROPERTY 的真实场景清单

以下内容 Lyra 里通常**不写**：

| 场景 | 例子 | 为什么不用 |
|---|---|---|
| 计时器 / 时间戳 | `TimeLastEquipped` / `TimeLastFired` | 纯计算用，引擎不关心 |
| 内部缓存 | `TMap<FName, int32> CachedCounts` | 运行时算完自己用 |
| 临时状态 bool | `bIsBeingDestroyed` | 不与编辑器/蓝图/网络交互 |
| 函数参数 / 局部变量 | `void Foo(int Damage)` 里的 `Damage` | UPROPERTY 只能修饰成员，不能修饰参数 |
| 纯 C++ 结构体的成员（无 USTRUCT） | 普通 `struct FMyHelper { int X; }` | 没被 UHT 处理，写了也无效 |
| 静态常量 | `static constexpr float DefaultSpeed = 600.f` | 编译期常量，不进反射 |

---

## 五、写错的后果

### 5.1 该写没写

| 症状 | 原因 |
|---|---|
| 编辑器面板里看不到这个属性 | 没 `EditAnywhere` |
| 蓝图里访问不到 | 没 `BlueprintReadOnly`/`BlueprintReadWrite` |
| 存档后读档值丢了 | 没 UPROPERTY（默认序列化） |
| 对象被 GC 误回收，指针变野 | UPROPERTY 缺失，GC 看不见引用 |
| 客户端收不到服务器数据 | 没 `Replicated` |

### 5.2 不该写却写了

| 症状 | 原因 |
|---|---|
| 编辑器面板一堆无关属性，很乱 | 给临时变量写了 `EditAnywhere` |
| 存档文件巨大、存了无用数据 | 给缓存/计时器写了 UPROPERTY（默认会存盘） |
| 蓝图能改本不该改的值 | 写了 `BlueprintReadWrite` |
| 编译错误 | 给局部变量/函数参数写 UPROPERTY（语法不允许） |

---

## 六、一句话决策流程

```
这个成员需要被引擎（编辑器/蓝图/存档/GC/网络）看见吗？
   ├─ 不需要 → 不写 UPROPERTY（普通 C++ 成员）
   └─ 需要 → 写 UPROPERTY，并选标记：
        ├─ 编辑器能改        → EditAnywhere / EditDefaultsOnly
        ├─ 蓝图能读          → BlueprintReadOnly
        ├─ 蓝图能改          → BlueprintReadWrite
        ├─ 不存盘但 GC 要管   → Transient
        ├─ 网络复制          → Replicated / ReplicatedUsing=回调
        └─ 只是想让 GC 看见   → UPROPERTY() 空括号即可
```

---

## 七、几个要记住的点

1. **判断标准是"引擎需不需要知道"**，不是"参数重不重要"。
2. **同一个类里可以混用**：`LyraWeaponInstance.h` 里配置字段写了 UPROPERTY，计时器没写。
3. **UPROPERTY 本身就送两个能力**：GC 追踪 + 反射元数据；`Transient` 只是额外关掉存盘。
4. **六问法**：编辑器 / 蓝图 / 存档 / GC / 网络 / 工具引用——任一命中就写。
5. **不该写别写**：会给编辑器面板添乱、撑大存档、暴露不该改的值。
6. **你的 `Tags` 必须写**：注释明说"编辑器可编辑 + 蓝图只读"，两条都命中。

---

## 依据清单

**Lyra 真实源码（写与不写的对照）**
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Weapons\LyraWeaponInstance.h:45-49,56-57,85-89` —— 同一个类里写/不写的对比
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Equipment\LyraEquipmentInstance.h:69-73` —— 网络复制标记

**你的文件**
- `E:\ue5\game_design\code\Tenkaichi\AI_Learning_Notes\自用练习用\LyraGame\Physics\PhysicalMaterialWithTags.h:38-41`

**引擎源码（5.4，与项目关联版本一致）**
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Runtime\CoreUObject\Public\UObject\ObjectMacros.h:401-418` —— 属性标志定义（`CPF_BlueprintReadOnly`、`CPF_Transient`、`CPF_Net` 等）
