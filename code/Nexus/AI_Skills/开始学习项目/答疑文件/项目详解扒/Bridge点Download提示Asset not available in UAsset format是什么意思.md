# Bridge 点 Download 提示「Asset not available in UAsset format」是什么意思？

> 2026-12-25 · Nexus · UE 5.6.1 · Quixel Bridge · 3D Plants → Fern

**这句话的意思是“当前无法以 UAsset 格式下载这项资源”。** 你选中的是 `Silvery Glade Fern`（一种蕨类植物）。Bridge 能显示预览图，但这次没拿到可供 UE 使用的资源文件，所以右下角的 **Add（添加）** 还是灰色的。

**想把这株蕨类放进 Nexus，可以直接去 [Fab 上的 Silvery Glade Fern](https://www.fab.com/listings/981de672-418c-4e86-9c98-ebf78b9004fe?lang=en) 找。** 写这篇答疑时，Quixel Megascans 的同名商品标为免费，列出的格式是 FBX 和 glTF。

![Bridge 选中了 Silvery Glade Fern，左下角显示格式提示，右下角 Add 按钮为灰色](./插图/Bridge-Silvery-Glade-Fern.png)

## 一、为什么能看见植物，却下载不了？

看图里右下角的三个控件。按 [UE 5.6 的 Bridge 说明](https://dev.epicgames.com/documentation/en-us/unreal-engine/quixel-bridge-plugin-for-unreal-engine?application_version=5.6)，UE 内置的 Bridge 下载 3D 资源时使用 UAsset 格式。浏览预览图和下载完整模型是两个步骤。

| 截图里的控件 | 它负责什么 |
| --- | --- |
| Medium Quality | 选择中等质量。换到 High 调的是质量，不能用它切换到 FBX。 |
| Download ↓ | 把资源下载到本地。这次提示就出在这一步。 |
| Add ＋ | 下载完成后，把资源添加到当前项目。这次还没走到这一步。 |

**UAsset 到底是什么？** 你上次看到的 `Grass.uasset` 是静态网格体，`Grass_Mat.uasset` 是材质实例。它们内容不同，都用 UE 的 `.uasset` 文件保存。FBX 和 glTF 是 UE 可以导入的模型文件格式。即使拿到的是 FBX，UE 也能在导入后生成自己的资源文件，不用手动改后缀。

## 二、怎么把这株蕨类放进 Nexus？

1. 打开上面的 Fab 商品页，核对名称和发布者。登录与编辑器相同的 Epic 账号，点 **Add to My Library（添加至我的库）**。已经在库里就跳过这步。
2. 回到 Nexus，打开 **窗口 → Fab → 我的库**，搜索 `Silvery Glade Fern`。找不到时检查格式筛选，确保显示兼容的 3D 格式。
3. 点商品卡片右下角的 **＋**，让 Fab 下载并添加到当前项目。这个加号在 [Fab 的「我的库」](https://dev.epicgames.com/documentation/zh-cn/unreal-engine/fab-window-in-unreal-engine?application_version=5.6)里，和截图中 Bridge 灰掉的 Add 是两个入口。
4. 在 UE 内容浏览器里找到新导入的**静态网格体**，双击预览，确认叶片、颜色和轮廓，再把它拖入关卡。

**如果 Fab 插件里没有加号**，可以回商品网页点 Download，选择 FBX。若下载的是压缩包，先完整解压并保留贴图目录。回到 UE 内容浏览器，选好目标文件夹，点「导入」并选择 `.fbx` 文件。导入后按 [Epic 的 FBX 网格体检查步骤](https://dev.epicgames.com/documentation/en-us/unreal-engine/importing-static-meshes-using-fbx-in-unreal-engine?application_version=5.6)打开模型预览。若叶片变白或显示成整块方片，再检查材质有没有接好颜色贴图和透明遮罩。

## 三、需要重装 UE 或者换账号吗？

**先不用重装。** 这张截图只能确认 Bridge 这次没拿到 UAsset。Fab 商品页列出的格式也不能单独证明 Bridge 报错的根因。

- **只有这株植物下载不了**，优先走上面的 Fab 入口。
- **换几种模型都出现同一提示**，先检查 Bridge 右上角的登录状态，必要时退出后重新登录。若点登录总跳到新闻页，见[之前的 Bridge 登录答疑](../Bridge点登录为什么总是弹出Quixel新闻页.md)。
- **已经能在内容浏览器里找到模型，但叶子显示不对**，说明已经走到材质检查这一步。可以对照[草包里的静态网格体、材质实例和纹理](./Fab草包里的静态网格体、材质、材质实例和纹理有什么区别.md)查看。
