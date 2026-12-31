# Source/Myra/Camera/LyraCameraComponent.h

<!-- S01-STEP-CODE -->

[第 10 课](#s10)

下面按课号给出文件的完整内容。已有文件请对照当前课号合并，不要把两个版本首尾相接。

<a id="s10"></a>

## 第 10 课 · 让相机跟随角色

[回到本课](../../../课堂记录/S01_从空白到角色移动/10_让相机跟随角色.md) · [总入口](../../../课堂记录/S01_从空白到角色移动/00_明天从这里开始.md)

~~~cpp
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
~~~
