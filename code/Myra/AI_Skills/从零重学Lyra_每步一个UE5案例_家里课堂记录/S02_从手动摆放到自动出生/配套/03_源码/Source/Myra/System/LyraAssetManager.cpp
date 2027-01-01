#include "LyraAssetManager.h"
#include "Character/LyraPawnData.h"
#include "Engine/Engine.h"

// 取本工程资产管理器单例，对照 Lyra Source/LyraGame/System/LyraAssetManager.cpp:40-52。
ULyraAssetManager& ULyraAssetManager::Get()
{
    check(GEngine);

    if (ULyraAssetManager* Singleton = Cast<ULyraAssetManager>(GEngine->AssetManager))
    {
        return *Singleton;
    }

    UE_LOG(LogTemp, Fatal, TEXT("Invalid AssetManagerClassName in DefaultEngine.ini. It must be set to LyraAssetManager!"));

    // Fatal 之后不会执行到这里，只为满足编译器返回引用。
    return *NewObject<ULyraAssetManager>();
}

// 需要后备数据时同步加载配置里的软引用。
const ULyraPawnData* ULyraAssetManager::GetDefaultPawnData() const
{
    return DefaultPawnData.IsNull() ? nullptr : DefaultPawnData.LoadSynchronous();
}
