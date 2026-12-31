# Source/Myra/Character/LyraPawnExtensionComponent.h

<!-- S01-STEP-CODE -->

[第 17 课](#s17)

下面按课号给出文件的完整内容。已有文件请对照当前课号合并，不要把两个版本首尾相接。

<a id="s17"></a>

## 第 17 课 · 角色数据与四个初始化状态

[回到本课](../../../课堂记录/S01_从空白到角色移动/17_角色数据与四个初始化状态.md) · [总入口](../../../课堂记录/S01_从空白到角色移动/00_明天从这里开始.md)

~~~cpp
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
~~~
