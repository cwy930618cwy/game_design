// 版权归 Epic Games 所有，保留所有权利。

// 避免同一个头文件在本次编译中被重复包含。
#pragma once

// 引入角色的父类 AModularCharacter。
#include "ModularCharacter.h"

// UE 自动生成，放在这个文件所有 #include 的最后。
#include "LyraCharacter.generated.h"

// 先告诉编译器，ULyraCameraComponent 是一个类。下面要保存它的指针。
class ULyraCameraComponent;

// 前置声明。角色要保存一个指向扩展组件的指针。
class ULyraPawnExtensionComponent;

// 通用角色父类，负责把各个角色共用的组件组织起来。
UCLASS(MinimalAPI, Config=Game, Meta=(ShortTooltip="包含移动、碰撞、相机和角色扩展的基础角色。"))
class ALyraCharacter : public AModularCharacter
{
    // 接入 UE 为 ALyraCharacter 生成的代码。
    GENERATED_BODY()

public:
    // UE 创建角色时调用。入参 ObjectInitializer 由 UE 提供。
    // 它让角色能指定默认移动组件的类型。构造函数无出参、无返回值。
    LYRAGAME_API ALyraCharacter(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

    // 英雄组件收到蹲伏输入后调用。根据本角色的状态请求蹲下或起身，无入参、无出参、无返回值。
    LYRAGAME_API void ToggleCrouch();

protected:
    // 新控制器接管角色，通知扩展组件重新检查准备条件。
    virtual void PossessedBy(AController* NewController) override;
    // 控制器离开时也要通知扩展组件。
    virtual void UnPossessed() override;
    // 客户端收到控制器更新时转发通知。
    virtual void OnRep_Controller() override;
    // 客户端收到玩家状态时转发通知。
    virtual void OnRep_PlayerState() override;
    // 引擎传入当前玩家的输入组件，实际输入由英雄组件绑定。
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    // UE 查询当前角色能否跳跃时调用。无入参、无出参，返回角色是否满足跳跃条件。
    virtual bool CanJumpInternal_Implementation() const override;

private:
    // 保存这个角色自己的扩展组件。构造函数负责创建它，蓝图可以读取这个引用。
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Lyra|Character", Meta=(AllowPrivateAccess="true"))
    TObjectPtr<ULyraPawnExtensionComponent> PawnExtComponent;

    // 保存当前角色自己的相机组件。构造函数创建它并赋值，蓝图可以读取。
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Lyra|Character", Meta=(AllowPrivateAccess="true"))
    TObjectPtr<ULyraCameraComponent> CameraComponent;
};