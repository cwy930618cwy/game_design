#pragma once
#include "Camera/CameraComponent.h"
#include "LyraCameraComponent.generated.h"

// 单机教学版的跟随相机，暂不加入镜头模式栈。
UCLASS()
class MYRA_API ULyraCameraComponent : public UCameraComponent
{
    GENERATED_BODY()
public:
    // UE 请求本帧视图时写入位置和朝向。DeltaTime 是帧间隔。
    virtual void GetCameraView(float DeltaTime, FMinimalViewInfo& DesiredView) override;
};
