# 答疑 — 「Config 还欠 2 处」到底是什么意思

> 你问的这一句：
> ```
> Config\ 还欠 2 处：
> 1. 碰撞段从 DefaultEditor.ini 搬到 DefaultEngine.ini
> 2. DefaultEngine.ini 加 r.AllowStaticLighting=False
> ```
> 下面逐条讲清：**「搬运」= 把哪几行从哪个文件剪掉、贴到哪个文件**；**「加一行」= 加什么、加在哪、为什么**。

---

## 第 1 条：「碰撞段从 DefaultEditor.ini 搬到 DefaultEngine.ini」

### 这句话在说什么（一句）

把 `Config\DefaultEditor.ini` 里的 **2 行**删掉，把这同样的 2 行**贴到** `Config\DefaultEngine.ini` 的**末尾**。

就是一个「剪切 → 粘贴」。

---

### 搬运前：你曾经是这样

`Config\DefaultEditor.ini`（有 2 行）：

```ini
[/Script/Engine.CollisionProfile]
+Profiles=(Name="WaterBodyCollision",CollisionEnabled=QueryOnly,bCanModify=False,ObjectTypeName="",CustomResponses=(...),HelpMessage="Default Water Collision Profile (Created by Water Plugin)")
```

`Config\DefaultEngine.ini`（没有这 2 行）。

---

### 搬运后：应该是这样

`Config\DefaultEditor.ini`（**变成空文件**，这 2 行删掉）：

```ini
（空）
```

`Config\DefaultEngine.ini`（**末尾多了这 2 行**）：

```ini
... 你原来有的 84 行 ...

[/Script/Engine.CollisionProfile]
+Profiles=(Name="WaterBodyCollision",CollisionEnabled=QueryOnly,bCanModify=False,ObjectTypeName="",CustomResponses=(...),HelpMessage="Default Water Collision Profile (Created by Water Plugin)")
```

---

### 为什么要搬（不搬会怎样）

因为 **UE 只去 `DefaultEngine.ini` 里找碰撞配置**，不会去 `DefaultEditor.ini` 里找。

两处源码证据：

**证据 ① 类头上写死了 `config=Engine`**

```
D:\ue5\Epic Games\UE_5.4\Engine\Source\Runtime\Engine\Classes\Engine\CollisionProfile.h:159

UCLASS(config=Engine, defaultconfig, MinimalAPI, meta=(DisplayName="Collision"))
       ↑ 意思是：这个类的配置只从「Engine 那本 ini」读
```

**证据 ② 读取代码写死了 `GEngineIni`**

```
D:\ue5\Epic Games\UE_5.4\Engine\Source\Runtime\Engine\Private\Collision\CollisionProfile.cpp:274

GConfig->GetSection(TEXT("/Script/Engine.CollisionProfile"), false, GEngineIni);
//                                                              ↑ 就是 DefaultEngine.ini
```

`GEngineIni` 这个全局变量 = `DefaultEngine.ini` 文件。
`DefaultEditor.ini` 对应的是另一个变量 `GEditorIni`，**读碰撞配置时压根不看它**。

**结论**：

```
写在 DefaultEditor.ini  →  引擎读不到  →  不报错、不提示、静默失效
                                       →  每次启动还是弹「碰撞描述文件设置不包括水体碰撞描述文件的条目」
写在 DefaultEngine.ini  →  引擎读得到  →  报错消失
```

> 🔑 一句话：**放错本子 = 白写。** 不报「我找不到」，只是当没写。

---

### 这 2 行本身在干什么

| 部分 | 含义 |
|---|---|
| `[/Script/Engine.CollisionProfile]` | 段头：碰撞配置类 |
| `+Profiles=` | **追加**一个碰撞预设（`+` = 往数组里加，不清空原有的） |
| `Name="WaterBodyCollision"` | 预设名字；`Water` 插件启动时**按这个名字去找**，找不到就报错 |
| `CollisionEnabled=QueryOnly` | 只参与查询（射线 / 重叠检测），不做物理模拟 |
| `bCanModify=False` | 锁定，用户不能在项目设置里改 |
| `ObjectTypeName=""` | 物体类型留空（Lyra 原文就是空串） |
| `CustomResponses=(...)` | 对各碰撞通道的响应：世界动态/角色/物理体/载具/可破坏物 = 重叠；可见性/相机 = 忽略 |
| `HelpMessage="..."` | 项目设置界面里显示的说明文字 |

