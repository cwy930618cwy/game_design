# UE5 启动时结构体检查用了 2.02 秒，为什么又出现两条 Condition failed？

> Nexus · UE 5.6.1 · 2026-12-25

**这次启动成功了，可以继续开发。** 结构体检查用了 2.02 秒，触发了耗时提示。自动化测试另外记录了两条失败信息，日志没有给出测试名，也没有指向 Nexus 的某个结构体或字段。

## 这四行分别在说什么？

| 日志 | 含义 |
| --- | --- |
| `LogClass: Display: AttemptToFindUninitializedScriptStructMembers ... Time: 2.02` | UE 检查结构体成员是否正确初始化。检查总耗时超过 2 秒就会打印这行，2.02 是耗时，单位为秒。检查已完成。 |
| `LogAutomationTest: Error: Condition failed`（连续两行） | 自动化测试里有条件未满足。比如测试期望某个值为真，实际得到假。两条错误可能来自同一项测试，也可能来自不同测试。 |
| `LogEngine: Initializing Engine...` | UE 进入引擎初始化阶段。是否完成，要继续往后找 `Engine is initialized`。 |

## 为什么不能把两条错误归因于这 2.02 秒？

对比 `Saved/Logs/` 里本次和之前六次 Nexus 启动记录，结果如下。

| 启动记录 | 结构体检查超过 2 秒 | `Condition failed` | 引擎初始化 |
| --- | --- | --- | --- |
| 本次 | 有，2.02 秒 | 2 条 | 完成 |
| 之前六次 | 均未出现这条耗时提示 | 每次 2 条 | 全部完成 |

之前没有这条耗时提示时，两条错误也会出现。**仅凭日志相邻，无法认定是检查耗时导致了测试失败。** 12 月 22 日的记录中已经有同样的错误，当时还没导入这次的 Fab 草包。

本次 `Saved/Logs/Nexus.log` 第 1157–1160 行对应提问里的四行。第 1214 行出现 `Engine is initialized`，第 1233 行显示地图检查 **0 个错误、0 个警告**。地图检查和自动化测试检查的内容不同，地图通过不能抵消前面的测试错误。

## 下次遇到时怎么判断？

1. **先确认启动结果。** 搜索 `Engine is initialized`。如果编辑器已经打开、关卡可用，可以继续工作。若启动中断，再看日志末尾是否有 `Fatal error`、`Unhandled Exception` 和调用栈。
2. **再找具体字段。** 搜索 `LogClass: Error`、`is not initialized properly` 和 `/Script/Nexus`。当日志明确点名项目结构体及成员时，再检查对应头文件里的默认值和构造函数。本次未找到点名未初始化字段的记录。
3. **需要定位失败测试时**，打开 **工具 → 会话前端（Session Frontend）→ 自动化（Automation）**。可先搜索并单独运行 `AttemptToFindUninitializedScriptStructMembers`，查看该项结果。若通过，继续核对其他启动自测的失败项，记录测试全名和错误详情。单项通过不能说明所有测试都通过。

现有证据不足以确定哪条断言失败。无需据此重导草包、删除缓存或修改项目代码。

## 核对依据

- 本机引擎的 `Engine/Source/Runtime/CoreUObject/Private/UObject/Class.cpp` 第 4182–4184 行设置了 2 秒的计时提示，第 4335–4344 行处理具体的未初始化字段，第 4367–4374 行把这项检查注册为启动自测。
- `Engine/Source/Runtime/Core/Private/Misc/AutomationTest.cpp` 第 495–514 行显示，UE 在运行启动自测时临时关闭了调用栈采集。仅靠这两条通用消息无法还原出错位置。
- [Epic 的 UE 5.6 自动化测试指南](https://dev.epicgames.com/documentation/en-us/unreal-engine/automation-system-user-guide-in-unreal-engine?application_version=5.6) 介绍了测试窗口、筛选器和结果面板。
