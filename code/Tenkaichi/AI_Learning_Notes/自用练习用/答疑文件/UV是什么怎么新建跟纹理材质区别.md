# UV 是什么、怎么新建、跟纹理材质有什么区别、什么时候用

> **结论先行**：
> - **UV 是坐标**，不是图、不是材质。它贴在**模型的每个顶点**上，告诉引擎「这张图贴到模型的哪个点」。
> - **U = 横轴，V = 纵轴**，取值通常 0~1，像给模型表面铺了一张「坐标纸」。
> - **纹理 = 那张图**（像素），**材质 = 使用说明**（怎么把图贴上去、怎么反光），**UV = 图贴哪**（坐标）。
> - UE 里 **UV 通道最多 4 套**（`MAX_TEXCOORDS = 4`），通道 0 放贴图、通道 1 常留给光照贴图。

---

## 一、UV 是什么（一句话 + 比喻）

🔑 **UV 是模型顶点的二维坐标，用来决定纹理图片的哪个位置贴到模型的哪个位置。**

```text
把 3D 模型想象成一个纸盒子：
├─ 纹理   = 一张印好图案的包装纸（2D 图片）
├─ UV     = 告诉你「包装纸的哪个角贴在盒子的哪个角」的坐标表
│           U 横向 0~1，V 纵向 0~1，(0,0) 一般是图片左下角
└─ 材质   = 说明书：「用这张包装纸，贴的时候要半透明，反光强度 0.3」
```

**关键**：UV 长在**模型**上（顶点数据），不是长在纹理或材质上。同一个模型可以有好几套 UV，每套服务于不同用途。

---

## 二、源码依据：UV 在 UE 5.4 里到底是什么

### 2.1 UV 通道最多 4 套

`D:\ue5\Epic Games\UE_5.4\Engine\Source\Runtime\Engine\Public\MeshUVChannelInfo.h:8`

```cpp
enum { MAX_TEXCOORDS = 4 };
```

`MeshUVChannelInfo.h:53-58`：

```cpp
/**
 * The UV density in the mesh, before any transform scaling, in world unit per UV.
 * This value represents the length taken to cover a full UV unit.
 */
UPROPERTY(EditAnywhere, AdvancedDisplay, Category = Basic, meta = (EditCondition = "bOverrideDensities"))
float LocalUVDensities[MAX_TEXCOORDS];
```

> 引擎注释原文：UV 密度表示「覆盖一个完整 UV 单位所占的世界长度」——这句直接说明 **UV 是模型空间里的度量**，属于网格数据。

### 2.2 顶点里真的存着 UV

`Rendering\SkeletalMeshLODModel.h:37`：

```cpp
FVector2f UVs[MAX_TEXCOORDS]; // UVs
```

`SkeletalRenderPublic.h:46-48`：

```cpp
float U;
float V;
FVector2D TextureCoordinates[MAX_TEXCOORDS];
```

**结论**：UV 是顶点结构里的 `FVector2f`（两个 float），每个顶点一套，最多 4 套。

### 2.3 StaticMesh 查通道数

`StaticMesh.h:1551-1553`：

```cpp
/** @return the number of UV channels. */
ENGINE_API int32 GetNumUVChannels(int32 LODIndex);
```

`StaticMesh.h:970-973`：光照贴图用第几套 UV：

```cpp
/** The light map coordinate index */
UPROPERTY(EditAnywhere, AdvancedDisplay, Category=StaticMesh, ...)
int32 LightMapCoordinateIndex;
```

→ **这就是「通道 1 留给光照贴图」的源码依据**：`LightMapCoordinateIndex` 是一个索引，指第几套 UV。

### 2.4 材质里读 UV 的节点

`Classes\Materials\MaterialExpressionTextureCoordinate.h:16-26`：

```cpp
/** Texture coordinate index */
int32 CoordinateIndex;              // 用第几套 UV

/** Controls how much the texture tiles horizontally, by scaling the U component ... */
float UTiling;                      // U 方向平铺次数

/** Controls how much the texture tiles vertically, by scaling the V component ... */
float VTiling;                      // V 方向平铺次数
```

→ 材质节点 **TextureCoordinate（TexCoord）** 的 `CoordinateIndex` 就是选 UV 通道，`UTiling/VTiling` 是重复次数。

---

## 三、怎么新建 UV（三种场景）

### 3.1 给导入的 StaticMesh 增加一套 UV 通道

1. 内容浏览器双击打开静态网格 → Static Mesh Editor
2. 菜单 **Window → UV Charts**（看现有 UV）
3. 细节面板 **Build Settings → Generate Lightmap UVs**
   - 勾上后，UE 自动生成第 1 通道（UV1）的光照贴图 UV
   - **Source Lightmap Index** 从哪套拷，**Destination Lightmap Index** 存到哪套（一般 1）
4. 想要自定义通道 → 在外部 DCC（Blender/Maya/3ds Max）里展开第二套 UV，导出时带上，再重新导入 FBX

> ⚠️ UE 的静态网格编辑器**不能直接手画 UV**——UV 在 DCC 软件里做，或用 UE 的建模模式（Modeling Tools）编辑。

### 1.2 用 UE 自带建模工具新建/编辑 UV

1. 放置 / 打开 **Modeling Tools** 编辑器模式
2. 选中静态网格 → 用 **UV Edit** 工具组（Project / Unwrap / Transform）
3. 选 `UV Channel 0` 编辑现有，或 `UV Channel 1` 放光照贴图
- 也可以用 **UV Texture Editor**（旧）或建模模式的 Unwrap 重新展开

### 3.3 在材质里「用」UV（不是新建纹理，是使用 UV）

材质图表里拖出 **TextureCoordinate** 节点：

