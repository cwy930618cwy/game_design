#pragma once

#include "GameFramework/PlayerState.h"
#include "LyraPlayerState.generated.h"

class ULyraPawnData;

// 玩家状态保存本玩家的角色数据，GameMode 优先从这里取。
UCLASS()
class MYRA_API ALyraPlayerState : public APlayerState
{
    GENERATED_BODY()
public:
    ALyraPlayerState();
    // 读取本玩家的角色数据。
    const ULyraPawnData* GetPawnData() const { return PawnData; }
    // 写入本玩家的角色数据。
    void SetPawnData(const ULyraPawnData* InPawnData) { PawnData = InPawnData; }
private:
    // 引用资产，单机练习不复制。
    UPROPERTY()
    TObjectPtr<const ULyraPawnData> PawnData;
};
