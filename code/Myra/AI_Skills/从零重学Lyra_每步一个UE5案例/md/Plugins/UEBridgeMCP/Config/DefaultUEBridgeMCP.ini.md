# 编辑器在哪个端口等候 MCP 连接

[回到项目配置](../../../.codex/config.toml.md) · [查看插件设置](../../../../../../Plugins/UEBridgeMCP/Config/DefaultUEBridgeMCP.ini)

Myra 的 UEBridgeMCP 在编辑器启动时读取此文件。这里保留 `bAutoStartServer=true` 和 `BindAddress=127.0.0.1`，使用独立的 `ServerPort=8096`。如果更换端口，项目级 Codex 配置中的地址要同步修改，再重启编辑器。

UE 的 HTTP 模块负责实际监听。可在 PowerShell 执行下面的只读检查，确认地址为 `127.0.0.1`，进程号属于 Myra 的 UnrealEditor。

```powershell
Get-NetTCPConnection -State Listen -LocalPort 8096 | Select-Object LocalAddress, LocalPort, OwningProcess
Get-Process -Name UnrealEditor | Select-Object Id, MainWindowTitle
```

