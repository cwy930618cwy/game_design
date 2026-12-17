# `LyraGameMode.cpp` 总结（733 行压成一张图）

> 来源：`Source\LyraGame\GameModes\LyraGameMode.cpp:1-733`
>
> **一句话**：这个类是**对局的"总导演"**——决定这一局用哪个 Experience、生成什么样的 Pawn、玩家从哪出生、挂了怎么重生，以及专用服务器怎么开服。

---

## 一、为什么需要它（先讲 why）

UE 自带的 `AGameModeBase` 只管最基本的"开一局"。Lyra 要额外做三件它不管的事：

1. 这一局的内容不是写死的，而是由一个叫 **Experience** 的数据资产决定（要动态选、动态加载）
2. 玩家生成什么角色，不由 GameMode 写死，而要按 **PawnData** 查
3. 出生点/重生逻辑交给**组件**处理，GameMode 只负责转调

所以 LyraGameMode 的大部分代码都是**覆写父类函数**，把默认行为换成"查数据 + 转调组件"。

---

## 二、全文件分成 7 块

| 块 | 函数 | 行号 | 一句话 |
|---|---|---|---|
| ① 构造 | `ALyraGameMode()` | 62-80 | 把 7 个默认类全换成 Lyra 版 |
| ② Experience 选择 | `InitGame()` → `HandleMatchAssignmentIfNotExpectingOne()` → `OnMatchAssignmentGiven()` | 128-242, 413-434 | 按优先级挑出这局用哪个 Experience |
| ③ 专用服务器 | `TryDedicatedServerLogin()` → `OnUserInitializedForDedicatedServer()` → `HostDedicatedServerMatch()` | 245-410 | 服务器登录 + 开服 |
| ④ 查 Pawn 数据 | `GetPawnDataForController()` | 83-125 | 三级回退找 PawnData |
| ⑤ 生成 Pawn | `SpawnDefaultPawnAtTransform_Implementation()` 等 | 474-548 | 按 PawnData 生成角色并挂组件 |
| ⑥ 出生点/重生 | `ChoosePlayerStart` `FailedToRestartPlayer` 等 | 550-637, 663-733 | 全交给出生点管理组件 |
| ⑦ 回调注册 | `InitGameState()` | 639-651 | 注册"Experience 加载完"回调 |

---

## 三、① 构造函数：7 个类全换成 Lyra 版

`（62-80）` 一行一个，全是 `ClassName = XXX::StaticClass();`：

| 字段 | 换成 |
|---|---|
| `GameStateClass` | `ALyraGameState` |
| `GameSessionClass` | `ALyraGameSession` |
| `PlayerControllerClass` | `ALyraPlayerController` |
| `ReplaySpectatorPlayerControllerClass` | `ALyraReplayPlayerController` |
| `PlayerStateClass` | `ALyraPlayerState` |
| `DefaultPawnClass` | `ALyraCharacter` |
| `HUDClass` | `ALyraHUD` |

**为什么**：父类默认是原生类，这里一刀切全换成 Lyra 自己的子类，后面所有逻辑才有 Lyra 组件可用。

---

## 四、② Experience 选择：全文件的主线

这是最重要的流程，串起三个函数：

```
InitGame() (128-135)
  └─ SetTimerForNextTick → 下一帧再判（给启动设置留时间）
       └─ HandleMatchAssignmentIfNotExpectingOne() (138-242)
            按优先级挑 Experience ID：
            ① URL 选项 ?Experience=xxx        (158-166)
            ② 编辑器：开发者设置覆盖值        (169-175)
            ③ 命令行 -Experience=xxx           (178-196)
            ④ 世界设置里配的默认值             (199-209)
            ⑤ 查不到资产 → 报错并回退         (216-222)
            ⑥ 还无效 → 默认 B_LyraDefaultExperience (225-238)
                 （若专用服务器则先去登录，return）
            ↓
          OnMatchAssignmentGiven() (413-434)
            └─ ExperienceComponent->SetCurrentExperience(ID)
               → 组件开始真正加载
                    ↓ 加载完
       InitGameState 注册的回调 → OnExperienceLoaded() (437-457)
            └─ 遍历所有玩家控制器，给没 Pawn 的 RestartPlayer
```

**关键套路**：每个 `if` 都带 `!ExperienceId.IsValid()`——**先到先得**，高优先级先填，后面就不覆盖了。这就是"按优先级从上往下挑"的实现方式。

---

## 五、③ 专用服务器：登录 → 开服

三个函数串成一条链：

1. `TryDedicatedServerLogin()`（245-275）：只在**专用服务器 + 默认地图**时才注册；绑动态委托 `OnUserInitializeComplete`，发起在线登录
2. `OnUserInitializedForDedicatedServer()`（382-410）：登录回调（成功失败都继续开服），解绑委托后调 `HostDedicatedServerMatch(Online)`
   - 登录发起失败时，代码直接手动调一次回调（263-267）
