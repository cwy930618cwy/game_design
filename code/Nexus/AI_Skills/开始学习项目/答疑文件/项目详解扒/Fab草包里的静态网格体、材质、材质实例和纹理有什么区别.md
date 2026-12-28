# Fab 草包里的静态网格体、材质、材质实例和纹理有什么区别？

> 2026-12-25 · Nexus · UE 5.6.1  
> 内容浏览器路径 `/Game/Fab/Grass_pack__lowpoly__game-ready_/`

**想把模型放进关卡，先双击预览 `Grass`，再把它拖进视口。** 这个包只有这一个静态网格体。看左图，草丛、底座和背板都在同一个模型里，所以拖进去会一起出现。

| 静态网格体 `Grass` | 材质实例 `Grass_Mat` | 纹理 `Grass_cards_RGBA` |
| :---: | :---: | :---: |
| ![带底座和背板的草丛模型](./插图/Grass.jpg) | ![用白色球体预览的材质实例](./插图/Grass_Mat.jpg) | ![平铺着多组草叶图案的纹理](./插图/Grass_cards_RGBA.jpg) |
| 关卡里摆放的模型 | 球只是用来展示表面效果的 | 一张图里可以放很多片草叶 |

这三张图取自项目里保存的资源缩略图。**中间是白球，右边明明有绿色的草，为什么？** 这个包把纹理导进来了，但保存的材质实例没有直接引用这些纹理。文件放在同一个目录里，UE 不会因此自动把它们连起来。

## 一、同一片草，四种资源各管什么？

| 类型 | 它管什么 | 拿草叶举例 |
| --- | --- | --- |
| 静态网格体（Static Mesh） | 模型的立体形状。顶点和三角形组成表面，UV 坐标标出表面各处对应图片的哪个位置。 | 草片有多高、往哪边斜、几片交叉在一起，都能在模型里看到。 |
| 纹理（Texture） | 按像素存放颜色或其他数值，平时也叫贴图。 | 一张图可以存草叶颜色，另一张可以记录叶面哪里更粗糙。 |
| 材质（Material） | 用节点规定怎样读取这些数据，算出表面的颜色、反光以及哪些地方可见。 | 让草叶显示颜色，把叶片之间的空隙裁掉。 |
| 材质实例（Material Instance） | 沿用父材质的节点，给父材质开放的参数设置不同的值。 | 父材质如果开放了颜色参数，就能做一份嫩绿的实例，再做一份枯黄的实例。 |

**为什么既有材质，又要有材质实例？** 假设你写了一条规则 `草叶最终颜色 = 纹理颜色 × 染色参数`。在材质里把乘法节点连好，在实例里选绿色或黄色。两份实例可以共用一张纹理和同一套节点。以后想换色，改实例就够了。想加上随风摆动的计算，才需要看父材质里的节点。

模型上用来指定表面外观的位置叫**材质槽**。一个模型可以有多个槽，分别管不同的面。槽里可以直接放材质，也可以放材质实例。纹理要交给材质读取。

## 二、这个包里的 18 个文件到底怎么连？

目录里有 **1 个静态网格体、4 个材质实例、13 张二维纹理**。独立的父材质在目录外。下面是 `Grass` 保存的默认材质槽，按槽位顺序列出。

```text
Grass（静态网格体）
├─ 槽 0 → Grass_Mat       ┐
├─ 槽 1 → Tall_grass_Mat  │
├─ 槽 2 → Checker_mat     ├─ 四个实例共用父材质 PhongSurfaceMaterial
└─ 槽 3 → Man_ref         ┘
```

- **为什么没找到父材质？** 四个实例的父级都指向 `/InterchangeAssets/Materials/PhongSurfaceMaterial`。双击 `Grass_Mat` 看「父级（Parent）」就能找到它。
- **为什么 `Grass_Mat` 名字里有 Mat，打开却没有节点图？** 作者可以自由命名。它的实际类型是 `MaterialInstanceConstant`（常量材质实例），打开后主要看参数。想看节点图就打开父材质。`Man_ref` 在这里也是材质实例，目录里没有另一个可单独拖出来的人物模型。

