// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致宏重定义
#pragma once


// 修改本文件时必须同步修改 DefaultEngine.ini 的 [/Script/Engine.CollisionProfile] 段
// 否则编辑器碰撞面板里的通道名会对不上，且不报错
// 这些信息也会随实例一起保存

// 交互检测通道；用于检测可交互的 Actor / 组件
#define Lyra_TraceChannel_Interaction					ECC_GameTraceChannel1

// 武器通道；打物理资产而不是胶囊体（精确骨骼体判定）
#define Lyra_TraceChannel_Weapon						ECC_GameTraceChannel2

// 武器通道；打 Pawn 胶囊体而不是物理资产（快速粗略判定）
#define Lyra_TraceChannel_Weapon_Capsule				ECC_GameTraceChannel3

// 武器通道；穿透多个 Pawn 而不在第一个命中处停止
#define Lyra_TraceChannel_Weapon_Multi					ECC_GameTraceChannel4

// 通道 5 由 ShooterCore 这个 GameFeature 插件占用（本项目主模块不使用）
// ECC_GameTraceChannel5