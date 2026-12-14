// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraGameData.h"
// 引入资产管理器；ULyraAssetManager 在这里（★ 本文件暂时编译不过，下一轮才建）
// #include "LyraAssetManager.h"

// UE5 新特性：内联 UHT 生成的反射代码
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraGameData)

// 构造函数；空实现
ULyraGameData::ULyraGameData()
{
}

// // 返回全局游戏数据；★ 源项目这里把类名写了两遍，必须照抄
// const ULyraGameData& ULyraGameData::ULyraGameData::Get()
// {
// 	return ULyraAssetManager::Get().GetGameData();
// }