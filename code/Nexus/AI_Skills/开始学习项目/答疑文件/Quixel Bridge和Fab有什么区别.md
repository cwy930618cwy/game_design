# Quixel Bridge 和 Fab 有什么区别？UE5 现在该用哪个？

> 2026-12-25 · Nexus · UE 5.6.1

**找新素材，先用 Fab。以前用 Bridge 下载到电脑上的素材，可以回 Bridge 的「本地（Local）」里找。** 两个插件可以同时保留，不用把同一份素材下载两次。

## 一、为什么两个地方都能看到石头、树木和地面材质？

**Megascans** 是 Quixel 制作的实物扫描素材库，里面有岩石模型、树桩、泥土地表等。**Quixel Bridge** 是专门用来浏览、下载和导入这些素材的工具。**Fab** 是 Epic 的综合素材商城，除了 Megascans，还能找到其他作者做的角色、动画、音效、场景包和插件。

所以旧教程里老师打开 Bridge 找一块石头，你在 Fab 里也可能找到同一块。想找一套角色攻击动画，直接去 Fab 搜更合适。

| 对比项 | Quixel Bridge | Fab |
| --- | --- | --- |
| UE 5.6 入口 | 窗口 → Quixel Bridge | 窗口 → Fab |
| 适合做什么 | 查找已下载的 Megascans，复用旧素材 | 获取新的 Megascans 和其他作者的资源 |
| 在哪里找以前的素材 | 「本地（Local）」显示电脑上已下载的内容 | 「我的库（My Library）」显示当前账号已获取的产品 |
| 现在怎么选 | Epic 已将 UE 插件标为已弃用，旧项目仍可能用到 | 新项目优先使用，也可以从网页或 Epic Games 启动器访问 |

**价格看哪儿？** Quixel 在 [2026 年 11 月 5 日的公告](https://quixel.com/news/update-megascans-are-going-free-again) 中宣布，Megascans 全库在 Fab 上重新免费开放。Fab 上其他作者的产品仍有免费和付费之分。跟着旧教程学习时，如果 Bridge 提示订阅，可以先到 Fab 找 Quixel 发布的同款素材。

## 二、旧教程让我用 Bridge 加一块岩石，在 Fab 里怎么做？

1. 在 Nexus 编辑器里打开 **窗口 → Fab**，搜索教程中的素材名。只知道是岩石的话，可以搜 `rock`，再看发布者是否为 **Quixel Megascans**。
2. 想把石头摆进关卡，就选 **3D 模型（3D Model）**。想给地面铺一层石头纹理，就选 **表面（Surface）**。看起来相似的缩略图，导入后的用途可能完全不同。
3. 打开详情页，确认有可用于当前项目的格式。按页面提示获取素材，选择 **添加到项目（Add to Project）**。如果已经在「我的库」中，可以从库里打开它。
4. 下载完成后，回到 UE 的**内容浏览器**搜索该素材。找到岩石的**静态网格体（Static Mesh）**，把它拖到关卡里。

最容易混淆的是这三个位置。**Fab 的「我的库」**说明账号已获取素材，**Bridge 的「本地」**说明电脑里有下载文件，**Nexus 的内容浏览器**才用来确认资源有没有进入这个项目。以前在 Bridge 领取过的资源，也不保证全部自动出现在 Fab 的「我的库」里，具体取决于当时的领取时间和方式。

## 三、上次 Fab 登录报错，能换 Bridge 吗？

如果需要的 Megascans 已经在 Bridge 的「本地」里，可以从那里尝试添加。如果素材已经在 Nexus 的内容浏览器中，直接用就行。要下载其他作者发布的 Fab 商品，Bridge 帮不上忙。

本次 `Saved/Logs/Nexus.log` 同时记录了 `Mounting Engine plugin Bridge` 和 `Mounting Engine plugin Fab`。上次的 `LogFab` 和 `EOS_Auth_InvalidToken` 指向账户登录问题，没有证据表明两个插件冲突。排查步骤见 [UE5 打开 Fab 为什么报这么多错](./UE5打开Fab为什么报这么多错.md)。

## 官方资料

- [UE 5.6 的 Quixel Bridge 插件说明](https://dev.epicgames.com/documentation/en-us/unreal-engine/quixel-bridge-plugin-for-unreal-engine?application_version=5.6) 介绍了插件状态、菜单入口和本地素材。
- [UE 5.6 的 Fab 窗口](https://dev.epicgames.com/documentation/zh-cn/unreal-engine/fab-window-in-unreal-engine?application_version=5.6) 介绍了搜索、产品预览和「我的库」。
- [在 Fab 中购买和下载素材](https://dev.epicgames.com/documentation/zh-cn/fab/purchasing-and-downloading-assets-in-fab) 的 Quixel 部分说明了旧素材的迁移条件。
