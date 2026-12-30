// 版权归 Epic Games 所有，保留所有权利。
#include "LyraPawnExtensionComponent.h"
#include "Components/GameFrameworkComponentDelegates.h"
#include "Components/GameFrameworkComponentManager.h"
#include "GameFramework/Controller.h"
#include "GameFramework/Pawn.h"
#include "LyraGameplayTags.h"

// 手写版已有。角色 A 和角色 B 都叫 PawnExtension，管理器按所属角色分别保存进度。
const FName ULyraPawnExtensionComponent::NAME_ActorFeatureName("PawnExtension");

// UE 构造组件时传入初始化器，无出参，构造函数没有返回值。
ULyraPawnExtensionComponent::ULyraPawnExtensionComponent(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
    // 沿用手写版的组件默认值。初始化靠事件触发，无需逐帧检查。
    PrimaryComponentTick.bStartWithTickEnabled = false;
    PrimaryComponentTick.bCanEverTick = false;
    SetIsReplicatedByDefault(true);

    // 构造时尚未指定数据。单机示例由角色默认值或实例详情提供资产。
    PawnData = nullptr;
}

// ① 手写版已有。注册组件时由 UE 调用，无参数、无返回值。
void ULyraPawnExtensionComponent::OnRegister()
{
    Super::OnRegister();

    // 登记当前角色、功能名和组件对象。此时还没有进入任何阶段。
    RegisterInitStateFeature();
}

// ② 手写版已有。UE 启动组件时调用，无参数、无返回值。
void ULyraPawnExtensionComponent::BeginPlay()
{
    Super::BeginPlay();

    // 监听同一角色的所有功能、所有阶段，只接收订阅之后的变化。
    BindOnActorInitStateChanged(NAME_None, FGameplayTag(), false);

    // 先请求进入第一个阶段。UE 会调用下面的 CanChangeInitState。
    ensure(TryToChangeInitState(LyraGameplayTags::InitState_Spawned));

    // 你的手写版已经调用了它。这个示例补上了下面的方法体。
    CheckDefaultInitialization();
}

// ③ Lyra 补充。开局、控制器变化、其他功能就绪时，都会调用这里。无参数、无返回值。
void ULyraPawnExtensionComponent::CheckDefaultInitialization()
{
    // 先请同一角色上的其他初始化功能各检查一次。只有本组件时没有其他对象要调用。
    CheckDefaultInitializationForImplementers();

    // 这是本组件本次要走的顺序。当前位置由管理器按角色和功能名保存。
    static const TArray<FGameplayTag> StateChain = {
        LyraGameplayTags::InitState_Spawned,
        LyraGameplayTags::InitState_DataAvailable,
        LyraGameplayTags::InitState_DataInitialized,
        LyraGameplayTags::InitState_GameplayReady
    };

    // UE 每尝试一步，都会再问 CanChangeInitState。返回最后到达的标签。
    ContinueInitStateChain(StateChain);
}

// ④ 由 UE 的 TryToChangeInitState 或 ContinueInitStateChain 调用。
// 入参依次是管理器、当前阶段、目标阶段。无出参，返回是否允许本次变化。
bool ULyraPawnExtensionComponent::CanChangeInitState(
    UGameFrameworkComponentManager* Manager,
    FGameplayTag CurrentState,
    FGameplayTag DesiredState) const
{
    // 从本组件获取所属角色。示例中由 ALyraCharacter 创建这个组件。
    APawn* Pawn = GetPawn<APawn>();

    // 手写版已有。空 → Spawned，只要求能找到所属 Pawn。
    if (!CurrentState.IsValid() && DesiredState == LyraGameplayTags::InitState_Spawned)
    {
        return Pawn != nullptr;
    }

    // Lyra 补充。Spawned → DataAvailable，先等角色数据，再按角色身份等控制器。
    if (CurrentState == LyraGameplayTags::InitState_Spawned &&
        DesiredState == LyraGameplayTags::InitState_DataAvailable)
    {
        // 没选中 PawnData 时，先停在 Spawned。
        if (!PawnData)
        {
            return false;
        }

        // 权威端或本机控制的 Pawn 还要等控制器接管。单机角色满足权威条件。
        if (Pawn->HasAuthority() || Pawn->IsLocallyControlled())
        {
            return GetController<AController>() != nullptr;
        }

        // 其他角色有数据即可通过这一步。
        return true;
    }

    // Lyra 补充。DataAvailable → DataInitialized，检查同一角色上所有已登记功能。
    if (CurrentState == LyraGameplayTags::InitState_DataAvailable &&
        DesiredState == LyraGameplayTags::InitState_DataInitialized)
    {
        // 传入所属角色和最低阶段，返回所有参与者是否都达标。
        return Manager->HaveAllFeaturesReachedInitState(Pawn, LyraGameplayTags::InitState_DataAvailable);
    }

    // Lyra 补充。DataInitialized → GameplayReady，扩展组件没有额外要求。
    if (CurrentState == LyraGameplayTags::InitState_DataInitialized &&
        DesiredState == LyraGameplayTags::InitState_GameplayReady)
    {
        return true;
    }

    // 其他请求不符合上面的四条相邻切换规则。
    return false;
}

// ⑤ Lyra 补充。组件管理器通过订阅送来变化信息 Params。无出参、无返回值。
void ULyraPawnExtensionComponent::OnActorInitStateChanged(const FActorInitStateChangedParams& Params)
{
    // 只在同一角色的其他功能到达 DataAvailable 时再检查，忽略自己的通知。
    if (Params.FeatureName != NAME_ActorFeatureName &&
        Params.FeatureState == LyraGameplayTags::InitState_DataAvailable)
    {
        CheckDefaultInitialization();
    }
}

// ⑥ Lyra 补充。ALyraCharacter::PossessedBy 在父类完成接管后调用。无参数、无返回值。
void ULyraPawnExtensionComponent::HandleControllerChanged()
{
    // 如果刚才只差控制器，现在就可以沿原来的阶段继续检查。
    CheckDefaultInitialization();
}

// ⑦ Lyra 补充。UE 传入组件离场原因，无出参、无返回值。
void ULyraPawnExtensionComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    // 接口负责移除这个组件的功能记录和之前绑定的状态监听。
    UnregisterInitStateFeature();
    Super::EndPlay(EndPlayReason);
}
