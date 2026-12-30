# 第 62 课 · 绑定之前，输入组件和配置分别从哪儿来？

[上一课 · 61](./61_谁真正开始绑定_HandleChangeInitState.md) · [学习目录](../../../00_学习目录.md) · [下一课 · 63](./63_把按键映射交给本地玩家_AddMappingContext.md)

**打开手写文件**　`Character/LyraHeroComponent.cpp`　（相对手写项目的 [Source/LyraGame](../../../../学习仿照lyra项目/Source/LyraGame/)）

**输入组件用来保存绑定，输入配置用来查动作。** 这两样东西都要交到 Hero 手里。先把函数开头写好，后面几课继续往同一对大括号里填。

## 1. 在 Hero 的 .cpp 顶部补三个包含

```cpp
// 定义项目的输入组件，提供 BindNativeAction。
#include "Input/LyraInputComponent.h"
// 定义本地玩家对象，提供取子系统的方法。
#include "Engine/LocalPlayer.h"
// 定义增强输入的本地玩家子系统。
#include "EnhancedInputSubsystems.h"
```

## 2. 紧跟 HandleChangeInitState 新增方法

```cpp
// 使用角色数据选择输入配置，使用英雄蓝图选择默认按键映射。
void ULyraHeroComponent::InitializePlayerInput(UInputComponent* PlayerInputComponent)
{
    // 每个本地玩家拥有独立的增强输入子系统。
    APlayerController* PC = GetController<APlayerController>();
    // 从控制器找到对应的本地玩家。
    ULocalPlayer* LP = PC->GetLocalPlayer();
    // 映射只添加到这个本地玩家。
    UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LP);
    // 输入组件类型由项目输入设置指定。
    ULyraInputComponent* LyraIC = Cast<ULyraInputComponent>(PlayerInputComponent);
    // 通过扩展组件取得本角色的数据。
    const ULyraPawnExtensionComponent* PawnExtComp = ULyraPawnExtensionComponent::FindPawnExtensionComponent(GetOwner());
    // 角色数据决定同一组标签具体对应哪些动作。
    const ULyraPawnData* PawnData = PawnExtComp ? PawnExtComp->GetPawnData<ULyraPawnData>() : nullptr;
    if (!Subsystem || !LyraIC || !PawnData || !PawnData->InputConfig)
    {
        return;
    }

    // 后续第 63、67、68 课依次在这个位置补映射、绑定和通知。
}
```

这里最后有两个右大括号。第一个结束提前返回的 `if`，第二个结束整个方法。先不要把下面的回调函数写到方法里面。

## 3. 逐个认领这六个局部变量

| 名字 | 沿哪条引用找过来 | 等会儿用来做什么 |
| --- | --- | --- |
| `PC` | 角色 A → 玩家控制器 | 找属于它的本地玩家 |
| `LP` | `PC->GetLocalPlayer()` | 区分本机的不同玩家 |
| `Subsystem` | 通过 LP 查这个玩家的增强输入子系统 | 启用按键映射 |
| `LyraIC` | 把传进来的输入组件转换为项目类型 | 保存动作到回调的绑定 |
| `PawnExtComp` | `GetOwner()` 得到 A，再在 A 身上查扩展组件 | 找保存配置的地方 |
| `PawnData` | 调扩展组件的 `GetPawnData<ULyraPawnData>()` | 读取其中的 `InputConfig` |

```text
第 50 课保存的 InputComponent → 转换类型 → LyraIC
英雄蓝图的 PawnExtension      → PawnData → InputConfig
本地玩家 LP                  → Subsystem
```

`Cast` 成功时仍然是同一个输入组件。第 30 课的 [DefaultInput.ini](../../../../../Config/DefaultInput.ini#L82) 决定默认创建的类型。`PawnExtComp ? ... : nullptr` 表示找到扩展组件才读取配置。

**最容易误判的一点。** 最后一个 `if` 缺任意一项就提前返回，只有本次输入初始化被跳过。这个方法返回 `void`，没有把失败交回状态判断。因此看到 GameplayReady 也不能据此推断绑定成功。

原版从 `ULyraLocalPlayer` 取子系统并清空旧映射。当前 Nexus 使用 `ULocalPlayer`，保留原控制器可能已经添加的映射。

**对照源码**　[Nexus · LyraHeroComponent.cpp 第 127 行](../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp#L127) · [Lyra 原版第 225 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L225) · [按文件查说明](../Source/LyraGame/Character/LyraHeroComponent.cpp.md)

---

[下一课 · 63　如何启用蓝图里选的两份映射？](./63_把按键映射交给本地玩家_AddMappingContext.md)
