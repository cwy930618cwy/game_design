# 06 — `System\LyraGameInstance.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\System\LyraGameInstance.h`（**38 行**）+ `.cpp`（**338 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraGameInstance.h` + `.cpp`
> **⚠️ S07 第 6 轮 —— S07 收尾**（`.h` 38 + `.cpp` 338 = **376 行**，S07 最长的一轮）。
> **⚠️ 本轮首次出现 `LYRAGAME_API`、`namespace Lyra`、`FAutoConsoleVariableRef`、`FAutoConsoleCommandWithWorldAndArgs`、`UE_WITH_DTLS` 条件编译**。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：**整局游戏的「玩家档案室」** —— 全局单例活着的这段时间（从启动到退出）都归它管：初始化状态、会话委托、加密握手、调试密钥。

```text
ULyraGameInstance（全局一个，与进程同生命周期）
│
├─ Init()（.cpp 87~114）
│   ├─ Super::Init()
│   ├─ 取 UGameFrameworkComponentManager → 注册 4 个初始化状态
│   │    Spawned → DataAvailable → DataInitialized → GameplayReady
│   ├─ DebugTestEncryptionKey 填 0..31（32 字节 AES256 调试密钥）
│   └─ 绑 UCommonSessionSubsystem::OnPreClientTravelEvent → OnPreClientTravelToSession
│
├─ Shutdown()（.cpp 116~124）→ 解绑会话委托，再 Super::Shutdown()
│
├─ GetPrimaryPlayerController()（.cpp 126~129）→ 父类结果 Cast 成 ALyraPlayerController
├─ CanJoinRequestedSession()（.cpp 131~140）→ 目前恒 true（占位）
├─ HandlerUserInitialized()（.cpp 142~157）→ 登录成功 → 本地玩家读设置
│
├─ ReceivedNetworkEncryptionToken()（.cpp 159~235）← 服务器发的第一道握手
├─ ReceivedNetworkEncryptionAck()（.cpp 237~310）  ← 客户端回的第二道握手
└─ OnPreClientTravelToSession()（.cpp 312~338）    ← 切图前往 URL 里塞 ?EncryptionToken=
```

**它在本阶段的位置**：

```text
S07 资产与实例：01 StartupJob → 02 CueManager → 03 AssetManager
              → 04 GameEngine → 05 GameSession → 06 GameInstance ← 本轮（收尾）
```

---

## 二、十个要点

### ① 首次出现 `LYRAGAME_API`（`.h` 13 行）★

```cpp
class LYRAGAME_API ULyraGameInstance : public UCommonGameInstance
```

- 前 5 轮的类**都没有**这个宏（`.h` 第 41 行注释当时还写着「★ 没有 LYRAGAME_API」）
- `XXX_API` = 模块导出宏（让别的模块能链接到本类的符号）
- ★ **本轮是第一个加它的类**（因为 `LyraGameInstance` 要被别的模块看到）

### ② `ULyraGameInstance` 父类是 `UCommonGameInstance`（`.h` 5 行）

- 不是引擎自带的 `UGameInstance`，而是 **CommonUI 插件**的 `UCommonGameInstance`
- include 是 `"CommonGameInstance.h"`（**没有目录前缀**，插件里的路径）

### ③ `.h` 第 22 行是一个 **Tab 空行**（`'\t'`）

```
第 21 行：  ALyraPlayerController* GetPrimaryPlayerController() const;
第 22 行：  '\t'   ← 不是空行！是一个 Tab
第 23 行：  virtual bool CanJoinRequestedSession() const override;
```

★ 与 03 号 `.h` 的 Tab 空行同款 —— 源项目原文。

### ④ `.h` 第 36 行 `/** */` 块注释已译中文

```cpp
/** 一个写死的加密密钥，只为试跑加密代码。这并不安全，生产环境不要用这种手法！ */
TArray<uint8> DebugTestEncryptionKey;
```

### ⑤ `.cpp` 第 22~80 行：巨大的 `namespace Lyra` ★

```cpp
namespace Lyra
{
	static bool bTestEncryption = false;
	static FAutoConsoleVariableRef CVarLyraTestEncryption(TEXT("Lyra.TestEncryption"), bTestEncryption, TEXT("..."), ECVF_Default);
	...
#if UE_WITH_DTLS
	static bool bUseDTLSEncryption = false;
	static FAutoConsoleVariableRef CVarLyraUseDTLSEncryption(...);
	static bool bTestDTLSFingerprint = false;
	...
#if !UE_BUILD_SHIPPING
	static FAutoConsoleCommandWithWorldAndArgs CmdGenerateDTLSCertificate(...CreateLambda(...));
#endif
#endif
};
```

- **3 个 `FAutoConsoleVariableRef`**（不是 `FAutoConsoleCommand`！是「控制台变量」）
  - 构造实参：变量名 / **绑定的 bool 引用** / 帮助文本 / 标志位
