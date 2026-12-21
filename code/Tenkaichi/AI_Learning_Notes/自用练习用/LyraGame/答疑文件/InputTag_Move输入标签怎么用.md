# 逐个讲 `InputTag_Move`：输入标签怎么用

> 进入第 3 组标签了——`InputTag.*`。前两组是"失败原因"和"行为约定"，这组是**输入动作 ID**：给每个玩家操作起个全局名字，用它去 InputConfig 里找到对应的 Enhanced Input Action，再绑到处理函数。
> 一句话：**`InputTag_Move` = "移动"这个操作的身份证，靠它从 InputConfig 表里查到 `IA_Move`，然后绑到 `Input_Move()` 函数。**

---

## 一、它是谁（声明 + 定义）

还原工程 `LyraGameplayTags.h:39-40`（声明）：

```cpp
// 移动输入
LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Move);
```

还原工程 `LyraGameplayTags.cpp:31`（定义）：

```cpp
UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Move, "InputTag.Move", "Move input.");
```

同组还有 `InputTag_Look_Mouse`、`InputTag_Look_Stick`、`InputTag_Crouch`、`InputTag_AutoRun` 等，全在 `InputTag.*` 命名空间下。

---

## 二、这组标签解决什么问题

Enhanced Input 里，一个"动作"是 `UInputAction` 资产（比如 `IA_Move`），玩家按键映射到它。但 C++ 代码里不方便直接引用具体资产（资产是可替换的、平台相关的）。

Lyra 的做法：**用 GameplayTag 当中间人**。

```
C++ 代码只认标签 InputTag.Move
        ↓ 去 InputConfig 数据资产里查
数据资产里配着：InputTag.Move → IA_Move 资产
        ↓ 拿到 IA_Move
绑定到处理函数 Input_Move()
```

好处：C++ 里写死 `InputTag_Move` 这个标签，换了输入资产、改了按键映射都不用改代码。

---

## 三、哪里用（绑定发生在 HeroComponent）

权威源 `LyraHeroComponent.cpp:271-290`，在 `SetupPlayerInputComponent()` 阶段：

```cpp
ULyraInputComponent* LyraIC = Cast<ULyraInputComponent>(PlayerInputComponent);

LyraIC->AddInputMappings(InputConfig, Subsystem);

// 技能输入：把 AbilityInputActions 里的标签绑到"按下/松开"回调
TArray<uint32> BindHandles;
LyraIC->BindAbilityActions(InputConfig, this, &ThisClass::Input_AbilityInputTagPressed, &ThisClass::Input_AbilityInputTagReleased, BindHandles);

// 原生输入：每个标签单独绑一个函数
LyraIC->BindNativeAction(InputConfig, LyraGameplayTags::InputTag_Move,      ETriggerEvent::Triggered, this, &ThisClass::Input_Move,      false);
LyraIC->BindNativeAction(InputConfig, LyraGameplayTags::InputTag_Look_Mouse, ETriggerEvent::Triggered, this, &ThisClass::Input_LookMouse, false);
LyraIC->BindNativeAction(InputConfig, LyraGameplayTags::InputTag_Look_Stick, ETriggerEvent::Triggered, this, &ThisClass::Input_LookStick, false);
LyraIC->BindNativeAction(InputConfig, LyraGameplayTags::InputTag_Crouch,    ETriggerEvent::Triggered, this, &ThisClass::Input_Crouch,    false);
LyraIC->BindNativeAction(InputConfig, LyraGameplayTags::InputTag_AutoRun,   ETriggerEvent::Triggered, this, &ThisClass::Input_AutoRun,   false);
```

`InputTag_Move` 就在 `:285`——传进去一个标签，绑出来一个函数调用。

### `BindNativeAction` 本体（`LyraInputComponent.h:42-50`）

```cpp
template<class UserClass, typename FuncType>
void ULyraInputComponent::BindNativeAction(const ULyraInputConfig* InputConfig, const FGameplayTag& InputTag, ETriggerEvent TriggerEvent, UserClass* Object, FuncType Func, bool bLogIfNotFound)
{
    check(InputConfig);
    if (const UInputAction* IA = InputConfig->FindNativeInputActionForTag(InputTag, bLogIfNotFound))
    {
        BindAction(IA, TriggerEvent, Object, Func);   // 拿到 IA，绑到 Enhanced Input
    }
}
```

就两步：**标签 → 查 IA → `BindAction`**。

---

## 四、标签→资产的映射表在哪配（`InputConfig`）

`FindNativeInputActionForTag`（`LyraInputConfig.cpp:14-30`）：

```cpp
const UInputAction* ULyraInputConfig::FindNativeInputActionForTag(const FGameplayTag& InputTag, bool bLogNotFound) const
{
    for (const FLyraInputAction& Action : NativeInputActions)
    {
        if (Action.InputAction && (Action.InputTag == InputTag))
        {
            return Action.InputAction;
        }
    }
    ...
}
```

