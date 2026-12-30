// 版权归 Epic Games 所有，保留所有权利。

// 避免重复包含这个头文件。
#pragma once

// 引入 Lyra 使用的初始化状态接口。后续再写各个阶段的逻辑。
#include "Components/GameFrameworkInitStateInterface.h"

// 引入专门给 Pawn 使用的组件父类。
#include "Components/PawnComponent.h"

// 引入上一课写的角色数据类型 ULyraPawnData。
#include "Character/LyraPawnData.h"

// UE 生成的头文件，放在本文件所有 #include 的最后。
#include "LyraPawnExtensionComponent.generated.h"

// 角色扩展组件。每个角色通过自己的组件保存一份角色数据的引用。
UCLASS(BlueprintType)
class LYRAGAME_API ULyraPawnExtensionComponent : public UPawnComponent, public IGameFrameworkInitStateInterface
{
    // 接入 UE 为这个类生成的代码。
    GENERATED_BODY()

public:
    // UE 创建扩展组件时调用。入参 ObjectInitializer 由引擎提供，用于初始化当前对象。
    // 构造函数无出参、无返回值。
    ULyraPawnExtensionComponent(const FObjectInitializer& ObjectInitializer);

    // 扩展组件共用的功能名。具体的名字在 .cpp 里定义。
    static const FName NAME_ActorFeatureName;

    // 初始化接口登记本组件时会调用它。无入参、无出参，返回本组件的功能名。
    virtual FName GetFeatureName() const override
    {
        // 把功能名 PawnExtension 交给调用者。
        return NAME_ActorFeatureName;
    }

    // UE 尝试切换初始化阶段时调用。无出参，返回 true 允许切换，false 拒绝切换。
    virtual bool CanChangeInitState(
        // 入参。当前角色所在游戏实例的组件管理器。
        UGameFrameworkComponentManager* Manager,
        // 入参。这个角色的 PawnExtension 现在处于哪个阶段。
        FGameplayTag CurrentState,
        // 入参。这次请求进入哪个阶段。
        FGameplayTag DesiredState) const override;

    // 其他组件进入新状态时，Params 提供功能名和新状态。
    virtual void OnActorInitStateChanged(const FActorInitStateChangedParams& Params) override;

    // 按游戏实例登记的顺序，前进到当前能到达的最远状态。
    virtual void CheckDefaultInitialization() override;

    // 英雄组件传入要查找的角色 Actor。无出参。
    // 返回这个角色已有的扩展组件指针。传入空指针或找不到组件时返回 nullptr。
    UFUNCTION(BlueprintPure, Category = "Lyra|Pawn")
    static ULyraPawnExtensionComponent* FindPawnExtensionComponent(const AActor* Actor)
    {
        // Actor 有值时，只在它拥有的组件中按类型查找。
        return (Actor ? Actor->FindComponentByClass<ULyraPawnExtensionComponent>() : nullptr);
    }

    // 英雄组件通过这个方法读取角色数据。T 是调用者想要的数据类型。
    // 无函数入参、无出参。返回只读指针，没选数据或类型不匹配时返回 nullptr。
    template<class T>
    const T* GetPawnData() const
    {
        // 按调用者指定的类型，返回下面保存的那份数据。
        return Cast<T>(PawnData);
    }

    // 由生成角色的服务端传入配置，同一角色只接受一次有效赋值。
    void SetPawnData(const ULyraPawnData* InPawnData);

    // 接管、失去控制器或收到控制器同步后调用。
    void HandleControllerChanged();

    // 玩家状态到达客户端后调用。
    void HandlePlayerStateReplicated();

    // 引擎完成玩家输入组件的创建后调用。
    void SetupPlayerInputComponent();

protected:
    // UE 注册组件时自动调用。无入参、无出参、无返回值。
    virtual void OnRegister() override;

    // 组件开始游戏时由 UE 调用。无入参、无出参、无返回值。
    virtual void BeginPlay() override;

    // 离场时撤销登记，离场原因由引擎传入。
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

    // 客户端收到角色数据时继续推进初始化。
    UFUNCTION()
    void OnRep_PawnData();

    // 数据资产由角色模板或生成端提供，蓝图子类可以继承同一配置。
    UPROPERTY(EditAnywhere, ReplicatedUsing=OnRep_PawnData, Category="Lyra|Pawn")
    TObjectPtr<const ULyraPawnData> PawnData;
};