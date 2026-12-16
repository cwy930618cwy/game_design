// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致重复定义
#pragma once

// 引入引擎基础类型；FName / TSubclassOf / int32 都由它带进
#include "CoreMinimal.h"
// 引入 Actor 基类；AActor 是第 62 行 TSubclassOf<AActor> 的模板参数
#include "GameFramework/Actor.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字必须与 .h 同名
#include "LyraCharacterPartTypes.generated.h"

// 前置声明子 Actor 组件；本文件其实没直接用到它，源项目原文保留
class UChildActorComponent;
// 前置声明角色部件组件；第 49 行 friend 声明用到
class ULyraPawnComponent_CharacterParts;
// 前置声明角色部件列表结构体；第 49 行 friend 声明用到
// // ★ 用 struct 不用 class —— FLyraCharacterPartList 是 USTRUCT
// struct FLyraCharacterPartList;

//////////////////////////////////////////////////////////////////////

// 生成的部件 Actor 上该怎么配置碰撞
// 声明为 UENUM；空括号零说明符
UENUM()
// 强类型枚举，底层类型必须是 uint8 —— UHT 只支持 uint8
// ★ 与 06 号 EBlueprintExposedNetMode 同款写法（UENUM + enum class : uint8）
enum class ECharacterCustomizationCollisionMode : uint8
{
	// 关闭生成出来的角色部件的碰撞
	NoCollision,

	// 保持角色部件自身的碰撞设置不动
	UseCollisionFromCharacterPart
};

//////////////////////////////////////////////////////////////////////

// 添加一条角色部件记录时创建的句柄，之后可用它来移除该部件
// 声明为蓝图可见结构体
USTRUCT(BlueprintType)
// 角色部件句柄；内部包一层 int32，只能由 FLyraCharacterPartList 改写
struct FLyraCharacterPartHandle
{
	// UHT 生成的样板代码
	GENERATED_BODY()

	// 把句柄重置为无效值
	void Reset()
	{
		// INDEX_NONE = -1，表示「无效句柄」
		PartHandle = INDEX_NONE;
	}

	// 判断句柄是否有效
	// ★ const —— 只读，不改自身
	bool IsValid() const
	{
		// 不等于 INDEX_NONE 就是有效
		return PartHandle != INDEX_NONE;
	}

// 私有区：句柄本体只给朋友类改
private:
	// 把 PartHandle 注册进反射但不暴露给蓝图（★ 没有 BlueprintReadOnly / EditAnywhere）
	UPROPERTY()
	// 句柄本体；默认 INDEX_NONE 表示无效
	int32 PartHandle = INDEX_NONE;

	// // ★ 友元声明：只授权 FLyraCharacterPartList 读写 PartHandle（同 03/12 号手法）
	// friend FLyraCharacterPartList;
};

//////////////////////////////////////////////////////////////////////
// 一条角色部件请求

// 声明为蓝图可见结构体
USTRUCT(BlueprintType)
// 角色部件请求；描述「要生成哪个部件、挂到哪个插槽、碰撞怎么处理」
struct FLyraCharacterPart
{
	// UHT 生成的样板代码
	GENERATED_BODY()

	// 要生成的部件类
	// ★ EditAnywhere + BlueprintReadWrite（策划可在编辑器选、蓝图可读写）
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AActor> PartClass;

	// 要挂载到的插槽名（如果没有就不写）
	// ★ 类型是 FName 不是 FString —— 插槽名在骨架网格体上按 FName 查找
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName SocketName;

	// 部件的图元组件（PrimitiveComponent）碰撞该怎么处理
	// ★ 默认值 = NoCollision（枚举的第一个值），显式写出完整限定名
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ECharacterCustomizationCollisionMode CollisionMode = ECharacterCustomizationCollisionMode::NoCollision;

	// 与另一条部件比较是否相同 —— ★ 忽略碰撞模式
	// ★ static 函数，两个形参都是 const 引用
	static bool AreEquivalentParts(const FLyraCharacterPart& A, const FLyraCharacterPart& B)
	{
		// 只比部件类与插槽名；碰撞模式不参与
		return (A.PartClass == B.PartClass) && (A.SocketName == B.SocketName);
	}
};