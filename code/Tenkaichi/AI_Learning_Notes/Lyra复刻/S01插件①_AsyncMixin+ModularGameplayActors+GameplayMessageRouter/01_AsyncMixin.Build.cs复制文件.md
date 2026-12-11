# 01 — `AsyncMixin.Build.cs` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Plugins\AsyncMixin\Source\AsyncMixin.Build.cs`（**29 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Plugins\AsyncMixin\Source\AsyncMixin.Build.cs`
> **用法**：照着下面代码逐行敲。**注释在每行上方，敲的时候整行 `//` 注释都不要抄**。

---

```csharp
// 版权声明：Epic Games 保留所有权利

// 引入 UnrealBuildTool 命名空间；ModuleRules / ReadOnlyTargetRules 都在这里
using UnrealBuildTool;

// 定义 AsyncMixin 模块规则类；类名必须与文件名前缀 AsyncMixin 一致
public class AsyncMixin : ModuleRules
{
	// 构造函数；UBT 编译本模块时调用；参数是「只读的目标规则」，模块不许改目标配置
	public AsyncMixin(ReadOnlyTargetRules Target) : base(Target)
	{
		// 公共依赖模块：本模块公共头文件里 include 了它们；依赖会向下传染给依赖本模块的模块
		PublicDependencyModuleNames.AddRange(
			// 字符串数组开始
			new string[]
			{
				// 最底层：FString / TArray / TSharedPtr（异步全靠智能指针）
				"Core",
				// UObject 系统：UObject / TSubclassOf / FPrimaryAssetId
				"CoreUObject",
				// 引擎主体：UGameInstance / 资产加载（StreamableManager）
				"Engine",
			}
		);

        PublicIncludePathModuleNames.AddRange(
            new string[] {
            }
        );
		
		PrivateDependencyModuleNames.AddRange(
			// 字符串数组开始
			new string[]
			{
			}
		);
	}
}
```

---

## 本段新元素

### ① `PublicIncludePathModuleNames`（第 18 行）

```text
┌─ 是什么：ModuleRules 上的 List<string> 字段
├─ 和 PublicDependencyModuleNames 的区别：
│   ├─ PublicDependencyModuleNames   → 既加 include 路径，又加链接依赖
│   └─ PublicIncludePathModuleNames  → 只加 include 路径，不链接
├─ 什么时候用：只需要对方头文件里的类型声明，不需要调用它的函数
└─ Lyra 这里留空 → 说明 AsyncMixin 的公共头文件不需要额外模块的头文件
```

### ② 为什么这段用的是 4 个空格（第 18~21 行）

```text
Lyra 源项目本身就是这样混用的：
├─ 第 9~16 行  PublicDependencyModuleNames   → Tab 缩进
├─ 第 18~21 行 PublicIncludePathModuleNames  → 4 空格缩进
└─ 第 23~27 行 PrivateDependencyModuleNames  → Tab 缩进

铁律：源项目细节原样保留，不许「顺手格式化」
```

### ③ 第 15 行 `"Engine",` 的尾逗号

```text
C# 允许数组初始化时最后一个元素带尾逗号：
	new string[]
	{
		"Core",
		"Engine",     ← 这里带逗号，合法
	}
写成不带逗号也合法，但 Lyra 源项目带逗号，必须照抄
```

### ④ 空数组也是「有内容」

```text
第 23~27 行：
	PrivateDependencyModuleNames.AddRange(
		new string[]
		{
		}
	);

整个 AddRange 调用没有添加任何模块，但这段代码必须存在：
├─ 理由 1：Lyra 源项目就有（一比一）
└─ 理由 2：给后续扩展者一个明确的「这里应该加私有依赖」的位置
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| 文件行数 | 29 行 |
| 第 15 行的 `"Engine",` | 带尾逗号 |
| 第 18~21 行缩进 | 4 个空格，不是 Tab |
| 第 22 行 | 一个空行（原文件含两个 Tab 的空白，敲成空行即可） |
| 注释 | 一条都没抄 |