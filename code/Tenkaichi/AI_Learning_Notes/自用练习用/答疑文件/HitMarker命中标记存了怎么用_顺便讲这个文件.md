# 命中标记存了之后怎么用（顺便说这个文件干嘛）

> 疑问：`LyraWeaponStateComponent.cpp:103-134`（`AddUnconfirmedServerSideHitMarkers`）
> 你说"这里记住了，然后咋使用呢？"——好，这份专讲**存进去之后谁取出来、怎么用**。

---

## 先记你圈的那段在干嘛

**开枪后，把"我打中了哪几个位置"记下来，先存着不显示。**

```
命中位置 → 转成屏幕坐标 → 存进 UnconfirmedServerSideHitMarkers（"未确认"列表）
```

**为什么"未确认"**：联机时客户端开枪先看到命中，要等服务器确认"真的打中了"才显示标记——防作弊、防误显示。

---

## 存了之后，三步用起来

### ① 谁调用存的（入口）

`LyraGameplayAbility_RangedWeapon.cpp:592`——射击技能打完命中检测后：

```cpp
WeaponStateComponent->AddUnconfirmedServerSideHitMarkers(TargetData, FoundHits);
//                                                        ↑ 命中结果
```

### ② 服务器确认后，搬到"已确认"列表

`LyraWeaponStateComponent.cpp:66-101`（`ClientConfirmTargetData`）：

```cpp
// 服务器回来说"这批命中确认了"
if (bSuccess && ...)
{
    // 从"未确认"里挑出成功的，搬进"已确认"列表
    LastWeaponDamageScreenLocations.Add(Entry);   // 第 91 行
}
UnconfirmedServerSideHitMarkers.RemoveAt(i);      // 第 97 行：未确认的清掉
```

**两个列表**：
- `UnconfirmedServerSideHitMarkers` = 暂存，等确认
- `LastWeaponDamageScreenLocations` = 确认过的，给 UI 用

### ③ UI 取出来画准星

`SHitMarkerConfirmationWidget.cpp:35-63`（准星 Widget 的绘制函数）：

```cpp
// UI 每帧绘制时，问组件要"已确认的命中位置"
WeaponStateComponent->GetLastWeaponDamageScreenLocations(OUT 位置列表);

// 在每个位置画一个 X（命中标记）
for (命中位置 : 位置列表)
{
    画一个标记(位置, 图标);
}
```

**这就是"用"**：玩家看到屏幕上那些"X"命中标记，就是从这来的。

---

## 一条链串起来

```
开枪 → 命中检测 → ① 存进"未确认"列表（你圈的那段）
                      ↓ 等服务器确认
                  ② 确认后搬进"已确认"列表
                      ↓ UI 每帧读取
                  ③ 准星 Widget 在屏幕上画 X
```

---

## 顺便：这个文件（`LyraWeaponStateComponent`）是干嘛的

**一句话：管武器的"命中反馈状态"——记录打中哪、等服务器确认、给 UI 提供准星标记。**

它做的事：
- 存命中位置（你圈的函数）
- 收服务器确认（`ClientConfirmTargetData`）
- 判断命中算不算成功（`ShouldShowHitAsSuccess`，看队伍关系能不能造成伤害）
- 给 UI 提供数据（`GetLastWeaponDamageScreenLocations`）

---

## 这个文件教的知识点

| 知识点 | 在哪 |
|---|---|
| `ProjectWorldToScreen` | 第 112 行——世界坐标转屏幕坐标（3D 位置 → 2D 屏幕点） |
| `UPhysicalMaterialWithTags` | 第 120 行——读材质标签判断命中部位（02 号文件） |
| `Emplace_GetRef` | 第 105 行——数组加一个元素并返回它的引用 |
| 客户端预测 + 服务器确认 | 整个"未确认 → 确认"两列表设计 |
| `AddDefaulted_GetRef` | 第 114 行——加默认构造元素并返回引用 |

---

## 一句话记住

> **这段是"先记下来"，`ClientConfirmTargetData` 是"确认后转正"，UI 是"取出来画 X"。** 三个角色：存 → 确认 → 显示。

---

## 依据清单

- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Weapons\LyraWeaponStateComponent.cpp:66-134`（确认 + 存，疑问处 103-134）
- 同文件 `.h:54-91` —— 两个列表、三个接口
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Weapons\LyraGameplayAbility_RangedWeapon.cpp:573,592` —— 谁调用存的
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\UI\Weapons\SHitMarkerConfirmationWidget.cpp:35-63` —— UI 取出来画
