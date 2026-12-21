# `LyraPawnData` 在 Lyra 项目里哪里用到

> 对应源码：`E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\`
> 它**不只是数据容器**：整个角色的「生成 → 能力 → 输入 → 相机」都靠它。

---

## 一、一张图看懂它在哪被用

```text
                   ┌──────────────────────────────┐
                   │  ULyraPawnData（数据资产）    │
                   │  PawnClass                    │
                   │  AbilitySets                  │
                   │  TagRelationshipMapping       │
                   │  InputConfig                  │
                   │  DefaultCameraMode            │
                   └──────┬───────────────────────┘
                          │ 被读
      ┌───────────────────┼────────────────────┬─────────────────┐
      ▼                   ▼                    ▼                 ▼
 ALyraGameMode     ULyraPawnExtension-    ULyraHeroComponent   ALyraPlayerState
 (选 Pawn 类)        Component (存起来)     (输入+相机)         (能力集)
```

---

## 二、逐个使用点（按流程顺序）

### ① 存进玩家身上：`LyraPlayerState` + `LyraPawnExtensionComponent`

**`ALyraPlayerState::SetPawnData`**（`Player\LyraPlayerState.cpp:185-212`）：

```cpp
void ALyraPlayerState::SetPawnData(const ULyraPawnData* InPawnData)
{
    ...
    PawnData = InPawnData;

    for (const ULyraAbilitySet* AbilitySet : PawnData->AbilitySets)   // ★ 用 AbilitySets
    {
        AbilitySet->GiveToAbilitySystem(AbilitySystemComponent, nullptr);
    }
    ...
}
```

**`ULyraPawnExtensionComponent::SetPawnData`**（`Character\LyraPawnExtensionComponent.cpp:76-98`）：

```cpp
PawnData = InPawnData;      // 存到组件成员 TObjectPtr<const ULyraPawnData>
Pawn->ForceNetUpdate();     // 网络同步
CheckDefaultInitialization();
```

---

### ② 生成 Pawn：`ALyraGameMode`

**`GetPawnDataForController`**（`GameModes\LyraGameMode.cpp:45-78`）——按 3 级回退找 PawnData：

```text
1. PlayerState 上已有的 PawnData（玩家中途换过 / 复活沿用）
2. 当前 Experience 的 DefaultPawnData（Experience->DefaultPawnData）
3. AssetManager 的全局默认（ULyraAssetManager::Get().GetDefaultPawnData()）
```

**`GetDefaultPawnClassForController_Implementation`**（`:332-343`）：

```cpp
if (const ULyraPawnData* PawnData = GetPawnDataForController(InController))
{
    if (PawnData->PawnClass)      // ★ 用 PawnClass
    {
        return PawnData->PawnClass;
    }
}
return Super::GetDefaultPawnClassForController_Implementation(InController);
```

**`SpawnDefaultPawnAtTransform_Implementation`**（`:345-369`）：

```cpp
SpawnActor<APawn>(PawnClass, ...)       // 先按 PawnClass 生成
if (ULyraPawnExtensionComponent* PawnExtComp = FindPawnExtensionComponent(SpawnedPawn))
{
    PawnExtComp->SetPawnData(PawnData); // 再把 PawnData 塞给新 Pawn
}
```

---

### ③ 输入：`ULyraHeroComponent::InitializePlayerInput`

`Character\LyraHeroComponent.cpp:246-286`：

```cpp
if (const ULyraPawnData* PawnData = PawnExtComp->GetPawnData<ULyraPawnData>())
{
    if (const ULyraInputConfig* InputConfig = PawnData->InputConfig)   // ★ 用 InputConfig
    {
        ...
        LyraIC->AddInputMappings(InputConfig, Subsystem);
        LyraIC->BindAbilityActions(InputConfig, this, ...);
        LyraIC->BindNativeAction(InputConfig, LyraGameplayTags::InputTag_Move, ...);
        LyraIC->BindNativeAction(InputConfig, LyraGameplayTags::InputTag_Look_Mouse, ...);
    }
}
```

**没这个 PawnData → 输入映射全都绑不上，按键没反应**。

---

### ④ 相机：`ULyraHeroComponent::DetermineDefaultCameraMode`

`Character\LyraHeroComponent.cpp:484-492`：

```cpp
if (const ULyraPawnData* PawnData = PawnExtComp->GetPawnData<ULyraPawnData>())
{
    return PawnData->DefaultCameraMode;   // ★ 用 DefaultCameraMode
}
```

---

### ⑤ 能力标签关系：`ULyraPawnExtensionComponent::InitializeAbilitySystem`

`Character\LyraPawnExtensionComponent.cpp:144-147`：

```cpp
if (ensure(PawnData))
{
    InASC->SetTagRelationshipMapping(PawnData->TagRelationshipMapping);   // ★ 用 TagRelationshipMapping
}
```

---

### ⑥ 全局兜底：`ULyraAssetManager`

`System\LyraAssetManager.cpp:139-142` + `.h:97`：

```cpp
UPROPERTY(Config)
TSoftObjectPtr<ULyraPawnData> DefaultPawnData;          // .h:97 配置里配的默认 PawnData

