#pragma once

#include "CoreMinimal.h"
#include "ModularCharacter.h"
#include "LyraCharacter.generated.h"

class ULyraCameraComponent;

// 让 UE 识别这个角色类，并允许蓝图把它选作父类。
UCLASS(Blueprintable, Config=Game)
class MYRA_API ALyraCharacter : public AModularCharacter
{
    GENERATED_BODY()

public:
    // UE 创建角色时提供初始化信息。构造函数没有返回值。
    ALyraCharacter(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
private:
    // 构造函数创建，蓝图可以查看这个继承组件。
    UPROPERTY(VisibleAnywhere, Category="Lyra|Camera")
    TObjectPtr<ULyraCameraComponent> CameraComponent;
};
