# Source/Myra/Camera/LyraCameraComponent.cpp

<!-- S01-STEP-CODE -->

[第 10 课](#s10)

下面按课号给出文件的完整内容。已有文件请对照当前课号合并，不要把两个版本首尾相接。

<a id="s10"></a>

## 第 10 课 · 让相机跟随角色

[回到本课](../../../课堂记录/S01_从空白到角色移动/10_让相机跟随角色.md) · [总入口](../../../课堂记录/S01_从空白到角色移动/00_明天从这里开始.md)

~~~cpp
#include "LyraCameraComponent.h"
#include "GameFramework/Pawn.h"

// 用根组件上方的点当观察中心，水平距离和高度来自相机相对位置。
void ULyraCameraComponent::GetCameraView(float DeltaTime, FMinimalViewInfo& DesiredView)
{
    Super::GetCameraView(DeltaTime, DesiredView);
    const APawn* Pawn = Cast<APawn>(GetOwner());
    if (!Pawn || !Pawn->GetController()) return;

    const FVector Offset = GetRelativeLocation();
    FRotator Aim = Pawn->GetViewRotation().GetNormalized();
    // 限制向上看的角度，避免这个无避障的简易镜头钻入平地。
    Aim.Pitch = FMath::Clamp(Aim.Pitch, -65.0, 25.0);
    Aim.Roll = 0.0;
    const FVector Pivot = Pawn->GetActorLocation() + FVector(0, 0, Offset.Z);
    DesiredView.Location = Pivot + Aim.RotateVector(FVector(Offset.X, Offset.Y, 0));
    DesiredView.Rotation = Aim;
}
~~~
