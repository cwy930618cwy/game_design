// 版权归 Epic Games 所有，保留所有权利。

// 避免同一个头文件在一次编译中被重复包含。
#pragma once

// 引入父类 UCommonGameInstance 的声明。
#include "CommonGameInstance.h"

// UE 的头文件工具自动生成这个文件。它要放在本文件所有 #include 的最后。
#include "LyraGameInstance.generated.h"

// 一次游戏会话共用的游戏实例，负责登记角色组件的初始化顺序。
UCLASS(MinimalAPI, Config=Game)
class ULyraGameInstance : public UCommonGameInstance
{
    // 接入 UE 为这个类生成的代码。
    GENERATED_BODY()

public:
    // UE 初始化游戏实例时调用。无入参、无出参、无返回值。
    // 在对应的 .cpp 里登记上一课写的四个初始化阶段。
    LYRAGAME_API virtual void Init() override;
};