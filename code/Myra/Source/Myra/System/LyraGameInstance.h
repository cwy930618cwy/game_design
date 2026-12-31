#pragma once
#include "CommonGameInstance.h"
#include "LyraGameInstance.generated.h"

// 游戏实例为本局注册初始化顺序。
UCLASS()
class MYRA_API ULyraGameInstance : public UCommonGameInstance
{
    GENERATED_BODY()
public:
    // UE 启动游戏实例时自动调用。
    virtual void Init() override;
};
