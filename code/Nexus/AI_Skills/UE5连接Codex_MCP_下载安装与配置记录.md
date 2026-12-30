# Nexus 的 UEBridgeMCP 下载、安装与 Codex 配置记录

2026-12-30 在 Windows 上完成。UE 5.6.1 打开 Nexus 后，Codex 通过本机 HTTP 连接编辑器，发现 **407 个工具**，并成功读取 `MainMap`。已装好的工程直接看 [日常使用与排查](UE5连接Codex_MCP.md)，无需每次重装。

| 本次安装项 | 实际值 |
| --- | --- |
| 项目 | [Nexus.uproject](../Nexus.uproject)，位于 `E:\ue5\game_design\code\Nexus` |
| 引擎 | `D:\ue5\Epic Games\UE_5.6\Engine`，UE 5.6.1，Build ID `43139311` |
| 工具链 | Git、Visual Studio 2022、MSVC 14.38、Windows SDK 10.0.26100.0、Codex |
| 插件 | [UEBridgeMCP 1.19.0 源码](https://github.com/uuuuzz/UEBridgeMCP/tree/51c7a0c2288fc00a36aa6b11b73e2789a58ea68e)，本地编译 |
| 连接 | Codex 服务 `unreal-engine` → Streamable HTTP → `http://127.0.0.1:8080/mcp` → UE 编辑器 |

## 1. 安装前确认工程和端口

安装时 Nexus 编辑器已关闭，工程里没有同名插件，8080 端口空闲，Codex 已信任此工程。下面的 PowerShell 命令按顺序在同一个窗口执行。换电脑时先改工程和引擎路径。

```powershell
Set-Location -LiteralPath 'E:\ue5\game_design\code\Nexus'
$ue = 'D:\ue5\Epic Games\UE_5.6\Engine'
$project = (Resolve-Path -LiteralPath '.\Nexus.uproject').Path
$record = (Resolve-Path -LiteralPath '.\AI_Skills\UE5连接Codex_MCP_下载安装与配置记录.md').Path
$build = Join-Path $ue 'Build\BatchFiles\Build.bat'
$dest = Join-Path (Get-Location).Path 'Plugins\UEBridgeMCP'
Get-Command git, codex
Get-Content -LiteralPath "$ue\Build\Build.version"
Get-Process -Name UnrealEditor -ErrorAction SilentlyContinue
Get-NetTCPConnection -State Listen -LocalPort 8080 -ErrorAction SilentlyContinue
```

如果已有同名插件，先核对本地改动。端口被占用时先确认进程归属，避免连接到另一个项目。

## 2. 从 GitHub 下载并核对版本

当时先用 `git ls-remote --symref` 查到主分支提交号，再浅克隆并核对 HEAD。原临时目录为 `$env:TEMP\NexusUEBridgeMCP-51c7a0c2`，其中还保存了 `Nexus.uproject.before`、`Nexus.sln.before` 和编译日志。系统清理临时目录后这些文件可能消失。

下面的复现命令每次使用新目录。如果主分支已有更新，自动取回本次安装的固定提交。

```powershell
$repo = 'https://github.com/uuuuzz/UEBridgeMCP.git'
$commit = '51c7a0c2288fc00a36aa6b11b73e2789a58ea68e'
$stage = Join-Path $env:TEMP ("NexusUEBridgeMCP-" + [guid]::NewGuid().ToString('N'))
git ls-remote --symref $repo HEAD
git clone --depth 1 --single-branch $repo $stage
if ($LASTEXITCODE -ne 0) { throw '下载失败' }
if ((git -C $stage rev-parse HEAD) -ne $commit) {
    git -C $stage fetch --depth 1 origin $commit
    if ($LASTEXITCODE -ne 0) { throw '取回指定版本失败' }
    git -C $stage switch --detach $commit
}
if ((git -C $stage rev-parse HEAD) -ne $commit) { throw '提交号不匹配' }
Copy-Item -LiteralPath $project -Destination "$stage\Nexus.uproject.before"
if (Test-Path -LiteralPath '.\Nexus.sln') {
    Copy-Item -LiteralPath '.\Nexus.sln' -Destination "$stage\Nexus.sln.before"
}
```

## 3. 保留本机访问限制并安装插件

本次先复制源码，再修改 [McpServer.cpp](../Plugins/UEBridgeMCP/Source/UEBridgeMCPEditor/Private/Server/McpServer.cpp) 中的请求处理。修改后只接受匹配 `127.0.0.1:端口` 的 Host，拒绝带 `Origin`、`Sec-Fetch-*` 的请求和 OPTIONS 预检，同时移除跨域通配响应头及原始请求头日志。

为方便重装，文末附有这次的完整差异。下面先在临时副本上用 Git 检查并应用文末补丁，再复制到工程。**保留本 Markdown 原文件**，Git 会从文件中识别补丁。若校验失败，停止复制，检查提交号和补丁内容。

```powershell
if (Test-Path -LiteralPath $dest) { throw '插件目录已存在，停止以避免覆盖' }
git -C $stage apply --check --ignore-space-change $record
if ($LASTEXITCODE -ne 0) { throw '补丁检查失败' }
git -C $stage apply --ignore-space-change $record
if ($LASTEXITCODE -ne 0) { throw '补丁应用失败' }
New-Item -ItemType Directory -Path $dest -ErrorAction Stop | Out-Null
$entries = 'Source','Config','Resources','UEBridgeMCP.uplugin','LICENSE','README.zh-CN.md','README.md','CHANGELOG.md'
foreach ($entry in $entries) {
    Copy-Item -LiteralPath (Join-Path $stage $entry) -Destination $dest -Recurse -ErrorAction Stop
}
Test-Path -LiteralPath "$dest\UEBridgeMCP.uplugin"
```

最后一行应为 `True`。文件应直接位于 [Plugins/UEBridgeMCP/UEBridgeMCP.uplugin](../Plugins/UEBridgeMCP/UEBridgeMCP.uplugin)。`Binaries` 和 `Intermediate` 由下一步编译生成。

## 4. 在 UE 工程中启用插件

在 [Nexus.uproject](../Nexus.uproject) 现有的 `Plugins` 数组末尾加入两项，保留原有插件，在前一项的闭合大括号后加逗号。以下片段展示两项组成的数组，实际编辑时只复制方括号以内的内容。已存在的条目无需重复添加。

```json
[
  { "Name": "PythonScriptPlugin", "Enabled": true, "TargetAllowList": ["Editor"] },
  { "Name": "UEBridgeMCP", "Enabled": true, "TargetAllowList": ["Editor"] }
]
```

两项都只对编辑器目标启用。[插件构建文件](../Plugins/UEBridgeMCP/Source/UEBridgeMCPEditor/UEBridgeMCPEditor.Build.cs) 依赖 UE 自带的 PythonScriptPlugin。MCP 服务直接在编辑器中运行，无需另外启动 Python 服务。

[DefaultUEBridgeMCP.ini](../Plugins/UEBridgeMCP/Config/DefaultUEBridgeMCP.ini) 沿用下载时的默认值。

```ini
[/Script/UEBridgeMCPEditor.McpServerSettings]
ServerPort=8080
bAutoStartServer=true
BindAddress=127.0.0.1
LogLevel=Log
```

实际监听由 UE 的 HTTP 模块负责，启动后还要查看第 7 节的端口结果。此服务没有独立令牌，同机进程可以调用它，请勿将端口转发到公网。

## 5. 编译编辑器并刷新 Visual Studio 工程

[Source/LyraEditor.Target.cs](../Source/LyraEditor.Target.cs) 定义了 `LyraEditor`，所以本项目编译目标用这个名字。首次安装先构建，再重新生成解决方案。两条命令都调用 UE 自带的 `Build.bat`。

```powershell
(Get-Content -LiteralPath $project -Raw | ConvertFrom-Json).Plugins.Name
& $build LyraEditor Win64 Development "-Project=$project" -WaitMutex -NoHotReloadFromIDE -MaxParallelActions=4 -NoUBTMakefiles "-Log=$stage\BuildNexus.log"
if ($LASTEXITCODE -ne 0) { throw '编译失败，请查看 BuildNexus.log' }
& $build -ProjectFiles "-Project=$project" -Game -Engine -2022 -WaitMutex "-Log=$stage\GenerateProject.log"
if ($LASTEXITCODE -ne 0) { throw '项目文件生成失败，请查看 GenerateProject.log' }
Get-Content -LiteralPath "$dest\Binaries\Win64\UnrealEditor.modules"
```

首次构建完成 239 项任务，耗时 291.91 秒。生成项目文件耗时 24.01 秒。两份日志均为 `Result: Succeeded`。插件产生 5 个编辑器模块。编译时 `GASToolUtils.cpp` 第 335 行出现 C4996 弃用警告，涉及 `NonInstanced`，未影响本次构建。

## 6. 写入 Nexus 的 Codex 配置

本次新建了 [Nexus/.codex/config.toml](../.codex/config.toml)，仅对这个受信任的工程生效，保留了用户级配置。重装时如果文件存在，只新增或更新同名服务段，保留其他设置。

```toml
[mcp_servers.unreal-engine]
url = "http://127.0.0.1:8080/mcp"
startup_timeout_sec = 20
tool_timeout_sec = 120
```

在项目根目录执行 `codex mcp get unreal-engine`，应显示 `enabled: true`、`transport: streamable_http` 和上述 URL。此时只能确认 Codex 已读到配置，下一步才验证编辑器连接。

## 7. 启动编辑器并验证连接

如果 Nexus 已经打开，跳过第一行。等待关卡加载完成后再运行其余命令。

```powershell
Start-Process -FilePath "$ue\Binaries\Win64\UnrealEditor.exe" -ArgumentList @("`"$project`"", '-NoSplash') -WorkingDirectory (Get-Location).Path
Get-NetTCPConnection -State Listen -LocalPort 8080 | Select-Object LocalAddress,LocalPort,OwningProcess
Get-Process -Name UnrealEditor | Select-Object Id,MainWindowTitle
Invoke-RestMethod -Uri 'http://127.0.0.1:8080/mcp'
curl.exe --noproxy 127.0.0.1 -sS -o NUL -w "%{http_code}" -H "Origin: https://example.invalid" http://127.0.0.1:8080/mcp
```

| 检查 | 首次实测结果 |
| --- | --- |
| 端口归属 | 仅监听 `127.0.0.1:8080`，进程号与 Nexus 编辑器一致 |
| 本机普通请求 | HTTP 200，服务名 `ue-bridge-mcp`，版本 `1.19.0`，`running = True` |
| 带网页来源的请求 | HTTP 403，符合本地限制 |
| Codex 工具发现 | 临时只读会话报告 `ready`，`mcpServerStatus/list` 返回 407 个工具 |
| Codex 实际调用 | `get-project-info` 返回 `Nexus`，`query-level-summary` 返回 `/Game/self/maps/MainMap.MainMap` 和场景物体 |

首次测试用临时脚本调用本机 `codex app-server`，没有改动关卡。日后复测只需在 Nexus 新开 Codex 对话，发送下面这句话。工具数可能随插件和工程配置变化。

> 用 unreal-engine 的 get-project-info 确认项目名，再用 query-level-summary 查询编辑器世界的关卡路径和前 3 个 Actor。只读取，不修改或保存。

## 8. 停用与恢复

- 临时断开时，保存工作并关闭 Nexus 编辑器即可。
- 长期停用时，在 UE 插件面板关闭 UE Bridge MCP，退出编辑器，在项目级配置中移除 `[mcp_servers.unreal-engine]` 段。其他插件如仍需 Python，可继续保留它。
- 若要恢复安装前的工程描述，先对比 `Nexus.uproject.before` 和当前工程，逐项撤回本次新增内容，避免覆盖后来添加的插件。升级其他版本时重新核对补丁和编译目标。

<details>
<summary>附录 · Nexus 对 UEBridgeMCP 1.19.0 的源码补丁（第 3 节自动读取）</summary>

```diff
diff --git a/Source/UEBridgeMCPEditor/Private/Server/McpServer.cpp b/Source/UEBridgeMCPEditor/Private/Server/McpServer.cpp
index 4be2476..3c026cb 100644
--- a/Source/UEBridgeMCPEditor/Private/Server/McpServer.cpp
+++ b/Source/UEBridgeMCPEditor/Private/Server/McpServer.cpp
@@ -231,4 +231,25 @@ void FMcpServer::ClearError()
 bool FMcpServer::HandleMcpRequest(const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete)
 {
+	// Nexus uses a native, loopback-only MCP client. Reject browser requests and DNS rebinding.
+	const FString ExpectedHost = FString::Printf(TEXT("127.0.0.1:%d"), ServerPort);
+	bool bLocalHost = false;
+	bool bBrowserRequest = false;
+	for (const auto& Header : Request.Headers)
+	{
+		if (Header.Key.Equals(TEXT("Host"), ESearchCase::IgnoreCase))
+		{
+			bLocalHost = Header.Value.Num() == 1 && Header.Value[0] == ExpectedHost;
+		}
+		bBrowserRequest |= Header.Key.Equals(TEXT("Origin"), ESearchCase::IgnoreCase)
+			|| Header.Key.StartsWith(TEXT("Sec-Fetch-"), ESearchCase::IgnoreCase);
+	}
+	if (!bLocalHost || bBrowserRequest || Request.Verb == EHttpServerRequestVerbs::VERB_OPTIONS)
+	{
+		auto Response = FHttpServerResponse::Create(TEXT("Local MCP client required"), TEXT("text/plain"));
+		Response->Code = EHttpServerResponseCodes::Forbidden;
+		OnComplete(MoveTemp(Response));
+		return true;
+	}
+
 	// Log detailed request info
 	FString VerbString;
@@ -245,10 +266,4 @@ bool FMcpServer::HandleMcpRequest(const FHttpServerRequest& Request, const FHttp
 	UE_LOG(LogUEBridgeMCPEditor, Log, TEXT("  Verb: %s"), *VerbString);
 	UE_LOG(LogUEBridgeMCPEditor, Log, TEXT("  Path: %s"), *Request.RelativePath.GetPath());
-	UE_LOG(LogUEBridgeMCPEditor, Log, TEXT("  Headers:"));
-	for (const auto& Header : Request.Headers)
-	{
-		FString HeaderValues = FString::Join(Header.Value, TEXT(", "));
-		UE_LOG(LogUEBridgeMCPEditor, Log, TEXT("    %s: %s"), *Header.Key, *HeaderValues);
-	}
 	if (Request.Body.Num() > 0)
 	{
@@ -257,16 +272,4 @@ bool FMcpServer::HandleMcpRequest(const FHttpServerRequest& Request, const FHttp
 	}
 
-	// Handle CORS preflight
-	if (Request.Verb == EHttpServerRequestVerbs::VERB_OPTIONS)
-	{
-		TUniquePtr<FHttpServerResponse> Response = FHttpServerResponse::Create(TEXT(""), TEXT("text/plain"));
-		Response->Headers.Add(TEXT("Access-Control-Allow-Origin"), {TEXT("*")});
-		Response->Headers.Add(TEXT("Access-Control-Allow-Methods"), {TEXT("GET, POST, DELETE, OPTIONS")});
-		Response->Headers.Add(TEXT("Access-Control-Allow-Headers"), {TEXT("Content-Type, Accept, Mcp-Session-Id, MCP-Protocol-Version")});
-		Response->Code = EHttpServerResponseCodes::NoContent;
-		OnComplete(MoveTemp(Response));
-		return true;
-	}
-
 	// Handle DELETE (session termination)
 	if (Request.Verb == EHttpServerRequestVerbs::VERB_DELETE)
@@ -277,5 +280,4 @@ bool FMcpServer::HandleMcpRequest(const FHttpServerRequest& Request, const FHttp
 
 		TUniquePtr<FHttpServerResponse> Response = FHttpServerResponse::Create(TEXT(""), TEXT("text/plain"));
-		Response->Headers.Add(TEXT("Access-Control-Allow-Origin"), {TEXT("*")});
 		Response->Code = EHttpServerResponseCodes::NoContent;
 		OnComplete(MoveTemp(Response));
@@ -298,5 +300,4 @@ bool FMcpServer::HandleMcpRequest(const FHttpServerRequest& Request, const FHttp
 
 			TUniquePtr<FHttpServerResponse> Response = FHttpServerResponse::Create(TEXT(""), TEXT("text/plain"));
-			Response->Headers.Add(TEXT("Access-Control-Allow-Origin"), {TEXT("*")});
 			Response->Code = EHttpServerResponseCodes::BadMethod;
 			OnComplete(MoveTemp(Response));
@@ -320,5 +321,4 @@ bool FMcpServer::HandleMcpRequest(const FHttpServerRequest& Request, const FHttp
 
 		TUniquePtr<FHttpServerResponse> Response = FHttpServerResponse::Create(JsonString, TEXT("application/json"));
-		Response->Headers.Add(TEXT("Access-Control-Allow-Origin"), {TEXT("*")});
 		Response->Code = EHttpServerResponseCodes::Ok;
 		OnComplete(MoveTemp(Response));
@@ -464,5 +464,4 @@ bool FMcpServer::HandleMcpRequest(const FHttpServerRequest& Request, const FHttp
 		{
 			TUniquePtr<FHttpServerResponse> HttpResponse = FHttpServerResponse::Create(TEXT(""), TEXT("text/plain"));
-			HttpResponse->Headers.Add(TEXT("Access-Control-Allow-Origin"), {TEXT("*")});
 			HttpResponse->Code = EHttpServerResponseCodes::Accepted;
 			OnComplete(MoveTemp(HttpResponse));
@@ -751,5 +750,4 @@ void FMcpServer::SendResponse(const FHttpResultCallback& OnComplete, const FMcpR
 
 	TUniquePtr<FHttpServerResponse> HttpResponse = FHttpServerResponse::Create(JsonString, TEXT("application/json"));
-	HttpResponse->Headers.Add(TEXT("Access-Control-Allow-Origin"), {TEXT("*")});
 
 	if (!CurrentSessionId.IsEmpty())
```

</details>
