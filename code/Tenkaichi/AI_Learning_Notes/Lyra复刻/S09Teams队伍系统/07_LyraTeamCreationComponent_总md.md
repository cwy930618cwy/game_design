# 07 — `Teams\LyraTeamCreationComponent.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Teams\LyraTeamCreationComponent.h`（**42 行**）+ `.cpp`（**151 行**）
> ✅ 源码已由 AI 直接写入 `Source\LyraGame\Teams\`（用户 2026-12-17 授权「一次性把队伍的 md 写完、代码也写完」）

---

## 一、这个文件干什么

队伍创建组件（UGameStateComponent）：Experience 加载完 → 建队伍 → 给玩家分队伍

---

## 二、要点

`BeginPlay` 注册 `CallOrRegister_OnExperienceLoaded_HighPriority`；`OnExperienceLoaded → ServerCreateTeams + ServerAssignPlayersToTeams`；`ServerCreateTeam` spawn PublicInfo / PrivateInfo；`GetLeastPopulatedTeamID` 挑人最少的队；`#if WITH_SERVER_CODE` 包住服务器实现

---

## 三、照抄细节

`UCLASS(Blueprintable)`；`TeamsToCreate : TMap<uint8, TObjectPtr<ULyraTeamDisplayAsset>>`；`#if WITH_SERVER_CODE` 出现在 .h 第 49 行、.cpp 第 57 行；`.cpp` 结尾 `#endif	// WITH_SERVER_CODE`（带 Tab）

---

## 四、文件

- `Source\LyraGame\Teams\LyraTeamCreationComponent.h`（42 行代码 / 65 行含注释）
- `Source\LyraGame\Teams\LyraTeamCreationComponent.cpp`（151 行代码 / 191 行含注释）
- `07_LyraTeamCreationComponent复制文件.md`
