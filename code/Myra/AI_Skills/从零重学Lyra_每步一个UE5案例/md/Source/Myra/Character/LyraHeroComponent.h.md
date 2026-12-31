# Source/Myra/Character/LyraHeroComponent.h

<!-- S01-STEP-CODE -->

[第 18 课](#s18)

下面按课号给出文件的完整内容。已有文件请对照当前课号合并，不要把两个版本首尾相接。

<a id="s18"></a>

## 第 18 课 · 让Hero接通W键

[回到本课](../../../课堂记录/S01_从空白到角色移动/18_让Hero接通W键.md) · [总入口](../../../课堂记录/S01_从空白到角色移动/00_明天从这里开始.md)

~~~cpp
#pragma once
#include "Components/GameFrameworkInitStateInterface.h"
#include "Components/PawnComponent.h"
#include "GameFeatures/GameFeatureAction_AddInputContextMapping.h"
#include "InputActionValue.h"
#include "LyraHeroComponent.generated.h"

// 为当前本地玩家接入增强输入，由组件管理器跟踪进度。
UCLASS(ClassGroup=(Lyra), meta=(BlueprintSpawnableComponent))
class MYRA_API ULyraHeroComponent : public UPawnComponent, public IGameFrameworkInitStateInterface
{
    GENERATED_BODY()
public:
    // 同一个 Actor 上每个功能必须有自己的名字。
    virtual FName GetFeatureName() const override { return TEXT("Hero"); }
    // 管理器询问从当前阶段到目标阶段的条件。
    virtual bool CanChangeInitState(UGameFrameworkComponentManager* Manager, FGameplayTag Current, FGameplayTag Desired) const override;
    // 数据或输入就绪时重试。
    virtual void CheckDefaultInitialization() override;
    // 收到角色准备好的输入组件后尝试推进阶段。
    void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent);
    // 管理器在阶段切换时调用，一次性安装映射和绑定。
    virtual void HandleChangeInitState(UGameFrameworkComponentManager* Manager, FGameplayTag Current, FGameplayTag Desired) override;
private:
    // 子蓝图填写，单机练习使用 IMC_Default。
    UPROPERTY(EditDefaultsOnly, Category="Input")
    TArray<FInputMappingContextAndPriority> DefaultInputMappings;

    // 输入组件由玩家创建，Hero 只暂存弱引用。
    TWeakObjectPtr<UInputComponent> PendingInput;
    // 本地玩家准备好后，安装映射并绑定动作。
    void InitializePlayerInput(UInputComponent* PlayerInputComponent);
    // 接收二维向量，用控制器朝向计算移动方向。
    void Input_Move(const FInputActionValue& Value);
    // 鼠标水平与竖直增量分别改变控制器的朝向。
    void Input_LookMouse(const FInputActionValue& Value);
protected:
    // 引擎注册组件时登记功能。
    virtual void OnRegister() override;
    // 进入游戏尝试初始化。
    virtual void BeginPlay() override;
    // 随角色退出，原因由引擎提供。
    virtual void EndPlay(const EEndPlayReason::Type Reason) override;
};
~~~
