# 02 — `Teams\LyraTeamPublicInfo.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Teams\LyraTeamPublicInfo.h`（**23 行**）+ `.cpp`（**25 行**）
> ✅ 源码已由 AI 直接写入 `Source\LyraGame\Teams\`（用户 2026-12-17 授权「一次性把队伍的 md 写完、代码也写完」）

---

## 一、这个文件干什么

队伍「公开档案」：基类 + 一份队伍显示资产（TeamDisplayAsset）

---

## 二、要点

`ULyraTeamDisplayAsset* GetTeamDisplayAsset()` 内联返回成员；`SetTeamDisplayAsset` 仅服务器、由 friend 创建组件调；`UpROPERTY(ReplicatedUsing=OnRep_TeamDisplayAsset)` 只复制一次（COND_InitialOnly）

---

## 三、照抄细节

继承 `ALyraTeamInfoBase`；`friend ULyraTeamCreationComponent` 放在类体顶部；`UPROPERTY(ReplicatedUsing=OnRep_TeamDisplayAsset)` 等号两边无空格；`ALyraTeamPublicInfo` 构造转发 Super

---

## 四、文件

- `Source\LyraGame\Teams\LyraTeamPublicInfo.h`（23 行代码 / 36 行含注释）
- `Source\LyraGame\Teams\LyraTeamPublicInfo.cpp`（25 行代码 / 39 行含注释）
- `02_LyraTeamPublicInfo复制文件.md`
