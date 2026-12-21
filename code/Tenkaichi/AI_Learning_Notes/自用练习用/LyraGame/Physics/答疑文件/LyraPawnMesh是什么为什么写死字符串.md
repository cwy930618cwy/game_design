# `LyraPawnMesh` 是什么？为什么写成字符串

> 疑问：`碰撞通道配置那段详解.md:50-55` 里 `+Profiles=(Name="LyraPawnMesh",...)`，这串写死的文字是什么？
>
> **一句话**：`LyraPawnMesh` 是一个**碰撞配置档案（Collision Profile）的名字**——字符串就是它的"身份证号"。C++ 里用同样的字符串去认领它。

---

## 什么是"碰撞配置档案"

一个角色有两块碰撞体：胶囊（粗，管移动）和网格（细，管命中）。它们各自要一套"对谁挡、对谁穿"的规则。

**把这一整套规则打包、起个名字** = 碰撞配置档案（Profile）。

```
档案名 "LyraPawnMesh" = {
    对 WorldStatic: Ignore
    对 Weapon 通道: Block
    对 Weapon_Multi: Overlap
    ...
}
```

ini 里那行 `+Profiles=(Name="LyraPawnMesh",...)` 就是**定义这个档案**。

---

## 为什么写死字符串：因为靠名字对上号

**ini 里定义**：

```ini
+Profiles=(Name="LyraPawnMesh", ...)   ← 档案名叫这个
```

**C++ 里用**（`LyraCharacter.cpp:27-28, 42, 47`）：

```cpp
static FName NAME_LyraCharacterCollisionProfile_Mesh(TEXT("LyraPawnMesh"));  // 同一个字符串
...
MeshComp->SetCollisionProfileName(NAME_LyraCharacterCollisionProfile_Mesh);  // 按名字认领
```

**流程**：

```
引擎启动 → 读 DefaultEngine.ini → 建了一个档案，名字叫 "LyraPawnMesh"
角色构造 → 网格组件调 SetCollisionProfileName("LyraPawnMesh")
         → 引擎按名字查到那套规则 → 应用到网格上
```

**字符串就是 C++ 和 ini 之间的"暗号"**——两边写一样的，才能对上。写错一个字母 → 引擎找不到档案 → 用默认规则（不报错，最难查那类 bug）。

---

## 为什么用字符串不用枚举

| | 枚举 `ECC_xxx` | 字符串档案名 |
|---|---|---|
| 谁能加新的 | 改 C++ 枚举、重编译 | **在 ini 里加一行，不用编译** |
| 谁能改规则 | 改代码 | 策划在编辑器/ini 里改 |
| 编辑器里能选吗 | 不方便 | ✅ 细节面板下拉框直接选 |

碰撞规则是**经常要调**的东西（这个通道要不要挡、那个要不要穿），用字符串命名就能**不改代码调配置**——这是 UE 故意的设计。

---

## 那为什么 `.h` 里用 `#define`，ini 里用字符串

两种"名字"服务于不同地方：

| | 在哪用 | 给谁看 |
|---|---|---|
| `#define Lyra_TraceChannel_Weapon ECC_GameTraceChannel2` | C++ 代码里写射线检测 | 编译器 |
| `Name="LyraPawnMesh"` | ini 配置和 `SetCollisionProfileName` | 引擎运行时查表 |

一个管**编译期替换**，一个管**运行时查表**——不矛盾，是两个层次的名字。

---

## 三个要记住的点

1. **`LyraPawnMesh` = 碰撞配置档案的名字**，一套"对谁挡/对谁穿"规则的身份证。
2. **字符串是 C++ 与 ini 的暗号**：ini 定义档案，C++ 用 `SetCollisionProfileName("LyraPawnMesh")` 认领（`LyraCharacter.cpp:47`）。
3. **写错不报错**：名字对不上就用默认规则——所以两边必须一字不差。

---

## 依据清单

- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Config\DefaultEngine.ini:207-208` —— `+Profiles=(Name="LyraPawnMesh"...)` 定义档案
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Character\LyraCharacter.cpp:27-28,42,47` —— C++ 用字符串认领档案
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Physics\LyraCollisionChannels.h:12-21` —— 对照：`#define` 是编译期名字

**相关**：`碰撞通道配置那段详解.md`（这段 ini 的整体讲解）
