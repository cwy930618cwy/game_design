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
