// 版权归 Epic Games 所有，保留所有权利。

// 避免同一个头文件在一次编译中被重复包含。
#pragma once

// 引入 UE 自带的相机组件，作为下面这个类的父类。
#include "Camera/CameraComponent.h"

// 由 UE 的头文件工具自动生成，放在本文件所有 #include 的最后。
#include "LyraCameraComponent.generated.h"

// 继承 UE 的基础相机功能，提供两个查询方法。
UCLASS()
class LYRAGAME_API ULyraCameraComponent : public UCameraComponent
{
	// 接入 UE 为这个类生成的代码。
	GENERATED_BODY()

public:
	// C++ 或蓝图调用。入参 Actor 是要查找相机的对象，无出参。
	// 返回该对象身上的 Lyra 相机组件指针。没找到时返回 nullptr。
	UFUNCTION(BlueprintPure, Category="Lyra|Camera")
	static ULyraCameraComponent* FindCameraComponent(const AActor* Actor);

	// 在已有的相机组件上调用。无入参、无出参。
	// 默认返回拥有这个相机组件的 Actor 指针。
	virtual AActor* GetTargetActor() const { return GetOwner(); }
};