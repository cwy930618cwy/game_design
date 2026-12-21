# `Gameplay.Zone.WeakSpot → 倍率` 在哪配？教你在 UE 里搜

> 你问上一份写的"武器配置里 WeakSpot 对应 2.0"到底在哪。
> **先纠正**：我写的 `2.0` 是**举例**，真实倍率要你自己打开资产看——这份教你**用 UE 自己搜出来**。

---

## 先懂一句：这个表配在"武器实例资产"里

`MaterialDamageMultiplier` 字段定义在：

```cpp
// LyraRangedWeaponInstance.h:186-190
UPROPERTY(EditAnywhere, Category = "Weapon Config")
TMap<FGameplayTag, float> MaterialDamageMultiplier;   // ← 标签 → 倍率的表
```

它是 `ULyraRangedWeaponInstance`（远程武器实例）的字段——**配在武器实例资产上**，不是写在代码里。

---

## 在 UE 里搜出来（一步步点）

### 为什么 `Class=LyraRangedWeaponInstance` / `Class=LyraEquipmentDefinition` 搜不到（你踩的坑）

**根因**：Lyra 的武器实例**不是 C++ 类本身的资产，而是蓝图派生类资产**——名字叫 `B_WeaponInstance_Rifle`、`B_WeaponInstance_Pistol`，而且放在 **ShooterCore 插件**里（不是主游戏的 Content）。

`Class=` 匹配的是资产的**资产类**（`AssetTextFilter.cpp:594` 的 `NAME_Class`）。蓝图资产的资产类是 `Blueprint`，它的**父类**才是 `LyraRangedWeaponInstance`——所以搜 C++ 类名搜不到。

### 正确搜法（3 种，任选）

**方法 A：直接搜资产名（最简单）**

```
内容浏览器搜索框输入：
B_WeaponInstance
```

会列出所有武器实例蓝图。真实资产（我查到的）：

```
ShooterCore/Content/Weapons/B_WeaponInstance_Base.uasset
ShooterCore/Content/Weapons/Pistol/B_WeaponInstance_Pistol.uasset   ← 有 WeakSpot 配置
ShooterCore/Content/Weapons/Rifle/B_WeaponInstance_Rifle.uasset    ← 有 WeakSpot 配置
```

**注意**：这些在 **ShooterCore 插件**里——内容浏览器默认可能只显示主游戏 Content，要勾选 **"显示插件内容"(Show Plugin Content)** 才能看到（内容浏览器左侧 Sources 面板 → 勾选 `Shooter Core`）。

**方法 B：搜蓝图类**

```
Class=Blueprint
```
然后配合名字 `WeaponInstance` 筛选。

**方法 C：从武器反查**
打开 `B_Rifle` / `B_Pistol` 这类武器蓝图 → 找 `Instance Type` 字段（装备定义里 `LyraEquipmentDefinition.h:47`）→ 它指向的就是 `B_WeaponInstance_Rifle`。

（我已经从 uasset 里验证过：`B_WeaponInstance_Rifle` 和 `B_WeaponInstance_Pistol` 里**确实有** `Gameplay.Zone.WeakSpot` 和 `MaterialDamageMultiplier` 两个字符串）

### 第 2 步：打开资产，找那个表

```
双击打开搜到的武器实例资产（比如 B_Weapon 相关）
→ 细节面板（Details）
→ 找分类 "Weapon Config"（字段 UPROPERTY 的 Category）
→ 里面就是 Material Damage Multiplier（标签 → 倍率 的表）
```

### 第 3 步：看 WeakSpot 那一行

表里每一行是 `标签 : 数值`：

```
Gameplay.Zone.WeakSpot   : ???    ← 这就是弱点倍率，点开看真实值
（我写的 2.0 只是举例，真实值以这里为准）
```

**没找到 WeakSpot 行**？说明这把武器没配弱点加成——换其他武器实例资产再找（步枪/手枪/霰弹枪各有一个）。

---

## 如果 `Class=` 搜不到武器实例

武器实例可能是**运行时创建**的（装备时 new 出来，不是独立资产）。这时去搜**引用了它的装备定义**：

```
1. 内容浏览器搜：Class=LyraEquipmentDefinition
2. 逐个打开，看 Instance Type 字段
3. 找到 Instance Type = RangedWeapon 的那个
4. 打开那个实例类的 CDO / 蓝图 → Weapon Config → Material Damage Multiplier
```

---

## 为什么用 `Class=` 而不用过滤器

（你前面踩过的坑）过滤器菜单只有引擎大类（Material、Texture），**没有自定义子类**。`Class=` 直接比资产的类名（`AssetTextFilter.cpp:18,585-598`），才能搜到 `LyraRangedWeaponInstance` 这种自定义类。

---

## 一句话记住

> **`MaterialDamageMultiplier` 表在武器实例资产的 "Weapon Config" 分类里。** 用 `Class=LyraRangedWeaponInstance` 搜出来 → 打开 → 找 `Material Damage Multiplier` → 看 `Gameplay.Zone.WeakSpot` 那一行的真实数值（我写的 2.0 只是举例）。

---

## 依据清单

- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Weapons\LyraRangedWeaponInstance.h:186-190` —— `MaterialDamageMultiplier` 字段定义（Category = "Weapon Config"）
- 同文件 `.cpp:131-146` —— 按标签查倍率的代码
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Equipment\LyraEquipmentDefinition.h:45-47` —— `InstanceType` 字段（武器实例类配在这）
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Equipment\LyraEquipmentManagerComponent.cpp:78` —— 用 `EquipmentCDO->InstanceType` 创建实例
- 引擎 `AssetTextFilter.cpp:18,585-598` —— `Class=` 搜索语法的实现

**相关**：`PhysMat_Player两个材质谁用干嘛的.md`（弱点材质的用途）、`UE5里怎么搜谁用了这个类_哪个材质挂了tag.md`（`Class=` 搜法）
