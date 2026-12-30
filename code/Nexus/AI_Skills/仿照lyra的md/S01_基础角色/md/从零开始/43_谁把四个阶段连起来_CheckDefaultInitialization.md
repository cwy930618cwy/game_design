# 第 43 课 · 规则写完了，谁来逐条问？

[上一课 · 42](./42_最后一步谁放行_GameplayReady.md) · [学习目录](../../../00_学习目录.md) · [下一课 · 44](./44_等到通知后谁再试_OnActorInitStateChanged.md)

**打开手写文件**　[LyraPawnExtensionComponent.h](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.h) · [LyraPawnExtensionComponent.cpp](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp)

回到你第 38 课已经写在 `BeginPlay()` 末尾的 `CheckDefaultInitialization();`。之前它调用的是[接口里的空实现](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/GameFrameworkInitStateInterface.h#L59)。这节给它写具体内容，原来的调用保留。

## 1. 在头文件接管这个方法

在 `public:` 里，放在 `CanChangeInitState(...) const override;` 后、`FindPawnExtensionComponent` 前。无参数、无返回值。

```cpp
// 按游戏实例登记的顺序，前进到当前能到达的最远状态。
virtual void CheckDefaultInitialization() override;
```

## 2. 在 .cpp 实现它

在 `BeginPlay` 整个函数结束之后、`CanChangeInitState` 之前，新起一个函数。下面的数组是四个标签，顺序和第 11 课一致。

```cpp
// 由引擎依次验证状态转换，等待中的组件会在下一次通知时继续。
void ULyraPawnExtensionComponent::CheckDefaultInitialization()
{
    CheckDefaultInitializationForImplementers();
    // 状态顺序与游戏实例中的注册顺序一致。
    static const TArray<FGameplayTag> StateChain = {
        LyraGameplayTags::InitState_Spawned, LyraGameplayTags::InitState_DataAvailable,
        LyraGameplayTags::InitState_DataInitialized, LyraGameplayTags::InitState_GameplayReady
    };
    ContinueInitStateChain(StateChain);
}
```

## 3. 只有两次调用，各自问谁

1. [CheckDefaultInitializationForImplementers](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L149) 不接收参数，也不返回值。UE 在第 159 行传入当前功能名，把自己排除掉。第 165 行逐个调用**其他功能**的 `CheckDefaultInitialization()`。同一角色上有 Hero 时，它也会被问一次。
2. [ContinueInitStateChain](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L101) 接收刚写的数组，读**自己**的当前阶段，返回本轮结束时的阶段。这里不接返回值，因为管理器已经记录进度。

## 4. 你最关心的那次调用在哪

```text
BeginPlay
  ├─ TryToChangeInitState(Spawned) → 先把空状态推进到数组第一项
  └─ CheckDefaultInitialization()
       ├─ 让其他功能各检查一次
       └─ ContinueInitStateChain(StateChain)
            114  查 PawnExtension 当前是 Spawned
            121  取数组下一项 DataAvailable
            122  调你写的 CanChangeInitState(Manager, 当前, 下一项)
                 ├─ false → 当前记录不变，这一轮不能越过去
                 └─ true  → 128 调 HandleChangeInitState
                              131 请 Manager 记录并通知
                              134 重新读取状态，继续往后看
```

[点开 UE 第 122 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L122)。这里直接调用 `CanChangeInitState`，循环里没有再调用 `TryToChangeInitState`。两个入口都会询问同一个虚函数。`this` 是扩展组件，就执行你刚写的四条规则。

**为什么第一步要单独写？** 数组里没有空标签。如果当前进度还是空的，循环找不到起点。`BeginPlay` 的首次请求解决的正是这件事。

**对照源码**　[Nexus · LyraPawnExtensionComponent.cpp 第 55 行](../../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L55) · [Lyra 原版第 213 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L213) · [按文件查说明](../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp.md)

---

[下一课 · 44　刚才没通过，Hero 准备好后谁再试？](./44_等到通知后谁再试_OnActorInitStateChanged.md)
