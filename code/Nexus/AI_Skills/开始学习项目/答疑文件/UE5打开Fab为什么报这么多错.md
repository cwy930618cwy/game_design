# UE5 打开 Fab 为什么报这么多错？会影响 Nexus 吗？

> 2026-12-25 · Nexus · UE 5.6.1 · Fab 0.0.14  
> 依据本次 `Saved/Logs/Nexus.log` 第 1183–1230 行。下文沿用日志时间，重启编辑器后行号可能变化。

**主要问题是 Fab 登录后又掉线了。** 如果你现在只想写 C++、改蓝图或在本地运行关卡，可以先继续。这组日志没有显示 Nexus 编译失败或资源损坏。需要从 Fab 下载素材时，再检查登录和导入结果。

## 一、为什么一次操作会刷出好几条 Error？

Fab 是 UE 编辑器里的素材商城。它通过 EOS（Epic 在线服务）登录账户，用内嵌浏览器显示商品页。一次登录失败，EOS 会记录具体原因，Fab 也会记录操作结果。后面再去取登录凭证，又会多出两行错误。

| 日志时间 | 关键字 | 当时发生了什么 |
| --- | --- | --- |
| 04:48:53–58 | `Logging in using persist` → `EOS_InvalidAuth` | Fab 尝试沿用上次的登录状态，没能通过验证。单凭这条无法判断密码是否有问题。 |
| 04:48:58 | `Reading exchange code from commandline` → `Token ... must not be null or empty` → `EOS_InvalidParameters` | Fab 改从启动参数读取临时登录码。这次传给 EOS 的码为空，所以 EOS 拒绝了请求。这里的 `Token` 指交换码，无需在项目里填写账号密码。 |
| 04:49:07 | `EOS_Auth_CopyUserAuthToken` → `unable to get auth token` | 此时还没登录成功。EOS 报告取令牌时有参数为空，Fab 随后报告取不到用户令牌。 |
| 04:49:53 | `Add listing to project` | Fab 收到了将商品添加到项目的请求。这一行只能确认操作开始，无法确认素材已经导入。 |
| 04:50:35–04:52:22 | `account portal` → `EOS_Success` → `User logged in` | Fab 改用浏览器授权，期间反复出现的 `authorization ... pending` 表示还在等用户确认。最终登录成功。 |
| 04:52:45–47 | `Window 'Fab' being destroyed` → `Closing browser during destruction` | Fab 窗口正在关闭，UE 随后清理了商品页。 |
| 04:53:22 | `Authentication session lost` → `EOS_Auth_InvalidToken` | 登录成功约一分钟后，EOS 再次验证令牌失败，登录会话丢失。紧接着的 `Can't set presence to offline` 表示无法向 Epic 同步离线状态。 |

**前面的“空”和后面的“无效”是两回事。** 前者是自动登录时缺少交换码，后者是已经登录后验证失败。日志只记录了关窗和掉线的先后顺序，无法确定掉线原因，也不能断定关窗导致掉线。

## 二、显卡、配置更新和崩溃提示要管吗？

- `CEF GPU acceleration enabled` 表示内嵌浏览器启用了 GPU 加速。这是状态信息，不需要因此改显卡设置。
- `Updating Product SDK Config` 和 `Completed - No Change` 表示 EOS 检查完配置，没有变化。
- `Deleting browser for Url=...` 表示释放对应的网页实例，不会删除项目里的素材。
- `this may cause a later crash` 提醒开发者关窗时的清理顺序存在风险。本次日志里没看到 `Fatal error` 或 `Unhandled Exception`。如果编辑器确实在关窗后闪退，再对照同一时间的 `Saved/Crashes/` 和 `Saved/Logs/Nexus.log` 排查。

## 三、想把素材加进项目，接下来怎么做？

1. 在编辑器里打开 **窗口 → Fab**，查看右上角的账户状态。如果提示登录，按浏览器提示完成 Epic 授权，再回到 UE。
2. 打开 **我的库（My Library）**，确认能看到目标素材。先在内容浏览器里看一下目标资源是否已存在，避免重复导入。
3. 如果素材还没进项目，选择支持 UE 5.6 的版本，点击 **添加到项目（Add to Project）**。等下载结束，在内容浏览器中找到并打开资源，这才算确认成功。
4. 如果又很快掉线，先在 [Fab 网页版](https://www.fab.com/) 用同一账户查看“我的库”。网页也失败时，检查 [Epic 服务状态](https://status.epicgames.com/) 和网络。只有编辑器失败时，保存项目，确认 Epic Games 启动器已登录，从启动器重新打开项目再试。

仅凭这组日志，不需要修改 `Nexus.Build.cs`、`DefaultEngine.ini`，也不用删除 `Saved` 目录。

## 核对依据

- 本机引擎的 `Engine/Plugins/Fab/Fab.uplugin` 将 Fab 声明为默认启用的编辑器模块。`Engine/Plugins/Fab/Source/Fab/Private/FabAuthentication.cpp` 第 198–200、256–281、390–407 行分别能看到登录重试、读取交换码和获取用户令牌的代码。
- Epic 文档介绍了 [UE 5.6 的 Fab 窗口](https://dev.epicgames.com/documentation/zh-cn/unreal-engine/fab-window-in-unreal-engine?application_version=5.6) 和 [EOS 各种登录方式所需的凭证](https://dev.epicgames.com/docs/api-ref/structs/eos-auth-credentials?lang=en-US)。
