// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "ModularPlayerState.h"
#include "Character/LyraPawnData.h"
#include "LyraPlayerState.generated.h"

// 就绪通知携带的本局体验。
class ULyraExperienceDefinition;

// 保存这名玩家选定的配置。更换角色实例后仍能再次读取。
UCLASS()
class LYRAGAME_API ALyraPlayerState : public AModularPlayerState
{
    GENERATED_BODY()

public:
    // 引擎初始化完玩家状态的组件后注册就绪回调。无参数，无返回值。
    virtual void PostInitializeComponents() override;

    // 调用者通过 T 指定数据类型。无入参，尚未设置或类型不匹配时返回空。
    template<class T>
    const T* GetPawnData() const { return Cast<T>(PawnData); }

    // 服务端传入这位玩家的配置 InPawnData，同一玩家只接受首次有效配置。无返回值。
    void SetPawnData(const ULyraPawnData* InPawnData);

private:
    // 体验组件传入已加载的 CurrentExperience，玩家向当前游戏模式查询自己的配置。无返回值。
    void OnExperienceLoaded(const ULyraExperienceDefinition* CurrentExperience);

    // 服务端选择的角色配置，随玩家状态复制给客户端。
    UPROPERTY(Replicated)
    TObjectPtr<const ULyraPawnData> PawnData;
};