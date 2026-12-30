# 声明第一个角色

[回到第 06 课](../../../课堂记录/06_写出第一个C++角色类.md) · [课堂目录](../../../课堂记录/00_课堂目录.md)

**文件位置**　`Source/Myra/Character/LyraCharacter.h`

把这个类看成创建角色时使用的类型。UCLASS 让 UE 生成反射信息，Blueprintable 允许在创建蓝图时选择它。MYRA_API 对应 Myra 主模块。

```cpp
#pragma once

#include "CoreMinimal.h"
#include "ModularCharacter.h"
#include "LyraCharacter.generated.h"

// 让 UE 识别这个角色类，并允许蓝图把它选作父类。
UCLASS(Blueprintable, Config=Game)
class MYRA_API ALyraCharacter : public AModularCharacter
{
    GENERATED_BODY()

public:
    // UE 创建角色时提供初始化信息。构造函数没有返回值。
    ALyraCharacter(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
};
```

冒号右侧是已经存在的父类。构造函数的 const FObjectInitializer& 接收引擎提供的初始化信息，& 表示引用，const 表示不能经由这个引用修改对象。生成头由 UnrealHeaderTool 管理。

[Myra 项目描述](../../../Myra.uproject.md)

