# UE5 中修复 Fab 导入时材质和贴图重名

> Nexus · UE 5.6.1 · 2026-12-25 · Grass Pack (lowpoly, game-ready)

## 先找到真正失败的文件

这次只有 `Interchange: Error` 指向了重名冲突。FBX 先生成了材质实例 `Man_ref`，接着导入器想用 PNG 文件名 `man_ref` 在同一目录创建一张纹理。UE 在这个路径下不区分这两个名字的大小写，资产类型不同也不能同名。

| 日志关键字 | 含义 | 处理方式 |
| --- | --- | --- |
| `Auto-detected normal map` | UE 自动识别了法线贴图 | 正常信息，检查贴图类型即可 |
| `Texture2D` 和 `MaterialInstanceConstant` 同名 | 贴图和材质实例争用了同一资产路径 | 保留模型引用的材质，给贴图加 `T_` 前缀 |
| `正在构建纹理`、`预计所需内存` | 纹理正在编码，日志列出了预计内存用量 | 单独这行不能说明内存不足 |
| FBX 未找到平滑组 | FBX 的网格法线相关提示 | 若模型有明显折痕再单独检查，改贴图名不会消除它 |

## 在编辑器里怎么修

1. **先保存并备份出问题的文件夹。** 内容浏览器里如果已经能看到资源，磁盘上却没有对应的 `.uasset`，请先保存该文件夹。备份时保留原目录结构。
2. **查谁在用旧名字。** 双击静态网格体，查看材质槽。这里的 `Grass` 已经引用了 `Man_ref`，所以保留材质实例及其路径。不要在资源管理器里改 `.uasset` 文件名。
3. **只补失败的贴图。** 把原始 `man_ref.png` 复制到项目的 `SourceArt` 下，命名为 `T_man_ref.png`。在内容浏览器打开草包文件夹，点「导入」选择副本。只更改大小写仍会撞名。
4. **把纹理接回材质。** 打开材质实例，检查父材质有没有提供颜色和透明遮罩输入。仅把 PNG 导入项目不会自动修好断开的引用。如果父材质缺少输入，在草包目录建一个专用父材质，避免修改引擎共享材质。
5. **保存后重载检查。** 检查材质实例实际使用的贴图，再打开网格预览。人物轮廓和叶片之间应能看到背景，背面不应消失，地面应有棋盘格。旧输出日志会保留历史报错，复查时要看新的时间戳。

## 这次草包的具体对应关系

目标目录为 `/Game/Fab/Grass_pack__lowpoly__game-ready_/`。原 FBX 将 `man_ref.png` 同时接到人物参照物的颜色和透明度。它和草叶用的是不同的贴图。原先四个材质实例都没有绑定本包贴图，因此还要检查导入器未报错的部分。

| 原材质槽 | 父材质 | 贴图参数 |
| --- | --- | --- |
| `Man_ref` | `M_GrassPack_Reference` | `ColorAlpha` 选 `T_man_ref` |
| `Grass_Mat` | `M_GrassPack_Cards` | `Grass_cards_RGBA`、`Grass_cards_Normal`、`Grass_cards_MRAO` |
| `Tall_grass_Mat` | `M_GrassPack_Cards` | `Grass_tall_card_RGBA`、`Grass_tall_card_Normal`、`Grass_tall_card_MRAO` |
| `Checker_mat` | 保留原 `PhongSurfaceMaterial` | `DiffuseColorMap` 选 `Checker_with_dec_texture` |

- 两个新父材质都使用**遮罩模式（Masked）**，开启双面（Two Sided）。`ColorAlpha` 的 RGB 接基础颜色，A 接不透明度遮罩。
- 草叶的 `LeafNormal` 接法线。`PackedMRAO` 使用 Masks 压缩，关闭 sRGB，R、G、B 分别接金属度、粗糙度、环境光遮蔽。本包两张 MRAO 的 G、B 通道已与单独的粗糙度和 AO 图逐像素比对，换其他包时要重新确认。
- **避免从 Fab 整包覆盖。** 原始压缩包里仍有同名文件，重新导入整包可能再次触发错误或覆盖已修好的材质。单独更新人物贴图时，使用 `SourceArt/Fab/Grass_pack__lowpoly__game-ready_/T_man_ref.png`。

## 用 UE Python 批量修复时怎么验证

本机 UE 5.6.1 的 `Engine/Source/Editor/MaterialEditor/Private/MaterialEditingLibrary.cpp` 中，`SetMaterialInstanceTextureParameterValue` 执行写入后仍返回初始值 `false`。本次测试因此出现过一次误判。要读取实际的参数值，并在另一次加载后重复检查。

```python
import unreal

# mi 是已有材质实例，texture 是已导入的 Texture2D。
mel = unreal.MaterialEditingLibrary
mel.set_material_instance_texture_parameter_value(mi, "ColorAlpha", texture)
mel.update_material_instance(mi)
bound = mel.get_material_instance_texture_parameter_value(mi, "ColorAlpha")
assert bound == texture
```

## 本次修复验证

在隔离工程里保留原资产路径，用 UE 5.6.1 写入修复，再启动独立进程重载。21 个资产全部加载成功，4 个材质槽、8 处贴图绑定和 2 个新父材质的节点连接均通过检查。写回 Nexus 后，21 个文件的 SHA-256 均与重载通过的副本一致，`Grass.uasset` 与原件一致。无界面检查没有验证关卡中的最终渲染效果。

本次原始 18 个资产的备份在本机 `Saved/GrassImportCheck/Original/`。该目录属于临时文件，清理 `Saved` 前如需长期保留，请另存备份。