## 三、为什么草要配这么多张图？

普通草有 6 张 `Grass_cards_*`（1024 × 1024），高草也有 6 张（2048 × 2048），大多以 `Grass_tall_card_` 开头。高草的 `Grass_tall_cards_SubsurfaceAmount` 多了一个 `s`。最后一张是 `Checker_with_dec_texture`，合计 13 张。

| 文件名后缀 | 常见用途 |
| --- | --- |
| `RGBA` | RGB 存颜色，A 是额外的 Alpha 通道。两张草的 RGBA 图都带 A 通道，可以单独查看里面有没有草叶轮廓。 |
| `Normal` | 法线贴图改变光照表现，让平面看起来有起伏，不会给草片增加三角形。 |
| `Roughness` | 粗糙度决定高光是集中还是分散。数值越大，高光越分散。 |
| `AO` | 环境光遮蔽，表示缝隙等位置有多少环境光被挡住。 |
| `MRAO` | 把金属度、粗糙度、环境光遮蔽等数据打包在一张图的不同通道里。具体通道顺序要核对，不能只凭文件名接线。 |
| `SubsurfaceAmount` | 可供支持次表面散射的材质控制透光效果，例如逆光时薄叶片透出的亮色。 |

**一块方形的面，怎么变成边缘细碎的草叶？** 常见做法是让模型提供一个简单的面，用 UV 对准纹理里的草叶。确认 A 通道里是白色草叶、黑色背景后，在自己的材质中选用遮罩模式（`Masked`），把 RGB 接到基础颜色（`Base Color`），把 A 接到不透明度蒙版（`Opacity Mask`）。低于阈值的背景像素就不显示了。模型的三角形没变，眼睛看到的轮廓却变了。

这是草片材质的做法示例。当前包里的四个实例都没有直接引用上述贴图，所以不能据此认定它们已经实现了这个效果。

## 四、在 UE 里自己验证一遍

1. **看形状。** 双击 `Grass`，切到「线框（Wireframe）」看三角形。再看右侧「材质槽（Material Slots）」，对照上面的四个名字。
2. **看参数。** 双击 `Grass_Mat`，找到父级和参数列表。对比 `Tall_grass_Mat`，就能看到两者共用哪个父材质。
3. **看通道。** 双击 `Grass_cards_RGBA`，在纹理编辑器里只显示 A 通道，再切回 RGB。对照看看哪些数据用来上色，哪些可能用来裁轮廓。
4. **看实际引用。** 右键 `Grass_Mat`，打开「引用查看器（Reference Viewer）」。左边看谁用了它，右边看它用了谁。再对 `Grass_cards_RGBA` 做一次，就能核实有没有材质在用这张图。

**只想让关卡里的一丛草变黄怎么办？** 假如实例有可调的颜色参数，先复制一份实例，在副本上调色。选中关卡里的那丛草，在「细节 → 材质」里只替换它对应的槽。直接修改共用的实例，会影响其他使用这份实例的物体。若想把底座和背板也去掉，就要处理模型的几何部分，调颜色不会拆开模型。

## 相关资料

- Epic 的[静态网格体材质设置](https://dev.epicgames.com/documentation/unreal-engine/using-materials-with-static-meshes-in-unreal-engine?lang=zh-CN)讲解关卡中单个物体与网格体默认材质的区别。
- UE 5.6 的[材质实例](https://dev.epicgames.com/documentation/zh-cn/unreal-engine/instanced-materials-in-unreal-engine?application_version=5.6)、[材质输入](https://dev.epicgames.com/documentation/zh-cn/unreal-engine/material-inputs-in-unreal-engine?application_version=5.6)和[材质混合模式](https://dev.epicgames.com/documentation/zh-cn/unreal-engine/material-blend-modes-in-unreal-engine?application_version=5.6)分别讲解参数继承、贴图输入和遮罩裁剪。
- Epic 的[引用查看器](https://dev.epicgames.com/documentation/unreal-engine/reference-viewer-in-unreal-engine?lang=zh-CN)说明怎样读懂资源之间的引用关系。
