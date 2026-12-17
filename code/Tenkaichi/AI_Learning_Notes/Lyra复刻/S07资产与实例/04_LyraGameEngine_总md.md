# 04 — `System\LyraGameEngine.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\System\LyraGameEngine.h`（**25 行**）+ `.cpp`（**19 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraGameEngine.h` + `.cpp`
> **⚠️ S07 第 4 轮 —— 最小的一轮**（`.h` 25 + `.cpp` 19 = **44 行**）。
> **⚠️ 本轮只重写 `Init`，且函数体只是调 `Super::Init`** —— 骨架占位。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：**换掉引擎的发动机** —— UE 启动时创建 `UGameEngine`，Lyra 换成自己的 `ULyraGameEngine`（在 `DefaultEngine.ini` 里配 `GameEngineClassName`）。

```text
DefaultEngine.ini:
[/Script/EngineSettings.GameMapsSettings]
GameEngineClassName=/Script/LyraGame.LyraGameEngine

引擎启动：
├─ 创建 GameEngine 实例（此时是 ULyraGameEngine）
├─ 调 ULyraGameEngine::Init(InEngineLoop)      ← 本轮唯一的覆写
│   └─ 只是 Super::Init(InEngineLoop)（把活交回给父类）
└─ 以后游戏专属的引擎初始化逻辑写在这里
```

**为什么它在本阶段**：

```text
S07 资产与实例：
00 → 01 StartupJob → 02 CueManager → 03 AssetManager → 04 GameEngine ← 本轮
                                                      05 GameSession
                                                      06 GameInstance
```

---

## 二、四个要点

### ① `UCLASS()` 空括号（`.h` 13 行）

- 对比 03 号 `UCLASS(Config = Game)`
- **空括号不能省**（省了 UHT 不生成反射）
- 全工程三种写法：`UCLASS()`（本轮）/ `UCLASS(Config = Game)`（03 号）/ `UCLASS(BlueprintType, ...)`（S06）

### ② 构造函数默认实参（`.h` 20 行）

```cpp
ULyraGameEngine(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
```

- 与 02 号 `LyraGameplayCueManager.h` 同款
- 声明处给默认值，**实现处（.cpp 第 10 行）不再重复写**

### ③ `.cpp` 第 7 行重复前置声明 `class IEngineLoop;`

- `.h` 第 9 行已有，`.cpp` 第 7 行**又写一遍**
- C++ 允许多次前向声明（不报错）
- Epic 的习惯，**照抄不要删**

### ④ `Init` 覆写（`.cpp` 第 15~18 行）

```cpp
void ULyraGameEngine::Init(IEngineLoop* InEngineLoop)
{
	Super::Init(InEngineLoop);
}
```

- 只把 `InEngineLoop` 原样传给父类，没有自己加逻辑
- 以后游戏专属初始化逻辑写这里

---

## 三、内部结构全景

```text
LyraGameEngine.h（25 行 / 含注释 37 行）
├─ #pragma once（3）
├─ #include "Engine/GameEngine.h"（5）
├─ #include "LyraGameEngine.generated.h"（7）★ 必须最后
├─ class IEngineLoop;（9）
├─ class UObject;（10）
├─ UCLASS()（13）★ 空括号
├─ class ULyraGameEngine : public UGameEngine（14~25）
│  ├─ GENERATED_BODY()（16）
│  ├─ public: 构造函数（18~20）
│  └─ protected: virtual Init（22~24）
└─ };

LyraGameEngine.cpp（19 行 / 含注释 25 行）
├─ #include "LyraGameEngine.h"（3）
├─ #include UE_INLINE_GENERATED_CPP_BY_NAME（5）
├─ class IEngineLoop;（7）★ 重复前置声明
├─ 构造函数（10~13）
└─ Init（15~18）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `Engine/GameEngine.h` | `UGameEngine` 基类 | 引擎 | ✅ |
| `LyraGameEngine.generated.h` | UHT 生成 | UHT | ✅ |

> ✅ **本轮零悬空依赖，可独立编译** —— 也是 S07 最轻的一轮。

---

## 五、怎么教（推进节奏）

1. **只出两件**（总 md + 复制文件 md），**无 json**。
2. ⚠️ `.h` 第 13 行 `UCLASS()` **空括号**。
3. ⚠️ `.h` 第 20 行构造函数**带默认值 `= FObjectInitializer::Get()`**。
4. ⚠️ `.cpp` 第 7 行 `class IEngineLoop;` —— **重复前置声明照抄**。
5. ⚠️ `.cpp` 第 12~13 行 `{` `}` 各占一行（空体）。
6. 敲完说「下一步」→ 剔注释逐字比对 → 发第 5 轮 `System\LyraGameSession.h` + `.cpp`。

---

## 六、本文件在项目里的位置

```text
现在：引擎入口占位（只转发 Init）
往后：
├─ 05 LyraGameSession（会话）
├─ 06 LyraGameInstance（实例）
└─ S08 之后：LyraGameMode 等
```

---

**下一步**：第 5 轮 `Source\LyraGame\System\LyraGameSession.h` + `.cpp`。