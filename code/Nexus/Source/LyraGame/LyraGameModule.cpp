#include "Modules/ModuleManager.h"

// 主游戏模块，角色的初始化由角色及组件自行完成。
class FLyraGameModule : public FDefaultGameModuleImpl
{
};

// 注册主模块，蓝图用 /Script/LyraGame 寻找原生类。
IMPLEMENT_PRIMARY_GAME_MODULE(FLyraGameModule, LyraGame, "LyraGame");
