# 05 — `Teams\LyraTeamStatics.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Teams\LyraTeamStatics.h`（**24 行**）+ `.cpp`（**79 行**）
> ✅ 源码已由 AI 直接写入 `Source\LyraGame\Teams\`（用户 2026-12-17 授权「一次性把队伍的 md 写完、代码也写完」）

---

## 一、这个文件干什么

蓝图函数库：给蓝图用的「查队伍 / 取显示资产 / 取参数兜底」五个静态函数

---

## 二、要点

`UBlueprintFunctionLibrary` 子类；`FindTeamFromObject`（四个输出参数）/ `GetTeamDisplayAsset` / 三个 `GetTeam*WithFallback`；`meta=(Keywords=..., DefaultToSelf="Agent", AdvancedDisplay=...)`

---

## 三、照抄细节

`.h` 全是 `static`；`.cpp` 第 15 行 70 斜杠分隔线；`.cpp` 第 13 行前置声明 `class UTexture;`

---

## 四、文件

- `Source\LyraGame\Teams\LyraTeamStatics.h`（24 行代码 / 38 行含注释）
- `Source\LyraGame\Teams\LyraTeamStatics.cpp`（79 行代码 / 96 行含注释）
- `05_LyraTeamStatics复制文件.md`
