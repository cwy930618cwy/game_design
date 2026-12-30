# 怎么用 AI 生成模型并放进 UE5

适用工程为 Nexus，`Nexus.uproject` 指定 UE 5.6。第一次建议做一个**放在地上、能挡住玩家的补给箱**。先确认游戏里看起来合适，再花时间处理贴图和动画。

**只有文字就用腾讯混元 3D，有参考图想免费试就用 Meshy 6 Lite。** 两条路都优先下载 `.glb`，直接拖进 UE5。模型尺寸、底面或旋转中心有问题时再用 Blender 修。

## 1. 按手里的素材选软件

| 现在有什么 | 用哪个工具 | 具体怎么选 |
| --- | --- | --- |
| 只有一句中文描述 | [腾讯混元 3D](https://3d.hunyuan.tencent.com/) | 选文生 3D，粘贴下方提示词。也能用图片生成。先看[官方说明](https://cloud.tencent.com/act/pro/hy3d)和当前页面的费用、下载权限。 |
| 有一张图，想免费试导入 | [Meshy](https://www.meshy.ai/) | 用图生 3D，选 `Meshy 6 Lite`，关闭 `Texture`。按[免费版说明](https://help.meshy.ai/en/articles/15696428-what-is-included-on-the-free-plan)，可下载的是该版本的无贴图模型。免费模型按 CC BY 4.0 授权，使用时按要求署名。 |
| 第一版背面变形，想换个 AI 比较 | [Tripo Studio](https://studio.tripo3d.ai/) | 用同一张图再生成一次。按[导出说明](https://www.tripo3d.ai/product-doc/studio/model-generation/image-to-3d)，免费试导出选 H2.5。[免费版生成物公开且不可商用](https://www.tripo3d.ai/help/billing/free-plan-features-and-trial-information)。 |
| 要做尺寸准确的墙、楼梯、地台 | [UE5 建模模式](https://dev.epicgames.com/documentation/zh-cn/unreal-engine/modeling-mode-in-unreal-engine?application_version=5.6) | Nexus 已启用 `ModelingToolsEditorMode`。按 `Shift + 5`，在“创建”里选 `Box`，输入尺寸，选择静态网格体输出，放置后确认。 |
| 已有模型，需要修形或拆件 | [Blender](https://www.blender.org/download/) | 免费桌面软件。可以修底面、调整尺寸、拆出箱盖，再导回 UE。 |

平台规则会变。生成前先看当前账号能否下载所选版本、能否带贴图、作品是否公开。需要商用时保留输入素材来源、生成记录和授权条款。未公开的项目素材先确认能否上传。

## 2. 生成第一个补给箱

### 只有文字

在混元的文生 3D 页面粘贴下面这段。第一版把箱盖做成固定的，先验证外形。

```text
单个原创科幻补给箱，宽、深、高比例约为 4:3:2。
封闭的长方体箱身，底面平整，四角有厚实的防撞护角，
正面两个对称的嵌入式锁扣，两侧有凹入式提手，箱盖闭合。
深灰色哑光外壳，橙色护角，轻微边缘磨损。
只要箱子本体，不要地面、底座、散落零件、文字、商标或人物。
```

### 已有参考图

用自己拍摄、绘制或有权使用的图片。选一张能同时看到正面、侧面和顶部的斜前方视图，背景干净，箱子四周留一点空白。

1. 打开 [Meshy 工作区教程](https://help.meshy.ai/en/articles/9991793-how-to-use-meshy-complete-beginner-s-tutorial)，按 `Create → Model` 上传图片。
2. 免费试做选 `Meshy 6 Lite`，关掉 `Texture`，点击 `Generate`。想保留免费可下载的版本，先下载白模，再尝试上色。
3. 需要完整配色且账号支持带贴图下载时，选定造型后再生成贴图，按[带贴图导出说明](https://help.meshy.ai/en/articles/15724161-how-to-export-meshy-models-with-colors-and-textures)下载 GLB。

**下载前把模型转一圈，再从底下看。** 检查背面有没有多长出锁扣、底面有没有粘着地板、提手有没有悬空。大块变形就调整图片重做。只有颜色不对，可以留到 UE 里解决。

## 3. 导入 Nexus 并实测

下面是建议新建的目录。原始文件和 UE 导入后生成的资产分开放。

| 存什么 | 建议位置 |
| --- | --- |
| 参考图、提示词、原始 GLB、修过的 Blender 文件 | 工程目录 `SourceArt/AI/SupplyCrate/` |
| 静态网格体、材质和贴图 | UE 内容浏览器 `/Game/self/Props/SupplyCrate/`，对应磁盘 `Content/self/Props/SupplyCrate/` |

1. **导入。** 在内容浏览器打开目标文件夹，把 `.glb` 拖进去。确认导入静态网格体（Static Mesh），有贴图时也导入材质和纹理。完成后把箱体网格命名为 `SM_SupplyCrate`。GLB 能把几何体和已有的纹理放在一个文件里，详见 [UE 5.6 的 glTF 导入说明](https://dev.epicgames.com/documentation/zh-cn/unreal-engine/importing-gltf-files-into-unreal-engine?application_version=5.6)。
2. **校准大小。** 双击网格体看近似尺寸。示例箱子目标为宽 80、深 60、高 40 厘米。若导入后宽 200 厘米，在测试关卡把实例的 XYZ 缩放统一设为 `80 ÷ 200 = 0.4`。确认合适后再把尺寸修回源文件。
3. **给白模上色。** 在内容浏览器新建材质 `M_Crate_Gray`，打开后添加 `Constant3Vector`，选深灰色并连接到 `Base Color`。将 `Constant` 设为 `0.65` 接到 `Roughness`。应用并保存，把材质拖到箱子上。单一材质槽会让整个箱子同色，橙色护角需要贴图或独立材质槽。
4. **设置碰撞。** 双击 `SM_SupplyCrate`，显示简单碰撞。如果已有的碰撞盒贴合箱体，直接保留。否则用“碰撞 → 添加盒体简单碰撞”，调整盒子包住箱体。保存后，确认关卡中该实例启用了碰撞，且对 `Pawn` 的响应为 `Block`。参见 [UE 5.6 静态网格体碰撞](https://dev.epicgames.com/documentation/zh-cn/unreal-engine/setting-up-collisions-with-static-meshes-in-unreal-engine?application_version=5.6)。
5. **运行测试。** 把箱子放到平地，点击播放，从正面和侧面走过去。角色应该在箱体边缘停下或正常踏上箱顶。若角色直接穿过，检查碰撞响应。若隔着一段距离就被挡住，检查有没有多余或过大的碰撞体。

## 4. 什么时候需要 Blender

- **箱子太大或悬空。** 在 Blender 里通过 `File → Import → glTF 2.0` 打开 GLB。对于单个箱体，在物体模式按 `N` 查看 `Dimensions`，按比例缩放到目标尺寸，按 `Ctrl + A → Scale` 应用缩放。让箱底中心对准世界原点，设好物体原点，再[导出 GLB](https://docs.blender.org/manual/en/5.3/addons/scene_gltf2.html)并重新导入。
- **箱盖要能打开。** 把箱身和盖子拆成两个独立网格，让盖子的旋转中心落在铰链上。导入 UE 后用一个 Actor 蓝图装两个静态网格体组件，单独旋转盖子。若生成结果内部是实心的，还要补做内壁。
- **只有 FBX 可下载。** 解压后保留贴图目录和相对路径，把 FBX 拖进内容浏览器。材质不对时逐项核对底色、法线、粗糙度和金属度，参见 [Epic 的 FBX 静态网格体说明](https://dev.epicgames.com/documentation/zh-cn/unreal-engine/fbx-static-mesh-pipeline-in-unreal-engine?application_version=5.6)。

## 5. 想做会跑动的角色

人形角色需要骨骼和蒙皮权重，先用一个走路动作验证关节变形。

1. 让 AI 生成完整的双足人形，采用 A 姿势或 T 姿势，手臂离开躯干，双腿分开。先去掉武器、披风和底座。
2. 在 Blender 检查手臂和身体有没有粘连，导出 FBX。上传到 [Mixamo](https://www.mixamo.com/)，按提示标记关节，预览走路动作，下载带蒙皮的 FBX。其[自动绑骨支持双足人形](https://helpx.adobe.com/creative-cloud/faq/mixamo-faq.html)，四足怪物需要另做骨架。
3. 在 UE 中按[骨骼网格体（Skeletal Mesh）](https://dev.epicgames.com/documentation/en-us/unreal-engine/fbx-skeletal-mesh-pipeline-in-unreal-engine?application_version=5.6)导入。第一次使用新骨架时让 UE 创建 Skeleton。需要复用项目里不同骨架的动作时，用 [IK Rig 和 IK Retargeter](https://dev.epicgames.com/documentation/zh-cn/unreal-engine/ik-rig-animation-retargeting-in-unreal-engine?application_version=5.6)做动画重定向。
4. 先在预览窗口检查脚底打滑、肩膀扭曲和膝盖弯曲方向，再用测试蓝图验证跑跳，保留原有玩家角色作为对照。
