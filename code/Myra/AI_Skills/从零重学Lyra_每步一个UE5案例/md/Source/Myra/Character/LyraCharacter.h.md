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

<!-- S01-STEP-CODE -->

[第 10 课](#s10) · [第 17 课](#s17) · [第 18 课](#s18)

下面按课号给出文件的完整内容。已有文件请对照当前课号合并，不要把两个版本首尾相接。

<a id="s10"></a>

## 第 10 课 · 让相机跟随角色

[回到本课](../../../课堂记录/S01_从空白到角色移动/10_让相机跟随角色.md) · [总入口](../../../课堂记录/S01_从空白到角色移动/00_明天从这里开始.md)

~~~cpp
#pragma once

#include "CoreMinimal.h"
#include "ModularCharacter.h"
#include "LyraCharacter.generated.h"

class ULyraCameraComponent;

// 让 UE 识别这个角色类，并允许蓝图把它选作父类。
UCLASS(Blueprintable, Config=Game)
class MYRA_API ALyraCharacter : public AModularCharacter
{
    GENERATED_BODY()

public:
    // UE 创建角色时提供初始化信息。构造函数没有返回值。
    ALyraCharacter(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
private:
    // 构造函数创建，蓝图可以查看这个继承组件。
    UPROPERTY(VisibleAnywhere, Category="Lyra|Camera")
    TObjectPtr<ULyraCameraComponent> CameraComponent;
};
~~~

<a id="s17"></a>

## 第 17 课 · 角色数据与四个初始化状态

[回到本课](../../../课堂记录/S01_从空白到角色移动/17_角色数据与四个初始化状态.md) · [总入口](../../../课堂记录/S01_从空白到角色移动/00_明天从这里开始.md)

~~~cpp
#pragma once

#include "CoreMinimal.h"
#include "ModularCharacter.h"
#include "LyraCharacter.generated.h"

class ULyraCameraComponent;
class ULyraPawnData;
class ULyraPawnExtensionComponent;

// 让 UE 识别这个角色类，并允许蓝图把它选作父类。
UCLASS(Blueprintable, Config=Game)
class MYRA_API ALyraCharacter : public AModularCharacter
{
    GENERATED_BODY()

public:
    // UE 创建角色时提供初始化信息。构造函数没有返回值。
    ALyraCharacter(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
    // 引擎初始化各组件后，交给扩展组件本次练习的数据。
    virtual void PostInitializeComponents() override;

private:
    // S01 临时入口，只填在关卡里的角色实例上，避免蓝图与数据资产循环引用。
    UPROPERTY(EditInstanceOnly, Category="Practice")
    TObjectPtr<ULyraPawnData> PracticePawnData;

    // 所有子蓝图都继承一份扩展组件。
    UPROPERTY(VisibleAnywhere, Category="Lyra|Pawn")
    TObjectPtr<ULyraPawnExtensionComponent> PawnExtComponent;

    // 构造函数创建，蓝图可以查看这个继承组件。
    UPROPERTY(VisibleAnywhere, Category="Lyra|Camera")
    TObjectPtr<ULyraCameraComponent> CameraComponent;
};
~~~

<a id="s18"></a>

## 第 18 课 · 让Hero接通W键

[回到本课](../../../课堂记录/S01_从空白到角色移动/18_让Hero接通W键.md) · [总入口](../../../课堂记录/S01_从空白到角色移动/00_明天从这里开始.md)

~~~cpp
#pragma once

#include "CoreMinimal.h"
#include "ModularCharacter.h"
#include "LyraCharacter.generated.h"

class ULyraCameraComponent;
class ULyraPawnData;
class ULyraPawnExtensionComponent;

// 让 UE 识别这个角色类，并允许蓝图把它选作父类。
UCLASS(Blueprintable, Config=Game)
class MYRA_API ALyraCharacter : public AModularCharacter
{
    GENERATED_BODY()

public:
    // UE 创建角色时提供初始化信息。构造函数没有返回值。
    ALyraCharacter(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
    // 引擎初始化各组件后，交给扩展组件本次练习的数据。
    virtual void PostInitializeComponents() override;

    // 玩家接管时 UE 提供输入组件，转交蓝图上的 Hero。
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
    // S01 临时入口，只填在关卡里的角色实例上，避免蓝图与数据资产循环引用。
    UPROPERTY(EditInstanceOnly, Category="Practice")
    TObjectPtr<ULyraPawnData> PracticePawnData;

    // 所有子蓝图都继承一份扩展组件。
    UPROPERTY(VisibleAnywhere, Category="Lyra|Pawn")
    TObjectPtr<ULyraPawnExtensionComponent> PawnExtComponent;

    // 构造函数创建，蓝图可以查看这个继承组件。
    UPROPERTY(VisibleAnywhere, Category="Lyra|Camera")
    TObjectPtr<ULyraCameraComponent> CameraComponent;
};
~~~
