# `PhysMat_Player` 和 `PhysMat_Player_WeakSpot` 是干嘛的、谁用了

> 你用 `Class=PhysicalMaterialWithTags` 搜出这两个材质。答案：**挂在角色身上的"身体部位标签"，用来实现爆头/弱点双倍伤害 + 命中标记显示。**

---

## 一句话区别

| 材质 | 挂的 tag | 作用 |
|---|---|---|
| `PhysMat_Player` | **无 tag** | 普通身体部位 → 正常伤害 |
| `PhysMat_Player_WeakSpot` | `Gameplay.Zone.WeakSpot` | 弱点部位 → **伤害加成 + 特殊命中标记** |

（tag 是从 uasset 里真实提取的：`PhysMat_Player_WeakSpot.uasset` 里有 `Gameplay.Zone.WeakSpot`，`PhysMat_Player.uasset` 里没有）

---

## 谁用了它们

### ① 挂在角色网格上（谁"用"这个材质）

资产路径 `Characters/Heroes/PhysMat_Player*.uasset` —— 在**角色（英雄）的骨骼网格体**上，不同部位分配不同物理材质：

```
角色的头/弱点部位 → PhysMat_Player_WeakSpot
角色的其他部位   → PhysMat_Player
```

（用 UE 编辑器验证：打开角色 Mesh → 细节面板 → Physical Material 覆盖，或用你刚学的 Reference Viewer 看谁引用了它）

### ② 代码怎么读它们（三处）

**用途 A：弱点伤害加成**

`LyraRangedWeaponInstance.cpp:131-146`：

```cpp
// 子弹打中 → 读材质的 Tags → 查表算伤害倍率
for (FGameplayTag MaterialTag : PhysMatWithTags->Tags)
    if (MaterialDamageMultiplier.Find(MaterialTag))   // 比如 WeakSpot → 2.0
        CombinedMultiplier *= 倍率;
```

打中弱点 → 标签是 `Gameplay.Zone.WeakSpot` → 武器配置里这个标签对应倍率 2.0 → **双倍伤害**。

**用途 B：命中标记显示不同图标**

`LyraWeaponStateComponent.cpp:120-127`（你之前问的那段）：

```cpp
// 命中时读材质标签，找 Gameplay.Zone 开头的 → 存进 HitZone
if (MaterialTag.MatchesTag(TAG_Gameplay_Zone))   // TAG_Gameplay_Zone = "Gameplay.Zone"
    Entry.HitZone = MaterialTag;
```

`SHitMarkerConfirmationWidget.cpp:50` 用 `HitZone` 查表 → **弱点命中显示不同的准星图标**（比如黄色 X）。

**用途 C：给 GE 加目标标签**

`LyraGameplayAbility.cpp:307-312`：

```cpp
// 把命中材质的标签塞进 GE 的目标标签
Spec.CapturedTargetTags.GetSpecTags().AppendTags(PhysMatWithTags->Tags);
```

让伤害 GE 知道"打中的是弱点"，GE 里可以按这个标签做额外处理。

---

## 一条链串起来

```
子弹打中角色的头（弱点部位）
  → Hit.PhysMaterial = PhysMat_Player_WeakSpot
  → 它挂着 tag "Gameplay.Zone.WeakSpot"
  → ① 武器读 tag → MaterialDamageMultiplier 查表 → 伤害 ×2
  → ② 命中标记读 tag → 显示特殊准星图标
  → ③ GE 目标标签加上它 → 伤害系统知道打中弱点
```

打中身体（普通材质）→ 无 tag → 正常伤害、普通准星。

---

## 教的知识点

| 知识点 | 在哪 |
|---|---|
| `PhysicalMaterialWithTags` 的 `Tags` 字段 | 02 号文件，材质上挂标签 |
| `MaterialDamageMultiplier` 按标签查倍率 | `LyraRangedWeaponInstance.cpp:138` |
| `TAG_Gameplay_Zone` 父标签匹配 | `LyraWeaponStateComponent.cpp:17,124` |
| 命中部位 → 不同 UI 图标 | `SHitMarkerConfirmationWidget.cpp:50` |
| 材质标签 → GE 目标标签 | `LyraGameplayAbility.cpp:311` |

---

## 一句话记住

> **`PhysMat_Player` = 普通身体（无标签），`PhysMat_Player_WeakSpot` = 弱点（挂 `Gameplay.Zone.WeakSpot`）。** 角色网格上按部位分配，打中弱点伤害翻倍、准星图标还不一样。

---

## 依据清单

- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Content\Characters\Heroes\PhysMat_Player_WeakSpot.uasset` —— 提取出 tag `Gameplay.Zone.WeakSpot`
- 同目录 `PhysMat_Player.uasset` —— 无 tag
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Weapons\LyraRangedWeaponInstance.cpp:131-146` —— 按标签算伤害倍率
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Weapons\LyraWeaponStateComponent.cpp:17,120-127` —— 命中标记读 Zone 标签
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\AbilitySystem\Abilities\LyraGameplayAbility.cpp:307-312` —— 材质标签塞进 GE
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\UI\Weapons\SHitMarkerConfirmationWidget.cpp:50` —— 用 HitZone 选图标
