 // 版权归 Epic Games 所有，保留所有权利。

    // 引入第 10 课的类声明，接下来实现其中的 Init()。
    #include "LyraGameInstance.h"

    // 引入组件管理器，使用它的 RegisterInitState 方法。
    #include "Components/GameFrameworkComponentManager.h"

    // 引入第 08 课声明的标签，使用其中的四个初始化状态。
    #include "LyraGameplayTags.h"

    // UE 初始化游戏实例时调用。无入参、无出参、无返回值。
    void ULyraGameInstance::Init()
    {
        // 先让父类初始化当前游戏实例的子系统。
        Super::Init();

        // this 是当前游戏实例。取出它的组件管理器，保存返回的指针。
        UGameFrameworkComponentManager* ComponentManager =
            GetSubsystem<UGameFrameworkComponentManager>(this);

        // 沿用 Lyra 的写法，拿到管理器后再登记顺序。
        if (ensure(ComponentManager))
        {
            // ① 组件已创建。空标签表示没有参照状态，false 表示追加到末尾。
            ComponentManager->RegisterInitState(
                LyraGameplayTags::InitState_Spawned, false, FGameplayTag());

            // ② 数据已齐备，放在“组件已创建”后面。
            ComponentManager->RegisterInitState(
                LyraGameplayTags::InitState_DataAvailable, false, LyraGameplayTags::InitState_Spawned);

            // ③ 数据已初始化，放在“数据已齐备”后面。
            ComponentManager->RegisterInitState(
                LyraGameplayTags::InitState_DataInitialized, false, LyraGameplayTags::InitState_DataAvailable);

            // ④ 可以参与游戏，放在“数据已初始化”后面。
            ComponentManager->RegisterInitState(
                LyraGameplayTags::InitState_GameplayReady, false, LyraGameplayTags::InitState_DataInitialized);
        }
    }