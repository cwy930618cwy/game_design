# 06 — `Teams\LyraTeamSubsystem.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Teams\LyraTeamSubsystem.h`（**80 行**）+ `.cpp`（**325 行**）
> ✅ 源码已由 AI 直接写入 `Source\LyraGame\Teams\`（用户 2026-12-17 授权「一次性把队伍的 md 写完、代码也写完」）

---

## 一、这个文件干什么

队伍子系统（UWorldSubsystem）：整个队伍系统的核心 —— 注册表 + 查询 + 标签栈 + 显示资产通知

---

## 二、要点

`FLyraTeamTrackingInfo`（USTRUCT：PublicInfo/PrivateInfo/DisplayAsset/委托）；`ELyraTeamComparison` 三态枚举；`TMap<int32, FLyraTeamTrackingInfo> TeamMap`；`RegisterTeamInfo / UnregisterTeamInfo / ChangeTeamForActor / FindTeamFromObject / FindPlayerStateFromActor / CompareTeams / CanCauseDamage / AddTeamTagStack / GetTeamTagStackCount / DoesTeamExist / GetTeamDisplayAsset`；`Initialize` 里注册作弊扩展 `ULyraTeamCheats`

---

## 三、照抄细节

`LYRAGAME_API ULyraTeamSubsystem : public UWorldSubsystem`；`DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam`；`UENUM(BlueprintType)`；`.cpp` 两处 `ensureMsgf` / `checkf`；`.cpp` 第 210~216 行是被注释掉的旧代码（照抄）

---

## 四、文件

- `Source\LyraGame\Teams\LyraTeamSubsystem.h`（80 行代码 / 148 行含注释）
- `Source\LyraGame\Teams\LyraTeamSubsystem.cpp`（325 行代码 / 406 行含注释）
- `06_LyraTeamSubsystem复制文件.md`
