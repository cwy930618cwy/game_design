# Myra 的本机 MCP 连接

[回到学习进度](../07_上课模板与进度.md) · [打开项目配置](../../../../.codex/config.toml)

这份文件供 Codex 打开 Myra 工作区时读取。服务名为 `unreal-engine`，使用本机地址 `http://127.0.0.1:8096/mcp`。Nexus 使用 8080，两个工程各用各的端口。

## 开始上课前怎样确认

1. 在 UE 中打开 `Myra.uproject`，等主窗口加载完毕。插件随编辑器启动，关闭编辑器后连接会中断。
2. 在 Myra 根目录执行 `codex mcp get unreal-engine`，检查地址和启用状态。它只能说明配置已被读取。
3. 通过 MCP 先调用 `get-project-info`，核对项目路径为 `E:/ue5/game_design/code/Myra/Myra.uproject`，再调用 `query-level-summary`，指定 `world=editor`，看当前地图。如果项目路径不一致，停止编辑。
4. 重新打开项目后若看到别的地图，从内容抽屉打开本课地图。第 01 课保留原启动设置。

编辑器端的端口见 [DefaultUEBridgeMCP.ini 的说明](../Plugins/UEBridgeMCP/Config/DefaultUEBridgeMCP.ini.md)。仅在本机使用此服务，它能执行编辑器脚本。
