# S02 第 10 课 · 一个主资产标识怎么变成可读取的对象？

[上一课 · 09](./09_谁把体验同步给客户端_CurrentExperience.md) · [S02 目录](../00_从体验到角色出生.md) · [下一课 · 11](./11_等待资源_StartExperienceLoad.md)

**这一步**　在 `GetLifetimeReplicatedProps` 后、`OnRep_CurrentExperience` 前插入 `SetCurrentExperience`。

这一步终于拿到一个具体的参数。假设第 21 课的 GameMode 把 `LyraExperienceDefinition:B_LyraDefaultExperience` 交给你。怎么从这串名字读出默认角色？

```cpp
// 把游戏模式选中的标识解析为体验蓝图类，读取它的类默认对象。
void ULyraExperienceManagerComponent::SetCurrentExperience(FPrimaryAssetId ExperienceId)
{
    // 资产扫描表将主资产标识对应到生成类的路径。
    const FSoftObjectPath AssetPath = ULyraAssetManager::Get().GetPrimaryAssetPath(ExperienceId);
    // 先取体验定义本身，再按需加载它关联的资源包。
    const TSubclassOf<ULyraExperienceDefinition> AssetClass = Cast<UClass>(AssetPath.TryLoad());
    if (!ensure(AssetClass && !CurrentExperience))
    {
        return;
    }

    CurrentExperience = GetDefault<ULyraExperienceDefinition>(AssetClass);
    StartExperienceLoad();
}
```

## 一行只追一个值

| 名字 | 从哪里来 | 现在拿到什么 |
| --- | --- | --- |
| `ExperienceId` | 第 20 课选出，第 21 课传入 | 类型和资产名，不是磁盘文件路径 |
| `AssetPath` | 资产管理器通过标识查表 | 指向生成类的软路径 |
| `AssetClass` | `TryLoad` 取对象，转换成 `UClass` 再约束类型 | `B_LyraDefaultExperience_C` 对应的类 |
| `CurrentExperience` | `GetDefault` 读这个类的默认对象 | 可以直接读它的 `DefaultPawnData` |

`ensure` 条件要求类有效，也要求本局尚未选定体验。若条件不满足就返回，避免重复开局。本方法没有出参，也不返回角色。

**为什么要读默认对象？** 在蓝图里打开“类默认值”修改的数据，就存在这个类的默认对象上。这里无需往场景里生成一个 Experience。原版[第 56～67 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp#L56)也先同步解析定义类，后面才处理资源包。下一课单独看后者。

**按文件查说明**　[LyraExperienceManagerComponent.cpp](../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp.md) · [LyraExperienceDefinition.h](../Source/LyraGame/GameModes/LyraExperienceDefinition.h.md)

---

[下一课 · 11　资源已经在内存里和还在加载，怎么分别处理？](./11_等待资源_StartExperienceLoad.md)
