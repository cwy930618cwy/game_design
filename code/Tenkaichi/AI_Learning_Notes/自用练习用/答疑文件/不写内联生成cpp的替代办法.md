# 不写 UE_INLINE_GENERATED_CPP_BY_NAME，还有别的办法吗

> 疑问来源：`PhysicalMaterialWithTags.cpp:6-8` 那行 include，不写能不能解决？
>
> **结论先行**：有，而且引擎**默认就支持**——**让 UBT 把 `.gen.cpp` 当独立源文件单独编译**（UE4 老做法）。但 UE5.4 强烈推荐内联写法，不写会收到引擎警告，并失去一些好处。

---

## 一、办法一：什么都不写，让 UBT 单独编译 .gen.cpp（可行，但不推荐）

### 1.1 引擎真实机制

UBT 的 `UEBuildModuleCPP.cs:495-506` 会把所有 `.gen.cpp` 收集进 `GeneratedFiles` 字典：

```csharp
// 找到所有 .gen.cpp 文件，加入待编译列表
string FileName = File.Name;
if (FileName.EndsWith(".gen.cpp"))
{
	string Key = Prefix + FileName.Substring(0, FileName.Length - ".gen.cpp".Length);
	GeneratedFiles.Add(Key, File);
}
```

然后 `UEBuildModuleCPP.cs:509-533` 遍历你的每个 `.cpp`，看它 include 了哪些 `.gen.cpp`：

```csharp
if (GeneratedFiles.Count > 0)
{
	// 如果被内联了，就从待编译列表里移除
	foreach (FileItem CPPFileItem in CPPFiles)
	{
		IList<string> ListOfInlinedGenCpps = ...GetListOfInlinedGeneratedCppFiles(CPPFileItem);
		foreach (string ListOfInlinedGenCppsItem in ListOfInlinedGenCpps)
		{
			string Key = Prefix + ListOfInlinedGenCppsItem;
			if (GeneratedFiles.Remove(Key, out FileItem? FoundGenCppFile))
			{
				// 标记为内联，不再单独编译
			}
		}
	}
}
```

**逻辑翻译**：

| 你的 `.cpp` 写没写内联 include | UBT 怎么处理 `.gen.cpp` |
|---|---|
| **写了** | 从独立编译列表里**移除**（因为已经被 include 进你的 cpp 了） |
| **不写** | 留在独立编译列表里，**作为单独的 .gen.cpp 编译成一个 .obj** |

**所以不写不会链接失败**——UBT 会自动把 `.gen.cpp` 当独立文件编译，`GetPrivateStaticClass()` 照样有实现。上一份 md 说的 LNK2019 是"假设 UBT 不编译 gen.cpp"的推演场景，实际 UBT 默认会兜底。

### 1.2 引擎甚至会警告你

`UEBuildModuleCPP.cs:535-553`：

```csharp
if (Rules.bEnableNonInlinedGenCppWarnings)
{
	// 检查哪些 .gen.cpp 没被内联
	foreach (string Name in GeneratedFiles.Keys)
	{
		// 找到对应的手写 .cpp
		if (CPPFilesLookup.TryGetValue(NameWithoutPrefix, out FileItem? Item))
		{
			Logger.LogWarning("'{0}' .gen.cpp not inlined. Add '#include UE_INLINE_GENERATED_CPP_BY_NAME({1})'", Item.Name, NameWithoutPrefix);
		}
	}
}
```

警告原文：**"'xxx.cpp' .gen.cpp not inlined. Add '#include UE_INLINE_GENERATED_CPP_BY_NAME(xxx)'"**

这个开关在 `ModuleRules.cs:1073-1076`：

```csharp
/// 当 .gen.cpp 本可以被内联进同名手写 cpp 时，启用警告
public bool bEnableNonInlinedGenCppWarnings { get; set; }
```

**这就是引擎在敦促你用内联写法**——老写法能用，但引擎认为不理想。

### 1.3 不内联的代价

| 问题 | 来源 |
|---|---|
| 每个 UCLASS 多一个 `.gen.cpp` 编译单元 | `GeneratedFiles` 独立编译，多 .obj |
| 生成文件的模板实例化顺序难控制 | `Unity.cs:199-204` 注释：放错顺序报 `C2908 explicit specialization has already been instantiated` |
| 增量编译哈希不跟踪 | 内联时 UBT 有 `InlineGenCppHash`（`TargetMakefile.cs:824-832`），独立编译时没有这层精细跟踪 |
| 收到引擎警告 | `bEnableNonInlinedGenCppWarnings` |

---

## 二、办法二：直接写死 include（不推荐）

因为宏只是拼字符串，你可以**直接写展开后的结果**：

