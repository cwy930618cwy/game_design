# 第 46 课 · 蓝图能选 Pawn Data，为什么还要 SetPawnData？

[上一课 · 45](./45_角色离场时谁注销_EndPlay.md) · [学习目录](../../../00_学习目录.md) · [下一课 · 47](./47_客户端怎么收到配置_OnRep_PawnData.md)

**打开手写文件**　[LyraPawnExtensionComponent.h](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.h) · [LyraPawnExtensionComponent.cpp](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp)

**你要传给它的具体东西，就是主工程里的那份 `SimplePawnData` 数据资产的对象指针。** 已经在蓝图里选好了这份资产，就沿用那个值，不必在 `BeginPlay` 再传一次。

## 1. 先分清两种来源

```text
当前 Nexus 的做法
B_Hero_Default → 选 PawnExtensionComponent → Pawn Data 选 SimplePawnData
                                                   ↓
                                         成员 PawnData 已有值

原版 Lyra 生成新角色的一种做法
LyraGameMode → 获取这位玩家的 PawnData → 找新角色的 PawnExtension
                                          ↓
                                  SetPawnData(PawnData)
```

打开[原版 LyraGameMode.cpp 第 345～365 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameMode.cpp#L345)。第 360 行就是实际调用者。S01 沿用第三人称游戏模式，当前主工程源码里没有照搬这个生成流程。

## 2. 给扩展组件加写入入口

在 `.h` 的 `public:` 里，放到整个 `GetPawnData<T>()` 结束之后、`protected:` 之前。

```cpp
// 由生成角色的服务端传入配置，同一角色只接受一次有效赋值。
void SetPawnData(const ULyraPawnData* InPawnData);
```

在 `.cpp` 文件末尾另起一个函数。入参 `InPawnData` 由调用者提供，只读。没有出参和返回值。

```cpp
// 生成端在数据尚未指定时写入配置，并请求同步。
void ULyraPawnExtensionComponent::SetPawnData(const ULyraPawnData* InPawnData)
{
    if (InPawnData && !PawnData && GetOwner()->HasAuthority())
    {
        PawnData = InPawnData;
        GetOwner()->ForceNetUpdate();
        CheckDefaultInitialization();
    }
}
```

## 3. 用同一份资产走两遍

| 条件 | 第一次传入，成员原本为空 | 蓝图已经选好，又传一次 |
| --- | --- | --- |
| `InPawnData` 传来有效对象了吗 | 是 | 是 |
| `!PawnData` 旧成员还空吗 | 是 | 否 |
| `GetOwner()->HasAuthority()` 拥有者有权威吗 | 假设是 | 前面已失败，跳过 |
| 结果 | 保存引用，尝试推进状态 | 保留原有配置 |

`PawnData = InPawnData` 只保存对象引用。`ForceNetUpdate()` 请求拥有者尽快参与网络更新，客户端何时收到还取决于复制条件。最后无参调用 `CheckDefaultInitialization()`，让本机第 40 课的条件重新判断。

**别再写一个查找函数。** 你的 `FindPawnExtensionComponent` 已经在头文件中实现，和[原版第 48 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.h#L48)一样。主工程把实现移到了 `.cpp`，两种写法只留一份。

**对照源码**　[Nexus · LyraPawnExtensionComponent.cpp 第 100 行](../../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L100) · [Lyra 原版第 76 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L76) · [按文件查说明](../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp.md)

---

[下一课 · 47　客户端怎么知道 PawnData 到了？](./47_客户端怎么收到配置_OnRep_PawnData.md)
