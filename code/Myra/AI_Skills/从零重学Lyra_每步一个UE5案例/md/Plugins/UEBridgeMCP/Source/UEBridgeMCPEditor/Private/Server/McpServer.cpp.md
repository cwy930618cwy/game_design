# 为什么连接地址写 127.0.0.1

[返回项目说明](../../../../../../Myra.uproject.md) · [打开插件源码](../../../../../../../../../Plugins/UEBridgeMCP/Source/UEBridgeMCPEditor/Private/Server/McpServer.cpp)

Myra 的插件在 `FMcpServer::HandleMcpRequest` 开头检查请求。Host 必须是 `127.0.0.1` 加当前端口，带有 `Origin` 或 `Sec-Fetch-*` 的浏览器请求以及 OPTIONS 预检会被拒绝。这里还移除了跨域通配响应头和完整请求头日志。

这些限制用于减少浏览器访问本机编辑器的风险。插件没有为每个本机进程单独鉴权，只在本机使用，勿向其他机器转发端口。此处属于编辑器工具维护，第 01 课无需改动。
