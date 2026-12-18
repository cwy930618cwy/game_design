# 08 — `Teams\AsyncAction_ObserveTeam.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Teams\AsyncAction_ObserveTeam.h`（**30 行**）+ `.cpp`（**50 行**）
> ✅ 源码已由 AI 直接写入 `Source\LyraGame\Teams\`（用户 2026-12-17 授权「一次性把队伍的 md 写完、代码也写完」）

---

## 一、这个文件干什么

蓝图异步节点：观察某个对象的队伍变化（只关心 TeamId）

---

## 二、要点

`UCancellableAsyncAction` 子类；`GENERATED_UCLASS_BODY()`；`ObserveTeam(TeamAgent)` 工厂；`Activate` 立刻广播一次 + `AddDynamic` 监听；`SetReadyToDestroy` 里 `RemoveAll`；`FTeamObservedAsyncDelegate(bool bTeamSet, int32 TeamId)`

---

## 三、照抄细节

`DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams`；`TWeakInterfacePtr<ILyraTeamAgentInterface> TeamInterfacePtr`；`.cpp` include 带 `Teams/` 前缀；`meta=(BlueprintInternalUseOnly="true", Keywords="Watch")`

---

## 四、文件

- `Source\LyraGame\Teams\AsyncAction_ObserveTeam.h`（30 行代码 / 52 行含注释）
- `Source\LyraGame\Teams\AsyncAction_ObserveTeam.cpp`（50 行代码 / 73 行含注释）
- `08_AsyncAction_ObserveTeam复制文件.md`
