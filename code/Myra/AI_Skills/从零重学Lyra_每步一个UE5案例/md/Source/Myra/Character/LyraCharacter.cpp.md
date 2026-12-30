# 构造函数怎样设置胶囊

[回到第 06 课](../../../课堂记录/06_写出第一个C++角色类.md) · [课堂目录](../../../课堂记录/00_课堂目录.md)

**文件位置**　`Source/Myra/Character/LyraCharacter.cpp`

Super 先接收初始化信息。父类创建的胶囊此时已经存在，GetCapsuleComponent 取得它的地址，箭头运算符调用它的方法。

```cpp
#include "LyraCharacter.h"
#include "Components/CapsuleComponent.h"

// 先让父类创建胶囊等组件，再设置这个角色的默认尺寸。
ALyraCharacter::ALyraCharacter(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
    // 两个参数分别是半径、半高，单位为厘米。全高为 180 厘米。
    GetCapsuleComponent()->InitCapsuleSize(40.0f, 90.0f);
}
```

InitCapsuleSize 的参数按半径、半高排列，单位为厘米。半高 90 对应全高 180。这个类目前沿用引擎移动组件，后续再加入原版角色用到的自定义组件。

[Myra 项目描述](../../../Myra.uproject.md) · [查看引擎的 InitCapsuleSize](<D:/ue5/Epic Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/Components/CapsuleComponent.h#L182>) · [对照蓝图数值](../../../课堂记录/07_用LyraCharacter创建角色蓝图.md)

