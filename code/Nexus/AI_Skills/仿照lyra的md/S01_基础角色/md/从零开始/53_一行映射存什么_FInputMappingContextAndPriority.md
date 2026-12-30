# 第 53 课 · 一份按键映射要填哪三个值？

[上一课 · 52](./52_两个碰撞名在哪配_DefaultEngine.ini.md) · [学习目录](../../../00_学习目录.md) · [下一课 · 54](./54_创建英雄组件_LyraHeroComponent.md)

**手写位置**　`GameFeatures/GameFeatureAction_AddInputContextMapping.h`　（相对手写项目的 [Source/LyraGame](../../../../学习仿照lyra项目/Source/LyraGame/)）

想让同一个角色同时使用键盘移动和鼠标转向，先在纸上画两行。每行记录**用哪份映射、优先级多少、要不要登记到玩家设置**。这就是今天写的结构体。

## 1. 新建文件

在手写项目 `Source/LyraGame` 下新建 `GameFeatures` 文件夹，再建 `GameFeatureAction_AddInputContextMapping.h`。这一阶段只需这个头文件。按顺序把下面两块写在同一个文件。

```cpp
// 版权归 Epic Games 所有，保留所有权利。
// 同一个编译单元里只展开一次。
#pragma once

// 提供 UE 基础类型。
#include "CoreMinimal.h"
// 反射工具生成，必须是本文件最后一条 include。
#include "GameFeatureAction_AddInputContextMapping.generated.h"

// 下面只需要保存映射资产的软引用，先声明类型。
class UInputMappingContext;
```

```cpp
// Lyra 英雄组件与输入映射功能共用的数据结构。本阶段只引入映射配置。
USTRUCT()
struct FInputMappingContextAndPriority
{
    GENERATED_BODY()

    // 蓝图中选定的按键映射，初始化本地玩家时加载。
    UPROPERTY(EditAnywhere, Category="Input", meta=(AssetBundles="Client,Server"))
    TSoftObjectPtr<UInputMappingContext> InputMapping;

    // 数值越大，多个映射同时匹配时优先级越高。
    UPROPERTY(EditAnywhere, Category="Input")
    int32 Priority = 0;

    // 是否将这份映射登记到玩家输入设置。
    UPROPERTY(EditAnywhere, Category="Input")
    bool bRegisterWithSettings = true;
};
```

## 2. 把成员和编辑器里的格子对上

| 成员 | 第一行举例 | 这项是给谁看的 |
| --- | --- | --- |
| `InputMapping` | `IMC_Default` | 第 63 课通过软引用加载这份映射 |
| `Priority` | `0` | 添加映射时传给子系统，数值较高的映射优先处理 |
| `bRegisterWithSettings` | 默认勾选 | 有用户设置对象时，是否也向它登记 |

`USTRUCT()` 和 `GENERATED_BODY()` 让 UE 能识别这个结构。`EditAnywhere` 让编辑器能展示并编辑字段。`TSoftObjectPtr` 可以先保存资源路径，真正取对象时再加载。`AssetBundles` 是资源分组信息，写了它也不会自己启用按键。

## 3. 只写一行的类型，怎么放两行

```text
第 53 课  FInputMappingContextAndPriority       定义每一行长什么样
第 54 课  Hero.DefaultInputMappings            一个数组，能存多行
第 63 课  for 循环                            依次启用每一行
第 70 课  B_Hero_Default                      在编辑器看实际填入的两行
```

原版文件在结构体之后还有 Game Feature 动作类。主工程 S01 只复用这个结构体，尚未接入插件的动态启停。不用为它另建 `.cpp` 或重复写模块依赖。

**对照源码**　[Nexus · GameFeatureAction_AddInputContextMapping.h 第 12 行](../../../../../Source/LyraGame/GameFeatures/GameFeatureAction_AddInputContextMapping.h#L12) · [Lyra 原版第 15 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameFeatures/GameFeatureAction_AddInputContextMapping.h#L15) · [按文件查说明](../Source/LyraGame/GameFeatures/GameFeatureAction_AddInputContextMapping.h.md)

---

[下一课 · 54　Hero 和 PawnExtension 怎么挂到同一人身上？](./54_创建英雄组件_LyraHeroComponent.md)
