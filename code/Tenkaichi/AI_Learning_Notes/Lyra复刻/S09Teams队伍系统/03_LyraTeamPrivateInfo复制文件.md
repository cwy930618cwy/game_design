# 03 — `Teams\LyraTeamPrivateInfo.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Teams\LyraTeamPrivateInfo.h`（**11 行**）+ `.cpp`（**7 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Teams\LyraTeamPrivateInfo.h` + `.cpp`
> **本文件已由 AI 直接写入 `Source\LyraGame\Teams\`**（用户 2026-12-17 授权），与磁盘内容一致。

---

## 一、`LyraTeamPrivateInfo.h`（11 行代码 / 29 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利
// Copyright Epic Games, Inc. All Rights Reserved.

// 只编译一次
#pragma once

// 引入队伍信息基类头；ALyraTeamInfoBase（本类父类）在这里
#include "LyraTeamInfoBase.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "LyraTeamPrivateInfo.generated.h"

// 前置声明 UObject；★ 本文件其实用不到（源项目原文，照抄）
class UObject;

// 声明为 UCLASS；★ 空括号
UCLASS()
// 继承队伍信息基类；★ 极简子类，只有一个构造函数
class ALyraTeamPrivateInfo : public ALyraTeamInfoBase
{
// 继承自父类 ALyraTeamInfoBase 的反射样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:
// 构造函数声明；形参带默认值 = FObjectInitializer::Get()
	ALyraTeamPrivateInfo(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
};
```

---

## 二、`LyraTeamPrivateInfo.cpp`（7 行代码 / 20 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利
// Copyright Epic Games, Inc. All Rights Reserved.

// 引入自己的头文件
#include "LyraTeamPrivateInfo.h"
// 引入队伍信息基类头（带 Teams/ 前缀 —— 源项目原文）
#include "Teams/LyraTeamInfoBase.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraTeamPrivateInfo)

// 构造函数：转发 ObjectInitializer 给父类
ALyraTeamPrivateInfo::ALyraTeamPrivateInfo(const FObjectInitializer& ObjectInitializer)
// 初始化列表：转发给父类 ALyraTeamInfoBase
	: Super(ObjectInitializer)
{
//@TODO: 以后用复制图（replication graph）真正做成私有信息
	//@TODO: Actually make private (using replication graph)
}
```