const ULyraPawnData* ULyraAssetManager::GetDefaultPawnData() const
{
    return GetAsset(DefaultPawnData);                    // .cpp:141
}
```

---

## 三、五个字段分别被谁读

| 字段 | 读取方 | 位置 | 作用 |
|---|---|---|---|
| `PawnClass` | `ALyraGameMode` | `LyraGameMode.cpp:336` | 生成哪个 Pawn 类 |
| `AbilitySets` | `ALyraPlayerState::SetPawnData` | `LyraPlayerState.cpp:203` | 给 ASC 授予能力集 |
| `TagRelationshipMapping` | `ULyraPawnExtensionComponent::InitializeAbilitySystem` | `LyraPawnExtensionComponent.cpp:146` | 能力标签阻塞关系 |
| `InputConfig` | `ULyraHeroComponent::InitializePlayerInput` | `LyraHeroComponent.cpp:250` | 绑定输入动作 |
| `DefaultCameraMode` | `ULyraHeroComponent::DetermineDefaultCameraMode` | `LyraHeroComponent.cpp:488` | 默认相机模式 |

---

## 四、Content 里的真实资产

```text
E:\ue5\LyraStarterGame5.6\LyraStarterGame\Content\Characters\Heroes\
├─ EmptyPawnData\DefaultPawnData_EmptyPawn.uasset
└─ SimplePawnData\SimplePawnData.uasset
```

打开 `SimplePawnData` 就能看到那五个字段填了什么。

---

## 五、一句话记住

> **`LyraPawnData` 是角色的"出厂配置单"**：GameMode 拿它的 `PawnClass` 生成角色，PlayerState 拿它的 `AbilitySets` 发能力，HeroComponent 拿它的 `InputConfig`/`DefaultCameraMode` 绑输入和相机，PawnExtensionComponent 拿它的 `TagRelationshipMapping` 配能力标签关系。

---

## 依据清单

- `Source\LyraGame\Character\LyraPawnExtensionComponent.cpp:76-98` —— `SetPawnData`（存）
- `Source\LyraGame\Character\LyraPawnExtensionComponent.cpp:144-147` —— `SetTagRelationshipMapping`
- `Source\LyraGame\Character\LyraHeroComponent.cpp:156-160, 248-250, 486-489` —— 三次 `GetPawnData<ULyraPawnData>()`
- `Source\LyraGame\GameModes\LyraGameMode.cpp:45-78, 332-343, 345-369` —— 三级回退 + `PawnClass` + `SetPawnData`
- `Source\LyraGame\Player\LyraPlayerState.cpp:109-122, 185-212` —— `OnExperienceLoaded` 取 + `AbilitySets` 授予
- `Source\LyraGame\System\LyraAssetManager.cpp:139-142`、`.h:97` —— `DefaultPawnData`
- `Content\Characters\Heroes\EmptyPawnData\DefaultPawnData_EmptyPawn.uasset`、`SimplePawnData\SimplePawnData.uasset` —— 真实资产