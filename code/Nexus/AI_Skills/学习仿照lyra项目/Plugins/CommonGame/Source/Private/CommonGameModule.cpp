// Copyright Epic Games, Inc. All Rights Reserved.
// 版权归 Epic Games 所有，保留所有权利。
#include "Modules/ModuleManager.h"

// 通用游戏模块的加载入口。
class FCommonGameModule : public IModuleInterface
{
};

// 让引擎按插件描述文件中的名字加载模块。
IMPLEMENT_MODULE(FCommonGameModule, CommonGame);
