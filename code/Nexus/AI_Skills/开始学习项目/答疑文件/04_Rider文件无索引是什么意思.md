# Rider 里文件显示「无索引」是什么意思

> 对象：`E:\ue5\game_design\code\Nexus\Source\Nexus\GameplayAbilitySystem\GameplayTagsDemo\KeyInputWidget.h`
> 相关：`03_编辑器卡死_新建控件蓝图选完父类后.md`（同一个新文件引发的连锁问题）

---

## 一、先确认：文件本身没问题

- 磁盘上存在，内容完整（`UCLASS()` + `UKeyInputWidget : public UUserWidget`），21:54 写入；
- 路径在模块 `Source/Nexus/` 下面，属于合法源码目录；
- `.idea/.idea.Nexus/.idea/indexLayout.xml` 里 `explicitExcludes` 为空 → **没有被手动排除**。

所以「无索引」不是文件坏了，而是 **Rider 还没把这个文件纳入它的项目模型/索引**。

---

## 二、「无索引」的含义

Rider 的代码功能（跳转、补全、报错检查、查找引用、重构）都依赖索引。

「无索引 / Not indexed」表示：Rider 知道磁盘上有这个文件（能打开、能看内容），
但**不把它当作当前工程的一部分**，所以：

| 表现 | 说明 |
|---|---|
| 文件名/图标发灰或带标记 | 文件不在 project model 里 |
| 不能 Ctrl+点击跳转、没有代码补全 | 没有符号索引 |
| 不参与编译/分析 | 只当普通文本文件看 |
| 文件内可能没有语法高亮/检查 | 同上 |

---

## 三、为什么会这样

Rider 的 UE 项目模型是在**打开工程那一刻**按 UBT 生成的（本工程 `.idea` 建于 16:37）。

`KeyInputWidget.h/.cpp` 是 21:53/21:54 在 CodeBuddy 里新建的，属于「Rider 运行期间、由外部程序创建的文件」：

- CodeBuddy 直接写磁盘，不会通知 Rider；
- Rider 的项目模型不会因为多了一个文件就自动重建，于是新文件只被 VFS 看到、没进模型 → 显示「无索引」。
- 同类现象：VS 的 `Nexus.vcxproj`（21:06 生成）里也查不到 `KeyInputWidget`，是同一个原因（工程文件是旧的）。

---

## 四、解决步骤

1. **重新加载磁盘内容**：Rider 菜单 `文件 → 重新加载所有磁盘内容`（`Ctrl+Alt+Y`）。
2. **等索引完成**：右下角/状态栏的索引进度条走完；期间别急着下结论。
3. 还不行就**重新生成工程文件并重开项目**（同 `01_生成sln记录.md` 的 UBT `-projectfiles` 命令），或直接关闭 Rider 再打开 `Nexus.uproject`。
4. 如果只是某个已打开的标签页显示旧内容：编辑区标签右键 → `从磁盘重新加载`。

验证：项目树里 `GameplayTagsDemo` 下应能看到 `KeyInputWidget.h/.cpp`，打开后能 Ctrl+点击 `UUserWidget`、`FGameplayTagContainer` 跳转，状态栏不再提示无索引。

---

## 五、和编辑器卡死的关系

两件事同源，但不是同一回事：

- **Rider「无索引」**：IDE 的索引/项目模型没刷新 → 按第四节刷新即可；
- **UE 编辑器不认 `UKeyInputWidget`**：`UnrealEditor-Nexus.dll` 还是 21:27 的旧版本，新类根本没编译进去 → 必须先 Build 再重启编辑器（见 `03_编辑器卡死_新建控件蓝图选完父类后.md`）。

以后在 CodeBuddy 里新建 C++ 文件后，养成两步：Rider 里 `Ctrl+Alt+Y` 刷新，然后 Build 一次再回编辑器用。
