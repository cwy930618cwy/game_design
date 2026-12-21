# `SimplePawnData` 有人用吗？谁"继承"它？默认会动的主角是它吗？

> 先破一个误解：**`ULyraPawnData` 是一张"配置表资产"（数据类），不是角色类。** 没有"主角类继承 PawnData"这回事。
> 主角是 **`ALyraCharacter`**（C++ 类），它在运行时会去**读**一张 PawnData 资产。

---

## 一、`SimplePawnData` 有人用吗？—— 有，但不是 C++ 里用

C++ 源码里搜 `SimplePawnData` → **0 处**（`Source\` 下搜不到）。

它在**资产里**被引用：

| 谁引用了它 | 位置 |
|---|---|
| `Content\System\Experiences\B_LyraDefaultExperience.uasset` 的 `DefaultPawnData` 字段 | 该资产内含字符串 `SimplePawnData`（偏移 1343） |
| 默认 GameMode | `Config\DefaultEngine.ini:66` `GlobalDefaultGameMode=/Game/B_LyraGameMode.B_LyraGameMode_C` |

> 注意：`Config\DefaultGame.ini:56` 里 `[/Script/LyraGame.LyraAssetManager]` 的 `DefaultPawnData=` 指的是**另一个**资产：
> `/Game/Characters/Heroes/EmptyPawnData/DefaultPawnData_EmptyPawn.DefaultPawnData_EmptyPawn`
> 那是"最后兜底"用的空 PawnData（里面什么字段都没填）。

---

## 二、`SimplePawnData` 里面填了什么（从资产里读出来的）

`Content\Characters\Heroes\SimplePawnData\SimplePawnData.uasset`：

```text
PawnClass         = /Game/Characters/Heroes/B_SimpleHeroPawn   （蓝图 Pawn 类）
InputConfig       = /Game/Input/InputData_SimplePawn
DefaultCameraMode = /Game/Characters/Cameras/CM_ThirdPerson
（AbilitySets / TagRelationshipMapping 这两个字段在资产里没有出现）
```

---

## 三、"默认会动的主角"到底是哪个类

**不是继承 PawnData，是 `ALyraCharacter` 子类链。**

```text
AActor
 └─ APawn
     └─ AModularPawn / AModularCharacter（ModularGameplay 插件）
         └─ ALyraCharacter                  C++：Source\LyraGame\Character\LyraCharacter.h:98
             │   class ALyraCharacter : public AModularCharacter,
             │       public IAbilitySystemInterface,
             │       public IGameplayCueInterface,
             │       public IGameplayTagAssetInterface,
             │       public ILyraTeamAgentInterface
             │
             ├─ Character_Default（蓝图）            Content\Characters\Character_Default
             │    └─ B_Hero_Default（蓝图）           Content\Characters\Heroes\B_Hero_Default
             │         └─ B_SimpleHeroPawn（蓝图）    Content\Characters\Heroes\B_SimpleHeroPawn
             │
             └─ ALyraCharacterWithAbilities（C++）   LyraCharacterWithAbilities.h:18
