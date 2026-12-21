# `PhysicalMaterialWithTags` 总结：目前查下来就是做弱点的

> 这两个文件本身极小（`.h` 42 行 + `.cpp` 15 行），**就给物理材质加了一个 `Tags` 字段**。
> Lyra 里查到的用途：**全在"爆头/弱点"这条链上**。

---

## 这两个文件干了什么

```cpp
// .h:29-41 —— 继承物理材质，只多一个字段
class UPhysicalMaterialWithTags : public UPhysicalMaterial
{
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FGameplayTagContainer Tags;   // ← 全部内容：一个标签容器
};

// .cpp:12-15 —— 空构造函数，转发给父类
```

**本质**：让策划在编辑器里给物理材质贴标签，代码按标签判断"打的是什么部位"。

---

**所以完整链路的第一环是**：
```
PA_Mannequin（物理资产）
  └─ head / neck 骨骼体 → PhysMaterialOverride = PhysMat_Player_WeakSpot（弱点）
  └─ 其他骨骼体        → PhysMaterialOverride = PhysMat_Player（普通）
       ↓ 子弹打中
   Hit.PhysMaterial 拿到对应材质 → 后面的 ③~⑥ 才成立
```

## 弱点链路（这 6 步就是全部用途）

```
① 角色网格的头/弱点部位
   → 材质 PhysMat_Player_WeakSpot（挂着 tag "Gameplay.Zone.WeakSpot"）

② 子弹打中 → Hit.PhysMaterial 拿到这个材质

③ LyraRangedWeaponInstance.cpp:131-146
   读材质 Tags → 查 MaterialDamageMultiplier 表 → 伤害 ×倍率

④ LyraWeaponStateComponent.cpp:120-127
   读材质 Tags → 找 Gameplay.Zone 开头 → 存进 HitZone

⑤ SHitMarkerConfirmationWidget.cpp:50
   用 HitZone 选准星图标 → 弱点显示不同 X

⑥ LyraGameplayAbility.cpp:307-312
   把材质 Tags 塞进伤害 GE 的目标标签
```

打中普通部位（`PhysMat_Player`，无 tag）→ ③⑤⑥ 都不触发 → 正常伤害、普通准星。

---

## 相关文件在哪（一张表）

### 代码文件

| 文件 | 作用 |
|---|---|
| `LyraGame\Physics\PhysicalMaterialWithTags.h/.cpp` | 你圈的：定义类 + `Tags` 字段 |
| `权威源\Physics\LyraCollisionChannels.h` | 01 号文件：碰撞通道别名（`Interaction` 通道） |
| `权威源\Weapons\LyraRangedWeaponInstance.cpp:131-146` | ③ 读标签算伤害倍率 |
| `权威源\Weapons\LyraWeaponStateComponent.cpp:120-127` | ④ 读标签存 HitZone |
| `权威源\UI\Weapons\SHitMarkerConfirmationWidget.cpp:50` | ⑤ 用 HitZone 选准星图标 |
| `权威源\AbilitySystem\Abilities\LyraGameplayAbility.cpp:307-312` | ⑥ 标签塞进 GE |
| `权威源\Weapons\LyraGameplayAbility_RangedWeapon.cpp:148` | 开枪时 `bReturnPhysicalMaterial = true`（才能拿到材质） |

### 资产文件

| 资产 | 作用 |
|---|---|
| `Content\Characters\Heroes\PhysMat_Player_WeakSpot.uasset` | 弱点材质，挂 `Gameplay.Zone.WeakSpot` |
| `Content\Characters\Heroes\PhysMat_Player.uasset` | 普通身体材质，无 tag |
| `Content\Characters\Heroes\Mannequin\Rig\PA_Mannequin.uasset` | ★ **物理资产**：把上面两个材质**分配到骨骼体**上（头/脖子 = WeakSpot，其他 = 普通） |
| `ShooterCore\Content\Weapons\Rifle\B_WeaponInstance_Rifle.uasset` | 配了弱点倍率的武器实例 |
| `ShooterCore\Content\Weapons\Pistol\B_WeaponInstance_Pistol.uasset` | 同上 |

**`PA_Mannequin` 为什么关键**：光有材质不够，得有人把它"挂到角色身上"。`PhysicsAsset` 为每个骨骼体（`SkeletalBodySetup`）存一个 `PhysMaterialOverride`——我从这个 uasset 里提取到 `head`、`neck_01...`、`spine_02...` 等骨骼体，以及两个材质的引用路径。

### 答疑文件（就在本目录）

| 文件 | 讲什么 |
|---|---|
| `PhysMat_Player两个材质谁用干嘛的.md` | 两个材质的区别和用途 |
| `弱点伤害倍率在哪配_教你在UE里搜.md` | 倍率表在哪个资产里、怎么搜 |
| `MaterialDamageMultiplier怎么实现的.md` | TMap 查表的实现机制（在总答疑目录） |
| `UE5里怎么搜谁用了这个类_哪个材质挂了tag.md` | 怎么在 UE 里搜这些资产 |
| `Class等于搜资产最好用.md` | `Class=` 搜法 |
| `选择使用此资产的Actor和哈希压缩日志是啥意思.md` | 右键这个 `.h` 的那次操作 |

---

## 一句话记住

> **这两个文件 = 给物理材质加个"标签栏"。Lyra 目前只用这一个标签（`Gameplay.Zone.WeakSpot`）做弱点：打中头 → 伤害加成 + 特殊准星。**

---

## 依据清单

- `E:\ue5\game_design\code\Tenkaichi\AI_Learning_Notes\自用练习用\LyraGame\Physics\PhysicalMaterialWithTags.h:1-42` / `.cpp:1-15`（疑问处）
- 权威源 `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\`（上表 6 个代码文件）
- 资产 `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Content\Characters\Heroes\PhysMat_Player*.uasset`（tag 从 uasset 提取）
- 资产 `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Plugins\GameFeatures\ShooterCore\Content\Weapons\`（武器实例）
