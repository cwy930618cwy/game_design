# GameplayAbilities：插件启用、模块依赖与插件源码位置

> 记录时间：2026-12-22
> 对应问题：`Nexus.Build.cs:13` 的 `PrivateDependencyModuleNames` 是什么？与 `Nexus.uproject:28-31` 的插件启用有什么区别？为什么项目里看不到插件代码？

## 一、问题背景

用户在 `Nexus.Build.cs` 第 13 行新增：

```csharp
PrivateDependencyModuleNames.AddRange(new string[] { "GameplayAbilities" });
```

而 `Nexus.uproject` 第 28-31 行早已启用该插件：

```json
{
    "Name": "GameplayAbilities",
    "Enabled": true
}
```

两处都出现了 `GameplayAbilities`，但作用完全不同，且缺一不可。

## 二、`.uproject` 的 Plugins 段：让引擎"启用插件"

**配置对象**：UE 引擎本身。
**作用层面**：项目加载期。

`.uproject` 里的 `Plugins` 数组告诉引擎："这个项目要启用 GameplayAbilities 插件"。引擎启动、加载项目时读取它，然后找到插件的 `.uplugin` 描述文件，按其中声明的模块列表去编译/加载。

本项目中该插件的描述文件在：

```text
D:\ue5\Epic Games\UE_5.6\Engine\Plugins\Runtime\GameplayAbilities\GameplayAbilities.uplugin
```

其中关键字段：

- `EnabledByDefault: false` —— 默认不启用，必须手动在 `.uproject` 里打开
- `Modules` 声明两个模块：
  - `GameplayAbilities`（`Runtime`，`PreDefault` 加载）—— 运行时核心
  - `GameplayAbilitiesEditor`（`UncookedOnly`，`PreDefault` 加载）—— 仅编辑器可用

**如果不写这段**：GAS 模块根本不会被编译和加载，后面 `Build.cs` 里写了依赖也会报"找不到模块"。

## 三、`Build.cs` 的 DependencyModuleNames：让"我的模块"能用它

**配置对象**：UBT（Unreal Build Tool）。
**作用层面**：C++ 编译期。

`Nexus.Build.cs` 是项目主模块 `Nexus` 的构建规则。在这里声明依赖，等于告诉 UBT："编译 Nexus 模块时，把 GameplayAbilities 模块的 Public 头文件路径加入 include 搜索路径，并链接它的符号。"

**如果不写这行**：即使插件已在 `.uproject` 启用，你的 C++ 代码里 `#include "AbilitySystemComponent.h"` 也会报 `Cannot open include file`，链接时同样会解析不到 GAS 符号。

## 四、两者区别对照

| 对比项 | `.uproject` → `Plugins` | `Build.cs` → `DependencyModuleNames` |
| --- | --- | --- |
| 配置对象 | UE 引擎 | UBT（构建工具） |
| 作用层面 | 项目加载 / 插件启停 | C++ 编译 / 链接 |
| 决定什么 | 插件模块是否存在、是否被加载 | 我的模块能否 include 头文件、链接符号 |
| 类比 | 把工具箱搬进房间 | 从工具箱里拿出工具使用 |
| 缺少后果 | 模块不存在，编译报"找不到模块" | 头文件找不到，链接失败 |
| 关系 | **AND**：两者必须同时成立 | **AND**：两者必须同时成立 |

一句话记忆：**`.uproject` 决定"能不能用这个插件"，`Build.cs` 决定"我的代码能不能调用它"。**

## 五、为什么项目里看不到插件代码

因为 GameplayAbilities 是**引擎自带插件（Engine Plugin）**，不是项目插件。

- 项目目录 `Source/` 只放你自己的游戏模块代码（`Nexus` 模块）
- 插件的源码在引擎安装目录，不在项目里

实际路径（本项目引擎版本 5.6）：

```text
D:\ue5\Epic Games\UE_5.6\Engine\Plugins\Runtime\GameplayAbilities\
├─ GameplayAbilities.uplugin        插件描述文件
├─ Source/
│  ├─ GameplayAbilities/            运行时模块：142 个 .h + 138 个 .cpp（含 1 个 Build.cs）
│  └─ GameplayAbilitiesEditor/      编辑器模块：25 个 .h + 23 个 .cpp（含 1 个 Build.cs）
├─ Config/
├─ Content/
└─ README.md
```

想看 GAS 源码（如 `UAbilitySystemComponent`、`UAbilitySystemGlobals`、`UGameplayAbility` 的实现），直接去上面的 `Source/GameplayAbilities/` 目录。

## 六、依赖传递：为什么不用单独启用 GameplayTags / GameplayTasks

引擎插件的模块 `GameplayAbilities.Build.cs` 已经 **Public 依赖**了这些模块：

```csharp
"Core", "CoreUObject", "NetCore", "Engine",
"GameplayTags", "GameplayTasks", "MovieScene",
"PhysicsCore", "DeveloperSettings", "DataRegistry"
```

因此：

1. `.uproject` 只需启用 `GameplayAbilities`，不必再单独启用 `GameplayTags` / `GameplayTasks`（它们是引擎核心模块，默认可用）。
2. 你的 `Nexus` 模块一旦依赖 `GameplayAbilities`，就能间接使用 `GameplayTags` 等类型——Public 依赖会沿依赖链传递。
3. 该插件还会自动拉起 `GameplayTagsEditor`、`Niagara`、`DataRegistry` 等关联插件（见 `.uplugin` 的 `Plugins` 段），这些都由引擎处理，无需手动配置。

## 七、重要提醒：Private 还是 Public？

用户当前写的是 `PrivateDependencyModuleNames`。这个选择有前提：

- **Private**：只有 `Nexus` 模块的 `.cpp` 文件能 include GAS 头文件；GAS 类型不会暴露给包含你头文件的其他模块。
- **Public**：`Nexus` 模块的 Public 头文件里如果使用了 GAS 类型（例如 `UAbilitySystemComponent*`、`UAttributeSet*`），必须放这里，否则 UHT 或其他模块 include 你的头文件时会找不到 GAS 类型，编译失败。

**本项目建议**：下一步要新建 GAS 角色类，几乎必然会在 `.h` 里声明 `UPROPERTY` 形式的 ASC / AttributeSet 指针。一旦头文件出现 GAS 类型，就应把第 13 行改成：

```csharp
PublicDependencyModuleNames.AddRange(new string[] { "GameplayAbilities" });
```

简单判断法：**GAS 类型只出现在 .cpp → Private 够用；出现在 .h（尤其是 UPROPERTY）→ 必须用 Public。**

## 八、当前状态小结

- `Nexus.uproject:28-31`：已启用插件（引擎层）✔
- `Nexus.Build.cs:13`：已添加模块依赖（编译层）✔（目前为 Private）
- 插件源码位置：引擎目录 `D:\ue5\Epic Games\UE_5.6\Engine\Plugins\Runtime\GameplayAbilities\`，项目内看不到是正常的
- 下一步：新建 GAS 角色类时，根据 GAS 类型是否出现在头文件，决定是否需要把依赖改为 Public

---

*本文件记录的是 2026-12-22 的项目快照与概念说明；引擎路径随项目所用 UE 版本变化。*