```

**`B_SimpleHeroPawn` 的 `NativeParentClass = /Script/LyraGame.LyraCharacter`**（从资产里读到的字符串）：
它的蓝图父类链是 `B_SimpleHeroPawn → B_Hero_Default → Character_Default → LyraCharacter`。

**所以"会动的主角" = `ALyraCharacter` 的蓝图子类 `B_SimpleHeroPawn`**，而 `SimplePawnData.PawnClass` 正指向它：

```text
SimplePawnData.PawnClass ──▶ B_SimpleHeroPawn ──▶ (父类链) ──▶ ALyraCharacter
```

---

## 四、为什么说 PawnData 只是"数据不是类型"

| | 是什么 | 关系 |
|---|---|---|
| `ULyraPawnData` | `UPrimaryDataAsset` 子类（**数据资产**） | 被读取的配置 |
| `ALyraCharacter` | Pawn/角色类（**代码类**） | 真正在场景里跑的那个东西 |
| `B_SimpleHeroPawn` | `ALyraCharacter` 的蓝图子类 | `SimplePawnData.PawnClass` 指向它 |

**没有任何类"继承 `ULyraPawnData`"**（源码里搜 `public ULyraPawnData` → 0 处）。
所有出现 `ULyraPawnData` 的地方都是"类型名 + 指针/引用"，例如：

```cpp
const ULyraPawnData* PawnData = PawnExtComp->GetPawnData<ULyraPawnData>();   // 只是变量类型
TObjectPtr<const ULyraPawnData> PawnData;                                   // 只是成员类型
```

真正"干活"的角色继承的是 `ALyraCharacter`。

---

## 五、数据是怎么串起来的（一图看懂）

```text
Config\DefaultEngine.ini:66   GlobalDefaultGameMode = B_LyraGameMode
        │
        ▼
B_LyraDefaultExperience（Experience 资产）
        │  DefaultPawnData
        ▼
SimplePawnData（ULyraPawnData 资产）
        │  PawnClass
        ▼
B_SimpleHeroPawn（蓝图） ── 父类链 ──▶ ALyraCharacter（C++）
        │  InputConfig
        ▼
InputData_SimplePawn ── 绑定输入 ── 才会"动"

（兜底：Config\DefaultGame.ini:56 AssetManager.DefaultPawnData = DefaultPawnData_EmptyPawn）
```

---

## 六、一句话记住

> **`SimplePawnData` 是"配置表"，没人继承它，但被 `B_LyraDefaultExperience` 的 `DefaultPawnData` 字段引用；它指向的 `PawnClass` 才是主角类 `B_SimpleHeroPawn → ALyraCharacter`。**
> 想改"默认移动的主角"，改的是 `SimplePawnData.PawnClass` 指向的蓝图，不是改 PawnData 的继承。

---

## 依据清单

- `Config\DefaultEngine.ini:66` —— `GlobalDefaultGameMode=/Game/B_LyraGameMode.B_LyraGameMode_C`
- `Config\DefaultGame.ini:56` —— `[/Script/LyraGame.LyraAssetManager] DefaultPawnData=DefaultPawnData_EmptyPawn`
- `Source\LyraGame\Character\LyraCharacter.h:98` —— `class ALyraCharacter : public AModularCharacter, ...`
- `Source\LyraGame\Character\LyraCharacterWithAbilities.h:18` —— `ALyraCharacterWithAbilities : public ALyraCharacter`
- `Source\LyraGame\Character\LyraPawnData.h:25` —— `ULyraPawnData : public UPrimaryDataAsset`
- `Source\LyraGame\GameModes\LyraGameMode.cpp:45-78` —— `GetPawnDataForController` 三级回退
- `Source\LyraGame\GameModes\LyraGameMode.cpp:332-343` —— `GetDefaultPawnClassForController_Implementation` 读 `PawnData->PawnClass`
- 资产 `Content\Characters\Heroes\SimplePawnData\SimplePawnData.uasset` —— `PawnClass=/Game/Characters/Heroes/B_SimpleHeroPawn`、`InputConfig=/Game/Input/InputData_SimplePawn`、`DefaultCameraMode=/Game/Characters/Cameras/CM_ThirdPerson`
- 资产 `Content\Characters\Heroes\B_SimpleHeroPawn.uasset` —— `NativeParentClass=/Script/LyraGame.LyraCharacter`，父类链 `B_SimpleHeroPawn → B_Hero_Default → Character_Default → LyraCharacter`
- 资产 `Content\System\Experiences\B_LyraDefaultExperience.uasset` —— `DefaultPawnData` 含 `SimplePawnData`
- `Source\` 全局搜 `SimplePawnData` / `public ULyraPawnData` —— 0 处