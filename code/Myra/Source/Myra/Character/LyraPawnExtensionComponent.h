#pragma once
#include "Components/GameFrameworkInitStateInterface.h"
#include "Components/PawnComponent.h"
#include "LyraPawnData.h"
#include "LyraPawnExtensionComponent.generated.h"

// 保存这具身体的角色数据，由组件管理器跟踪进度。
UCLASS(ClassGroup=(Lyra), meta=(BlueprintSpawnableComponent))
class MYRA_API ULyraPawnExtensionComponent : public UPawnComponent, public IGameFrameworkInitStateInterface
{
    GENERATED_BODY()
public:
    // 同一个 Actor 上每个功能必须有自己的名字。
    virtual FName GetFeatureName() const override { return TEXT("PawnExtension"); }
    // 管理器询问从当前阶段到目标阶段的条件。
    virtual bool CanChangeInitState(UGameFrameworkComponentManager* Manager, FGameplayTag Current, FGameplayTag Desired) const override;
    // 数据或输入就绪时重试。
    virtual void CheckDefaultInitialization() override;
    // 本课由手放角色传入一次，后面改由出生流程调用。
    void SetPawnData(const ULyraPawnData* InPawnData);
    // Hero 从这里读取共享数据。
    const ULyraPawnData* GetPawnData() const { return PawnData.Get(); }
private:
    // 引用资产，避免在组件内复制整份配置。
    UPROPERTY(Transient)
    TObjectPtr<const ULyraPawnData> PawnData;
protected:
    // 引擎注册组件时登记功能。
    virtual void OnRegister() override;
    // 进入游戏尝试初始化。
    virtual void BeginPlay() override;
    // 随角色退出，原因由引擎提供。
    virtual void EndPlay(const EEndPlayReason::Type Reason) override;
};