- **1 个 `FAutoConsoleCommandWithWorldAndArgs`**（`!UE_BUILD_SHIPPING` 里，发布版没有）
  - 回调用 **`CreateLambda`**（不是 `CreateStatic` / `CreateUObject`）→ 匿名 lambda
  - lambda 形参：`(const TArray<FString>& InArgs, UWorld* InWorld)`
- 第 68 行 `/* ... */` 单行块注释已译中文
- 第 80 行 `};` 结尾（**命名空间带分号** —— 源项目原文，通常命名空间不带分号；照抄）

### ⑥ `Init()` 注册 4 个初始化状态（`.cpp` 87~114）★

```cpp
UGameFrameworkComponentManager* ComponentManager = GetSubsystem<UGameFrameworkComponentManager>(this);
if (ensure(ComponentManager))
{
	ComponentManager->RegisterInitState(LyraGameplayTags::InitState_Spawned, false, FGameplayTag());
	ComponentManager->RegisterInitState(LyraGameplayTags::InitState_DataAvailable, false, LyraGameplayTags::InitState_Spawned);
	ComponentManager->RegisterInitState(LyraGameplayTags::InitState_DataInitialized, false, LyraGameplayTags::InitState_DataAvailable);
	ComponentManager->RegisterInitState(LyraGameplayTags::InitState_GameplayReady, false, LyraGameplayTags::InitState_DataInitialized);
}
```

```text
状态链：Spawned → DataAvailable → DataInitialized → GameplayReady
四参：标签 / 是否已注册的 bool(false) / 前置状态标签
```

- **4 个状态常量**都在 `LyraGameplayTags` 命名空间（S00 建的 `LyraGameplayTags.h`）
- `GetSubsystem<T>(this)` 取子系统（UGameInstance 的子系统）

### ⑦ 调试密钥填充（`.cpp` 103~108）

```cpp
DebugTestEncryptionKey.SetNum(32);
for (int32 i = 0; i < DebugTestEncryptionKey.Num(); ++i)
{
	DebugTestEncryptionKey[i] = uint8(i);
}
```

- `SetNum(32)` 开 32 字节（AES256 的密钥长度）
- 逐字节填 `0..31`

### ⑧ 两个加密握手（`.cpp` 159~310）★ 大段

| 函数 | 谁调 | 做什么 |
|---|---|---|
| `ReceivedNetworkEncryptionToken(Token, Delegate)` | **服务器** | 收到客户端令牌 → 填 `FEncryptionKeyResponse` → `Delegate.ExecuteIfBound(Response)` |
| `ReceivedNetworkEncryptionAck(Delegate)` | **客户端** | 取唯一 ID 重建令牌 → 填指纹 → 回报 |

```text
共同骨架：
├─ 构造 Response（FEncryptionKeyResponse）
├─ 令牌空 → InvalidToken；否则 → Success + Key = DebugTestEncryptionKey
├─ #if UE_WITH_DTLS → 走 DTLS 分支（证书 / 指纹 / 文件读写）
│    └─ #endif 之前有 else      ← ★ 条件编译切开 if/else 的写法！
└─ Delegate.ExecuteIfBound(Response)   ← 委托调用
```

★ **`#if UE_WITH_DTLS` 里包着 `if (...) { ... } else`** —— `else` 在 `#endif` 之后。
这是源项目原文的写法（宏开时编译成 if/else，宏关时只剩 else 的块）。

### ⑨ `BytesToHex` / `HexToBytes`（`.cpp` 210 / 271）

- 引擎工具函数：字节数组 ↔ 十六进制字符串
- `FPaths::ProjectSavedDir()` / `ProjectContentDir()` / `MakeValidFileName()` / `Combine()`
- `FFileHelper::SaveStringToFile` / `LoadFileToString`

### ⑩ `OnPreClientTravelToSession(FString& URL)`（`.cpp` 312~338）

- 形参是 **`FString&`（非 const 引用）** —— 直接改 URL
- 两处 `URL += TEXT("?EncryptionToken=") + ...`（DTLS 走唯一 ID；否则 `?EncryptionToken=1`）

---

## 三、内部结构全景

