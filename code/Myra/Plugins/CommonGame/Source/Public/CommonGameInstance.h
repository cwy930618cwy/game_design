#pragma once
#include "Engine/GameInstance.h"
#include "CommonGameInstance.generated.h"

// 教学版保留公共父类层级，暂不接入原版的在线服务和 UI。
UCLASS(Abstract)
class COMMONGAME_API UCommonGameInstance : public UGameInstance
{
    GENERATED_BODY()
};
