// 版权归 Epic Games 所有，保留所有权利。

// 引入上一课写的相机类和方法声明。
#include "LyraCameraComponent.h"

// 引入 AActor 的定义，下面要调用它的 FindComponentByClass。
#include "GameFramework/Actor.h"

// 调用者传入要查找的 Actor，无出参。
// 返回它身上找到的第一个 Lyra 相机组件指针。没传对象或没找到时返回 nullptr。
ULyraCameraComponent* ULyraCameraComponent::FindCameraComponent(const AActor* Actor)
{
	// 有对象就在它身上查找。没有对象就直接返回空指针。
	return Actor ? Actor->FindComponentByClass<ULyraCameraComponent>() : nullptr;
}