```text
TextureCoordinate (CoordinateIndex=0, UTiling=1, VTiling=1)
   └─ UV 坐标 ──▶ TextureSample 的 UVs 引脚
                      └─ 采样出来的颜色 ──▶ Base Color
```

- `CoordinateIndex=0` → 用 UV 通道 0（贴图）
- `CoordinateIndex=1` → 用 UV 通道 1（通常是光照贴图）
- `UTiling = 2` → 横向重复 2 次（平铺）

---

## 二、UV / 纹理 / 材质 三者区别（最容易混的地方）

| 东西 | 本质 | 存在哪里 | 类比 |
|---|---|---|---|
| **UV** | 每个顶点的一对二维坐标 `(U, V)` | **模型的顶点数据里**（`FStaticMeshVertexBuffer` 的 UV 流） | 快递单上的「收件坐标」 |
| **纹理（Texture）** | 一张 2D 图片（像素数组） | `.uasset` 里的 UTexture2D | 印好图案的包装纸 |
| **材质（Material）** | 一张节点图，规定「用哪个 UV、采哪张图、怎么算光照/金属/粗糙度」 | `.uasset` 里的 UMaterial | 包装说明书 |

**关键点**：

- **UV 属于模型**，不属于纹理，也不属于材质。同一个模型可以有多套 UV。
- **纹理不含 UV**——它只是图片，坐标由模型的 UV 提供。
- **材质不产生 UV**——它只是**读取** UV 去采样纹理（`TextureCoordinate` 节点）。
- 流程是：`模型带 UV` + `纹理图片` →（材质把它们接起来）→ 屏幕上看到贴好图的模型。

```text
模型顶点:  (x,y,z) + (u,v)   ← UV 在这里
                       │
                       ▼
材质节点:  TexCoord(0) ──▶ TextureSample(纹理图) ──▶ BaseColor
                       ▲
                       └── 纹理在这里（图片本身）
材质整体 = 上面这张节点连接图
```

---

## 三、什么时候用（举例）

### 例 1：给一个箱子贴木纹（UV 通道 0）

```text
1. 建模软件里展开 UV：把箱子六个面摊平到 0~1 的方框里
2. 导入 UE → Static Mesh 自动带 UV 通道 0
3. 建材质：TextureCoordinate(0) → TextureSample(木纹) → Base Color
结果：木纹按 UV 贴到箱子每个面
```

### 例 2：平铺地砖（改 UV 的 UTiling / VTiling）

```text
地板 UV 是 0~1，贴一张 512×512 地砖
想让地面铺 10×10 块 → TextureCoordinate 的 UTiling=10、VTiling=10
（等价于把 UV 坐标放大 10 倍，纹理重复采样）
```

### 例 3：静态光照要第二套 UV（UV 通道 1）

```text
UStaticMesh 有 LightMapCoordinateIndex（源码 StaticMesh.h:970-973）
├─ 默认值 0，但光照贴图需要「不重叠、有间隔」的 UV
├─ 通常做法：UV0 给贴图（可重叠省空间），UV1 专门给光照贴图（必须不重叠）
└─ 在 Static Mesh 编辑器里把 Light Map Coordinate Index 设为 1
```

**为什么需要第二套**：贴图允许重叠（多个面共用一块图省空间），但光照贴图每个面必须有独立区域存明暗信息，两者要求冲突，所以要分开两套 UV。

### 例 4：同一模型多种贴图共用一套 UV

```text
一个角色模型：
├─ UV0 → 漫反射贴图（颜色）
├─ UV0 → 法线贴图（凹凸）
└─ UV0 → 粗糙度贴图
三张图共用同一套 UV0，因为它们的「贴法」一样，只是图片内容不同
```

### 例 5：顶点动画 / 特效需要自定义 UV

```text
材质里用 UV 做渐变遮罩：
TextureCoordinate(0).U → 做从左到右的颜色渐变
不需要任何纹理图片，直接用 UV 数值算颜色
这时 UV 是「数据源」而不是「贴图坐标」
```

---

## 四、UE 源码依据（5.4 实查）

| 事实 | 文件:行号 | 原文要点 |
|---|---|---|
| UV 通道最多 4 套 | `Engine\Source\Runtime\Engine\Public\MeshUVChannelInfo.h:8` | `enum { MAX_TEXCOORDS = 4 };` |
| UV 密度存在每个通道上 | `MeshUVChannelInfo.h:53-58` | `LocalUVDensities[MAX_TEXCOORDS]`，注释「每世界单位覆盖一个完整 UV 单位的长度」，用于纹理流送 |
| Static Mesh 有 UV 通道计数接口 | `Engine\Classes\Engine\StaticMesh.h:1553` | `ENGINE_API int32 GetNumUVChannels(int32 LODIndex);` |
| 光照贴图用哪个 UV 通道可配 | `StaticMesh.h:970-973` | `int32 LightMapCoordinateIndex`，`UIMin=0, UIMax=3` |
| 顶点缓冲里 UV 与法线/颜色并列存 | `Engine\Public\Rendering\SkeletalMeshLODModel.h:36-39` | `FVector2f UVs[MAX_TEXCOORDS];` 紧挨 `VertexColor` |
| 材质用哪个 UV 通道由节点属性决定 | `Engine\Classes\Materials\MaterialExpressionTextureCoordinate.h:16-26` | `CoordinateIndex` + `UTiling`/`VTiling`（注释明确「按指定量缩放顶点 UV 的 U/V 分量」） |

> ⚠️ 上面全部是 **5.4** 路径。别拿 `LyraStarterGame5.6` 或 `UE_5.6` 的源码当依据。

---

## 五、一句话记住

**UV 是模型的「坐标表」，纹理是「图片」，材质是「说明书」；材质拿 UV 当地址去纹理里取颜色。**
