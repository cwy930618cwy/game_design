# InitState 注册了，谁触发？

> 疑问：`LyraGameplayTags三个tag举例.md:18-39` 里注册了四个状态（`Spawned`→`DataAvailable`→`DataInitialized`→`GameplayReady`），**谁推动它们往前走**？
>
> **一句话**：`LyraGameInstance` 只**定规则**（四步和依赖），真正**推进**的是 `ULyraPawnExtensionComponent`（角色身上的扩展组件）——它调 `TryToChangeInitState` 一步步推进。

---

## 两个角色，别搞混

| 谁 | 干什么 | 类比 |
|---|---|---|
| `LyraGameInstance.cpp:157-163` | **注册**四个状态 + 依赖关系 | 定好"游戏规则：要过 4 关，第 2 关要等第 1 关" |
| `LyraPawnExtensionComponent.cpp` | **推进**状态（触发） | 玩家实际去闯关、过关 |

注册只是"告诉系统有这四关"，**不会自动走**。得有人喊"开始"和"下一关"。

---

## 触发链（权威源 `LyraPawnExtensionComponent.cpp`）

### ① 起点：组件 BeginPlay 主动推第一步

```cpp
// :53-65
RegisterInitStateFeature();                                    // 注册自己是"状态参与者"
BindOnActorInitStateChanged(NAME_None, FGameplayTag(), false);  // 监听别人状态变化
ensure(TryToChangeInitState(LyraGameplayTags::InitState_Spawned));  // ★ 推到 Spawned
CheckDefaultInitialization();                                  // ★ 尝试往下推
```

**`TryToChangeInitState(Spawned)` 就是第一脚**——角色组件一诞生，自己把状态推到 `Spawned`。

### ② 自动往下推：`CheckDefaultInitialization()`

```cpp
// :213-221
void ULyraPawnExtensionComponent::CheckDefaultInitialization()
{
    CheckDefaultInitializationForImplementers();
    static const TArray<FGameplayTag> StateChain = {
        InitState_Spawned, InitState_DataAvailable,
        InitState_DataInitialized, InitState_GameplayReady };
    ContinueInitStateChain(StateChain);   // ★ 沿链尝试推进
}
```

`ContinueInitStateChain` 是引擎函数：**问"能不能进下一关？"能就进，进了再问下一关**——一路推到推不动为止。

### ③ 能不能进：靠 `CanChangeInitState` 判断

```cpp
// :224-270（精简）
bool CanChangeInitState(... CurrentState, DesiredState) const
{
    // Spawned → DataAvailable：PawnData 设好了吗？
    if (CurrentState == Spawned && DesiredState == DataAvailable)
        return PawnData != nullptr;

    // DataAvailable → DataInitialized：所有 feature 都到 DataAvailable 了吗？
    else if (... DataInitialized)
        return Manager->HaveAllFeaturesReachedInitState(Pawn, DataAvailable);

    // DataInitialized → GameplayReady：所有 feature 都到 DataInitialized 了吗？
    ...
}
```

**每一关有门槛**：
- `Spawned` → `DataAvailable`：**`PawnData` 设好了**（`SetPawnData` 时会调 `CheckDefaultInitialization()`，`:97`）
- `DataAvailable` → `DataInitialized`：**所有 feature 都到了 DataAvailable**
- `DataInitialized` → `GameplayReady`：**所有 feature 都到了 DataInitialized**

### ④ 别人推的时候我跟进：`OnActorInitStateChanged`

```cpp
// :280-287
void OnActorInitStateChanged(const FActorInitStateChangedParams& Params)
{
    if (Params.FeatureState == InitState_DataAvailable)
        CheckDefaultInitialization();   // 别人到了 DataAvailable → 我再试推
}
```

**状态是全局协作的**——某个 feature 到位了，通过回调通知，组件就再试一次推进。

---

## 谁在设 `PawnData`（第一道门槛的钥匙）

回到你之前问过的 `LyraGameMode.cpp:516`：

```
GameMode 生成 Pawn → PawnExtComp->SetPawnData(PawnData)
  → SetPawnData 里调 CheckDefaultInitialization()（权威源 :97）
  → 门槛满足 → 从 Spawned 推到 DataAvailable
  → 继续推到 DataInitialized → GameplayReady
```

**这就串起来了**：GameMode 塞 PawnData 那一下，就是推动初始化状态的**第一把钥匙**。

---

## 一条链串起来

```
角色生成
  ↓
PawnExtensionComponent::BeginPlay
  → TryToChangeInitState(Spawned)  ★ 第一脚
  ↓
GameMode 调 SetPawnData
  → CheckDefaultInitialization()   ★ 第二脚
  → CanChangeInitState 判断"PawnData 有了" → 推到 DataAvailable
  ↓
所有 feature 都 DataAvailable 了
  → 推到 DataInitialized → 推到 GameplayReady
  ↓
角色可以正式玩了
```

---

## 一句话记住

> **注册 = 定规则（GameInstance），触发 = 闯关（PawnExtensionComponent）。**
> 触发靠三个动作：`TryToChangeInitState(Spawned)` 起头、`SetPawnData` 开门、`CheckDefaultInitialization` 一路往下推。

---

## 依据清单

**你的还原工程**
- `Source\LyraGame\System\LyraGameInstance.cpp:157-163` —— 注册四步（疑问处）

**权威源 5.6（推进逻辑，S11 才复刻到你的工程）**
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Character\LyraPawnExtensionComponent.cpp:53-65` —— BeginPlay 起头推进
- 同文件 `:97,200-210,213-221` —— `CheckDefaultInitialization` 调用点
- 同文件 `:224-270` —— `CanChangeInitState` 各关门槛
- 同文件 `:272-287` —— `HandleChangeInitState` + `OnActorInitStateChanged`

**相关**
- `LyraGameplayTags三个tag举例.md` —— 四个 InitState 标签的定义和注册
- `机器人到底在哪生成的_SpawnOneBot逐层拆解.md` —— `CheckDefaultInitialization` 的调用场景
