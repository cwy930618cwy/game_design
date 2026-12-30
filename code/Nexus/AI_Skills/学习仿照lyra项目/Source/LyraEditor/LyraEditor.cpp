#include "Modules/ModuleManager.h"

// 编辑器专用模块，游戏运行时不依赖编辑器工具。
class FLyraEditorModule : public FDefaultGameModuleImpl
{
};

// 以 Lyra 原名注册编辑器模块。
IMPLEMENT_MODULE(FLyraEditorModule, LyraEditor);
