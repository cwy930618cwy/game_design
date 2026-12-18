# 04 — `Teams\LyraTeamDisplayAsset.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Teams\LyraTeamDisplayAsset.h`（**36 行**）+ `.cpp`（**102 行**）
> ✅ 源码已由 AI 直接写入 `Source\LyraGame\Teams\`（用户 2026-12-17 授权「一次性把队伍的 md 写完、代码也写完」）

---

## 一、这个文件干什么

队伍外观数据资产：标量 / 颜色 / 纹理三类参数 + 四个 Apply 函数

---

## 二、要点

`UCLASS(BlueprintType)` 继承 `UDataAsset`（不是 UPrimaryDataAsset）；三个 `TMap` 参数表 + `FText TeamShortName`；`ApplyToMaterial / ApplyToMeshComponent / ApplyToNiagaraComponent / ApplyToActor`；`#if WITH_EDITOR` 的 `PostEditChangeProperty` 广播给所有子系统

---

## 三、照抄细节

`.h` 三次 `public:`；`UFUNCTION(..., Category=Teams)` 大多无空格（45 行 `meta=(DefaultToSelf="TargetActor")`）；`.cpp` 结尾 `#endif` 在 172 行

---

## 四、文件

- `Source\LyraGame\Teams\LyraTeamDisplayAsset.h`（36 行代码 / 56 行含注释）
- `Source\LyraGame\Teams\LyraTeamDisplayAsset.cpp`（102 行代码 / 120 行含注释）
- `04_LyraTeamDisplayAsset复制文件.md`
