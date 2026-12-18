# 10 — `Teams\LyraTeamCheats.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Teams\LyraTeamCheats.h`（**18 行**）+ `.cpp`（**46 行**）
> ✅ 源码已由 AI 直接写入 `Source\LyraGame\Teams\`（用户 2026-12-17 授权「一次性把队伍的 md 写完、代码也写完」）

---

## 一、这个文件干什么

作弊管理器扩展：控制台命令 `CycleTeam / SetTeam / ListTeams`

---

## 二、要点

`UCheatManagerExtension` 子类；三个 `UFUNCTION(Exec, ...)`（前两个带 `BlueprintAuthorityOnly`）；`.cpp` 用 `UWorld::GetSubsystem<ULyraTeamSubsystem>(GetWorld())` 取子系统

---

## 三、照抄细节

`UCLASS()`；`Exec` 说明符首次出现；`.cpp` 第 12 行是 70 斜杠分隔线；三个函数都是 `virtual`

---

## 四、文件

- `Source\LyraGame\Teams\LyraTeamCheats.h`（18 行代码 / 32 行含注释）
- `Source\LyraGame\Teams\LyraTeamCheats.cpp`（46 行代码 / 66 行含注释）
- `10_LyraTeamCheats复制文件.md`
