# 第 25 课 · 同一个按键怎么切换蹲下和起身？

[上一课 · 角色转向和眼高](24_角色转向和眼高为什么直接写在角色上_LyraCharacter.cpp.md) · [学习目录](../../../00_学习目录.md) · [角色头文件速查](../Source/LyraGame/Character/LyraCharacter.h.md) · [角色实现速查](../Source/LyraGame/Character/LyraCharacter.cpp.md)

第 23 课写的 `bCanCrouch = true` 让角色具备蹲伏能力。今天给角色加一个方法 `ToggleCrouch()`。原版 Lyra 的英雄组件每次收到蹲伏输入，都会调用这个方法，让角色自己决定该蹲下还是起身。

    站在地上，调用一次     → 请求蹲下
    已经蹲下，再调用一次   → 请求起身
    站立起跳，在半空调用   → 没有待处理的蹲伏请求时，保持原状

## 先对齐上一课的顺序

你写的五个值都正确。当前相机创建和位置设置排在五个属性之后，和[原版第 72～80 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L72)顺序相反。当前这几行互不依赖，调换顺序是为了方便你逐行对照。

在[手写的 LyraCharacter.cpp](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.cpp#L76)里，把第 93～97 行的两句相机代码和注释一起剪切，放到 `SetCrouchedHalfHeight(65.0f);` 后面、`bUseControllerRotationPitch = false;` 的注释前面。只移动一次，别多留一份。

    构造函数末尾
    ├── 设置蹲伏半高
    ├── 创建相机、设置相机位置     ← 把这段移到这里
    ├── 三个转向开关
    ├── 两个眼高
    }                              ← 构造函数到这里结束

## 1. 在 LyraCharacter.h 里声明方法

打开[你写的 LyraCharacter.h 第 25 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.h#L25)。在构造函数声明的下一行、`private:` 之前加下面这一句，保持在 `public:` 区域里。

    // 英雄组件收到蹲伏输入后调用。根据本角色的状态请求蹲下或起身，无入参、无出参、无返回值。
    LYRAGAME_API void ToggleCrouch();

为什么放在 `public:`？原版 [LyraHeroComponent.cpp 第 455 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L455)会从角色外面调用 `Character->ToggleCrouch();`。`Character` 已经指向要操作的角色，所以括号里不用再传角色，也不用传按键。

## 2. 在 LyraCharacter.cpp 最后写方法体

按 `Alt+O` 切回 [LyraCharacter.cpp](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.cpp)。找到构造函数最后的 `}`，在**这个右大括号后面**空一行，再写下面的完整方法。文件开头已有 `#include "LyraCharacterMovementComponent.h"`，无需再加。

    // 英雄组件每次触发蹲伏输入时调用。读取当前角色状态并发出请求，无入参、无出参、无返回值。
    void ALyraCharacter::ToggleCrouch()
    {
        // 取出这个角色已有的移动组件。本方法通过该指针只读取状态。
        const ULyraCharacterMovementComponent* LyraMoveComp = CastChecked<ULyraCharacterMovementComponent>(GetCharacterMovement());

        // 已经蹲下，或者已经请求蹲下但还没执行，就请求起身或取消待执行的蹲伏。
        if (IsCrouched() || LyraMoveComp->bWantsToCrouch)
        {
            // 清除蹲伏请求。使用默认参数，无返回值。
            UnCrouch();
        }
        // 当前没有蹲伏请求，而且处于地面移动模式，才发起新的蹲伏请求。
        else if (LyraMoveComp->IsMovingOnGround())
        {
            // 请求当前角色蹲下。使用默认参数，无返回值。
            Crouch();
        }
    }

**今天只写这一个方法。** 对照原版 [LyraCharacter.h 第 121 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.h#L121)和 [LyraCharacter.cpp 第 426～438 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L426)。原版头文件里的 `UE_API` 在[第 13 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.h#L13)定义为 `LYRAGAME_API`。手写版沿用 [S01 的声明](../../../../../Source/LyraGame/Character/LyraCharacter.h#L24)和[实现](../../../../../Source/LyraGame/Character/LyraCharacter.cpp#L99)。

### 第 20 课已经写过 LyraMoveComp，为什么又写一次？

上次的 `LyraMoveComp` 是构造函数里的局部变量，出了那个 `}` 就用不到这个名字了。今天进入另一个函数，要重新取一次指针。拿到的仍是同一个移动组件。

    构造函数里的 LyraMoveComp ────┐
                                   ├──→ 这个角色已有的移动组件
    ToggleCrouch 里的 LyraMoveComp ┘

这里的 `const` 表示通过这个指针只读状态。下面的 `Crouch()` 和 `UnCrouch()` 是当前角色继承的方法，调用它们相当于写 `this->Crouch()` 和 `this->UnCrouch()`。

## 3. 为什么既要看 IsCrouched()，又要看 bWantsToCrouch？

这两个值回答的问题不同。`IsCrouched()` 问“已经蹲下了吗”，`bWantsToCrouch` 问“现在想蹲下吗”。中间可能差一次移动更新。

| 原版角色此刻的状态 | `IsCrouched()` | `bWantsToCrouch` | 这时调用 `ToggleCrouch()` |
| --- | --- | --- | --- |
| 站在地上，还没有请求 | false | false | 调 `Crouch()`，请求蹲下 |
| 刚请求蹲下，移动组件还没处理 | false | true | 调 `UnCrouch()`，取消刚才的请求 |
| 已经蹲下，仍想保持蹲伏 | true | true | 调 `UnCrouch()`，请求起身 |
| 站立起跳后仍在半空，没有蹲伏请求 | false | false | 地面条件也不满足，什么都不做 |

重点看第二行。如果只检查 `IsCrouched()`，第二次调用时角色还站着，又会请求一次蹲下。加上 `|| bWantsToCrouch`，就能把尚未执行的请求取消掉。

## 4. 左 Ctrl 最后怎么走到这里？

    原版英雄组件  Input_Crouch()
        ↓  调用 Character->ToggleCrouch()
    今天写的角色方法
        ├── Crouch()     条件允许时把 bWantsToCrouch 设为 true
        └── UnCrouch()   把 bWantsToCrouch 设为 false
        ↓
    UE 移动组件下一次更新
        └── 检查当前状态和请求，再实际蹲下或尝试起身

在 Rider 可以按顺序看 [Lyra 绑定蹲伏输入](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L288) → [英雄组件调用角色](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L451) → [角色选择请求](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L426) → [UE 写入请求](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L440) → [移动组件处理请求](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/CharacterMovementComponent.cpp#L3396)。

举个容易看到区别的情况。角色蹲在低矮的通道里，按一次左 Ctrl，起身请求已经发出。若站立胶囊体会撞到天花板，[UE 的空间检查](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/CharacterMovementComponent.cpp#L3365)会阻止这次起身，角色仍然蹲着。

**保存这两个文件即可。** 现在手写角色有了切换方法，英雄组件和输入绑定还没接入。按键调用流程来自原版 Lyra，本课不用打开蓝图或编译。

[下一课 · 移动组件允许跳跃，为什么蹲着还跳不了？](26_移动组件允许跳跃为什么蹲着还跳不了_CanJumpInternal_Implementation.md)
