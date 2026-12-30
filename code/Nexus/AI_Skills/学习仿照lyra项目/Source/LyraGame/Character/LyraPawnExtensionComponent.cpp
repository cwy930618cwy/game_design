// 版权归 Epic Games 所有，保留所有权利。

// 引入刚才声明构造函数的组件类。
#include "LyraPawnExtensionComponent.h"

// 引入第 8 课声明的初始化标签，下面要用到 InitState_Spawned。
#include "LyraGameplayTags.h"
// 下面要调用 Pawn 的权限、控制状态和控制器查询方法。
#include "GameFramework/Pawn.h"
// 让编译器看到玩家控制器及其父类的定义，与主工程包含项对应。
#include "GameFramework/PlayerController.h"
// 引入组件管理器，下面要调用它的进度查询方法。
#include "Components/GameFrameworkComponentManager.h"
// 引入状态通知的完整结构，下面读取功能名和新阶段。
#include "Components/GameFrameworkComponentDelegates.h"
// 提供登记网络复制属性的 DOREPLIFETIME 宏。
#include "Net/UnrealNetwork.h"

// 定义扩展组件的静态成员，功能名与原版 Lyra 一致。
const FName ULyraPawnExtensionComponent::NAME_ActorFeatureName("PawnExtension");

// UE 创建组件时传入初始化器。构造函数无出参、无返回值。
ULyraPawnExtensionComponent::ULyraPawnExtensionComponent(const FObjectInitializer& ObjectInitializer)
    // 先把初始化器交给父类 UPawnComponent。
    : Super(ObjectInitializer)
{
    // 初始时不启用这个组件的逐帧更新。
    PrimaryComponentTick.bStartWithTickEnabled = false;

    // 这个组件无需每帧工作，不注册它的主 Tick。
    PrimaryComponentTick.bCanEverTick = false;

    // 传入 true，默认允许组件参与网络复制。无出参、无返回值。
    SetIsReplicatedByDefault(true);

    // 先把角色数据引用设为空，具体配置由蓝图默认值或生成角色的代码提供。
    PawnData = nullptr;
}

// UE 注册当前组件时调用。无入参、无出参、无返回值。
void ULyraPawnExtensionComponent::OnRegister()
{
    // 先让父类完成组件注册。无参数，无返回值。
    Super::OnRegister();

    // 把当前角色、功能名和当前组件登记给初始化系统。无参数，无返回值。
    RegisterInitStateFeature();
}

// UE 开始运行这个组件时调用。无入参、无出参、无返回值。
void ULyraPawnExtensionComponent::BeginPlay()
{
    // ① 让父类完成开始游戏的处理。无参数，无返回值。
    Super::BeginPlay();

    // ② 监听当前角色所有功能之后的状态变化。三个入参见下表，无出参、无返回值。
    BindOnActorInitStateChanged(NAME_None, FGameplayTag(), false);

    // ③ 传入目标状态 Spawned。切换成功返回 true，失败返回 false，无出参。
    ensure(TryToChangeInitState(LyraGameplayTags::InitState_Spawned));

    // ④ 检查还能否继续初始化。无参数，无返回值。
    CheckDefaultInitialization();
}

// 先注销功能，再让父类处理引擎传来的离场原因。
void ULyraPawnExtensionComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    UnregisterInitStateFeature();
    Super::EndPlay(EndPlayReason);
}

// 入参依次为组件管理器、当前阶段、目标阶段。无出参，返回是否允许本次切换。
bool ULyraPawnExtensionComponent::CanChangeInitState(
    UGameFrameworkComponentManager* Manager,
    FGameplayTag CurrentState,
    FGameplayTag DesiredState) const
{
    // 从当前组件的拥有者取得 Pawn。没有传入参数，取不到时返回空指针。
    APawn* Pawn = GetPawn<APawn>();

    // 第一次切换时，当前还没有阶段，目标是 Spawned。
    if (!CurrentState.IsValid() && DesiredState == LyraGameplayTags::InitState_Spawned)
    {
        // 组件挂在 Pawn 身上就允许进入 Spawned。
        return Pawn != nullptr;
    }

    // 从 Spawned 进入 DataAvailable，先确认已经拿到角色配置。
    if (CurrentState == LyraGameplayTags::InitState_Spawned && DesiredState == LyraGameplayTags::InitState_DataAvailable)
    {
        // 有权威或由本机控制的 Pawn 还要等控制器接管。
        return PawnData && ((!Pawn->HasAuthority() && !Pawn->IsLocallyControlled()) || Pawn->GetController());
    }

    // 从 DataAvailable 进入 DataInitialized，要等同一个 Pawn 上登记的功能都准备好数据。
    if (CurrentState == LyraGameplayTags::InitState_DataAvailable && DesiredState == LyraGameplayTags::InitState_DataInitialized)
    {
        // 传入当前 Pawn 和最低要求的阶段，返回所有功能是否都已达到这个阶段。
        return Manager->HaveAllFeaturesReachedInitState(Pawn, LyraGameplayTags::InitState_DataAvailable);
    }

    // 只允许从数据初始化完成进入可开始游戏。其他没有匹配的请求一律拒绝。
    return CurrentState == LyraGameplayTags::InitState_DataInitialized && DesiredState == LyraGameplayTags::InitState_GameplayReady;
}

// 让客户端也能收到服务端指定的角色数据，OutLifetimeProps 由引擎收集。
void ULyraPawnExtensionComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(ULyraPawnExtensionComponent, PawnData);
}

// 任一其他组件取得数据时，都可能满足继续初始化的条件。
void ULyraPawnExtensionComponent::OnActorInitStateChanged(const FActorInitStateChangedParams& Params)
{
    if (Params.FeatureName != NAME_ActorFeatureName && Params.FeatureState == LyraGameplayTags::InitState_DataAvailable)
    {
        CheckDefaultInitialization();
    }
}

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

// 生成端在数据尚未指定时写入配置，并请求同步。
void ULyraPawnExtensionComponent::SetPawnData(const ULyraPawnData* InPawnData)
{
    if (InPawnData && !PawnData && GetOwner()->HasAuthority())
    {
        PawnData = InPawnData;
        GetOwner()->ForceNetUpdate();
        CheckDefaultInitialization();
    }
}

// 收到服务端配置，重新检查准备条件。
void ULyraPawnExtensionComponent::OnRep_PawnData()
{
    CheckDefaultInitialization();
}

// 控制器可能晚于角色创建。
void ULyraPawnExtensionComponent::HandleControllerChanged()
{
    CheckDefaultInitialization();
}

// 玩家状态可能晚于角色到达客户端。
void ULyraPawnExtensionComponent::HandlePlayerStateReplicated()
{
    CheckDefaultInitialization();
}

// 本地玩家的输入组件已创建，英雄组件可以继续准备。
void ULyraPawnExtensionComponent::SetupPlayerInputComponent()
{
    CheckDefaultInitialization();
}
