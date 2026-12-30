// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "ModularCharacter.h"
#include "LyraCharacter.generated.h"

// UE 接管 Pawn 时传入的控制器。
class AController;

// 每个角色独立持有一个扩展组件。
class ULyraPawnExtensionComponent;

// 只摘出角色与 PawnExtension 相连的部分。
UCLASS(MinimalAPI, Config=Game)
class ALyraCharacter : public AModularCharacter
{
    // 接入 UE 生成的类信息。
    GENERATED_BODY()

public:
    // 手写版已有。UE 传入对象初始化器，无出参，构造函数没有返回值。
    LYRAGAME_API ALyraCharacter(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

protected:
    // Lyra 补充。UE 传入刚接管角色的控制器，无出参、无返回值。
    virtual void PossessedBy(AController* NewController) override;

private:
    // 手写版已有。保存构造时创建的角色扩展组件。
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Lyra|Character", Meta=(AllowPrivateAccess="true"))
    TObjectPtr<ULyraPawnExtensionComponent> PawnExtComponent;
};
