#pragma once

#include "CoreMinimal.h"
#include "ModularCharacter.h"
#include "LyraCharacter.generated.h"

class ULyraCameraComponent;
class ULyraPawnData;
class ULyraPawnExtensionComponent;

// 让 UE 识别这个角色类，并允许蓝图把它选作父类。
UCLASS(Blueprintable, Config=Game)
class MYRA_API ALyraCharacter : public AModularCharacter
{
    GENERATED_BODY()

public:
    // UE 创建角色时提供初始化信息。构造函数没有返回值。
    ALyraCharacter(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
    // 引擎初始化各组件后，交给扩展组件本次练习的数据。
    virtual void PostInitializeComponents() override;

    // 玩家接管时 UE 提供输入组件，转交蓝图上的 Hero。
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
    // S01 临时入口，只填在关卡里的角色实例上，避免蓝图与数据资产循环引用。
    UPROPERTY(EditInstanceOnly, Category="Practice")
    TObjectPtr<ULyraPawnData> PracticePawnData;

    // 所有子蓝图都继承一份扩展组件。
    UPROPERTY(VisibleAnywhere, Category="Lyra|Pawn")
    TObjectPtr<ULyraPawnExtensionComponent> PawnExtComponent;

    // 构造函数创建，蓝图可以查看这个继承组件。
    UPROPERTY(VisibleAnywhere, Category="Lyra|Camera")
    TObjectPtr<ULyraCameraComponent> CameraComponent;
};
