# B_ExplorerLight.uasset · 这盏灯长什么样？

[回到操作步骤](../../../../../00_先看这里_开启探索模式.md) · [谁创建这盏灯](../ShooterExplorer.uasset.md)

这是本课用 UE 5.6 新建的点光源组件蓝图，父类为 [UPointLightComponent](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/Components/PointLightComponent.h#L17)。它只保存灯光的默认设置，事件图里不用接任何线。

在内容浏览器中打开「插件 → ShooterExplorer → Blueprint → B_ExplorerLight」，点工具栏的「类默认值」。右侧详情面板可以按下面的英文名搜索。

| 设置 | 本课保存的值 | 影响 |
| --- | --- | --- |
| `Mobility` | Movable | 灯可以随角色移动。 |
| `Relative Location` | X 0、Y 0、Z 130 | 相对角色根组件向上偏移 130 厘米。 |
| `Light Color` | RGB 54、178、255 | 周围的墙面会被照成蓝色。 |
| `Intensity Units` / `Intensity` | Candelas / 40 | 控制发光强度。 |
| `Attenuation Radius` | 650 厘米 | 限制灯光能照到的范围。 |
| `Cast Shadows` | 关闭 | 这盏灯不额外投射阴影。 |

## 自己动手改一次颜色

1. 停用探索模式，停止运行游戏。
2. 在灯蓝图的「类默认值」里搜索 `Light Color`，点击色块选橙色，确定后编译并保存。
3. 再次运行，输入 `LoadGameFeaturePlugin ShooterExplorer`。这次墙边应该出现橙光。

不用再去英雄蓝图里添加点光源。每次激活插件时，[组件管理器](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L541) 会按这份蓝图创建组件，并把它挂在角色的根组件上。
