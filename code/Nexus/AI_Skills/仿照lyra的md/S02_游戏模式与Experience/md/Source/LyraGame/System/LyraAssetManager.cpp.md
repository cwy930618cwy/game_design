# LyraAssetManager.cpp · 复用 UE 的资产管理器

[S02 目录](../../../00_从体验到角色出生.md) · [第 05 课 · 为什么只拿到一个名字，UE 就能查到蓝图？](../../../从零开始/05_找资产的人_LyraAssetManager.md)

[Nexus 项目文件](../../../../../../../Source/LyraGame/System/LyraAssetManager.cpp) · [Lyra 5.6 同路径对照](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/System/LyraAssetManager.cpp#L40)

相对路径为 `Source/LyraGame/System/LyraAssetManager.cpp`。

## 打开后先看哪里

Get 取现有的引擎单例。GetDefaultPawnData 在需要时同步读取后备软引用。

DefaultEngine.ini 负责选择子类，DefaultGame.ini 指定后备资产。这两个设置分别决定谁读、读什么。

## 对照文件里的声明与实现

| 位置 | 找这个名字 | 读这一行时记住什么 |
| --- | --- | --- |
| [第 6 行](../../../../../../../Source/LyraGame/System/LyraAssetManager.cpp#L6) | `Get` | 复用 UE 创建的唯一资产管理器，配置中的管理器类型必须与这里一致。 |
| [第 12 行](../../../../../../../Source/LyraGame/System/LyraAssetManager.cpp#L12) | `GetDefaultPawnData` | 仅在需要后备配置时取出软引用指向的资产。 |

## 接着看

[LyraAssetManager.h](../../../Source/LyraGame/System/LyraAssetManager.h.md) · [LyraGameMode.cpp](../../../Source/LyraGame/GameModes/LyraGameMode.cpp.md)
