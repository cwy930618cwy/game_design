# 08 — `LyraDevelopmentStatics.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\System\LyraDevelopmentStatics.h`（**53 行**）+ `.cpp`（**200 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraDevelopmentStatics.h` + `.cpp`
> **本轮定位**：S06 组② 第 2 轮（工具函数层收尾）。上一轮 07 是「给蓝图开的后门」，本轮是「给开发者开的后门」。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：07 号是给**玩家/蓝图**用的工具台，本轮是给**开发者自己**用的调试台—— cheat 控制台输个类名就能跳、能查，不用在编辑器里翻蓝图。

```text
没有它，开发时要做这些事：
├─ 想跳过热身直接进战斗 → 手动改地图 / 改 GameMode 参数
├─ 想知道「当前该在哪个世界跑作弊」→ 自己判断 PIE / 监听服 / 专用服
├─ cheat 控制台想输入 "BP_MyWeapon" 拿到类 → 不知道怎么全局查蓝图类
└─ 编辑器 PIE 里想关掉装饰背景 / 放开机器人攻击 → 没法读开发者设置

有了它：四个静态函数 + 一个模板重载，全在蓝图 / cheat 里一行调用
```

**五个函数分两拨**：

| 函数 | 属于 | 干什么 |
|---|---|---|
| `ShouldSkipDirectlyToGameplay` | 公开 | 编辑器 PIE 里跳过热身直接进玩法 |
| `ShouldLoadCosmeticBackgrounds` | 公开 | 决定大厅装饰背景加不加载（`ExpandBoolAsExecs` 展开执行引脚） |
| `CanPlayerBotsAttack` | 公开 | 机器人能不能攻击 |
| `FindPlayInEditorAuthorityWorld` | 公开 | 找 PIE 里该跑服务端作弊的世界 |
| `FindClassByShortName` | 公开 + 模板重载 | 短名查类，先查原生类再查蓝图 |

**三个配置开关全在 `ULyraDeveloperSettings`（S21 才建）**：

```
bTestFullGameFlowInPIE          → 取反 = 跳过直接进玩法
bSkipLoadingCosmeticBackgrounds → 取反 = 加载装饰背景
bAllowPlayerBotsToAttack        → 机器人能否攻击
```

---

## 二、结构树（照着这个建目录）

```
Source\LyraGame\System\
├── LyraSystemStatics.h/.cpp        ← 07 已建
└── LyraDevelopmentStatics.h        ← 本轮新建（53 行）
    LyraDevelopmentStatics.cpp      ← 本轮新建（200 行）
```

**`.h` 结构**（31 行代码）：

```
1. #pragma once + 2 个 include（BlueprintFunctionLibrary / SubclassOf）
2. generated.h（必须最后）
3. 5 个前置声明（UClass / UObject / UWorld / FAssetData / FFrame）
4. UCLASS() + class ULyraDevelopmentStatics : UBlueprintFunctionLibrary
5. public: 3 个 UFUNCTION(bool) + 2 个普通 static
6. 模板重载 FindClassByShortName<DesiredClass>（体内一行转调）
7. private: GetAllBlueprints() + FindBlueprintClass()
```

**`.cpp` 结构**（166 行代码）：

```
1. 10 个 include（★ 第 6 行 Development/LyraDeveloperSettings.h 悬空，S21）
2. 前 3 个函数（ShouldXxx，各 10 行，#if WITH_EDITOR 包住）
3. FindPlayInEditorAuthorityWorld（39 行，遍历 GEngine->GetWorldContexts）
4. GetAllBlueprints（22 行，AssetRegistry 取全部蓝图）
5. FindBlueprintClass（34 行，按名字匹配 + IsChildOf 校验）
6. FindClassByShortName（70 行，全文件最重：路径清洗 → 原生查类 → 蓝图查类 → 类型校验）
```

---

## 三、依赖关系（谁卡谁）

| 依赖 | 出现在 | 何时补上 |
|---|---|---|
| `Development/LyraDeveloperSettings.h` | `.cpp` 第 10 行 + CDO 读取 3 处 | **S21**（本轮悬空，编译不过属预期） |
| `Kismet/BlueprintFunctionLibrary.h` | `.h` 第 7 行 | 引擎自带 ✅ |
| `AssetRegistry/*` | `.cpp` 第 6/8/16 行 | 引擎自带 ✅ |
| `Engine/Blueprint.h` | `.cpp` 第 12 行 | 引擎自带 ✅ |
| `LogConsoleResponse` | `.cpp` 第 263/275 行 UE_LOG | 引擎自带 ✅ |