```text
LyraGameInstance.h（38 行代码 / 58 行含注释）
├─ #pragma once（3）
├─ #include "CommonGameInstance.h"（5）
├─ #include "LyraGameInstance.generated.h"（7）
├─ class ALyraPlayerController;（9）
├─ class UObject;（10）★ 用不到
├─ UCLASS(Config = Game)（12）
├─ class LYRAGAME_API ULyraGameInstance : public UCommonGameInstance（13~38）
│  ├─ GENERATED_BODY()（15）
│  ├─ public: 构造函数 + 6 个函数（17~27）
│  └─ protected: Init / Shutdown / OnPreClientTravelToSession + 字段（29~37）
│     ★ 【Tab 空行】在第 22 行
└─ };

LyraGameInstance.cpp（338 行代码 / 487 行含注释）
├─ 13 个 include（3~12）
├─ #if UE_WITH_DTLS 里 3 个 include（14~18）
├─ #include UE_INLINE_GENERATED_CPP_BY_NAME（20）
├─ namespace Lyra（22~80）
│  ├─ bTestEncryption + CVar（24~29）
│  ├─ #if UE_WITH_DTLS：bUseDTLSEncryption + CVar（32~37）
│  ├─ bTestDTLSFingerprint + CVar（40~45）
│  └─ #if !UE_BUILD_SHIPPING：CmdGenerateDTLSCertificate（48~77）
├─ 构造函数（82~85）
├─ Init（87~114）
├─ Shutdown（116~124）
├─ GetPrimaryPlayerController（126~129）
├─ CanJoinRequestedSession（131~140）
├─ HandlerUserInitialized（142~157）
├─ ReceivedNetworkEncryptionToken（159~235）
├─ ReceivedNetworkEncryptionAck（237~310）
└─ OnPreClientTravelToSession（312~338）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `CommonGameInstance.h` | `UCommonGameInstance` 基类 | CommonUI 插件 | ✅ |
| `CommonSessionSubsystem.h` | `UCommonSessionSubsystem`（会话子系统） | CommonUI 插件 | ✅ |
| `CommonUserSubsystem.h` | `UCommonUserInfo` 等 | CommonUI 插件 | ✅ |
| `Components/GameFrameworkComponentManager.h` | `UGameFrameworkComponentManager` | 引擎 | ✅ |
| `HAL/IConsoleManager.h` | `FAutoConsoleVariableRef` 等 | 引擎 | ✅ |
| `LyraGameplayTags.h` | `LyraGameplayTags::InitState_*` | **S00 已建** | ✅ |
| `Player/LyraPlayerController.h` | `ALyraPlayerController` | **S07 后续 / S12** | ⚠️ 见下 |
| `Player/LyraLocalPlayer.h` | `ULyraLocalPlayer` | **S07 后续** | ⚠️ 见下 |
| `GameFramework/PlayerState.h` | `APlayerState` | 引擎 | ✅ |
| `DTLSCertStore.h` / `DTLSHandlerComponent.h` / `Misc/FileHelper.h` | 仅 `#if UE_WITH_DTLS` | 引擎 | 条件 |

> ⚠️ **有两处依赖还没建**：`Player/LyraPlayerController.h`（S12 才建）、`Player/LyraLocalPlayer.h`（后续轮次）。
> ★ **它们都是 include 语句，编译要等那两个文件也在** —— 你现在敲完本文件先放着，等后续轮次补齐即可。
> ★ 但注意：`#include "Player/LyraPlayerController.h"` 是**无条件 include**（不在 #if 里）—— 缺文件会报 C1083。

---

## 五、怎么教（推进节奏）

1. **只出两件**（总 md + 复制文件 md），**无 json**。
2. ⚠️ `.h` **第 22 行是一个 Tab 空行**（不是空行）。
3. ⚠️ `.h` 第 13 行 **`LYRAGAME_API`** —— 首次出现。
4. ⚠️ `.cpp` 第 22~80 行 `namespace Lyra` —— 3 个 `FAutoConsoleVariableRef` + 1 个 `FAutoConsoleCommandWithWorldAndArgs`（`CreateLambda`）。
5. ⚠️ `.cpp` 第 80 行 `};` —— **命名空间结尾带分号**（源项目原文）。
6. ⚠️ `.cpp` 有 4 组 `#if UE_WITH_DTLS` / `#if !UE_BUILD_SHIPPING` —— **`#if / #else / #endif` 的交错写法要点照抄**。
7. ⚠️ `.cpp` 第 68 行 `/* ... */`、`.h` 第 36 行 `/** */` —— 块注释已译中文。
8. 敲完说「下一步」→ 剔注释逐字比对 → **S07 全部 6 轮打完**。

---

## 六、S07 全部 6 轮完成后的全景

```text
S07 资产与实例（6 轮全部完成）
├─ 01 LyraAssetManagerStartupJob.h/.cpp   ✅
├─ 02 LyraGameplayCueManager.h/.cpp       ✅
├─ 03 LyraAssetManager.h/.cpp             ✅
├─ 04 LyraGameEngine.h/.cpp               ✅
├─ 05 LyraGameSession.h/.cpp              ✅
└─ 06 LyraGameInstance.h/.cpp             ← 本轮

接下来：S08（LyraGameMode / LyraGameState / LyraExperience 等）
```

---

**下一步**：S07 收尾验收通过后 → 进入 **S08**（阶段总 md 待建）。