```cpp
// 不写宏，直接 include 生成文件
#include "PhysicalMaterialWithTags.gen.cpp"
```

**效果完全一样**（宏展开就是这个）。但缺点：

| 缺点 | 说明 |
|---|---|
| 失去 UBT 的内联识别 | UBT 的 `InlineGeneratedCpps.cs:23` 用**正则**匹配 `#include "..."` 来找内联关系——写死的字符串**也能被识别**，所以这条其实不是大问题 |
| 依赖生成文件路径正确 | 引擎的 include path 要包含 UHT 目录（`UEBuildModuleCPP.cs:338` `IncludePaths.Add(GeneratedCodeDirectoryUHT)`），一般没问题 |
| 不如宏规范 | Lyra 全项目都用宏写法，你写死的会显得特殊 |

**结论**：能跑，但没必要——宏就是为你省事和统一风格的。

---

## 三、办法三：把代码写进头文件（不推荐，会踩坑）

理论上你可以把 `.gen.cpp` 的内容复制进 `.cpp` 或头文件——**别这么做**：

- `.gen.cpp` 是 UHT 每次编译重新生成的产物，放在 `Intermediate\...\UHT\` 下，文件头写着 `DO NOT modify this manually! Edit the corresponding .h files instead!`（`ModularPawn.gen.cpp:2-5`）
- 手写会被下次 UHT 覆盖
- 里面的 `IMPLEMENT_CLASS(...)` 宏有复杂的注册逻辑（`ObjectMacros.h:2068-2099`），手写容易漏

---

## 四、三种办法对照

| 办法 | 能不能解决 | 引擎态度 | 推荐度 |
|---|---|---|---|
| ① 什么都不写（UBT 独立编译 .gen.cpp） | ✅ 能 | 会警告"should be inlined" | ⚠️ 能用但过时 |
| ② 写宏（Lyra 的做法） | ✅ 能 | 引擎推荐 | ✅✅✅ 强烈推荐 |
| ③ 直接写死 `#include "X.gen.cpp"` | ✅ 能 | 等价于宏 | ⚠️ 能用但不统一 |
| ④ 复制生成代码到 cpp | ❌ 会被覆盖 | 禁止 | ❌ 别做 |

---

## 五、那为什么 Lyra 还要写这行

因为内联写法是 UE5 的**新标准**：

1. **UBT 能精确跟踪**：`TargetMakefile.cs:824-832` 算 `InlineGenCppHash`，生成文件变了才重编译
2. **控制编译顺序**：`Unity.cs:199-204` 说明生成的模板函数必须在前面，内联能严格控制
3. **少一个编译单元**：不单独编译 `.gen.cpp`，链接更快
4. **引擎默认引导**：`bEnableNonInlinedGenCppWarnings` 警告你不内联
5. **统一风格**：Lyra 每个有 UCLASS 的 `.cpp` 都这么写

---

## 六、几个要记住的点

1. **不写也能跑**：UBT 会把 `.gen.cpp` 当独立文件编译（`UEBuildModuleCPP.cs:495-533`），不写不会必然后链接失败。
2. **但引擎会警告**：`bEnableNonInlinedGenCppWarnings` 打开时会提示你加这行。
3. **内联是新标准**：可跟踪哈希、控制顺序、减少编译单元。
4. **宏可以换成写死的 include**：`UE_INLINE_GENERATED_CPP_BY_NAME(X)` = `#include "X.gen.cpp"`，效果相同，但风格不统一。
5. **别碰生成文件**：`.gen.cpp` 是 UHT 产物，头写了 DO NOT modify。
6. **Lyra 全项目都用内联写法**：照抄最安全。

---

## 依据清单

**引擎源码（5.4，与项目关联版本一致）**
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Programs\UnrealBuildTool\Configuration\UEBuildModuleCPP.cs:495-533` —— 收集与移除内联 .gen.cpp 的完整逻辑
- `UEBuildModuleCPP.cs:535-553` —— 未内联警告
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Programs\UnrealBuildTool\Configuration\ModuleRules.cs:1073-1076` —— `bEnableNonInlinedGenCppWarnings` 开关
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Programs\UnrealBuildTool\System\Unity.cs:199-204` —— 生成文件顺序要求
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Programs\UnrealBuildTool\System\TargetMakefile.cs:824-832` —— 内联哈希跟踪
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Programs\UnrealBuildTool\Modes\InlineGeneratedCpps.cs:23` —— 正则识别 include
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Runtime\CoreUObject\Public\UObject\ObjectMacros.h:719-721,2068-2099` —— 宏与注册实现

**你的文件**
- `E:\ue5\game_design\code\Tenkaichi\AI_Learning_Notes\自用练习用\LyraGame\Physics\PhysicalMaterialWithTags.cpp:6-8`