> ⚠️ **本轮唯一悬空点是 `LyraDeveloperSettings.h`**（S21）。跟 07 的 `LyraUserFacingExperienceDefinition.h`（S08）是两回事。
> **照写，别注释掉**。要临时注释就记到 `编译通过临时注释\临时注释清单.md`，别再重演上一轮。

---

## 四、这一轮的新东西（先讲透再敲）

### ① `GetDefault<ULyraDeveloperSettings>()` —— 取 CDO

```text
GetDefault<T>() = 拿 T 类的「默认对象」（Class Default Object）
├─ CDO 是引擎为每个 UCLASS 建的唯一实例，存着配置里的默认值
├─ 这里用它读 DeveloperSettings 的三个 bool 开关
└─ 本轮编译不过：ULyraDeveloperSettings 在 S21 才建
```

### ② `meta=(ExpandBoolAsExecs="ReturnValue")` —— bool 拆执行引脚

```text
普通 bool 返回值 → 蓝图节点上是一个数据引脚（勾一个 bool）
加了 ExpandBoolAsExecs → 变成两个执行引脚：True / False
本文件 ShouldLoadCosmeticBackgrounds 用了它 → 蓝图里直接分两条流程走
```

### ③ `FARFilter::ClassPaths` —— 5.4 专有写法

```text
Filter.ClassPaths.Add(UBlueprint::StaticClass()->GetClassPathName());
├─ 5.4：ClassPaths（复数，存 FTopLevelAssetPath）
├─ 5.5+：改成 ClassPath（单数）
└─ ⚠️ 别拿 5.6 文档来改这行，会编不过
```

### ④ `UClass::TryFindTypeSlow<T>` —— 慢速全局查类

```text
按字符串名字找 UClass，引擎内部遍历所有已加载类型
├─ 比 StaticFindObject 慢，但不用知道包名
└─ cheat 控制台场景：用户只输入一个短名，天然适合慢速查找
```

### ⑤ `FindClassByShortName` 的四段式

```text
① 名字清洗：空/含空格 → 非法；type'path' → 纯路径；拆包名的合法性校验
② 原生查类：TryFindTypeSlow<TargetName>
③ 蓝图兜底：上面没结果 → GetAllBlueprints → FindBlueprintClass（去 _C + 匹配 + IsChildOf）
④ 最终校验：找到的类必须是 DesiredBaseClass 的子类，否则作废 + 打日志
```

### ⑥ 两处「源项目的怪异」，照抄别修

| 怪异 | 位置 | 说明 |
|---|---|---|
| `return ServerWorld;`（不是 TestWorld） | `.cpp` 第 118 行 | 逻辑上像是返回旧候选而非更优的，源项目就这么写 |
| `FName PluginAssetPath;` 声明没用 | `.cpp` 第 138 行 | 死变量，源项目保留，不许删 |

---

## 五、推进节奏

1. **一轮只做这一对文件**（`.h` + `.cpp`），发完就停。
2. 你敲完说「下一步」→ 我先剔注释逐字比对（`codeOurs / codeEngine / diff`），`diff=0` 才推进。
3. 本轮编译不过属预期，不用管；**别把悬空代码注释掉**，要注释就记清单。
4. 下一轮：S06 组③ 第 09 轮 `Messages\LyraVerbMessage.h`（39 行，`USTRUCT` 消息契约）。

---

## 六、本轮三件套

| 文件 | 说明 |
|---|---|
| `08_LyraDevelopmentStatics_总md.md` | 本文件 |
| `08_LyraDevelopmentStatics复制文件.md` | 完整代码 + 每行上方中文注释（照抄用） |
| `08_LyraDevelopmentStatics.h_参数列表.json` | `.h` 全部符号 / 类型 / 用法 |
| `08_LyraDevelopmentStatics.cpp_参数列表.json` | `.cpp` 全部符号 / 类型 / 用法 |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\System\LyraDevelopmentStatics.h:1-53`
- `E:\ue5\LyraStarterGame\Source\LyraGame\System\LyraDevelopmentStatics.cpp:1-200`
- `ULyraDeveloperSettings`：`E:\ue5\LyraStarterGame\Source\LyraGame\Development\LyraDeveloperSettings.h`（S21）