> 📌 为什么会有这条需求：`.uproject` 里启用了 `Water` 插件，它启动时执行
> `WaterEditorModule.cpp:347 CheckForWaterCollisionProfile()`，查不到 `WaterBodyCollision` 就报错 + 弹窗。

---

## 第 2 条：「DefaultEngine.ini 加 r.AllowStaticLighting=False」

### 这句话在说什么（一句）

在 `Config\DefaultEngine.ini` 里找到 `[/Script/Engine.RendererSettings]` 这一段，**在这一段里加一行**：

```ini
r.AllowStaticLighting=False
```

---

### 加在哪（具体位置）

**不是随便找个地方加**，必须加在 `[/Script/Engine.RendererSettings]` 段的里面。

你现在的 `DefaultEngine.ini` 结构（84 行 / 9 段）：

```
Config\DefaultEngine.ini
├─ [/Script/EngineSettings.GameMapsSettings]                     L3-L4
├─ [/Script/WindowsTargetPlatform.WindowsTargetSettings]          L6-L32
├─ [/Script/Engine.RendererSettings]                             L33-L48   ← ★ 加在这里面
│  ├─ r.Mobile.EnableNoPrecomputedLightingCSMShader=True
│  ├─ r.GenerateMeshDistanceFields=True
│  ├─ r.DynamicGlobalIlluminationMethod=1
│  ├─ r.ReflectionMethod=1
│  ├─ r.Shadow.Virtual.Enable=1
│  ├─ r.DefaultFeature.AutoExposure.ExtendDefaultLuminanceRange=True
│  ├─ r.DefaultFeature.LocalExposure.HighlightContrastScale=0.8
│  └─ r.DefaultFeature.LocalExposure.ShadowContrastScale=0.8            ← L48
│
│     ★★★ 就在这里加一行 ★★★
│     r.AllowStaticLighting=False
│
├─ [/Script/LinuxTargetPlatform.LinuxTargetSettings]              L50-L51
├─ [/Script/HardwareTargeting.HardwareTargetingSettings]          L53-L57
├─ [/Script/WorldPartitionEditor.WorldPartitionEditorSettings]    L59-L60
├─ [/Script/Engine.UserInterfaceSettings]                         L62-L65
├─ [/Script/Engine.Engine]                                        L67-L69
└─ [/Script/AndroidFileServerEditor.AndroidFileServerRuntimeSettings]  L71-L83
```

**改完的样子（局部）**：

```ini
[/Script/Engine.RendererSettings]
r.Mobile.EnableNoPrecomputedLightingCSMShader=True

r.GenerateMeshDistanceFields=True

r.DynamicGlobalIlluminationMethod=1

r.ReflectionMethod=1

r.Shadow.Virtual.Enable=1

r.DefaultFeature.AutoExposure.ExtendDefaultLuminanceRange=True

r.DefaultFeature.LocalExposure.HighlightContrastScale=0.8

r.DefaultFeature.LocalExposure.ShadowContrastScale=0.8

; ★ 新加的这行：关掉静态光照（全走 Lumen 动态光照）
r.AllowStaticLighting=False

[/Script/LinuxTargetPlatform.LinuxTargetSettings]
TargetedRHIs=SF_VULKAN_SM6
```

> ⚠️ 加在别的段里（比如 `[/Script/Engine.Engine]` 下面）**不生效** —— 因为 `r.AllowStaticLighting` 是 `URendererSettings` 的成员，只从 `[/Script/Engine.RendererSettings]` 段读。

---

### 为什么要加（不加会怎样）

**不加时**：这个开关的默认值是 `True` = 「允许静态光照」。

**后果**：场景里只要放了 Static / Stationary 的光源，编辑器视口左上角就显示红字：

```
光照需要重建（1 未构建对象）
```

而且每次改光源，都得手动点「Build → Build Lighting Only」跑一遍烘焙（可能要几分钟）。

