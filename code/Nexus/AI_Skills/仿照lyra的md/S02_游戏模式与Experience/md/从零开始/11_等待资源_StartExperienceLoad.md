# S02 第 11 课 · 资源已经在内存里和还在加载，怎么分别处理？

[上一课 · 10](./10_拿到体验蓝图_SetCurrentExperience.md) · [S02 目录](../00_从体验到角色出生.md) · [下一课 · 12](./12_叫醒等待者_OnExperienceLoaded.md)

**这一步**　在 `OnRep_CurrentExperience` 后加 `StartExperienceLoad`。这个方法分成两截来写。

先看输入。上节已经选中了一个体验。本节没有新的函数参数，它读取当前组件上的 `CurrentExperience`。

## 1. 先决定要哪种资源

```cpp
// 先设置状态，再请求本机所需的资源包。缓存命中时也要走同一完成入口。
void ULyraExperienceManagerComponent::StartExperienceLoad()
{
    check(CurrentExperience && LoadState == ELyraExperienceLoadState::Unloaded);
    LoadState = ELyraExperienceLoadState::Loading;

    // 单机和编辑器可以同时使用客户端和服务端资源。
    const ENetMode OwnerNetMode = GetOwner()->GetNetMode();
    // 资源包名沿用 GameFeatures 提供的客户端与服务端约定。
    TArray<FName> BundlesToLoad;
    if (GIsEditor || OwnerNetMode != NM_DedicatedServer)
    {
        BundlesToLoad.Add(UGameFeaturesSubsystemSettings::LoadStateClient);
    }
    if (GIsEditor || OwnerNetMode != NM_Client)
    {
        BundlesToLoad.Add(UGameFeaturesSubsystemSettings::LoadStateServer);
    }
```

`OwnerNetMode` 来自所属 GameState。编辑器和单机可以同时需要两组，纯客户端不要求服务端那组，专用服务器不要求客户端那组。这里的 Client、Server 是资源包名称，引用它们不会激活一个玩法插件。

## 2. 还在同一个函数里，继续写到末尾

```cpp
    // 只请求当前体验的资源包，不清空已有资源包。
    TSharedPtr<FStreamableHandle> Handle = ULyraAssetManager::Get().ChangeBundleStateForPrimaryAssets(
        { CurrentExperience->GetPrimaryAssetId() }, BundlesToLoad, {}, false,
        FStreamableDelegate(), FStreamableManager::AsyncLoadHighPriority);

    // 未产生异步请求或资源已经在内存时，直接进入完成流程。
    if (!Handle.IsValid() || Handle->HasLoadCompleted())
    {
        OnExperienceLoadComplete();
    }
    else
    {
        Handle->BindCompleteDelegate(FStreamableDelegate::CreateUObject(this, &ThisClass::OnExperienceLoadComplete));
    }
}
```

| 传给 ChangeBundleStateForPrimaryAssets 的值 | 本课怎么读 |
| --- | --- |
| 放着一个 ID 的数组 | 只操作当前体验 |
| `BundlesToLoad` | 要增加的包 |
| `{}` 和 `false` | 没有指定要去掉的包，也不要求清空原有的包 |
| 空完成委托、较高优先级 | 先取得返回的加载句柄，下面再接通知 |

```text
资源已就绪或没有产生异步句柄 → 直接调用 OnExperienceLoadComplete
异步加载还在进行             → 把同一个方法交给句柄，完成后再调用
```

[原版第 136～204 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp#L136)还把 Action Set 纳入请求。本阶段只有默认角色的硬引用，第一条路径很常见。不要为了观察“等待”再加一个固定延时。

**按文件查说明**　[LyraExperienceManagerComponent.cpp](../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp.md)

---

[下一课 · 12　为什么要先写 Loaded，再广播？](./12_叫醒等待者_OnExperienceLoaded.md)
