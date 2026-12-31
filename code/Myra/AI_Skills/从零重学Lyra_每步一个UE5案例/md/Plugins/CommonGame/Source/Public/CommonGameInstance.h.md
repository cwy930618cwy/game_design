# Plugins/CommonGame/Source/Public/CommonGameInstance.h

<!-- S01-STEP-CODE -->

[第 17 课](#s17)

下面按课号给出文件的完整内容。已有文件请对照当前课号合并，不要把两个版本首尾相接。

<a id="s17"></a>

## 第 17 课 · 角色数据与四个初始化状态

[回到本课](../../../../课堂记录/S01_从空白到角色移动/17_角色数据与四个初始化状态.md) · [总入口](../../../../课堂记录/S01_从空白到角色移动/00_明天从这里开始.md)

~~~cpp
#pragma once
#include "Engine/GameInstance.h"
#include "CommonGameInstance.generated.h"

// 教学版保留公共父类层级，暂不接入原版的在线服务和 UI。
UCLASS(Abstract)
class COMMONGAME_API UCommonGameInstance : public UGameInstance
{
    GENERATED_BODY()
};
~~~
