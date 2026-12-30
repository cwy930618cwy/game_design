# Nexus 如何用 Codex 操作 UE5 编辑器

Nexus 已配置 [UEBridgeMCP 1.19.0](https://github.com/uuuuzz/UEBridgeMCP/tree/51c7a0c2288fc00a36aa6b11b73e2789a58ea68e)。插件在打开编辑器时启动，关闭编辑器后连接结束。无需另开 Python 服务，无需为 MCP 单独填写模型 API Key。

## 平时怎么用

1. 打开 [Nexus.uproject](../Nexus.uproject)，等编辑器加载完关卡。
2. 在 Codex 中打开 Nexus 项目。如果会话在安装前就已打开且看不到工具，在同一项目新开对话。
3. 先发一条只读指令，确认连对工程。

> 调用 unreal-engine 的 get-project-info 和 query-level-summary，告诉我项目名、关卡名和前 5 个 Actor，不修改任何内容。

确认之后，可以让 Codex 操作场景。例如下面这条会创建临时物体。

> 在当前关卡放一个宽 80、深 60、高 40 厘米的立方体，命名为 Test_SupplyCrate。只改这个物体，先不要保存关卡。

MCP 负责把指令传给编辑器。模型生成、网格编辑和导入分别需要对应的工具或脚本。制作流程见 [UE5 模型生成方案](UE5模型生成方案.md)。

## 本项目的配置

| 项目 | 设置 |
| --- | --- |
| UE 版本和编译目标 | UE 5.6.1，`LyraEditor Win64 Development` |
| 插件 | [UEBridgeMCP](../Plugins/UEBridgeMCP/UEBridgeMCP.uplugin) 和 PythonScriptPlugin，只对编辑器启用 |
| Codex 配置 | [项目级 config.toml](../.codex/config.toml)，服务名 `unreal-engine` |
| 传输方式 | Streamable HTTP，`http://127.0.0.1:8080/mcp` |
| 首次验证 | Codex 发现 407 个工具，读到了 `Nexus` 和 `/Game/self/maps/MainMap.MainMap` |

[本地插件的请求处理](../Plugins/UEBridgeMCP/Source/UEBridgeMCPEditor/Private/Server/McpServer.cpp) 限定本机 Host，拒绝带 Origin 或 Sec-Fetch 请求头的浏览器请求，并移除了跨域通配响应头和原始请求头日志。更新上游插件时保留这些改动。这个服务没有独立令牌，同机程序可以调用它，请保留本机监听，不要转发到公网。

## 连不上时

在 Nexus 根目录打开 PowerShell，执行下面两条只读检查。

```powershell
codex mcp get unreal-engine
Invoke-RestMethod -Uri 'http://127.0.0.1:8080/mcp'
```

- 第一条应显示 `enabled: true`。若找不到服务，检查是否在受信任的 Nexus 目录以及项目里的 `.codex/config.toml` 是否存在。
- 第二条应返回 `ue-bridge-mcp` 和 `running = True`。若失败，检查 UE 输出日志里的 `MCP Server started`，确认端口没有被另一个项目占用。请用上面的命令检查，浏览器请求会被拒绝。
- 两条都正常时，若早先打开的 Codex 会话仍未显示工具，在 Nexus 新开对话或重启 Codex。
- 暂时断开服务时，保存工作并关闭 Nexus 编辑器即可。要停用插件，在 UE 的“编辑 → 插件”中关闭 UE Bridge MCP，重启编辑器，并从本项目的 Codex 配置中移除对应服务段。
