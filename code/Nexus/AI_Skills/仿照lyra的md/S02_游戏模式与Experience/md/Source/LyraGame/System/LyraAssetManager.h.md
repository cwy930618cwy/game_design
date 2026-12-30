# LyraAssetManager.h · 资产管理器的全局入口

[S02 目录](../../../00_从体验到角色出生.md) · [第 05 课 · 为什么只拿到一个名字，UE 就能查到蓝图？](../../../从零开始/05_找资产的人_LyraAssetManager.md)

[Nexus 项目文件](../../../../../../../Source/LyraGame/System/LyraAssetManager.h) · [Lyra 5.6 同路径对照](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/System/LyraAssetManager.h#L31)

相对路径为 `Source/LyraGame/System/LyraAssetManager.h`。

## 打开后先看哪里

声明 Get 和 GetDefaultPawnData 两个查询，配置字段由 Config=Game 决定读取位置。

无参数。前者返回管理器引用，后者返回项目后备角色配置指针。

## 对照文件里的声明与实现

| 位置 | 找这个名字 | 读这一行时记住什么 |
| --- | --- | --- |
| [第 8 行](../../../../../../../Source/LyraGame/System/LyraAssetManager.h#L8) | `ULyraPawnData` | 角色配置的具体字段只在实现文件中使用。 |
| [第 12 行](../../../../../../../Source/LyraGame/System/LyraAssetManager.h#L12) | `ULyraAssetManager` | 引擎按 DefaultEngine.ini 创建这个全局资产管理器。 |
| [第 18 行](../../../../../../../Source/LyraGame/System/LyraAssetManager.h#L18) | `Get` | 游戏模式和体验组件调用。无入参，返回引擎持有的管理器引用。 |
| [第 21 行](../../../../../../../Source/LyraGame/System/LyraAssetManager.h#L21) | `GetDefaultPawnData` | 当体验没有指定角色时调用。无入参，返回项目的后备配置或空指针。 |
| [第 26 行](../../../../../../../Source/LyraGame/System/LyraAssetManager.h#L26) | `DefaultPawnData` | 从 DefaultGame.ini 读取后备角色数据的软引用。 |

## 接着看

[LyraAssetManager.cpp](../../../Source/LyraGame/System/LyraAssetManager.cpp.md) · [DefaultEngine.ini](../../../Config/DefaultEngine.ini.md) · [DefaultGame.ini](../../../Config/DefaultGame.ini.md)
