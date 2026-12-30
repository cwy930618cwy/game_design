// 让当前文件认识你写的灯类。
#include "InitStateLamp.h"

// 引入组件管理器和用于订阅的原生委托类型。
#include "Components/GameFrameworkComponentManager.h"

// 复用 LyraGame 已定义的初始化标签。
#include "LyraGameplayTags.h"

// 引入 FTimerManager 的 SetTimer 和 ClearTimer。
#include "TimerManager.h"

// 下面要创建点光源并调用它的方法，因此需要完整定义。
#include "Components/PointLightComponent.h"

// 引入管理器发送的状态变化信息 FActorInitStateChangedParams。
#include "Components/GameFrameworkComponentDelegates.h"

// 实现头文件里声明的构造函数。UE 构造灯时调用，无参数、无返回值。
AInitStateLamp::AInitStateLamp()
{
    // 创建一个点光源，把返回的指针保存进这盏灯的 Light 变量。
    Light = CreateDefaultSubobject<UPointLightComponent>(TEXT("Light"));

    // 用刚创建的光源作为根组件。返回值表示设置是否成功。
    SetRootComponent(Light);

    // 设置为可移动模式，允许运行时动态改变照明。没有返回值。
    Light->SetMobility(EComponentMobility::Movable);

    // 先关闭照明。false 是传入的可见性，方法没有返回值。
    Light->SetVisibility(false);

    // 为这盏灯创建名叫 Power 的电源组件，把返回的指针保存到 Power。
    Power = CreateDefaultSubobject<ULampPowerComponent>(TEXT("Power"));
}

// 接口在登记和查询时调用。无参数，返回电源的功能名。
FName ULampPowerComponent::GetFeatureName() const
{
    // 所有灯共用这个名字，管理器还会按所属 Actor 区分每一盏灯。
    static const FName NAME_ActorFeatureName(TEXT("LampPower"));
    return NAME_ActorFeatureName;
}

// UE 注册电源组件时调用。无参数，无返回值。
void ULampPowerComponent::OnRegister()
{
    Super::OnRegister();

    // 向管理器登记「这盏灯、LampPower、这个电源组件」。
    RegisterInitStateFeature();
}

// UE 启动电源组件时调用。无参数，无返回值。
void ULampPowerComponent::BeginPlay()
{
    Super::BeginPlay();

    // 第一次只问「电源组件已经挂到灯上了吗」。
    TryToChangeInitState(LyraGameplayTags::InitState_Spawned);

    // 再问「有电了吗」。此时还没有电。
    CheckDefaultInitialization();
}

// 开局和通电后都从这里检查下一步。无参数，无返回值。
void ULampPowerComponent::CheckDefaultInitialization()
{
    // 复用 Lyra 的前两个阶段。管理器保存进度，这里只列顺序。
    static const TArray<FGameplayTag> StateChain = {
        LyraGameplayTags::InitState_Spawned,
        LyraGameplayTags::InitState_DataAvailable
    };

    // UE 从当前阶段向后尝试，返回最后到达的阶段。本例不需要接收它。
    ContinueInitStateChain(StateChain);
}

// UE 传入管理器、当前阶段和目标阶段，返回值交给 UE 的 if 判断。
bool ULampPowerComponent::CanChangeInitState(UGameFrameworkComponentManager* Manager,
    FGameplayTag CurrentState, FGameplayTag DesiredState) const
{
    // 第一次进入 Spawned，只要有所属 Actor 就允许。
    if (!CurrentState.IsValid() && DesiredState == LyraGameplayTags::InitState_Spawned)
    {
        return GetOwner() != nullptr;
    }

     // 同一个判断会被问两次。开局返回 false，通电后返回 true。
    if (CurrentState == LyraGameplayTags::InitState_Spawned &&
        DesiredState == LyraGameplayTags::InitState_DataAvailable)
    {
        return bHasPower;
    }

    // 其他请求暂时都拒绝。第 07 步会在这句前面加一条规则。
    return false;
}

// UE 启动灯时调用。无参数，无返回值。
void AInitStateLamp::BeginPlay()
{
    // 父类会先运行组件的 BeginPlay，电源完成上面的第一次检查。
    Super::BeginPlay();

    // 取得这盏灯所在游戏实例的组件管理器。
    UGameFrameworkComponentManager* Manager = UGameFrameworkComponentManager::GetForActor(this);
    if (!Manager)
    {
        return;
    }

    // 只订阅自己身上 LampPower 达到 DataAvailable 的通知。
    PowerChangedHandle = Manager->RegisterAndCallForActorInitState(
        this,
        Power->GetFeatureName(),
        LyraGameplayTags::InitState_DataAvailable,
        FActorInitStateChangedDelegate::CreateUObject(this, &AInitStateLamp::OnPowerReady),
        true);

    // 两秒后只调用一次电源的 SupplyPower。计时器不直接开灯。
    GetWorldTimerManager().SetTimer(PowerTimer, Power.Get(), &ULampPowerComponent::SupplyPower, 2.f, false);
}

// 计时器到点后调用。无参数，无返回值。
void ULampPowerComponent::SupplyPower()
{
    // 改完条件以后，还要主动再问一次。管理器不会轮询这个变量。
    bHasPower = true;
    CheckDefaultInitialization();
}

// 管理器记录新阶段后调用。Params 是这次变化的信息，无返回值。
void AInitStateLamp::OnPowerReady(const FActorInitStateChangedParams& Params)
{
    // 订阅时已经指定了灯、功能和目标阶段，这里直接开灯。
    Light->SetVisibility(true);
}

// UE 传入离场原因。先取消计时和监听，再交给父类，无返回值。
void AInitStateLamp::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    GetWorldTimerManager().ClearTimer(PowerTimer);

    // 通过原来的句柄取消本灯的通知。
    if (UGameFrameworkComponentManager* Manager = UGameFrameworkComponentManager::GetForActor(this))
    {
        Manager->UnregisterActorInitStateDelegate(this, PowerChangedHandle);
    }

    Super::EndPlay(EndPlayReason);
}

// UE 传入离场原因。移除这盏灯的电源记录，无返回值。
void ULampPowerComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    UnregisterInitStateFeature();
    Super::EndPlay(EndPlayReason);
}