**加了之后**：

```
r.AllowStaticLighting=False
   ↓
静态光照总开关关闭
   ↓
光源只能设为 Movable（或引擎自动改成 Movable）
   ↓
全部交给 Lumen 动态全局光照
   ↓
红字消失，也不用再烘焙
```

**Lyra 就是这么做**的：

```
E:\ue5\LyraStarterGame\Config\DefaultEngine.ini:88
r.AllowStaticLighting=False
```

因为 Lyra 全用 Lumen（`r.DynamicGlobalIlluminationMethod=1`），**根本不需要烘焙**。你已经有 Lumen 了，却没有关静态光照 —— 两者并存 → 引擎一直提示你「去烘焙」。

---

## 你现在的实际状态（我刚才查过）

| # | 事项 | 状态 |
|---|---|---|
| 1 | 碰撞段从 `DefaultEditor.ini` 搬到 `DefaultEngine.ini` | ✅ **已完成**（`DefaultEditor.ini` 是空的；`DefaultEngine.ini` 里有 `[/Script/Engine.CollisionProfile]` + `WaterBodyCollision`） |
| 2 | `DefaultEngine.ini` 加 `r.AllowStaticLighting=False` | ❌ **还没加** |

所以现在只剩**第 2 件**要做：打开 `Config\DefaultEngine.ini`，在 `[/Script/Engine.RendererSettings]` 段里加一行 `r.AllowStaticLighting=False`。

---

## 一条命令检查（改完自己跑）

```powershell
$e = "E:\ue5\game_design\code\Tenkaichi\Config\DefaultEngine.ini"
$d = "E:\ue5\game_design\code\Tenkaichi\Config\DefaultEditor.ini"

"① 碰撞段搬到 Engine 里了吗：" + ((Get-Content $e -Raw) -match 'Name="WaterBodyCollision"')
"② Editor.ini 清空了吗     ：" + ([string]::IsNullOrWhiteSpace((Get-Content $d -Raw)))
"③ AllowStaticLighting 加了吗：" + ((Get-Content $e -Raw) -match 'r\.AllowStaticLighting=False')
```

期望输出：

```
① 碰撞段搬到 Engine 里了吗：True
② Editor.ini 清空了吗     ：True
③ AllowStaticLighting 加了吗：False   ← 改成 True 就完成了
```

---

## 一句话总结

**第 1 条 = 把 `WaterBodyCollision` 那 2 行从 `DefaultEditor.ini` 剪切、贴到 `DefaultEngine.ini` 末尾（因为引擎只认 Engine 那本 ini，写 Editor 里等于没写）。第 2 条 = 在 `[/Script/Engine.RendererSettings]` 段里加一行 `r.AllowStaticLighting=False`，关掉静态光照烘焙，让 Lumen 全接管，红字「光照需要重建」不再出现。你现在第 1 条已经做完，只剩第 2 条。**

---

## 源码依据

- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Runtime\Engine\Classes\Engine\CollisionProfile.h:159`（`UCLASS(config=Engine, defaultconfig)`）
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Runtime\Engine\Private\Collision\CollisionProfile.cpp:274`（`GConfig->GetSection(..., GEngineIni)`）
- `D:\ue5\Epic Games\UE_5.4\Engine\Plugins\Experimental\Water\Source\Editor\Private\WaterEditorModule.cpp:339-355`（`CheckForWaterCollisionProfile`，报错来源）
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Runtime\Engine\Classes\Engine\RendererSettings.h:297`（`UCLASS(config=Engine, defaultconfig)`，`r.AllowStaticLighting` 是它的成员）
- `E:\ue5\LyraStarterGame\Config\DefaultEngine.ini:88`（`r.AllowStaticLighting=False` 原文）
- `E:\ue5\LyraStarterGame\Config\DefaultEngine.ini:175`（`WaterBodyCollision` 原文）
- `E:\ue5\game_design\code\Tenkaichi\Config\DefaultEngine.ini:33-48`（你的 `[/Script/Engine.RendererSettings]` 段现状）
- `E:\ue5\game_design\code\Tenkaichi\Config\DefaultEditor.ini`（实查：空文件）