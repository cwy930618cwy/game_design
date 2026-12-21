# "选择使用此资产的 Actor" + 那行 LogUObjectHash 日志是啥意思

> 你右键 `PhysicalMaterialWithTags.h` → 资产操作 → 选择使用此资产的 Actor，然后输出日志：
> `LogUObjectHash: Compacting FUObjectHashTables data took 1.19ms`
>
> **一句话**：这是两件独立的事——菜单是"**反向查谁用了这个资产**"，日志是引擎顺手做了个**内存整理**，1.19ms 是耗时，**不是报错**。

---

## ① 菜单项干嘛的

**"选择使用此资产的 Actor" = 反过来问：关卡里哪些物体用了这个东西？**

```
正向：这个 Actor 用了什么资产？     ← 看细节面板
反向：这个资产被哪些 Actor 用了？   ← 你点的这个菜单
```

例子：你有个"金属"物理材质资产，点这个菜单 → 编辑器帮你把关卡里所有用了这个材质的物体**选中**（大纲视图里高亮）。

**干嘛用**：改一个材质前，先看看"哪些地方用了它"，避免改了之后不知道影响谁。

---

## ② 你右键的是 `.h`，这里有个坑

你右键的是 `PhysicalMaterialWithTags.h`——**这是一个 C++ 类定义文件，不是资产实例（`.uasset`）**。

| | `.h` 里的类 | 资产实例 |
|---|---|---|
| 是什么 | 类的**图纸** | 按图纸造出来的**具体东西** |
| 在内容浏览器 | ❌ 不在 | ✅ 在 |
| 这个菜单能用吗 | 基本查不到东西 | 能查到谁用了它 |

**所以你点了之后没选中任何 Actor 是正常的**——因为 `UPhysicalMaterialWithTags` 只是个类，关卡里用的是由它生成的**具体材质资产**，不是这个 `.h` 本身。

想查"哪些物体用了某个物理材质"，应该右键**内容浏览器里的那个材质资产**（`.uasset`），不是 `.h` 文件。

---

## ③ 那行日志什么意思

```
LogUObjectHash: Compacting FUObjectHashTables data took 1.19ms
```

拆开看：

| 词 | 意思 |
|---|---|
| `UObjectHashTables` | 引擎内部一张"大表"，记录所有 UObject 在哪（按名字/类/包索引） |
| `Compacting` | **压缩整理**——删掉表里失效的旧记录，腾出空间 |
| `took 1.19ms` | 这次整理花了 **1.19 毫秒** |

**触发原因**：你点"反向查引用"时，引擎要遍历哈希表找"谁引用了它"，顺手把表整理了一遍。

**引擎源码**（`UObjectHash.cpp:764`）：

```cpp
UE_LOG(LogUObjectHash, Log, TEXT("Compacting FUObjectHashTables data took %6.2fms"),
    1000.0f * float(FPlatformTime::Seconds() - StartTime));
```

注意日志级别是 `Log`（普通信息），**不是 Warning / Error**。

---

## 一句话记住

> **菜单 = "谁用了这个资产"（反向查引用）；日志 = 引擎顺手整理了下内存表，1.19ms 是耗时，完全正常。**
> 你右键 `.h` 查不到东西是正常的——那是类图纸，不是资产实例，要对 `.uasset` 右键才行。

---

## 依据清单

- `D:\ue5\Epic Games\UE_5.6\Engine\Source\Runtime\CoreUObject\Private\UObject\UObjectHash.cpp:706,764` —— `ShrinkMaps()` 压缩哈希表 + 打印耗时日志
- 同文件 `:1538-1542` —— `ShrinkUObjectHashTables()` 调用入口
- 你圈的文件 `Source\LyraGame\Physics\PhysicalMaterialWithTags.h:1-42` —— 是 C++ 类定义（图纸），非资产实例
