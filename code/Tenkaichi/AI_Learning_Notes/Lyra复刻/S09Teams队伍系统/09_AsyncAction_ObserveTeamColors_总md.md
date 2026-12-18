# 09 — `Teams\AsyncAction_ObserveTeamColors.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Teams\AsyncAction_ObserveTeamColors.h`（**33 行**）+ `.cpp`（**77 行**）
> ✅ 源码已由 AI 直接写入 `Source\LyraGame\Teams\`（用户 2026-12-17 授权「一次性把队伍的 md 写完、代码也写完」）

---

## 一、这个文件干什么

蓝图异步节点：观察队伍 + 颜色变化（比 08 多监听「显示资产变化」）

---

## 二、要点

`UCancellableAsyncAction` 子类；`FTeamColorObservedAsyncDelegate(bool, int32, const ULyraTeamDisplayAsset*)` 三参数；`BroadcastChange` 里切换对新旧队伍的 `GetTeamDisplayAssetChangedDelegate` 监听；`TWeakObjectPtr<UObject> TeamInterfaceObj` + `LastBroadcastTeamId`

---

## 三、照抄细节

`DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams`；三个 `UFUNCTION()` 回调；`GENERATED_UCLASS_BODY()`；`.cpp` 用 `UWorld::GetSubsystem<ULyraTeamSubsystem>(World)`

---

## 四、文件

- `Source\LyraGame\Teams\AsyncAction_ObserveTeamColors.h`（33 行代码 / 56 行含注释）
- `Source\LyraGame\Teams\AsyncAction_ObserveTeamColors.cpp`（77 行代码 / 110 行含注释）
- `09_AsyncAction_ObserveTeamColors复制文件.md`
