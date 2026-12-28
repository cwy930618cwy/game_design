# LyraGameState.cpp · 谁创建组件？

[查看实现](../../../../Source/LyraGame/GameModes/LyraGameState.cpp)。构造时调用 `CreateDefaultSubobject`，尖括号里指定组件类型，括号里传对象名，返回的组件指针保存在成员变量里。[游戏模式](LyraGameMode.cpp.md) 随后按类型找到它。