3. `HostDedicatedServerMatch()`（278-379）：
   - 命令行读 `-UserExperience=` / `-Playlist=`
   → 加载所有 UserFacingExperience 资产
   → 找到指定项（找不到就用 `bIsDefaultExperience` 那项）
   → `CreateHostingRequest()` → `HostSession()` 真正开服

---

## 六、④ 查 PawnData：三级回退

`GetPawnDataForController()`（83-125）按顺序找，找到就返回：

```
① 控制器的 PlayerState 上设了 PawnData？ → 用它（86-98）
② 当前 Experience 里配了 DefaultPawnData？ → 用它（108-117）
③ 都没有 → AssetManager 的 GetDefaultPawnData()（120）
④ Experience 还没加载完 → 返回 nullptr（124）
```

**为什么三级**：玩家状态可能自带数据（如观战切换角色），没有就用这局配置的，再没有就用全局默认。

---

## 七、⑤ 生成 Pawn

`GetDefaultPawnClassForController_Implementation()`（474-489）调用④，取 `PawnData->PawnClass`，没有则走父类。

`SpawnDefaultPawnAtTransform_Implementation()`（492-548）流程：

```
SpawnActor<APawn> 时 bDeferConstruction=true（先生成、不构造完）
  └─ 找 Pawn 上的 ULyraPawnExtensionComponent
       └─ SetPawnData(查到的 PawnData)   ← 关键：数据先塞进组件
  └─ FinishSpawning()                    ← 再完成构造
```

**为什么延迟构造**：组件初始化时要读 PawnData，必须在 `FinishSpawning` 之前把数据设好，否则组件拿到空数据。

---

## 八、⑥ 出生点 / 重生：全转调组件

这一组函数基本是**两三行的转调**，GameMode 自己不实现逻辑：

| 函数 | 行号 | 做法 |
|---|---|---|
| `ShouldSpawnAtStartSpot()` | 551-555 | 恒 `false`（不用出生点） |
| `ChoosePlayerStart_Implementation()` | 570-581 | 转调 `PlayerSpawningComponent->ChoosePlayerStart()` |
| `FinishRestartPlayer()` | 584-595 | 先通知组件，再走父类 |
| `PlayerCanRestart_Implementation()` | 598-602 | 转调通用版 `ControllerCanRestart` |
| `ControllerCanRestart()` | 605-637 | 玩家/机器人分别判断，最后问组件 |
| `HandleStartingNewPlayer_Implementation()` | 558-567 | Experience 加载完才走父类（否则由 `OnExperienceLoaded` 补做） |
| `RequestPlayerRestartNextFrame()` | 664-685 | `SetTimerForNextTick` 下一帧重启（玩家/机器人各调不同函数） |
| `FailedToRestartPlayer()` | 696-733 | 有 Pawn 类就下一帧重试，没有就放弃（防无限循环） |
| `UpdatePlayerStartSpot()` | 688-693 | 空实现，直接 `return true`（等 PostLogin 再生成） |

**共同套路**：`GameState->FindComponentByClass<ULyraPlayerSpawningManagerComponent>()` 拿到组件 → 转调 → 拿不到就走父类。

---

## 九、⑦ 回调注册

`InitGameState()`（640-651）：找到 ExperienceManagerComponent，注册 `CallOrRegister_OnExperienceLoaded(...CreateUObject(this, &OnExperienceLoaded))`——Experience 加载完就调 `OnExperienceLoaded()` 给已有玩家生成 Pawn。

**为什么用 `CallOrRegister` 而不是普通 `Add`**：如果 Experience 此时已经加载完了，会**立即回调**；没加载完才登记等待——避免错过事件。

---

## 十、几个要记住的点

1. **全文件主线是 Experience**：选 ID → 加载 → 回调里生成玩家。其他都是围绕它的配套。
2. **优先级用 `!ExperienceId.IsValid()` 串起来**——先到先得，不是 switch。
3. **PawnData 三级回退**：PlayerState → Experience → AssetManager。
4. **延迟构造**：`bDeferConstruction=true` → 先塞 PawnData → 再 `FinishSpawning()`。
5. **出生点/重启全交给组件**，GameMode 只做转调和兜底。
6. **Experience 回调用 `CallOrRegister`**，避免已加载时错过。
7. **专用服务器独立链路**：登录 → 解绑 → 读命令行 → 找 Experience → HostSession。

---

## 依据清单

**你的还原工程**
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\GameModes\LyraGameMode.cpp:1-733`（全文）
  - 构造 62-80；查 PawnData 83-125；Experience 选择 128-242、413-434
  - 专用服务器 245-410；生成 Pawn 474-548；出生点/重生 550-637、663-733；回调注册 639-651