它遍历 `NativeInputActions` 数组。这个数组在 `LyraInputConfig.h:54-60`：

```cpp
UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Meta = (TitleProperty = "InputAction"))
TArray<FLyraInputAction> NativeInputActions;

UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Meta = (TitleProperty = "InputAction"))
TArray<FLyraInputAction> AbilityInputActions;
```

每一项 `FLyraInputAction`（`LyraInputConfig.h:19-31`）就是一对：

```cpp
USTRUCT(BlueprintType)
struct FLyraInputAction
{
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
    TObjectPtr<const UInputAction> InputAction = nullptr;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Meta = (Categories = "InputTag"))
    FGameplayTag InputTag;
};
```

**配置位置**：`ULyraInputConfig` 是个 DataAsset，在 PawnData里被引用（`LyraPawnData.h` 里有 `InputConfig` 字段）。打开那个 InputConfig 资产，在 **Native Input Actions** 数组里配：

| 字段 | 值 |
|---|---|
| Input Tag | `InputTag.Move` |
| Input Action | `IA_Move` 资产 |

这样 C++ 里 `BindNativeAction(..., InputTag_Move, ...)` 就能查到 `IA_Move`。

---

## 五、绑到哪个函数（`Input_Move` 干嘛的）

权威源 `LyraHeroComponent.cpp:374-402`：

```cpp
void ULyraHeroComponent::Input_Move(const FInputActionValue& InputActionValue)
{
    APawn* Pawn = GetPawn<APawn>();
    AController* Controller = Pawn ? Pawn->GetController() : nullptr;

    // 玩家再次移动就取消自动跑
    if (ALyraPlayerController* LyraController = Cast<ALyraPlayerController>(Controller))
    {
        LyraController->SetAutoRunning(false);
    }

    if (Controller)
    {
        const FVector2D Value = InputActionValue.Get<FVector2D>();
        const FRotator MovementRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);

        if (Value.X != 0.0f)
        {
            const FVector MovementDirection = MovementRotation.RotateVector(FVector::RightVector);
            Pawn->AddMovementInput(MovementDirection, Value.X);   // 左右移动
        }
        if (Value.Y != 0.0f)
        {
            const FVector MovementDirection = MovementRotation.RotateVector(FVector::ForwardVector);
            Pawn->AddMovementInput(MovementDirection, Value.Y);   // 前后移动
        }
    }
}
```

拿到 Enhanced Input 传来的 2D 值（摇杆/ WASD），按控制器的朝向转成世界方向，调 `AddMovementInput`。顺带取消自动跑。

---

## 六、两种输入标签的区别（重要）

`InputConfig` 里有**两个数组**，别混：

| 数组 | 绑定方式 | 用途 |
|---|---|---|
| `NativeInputActions` | `BindNativeAction`：**手动**一个标签绑一个 C++ 函数 | 移动、视角、蹲下、自动跑（主角固有操作） |
| `AbilityInputActions` | `BindAbilityActions`：**自动**绑到"按下/松开"回调，再转发给 GAS 技能 | 开火、跳跃等技能输入 |

`InputTag_Move` 属于第一类（Native）——直接在 `LyraHeroComponent.cpp:285` 写死绑定。技能输入是第二类，走 `Input_AbilityInputTagPressed/Released`（`:283`），靠标签匹配技能的 `AbilityInputTag`。

---

## 七、一句话记住

> `InputTag_Move` = **"移动"操作的标签身份证**。
> C++ 里写死这个标签 → `BindNativeAction` 拿它去 InputConfig 的 `NativeInputActions` 里查到 `IA_Move` → `BindAction` 绑到 `Input_Move()` → 收到 2D 输入值 → `AddMovementInput`。
> 标签是"中间人"，让 C++ 不用直接引用具体输入资产。

---

## 依据清单

- 还原工程 `LyraGameplayTags.h:39-40` / `.cpp:31` —— 声明 + 定义
- 权威源 5.6 `Character\LyraHeroComponent.cpp:271-290` —— 绑定入口，`InputTag_Move` 在 `:285`
- 同上 `.cpp:374-402` —— `Input_Move()` 实现
- 权威源 5.6 `Character\LyraHeroComponent.h:81-88` —— 输入处理函数声明
- 权威源 5.6 `Input\LyraInputComponent.h:42-50` —— `BindNativeAction` 模板
- 同上 `.h:52-72` —— `BindAbilityActions` 模板（对比用）
- 权威源 5.6 `Input\LyraInputConfig.h:19-31,54-60` —— `FLyraInputAction` 结构 + 两个数组
- 权威源 5.6 `Input\LyraInputConfig.cpp:14-30` —— `FindNativeInputActionForTag`

**相关**：`怎么查谁配置了属性.md`（去 InputConfig DataAsset 里找映射表）、`LyraGameplayAbility_h这个文件干嘛的.md`（技能输入走的是另一套 AbilityInputActions）
