# Bridge 点登录为什么总是弹出 Quixel 新闻页？

> 2026-12-25 · Nexus · UE 5.6.1 · Bridge 2025.0.1

**可以关掉这个弹窗。** 弹窗标题虽然写着 `Login`，里面显示的却是 Quixel 网站的 `News`（新闻）栏目。右下角仍显示 `SIGN IN`，说明 Bridge 还处于未登录状态。反复点击只会再次打开登录窗口。

## 弹窗里的英文是什么意思？

[`Update: Megascans are going free again`](https://quixel.com/news/update-megascans-are-going-free-again) 是 Quixel 在 2026 年 11 月 5 日发布的公告，意思是「Megascans 素材库在 Fab 上重新免费开放」。点新闻标题只能阅读公告，无法完成 Bridge 登录。

这次 `Saved/Logs/Nexus.log` 的第 1244、1247、1258 行记录了弹窗关闭时所在的页面，两次在 Quixel 首页，一次在新闻页。[Epic 社区也有同版本用户报告类似现象](https://forums.unrealengine.com/t/quixel-bridge-wont-sign-in/2728896)。现有记录无法确定登录卡在哪一步，也没有显示密码错误。

## 怎么拿到截图里的大理石栏杆？

1. 关闭 Bridge 的登录小窗，直接打开 [Fab 上的 Modular Marble Rail Kit](https://www.fab.com/listings/8e6fca8c-386c-4f99-af93-c7a28c2ad768)。发布者是 Quixel Megascans，核对时页面标为 **Free（免费）**。
2. 在网页上点 **Download（下载）**，按提示登录 Epic 账号。可以选择 **FBX**。如果下载的是压缩包，先解压并保留配套贴图。
3. 回到 Nexus，在 UE 的**内容浏览器**里打开目标文件夹，点**导入（Import）**，选择下载的 `.fbx` 文件。导入完成后，把**静态网格体（Static Mesh）**拖进关卡。

如果点的是 **Add to My Library（添加至我的库）**，素材只会加入账号的收藏库。还需要下载并导入，才能在关卡里使用。

另见 [Quixel Bridge 和 Fab 有什么区别](./Quixel%20Bridge和Fab有什么区别.md)。
