#pragma once

#include "GameFramework/PlayerState.h"
#include "LyraPlayerState.generated.h"

class ULyraPawnData;

// 对照 Lyra Source/LyraGame/Player/LyraPlayerState.h:51, 66, 68, 146-147。
// Myra 去掉了 AbilitySystem、队伍接口与复制，保留 PawnData 字段与 Get/Set。
UCLASS()
class MYRA_API ALyraPlayerState : public APlayerState
{
    GENERATED_BODY()
public:
    ALyraPlayerState();
    // 读取本玩家的角色数据，按请求类型转型。
    template <class T>
    const T* GetPawnData() const { return Cast<T>(PawnData); }
    // 写入本玩家的角色数据。
    void SetPawnData(const ULyraPawnData* InPawnData) { PawnData = InPawnData; }
private:
    // 引用资产，单机练习不复制。
    UPROPERTY()
    TObjectPtr<const ULyraPawnData> PawnData;
};
