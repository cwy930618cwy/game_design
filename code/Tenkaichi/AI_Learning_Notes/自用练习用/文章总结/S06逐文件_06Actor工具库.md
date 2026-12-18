# S06 逐文件 06：`LyraActorUtilities.h/.cpp`

> 文件：`Source\LyraGame\System\LyraActorUtilities.h`（43 行）+ `.cpp`（41 行）

---

## 这个文件就干一件事

**给蓝图一个节点：一接上，自动长出四个执行引脚（单机 / 专用服务器 / 监听服务器 / 客户端）。**

判断"我现在是服务器还是客户端"这件事，蓝图里画个节点就完事，不用自己写一串 Cast。

---

## 代码（核心就 3 块）

**① 一个蓝图可见的枚举（四个值）**：

```cpp
UENUM()
enum class EBlueprintExposedNetMode : uint8   // ★ 必须 uint8，UHT 只认它
{
    Standalone,          // 单机
    DedicatedServer,     // 专用服务器
    ListenServer,        // 监听服务器
    Client               // 客户端
};
```

**② 函数库类 + 一个 static 函数**：

```cpp
UCLASS()
class ULyraActorUtilities : public UBlueprintFunctionLibrary   // ★ 必须继承它
{
    GENERATED_BODY()

    UFUNCTION(BlueprintCallable, Category="Lyra",
        meta=(WorldContext="WorldContextObject", ExpandEnumAsExecs=ReturnValue))
    static EBlueprintExposedNetMode SwitchOnNetMode(const UObject* WorldContextObject);
};
```

**③ `.cpp`：沿 Outer 链找 Actor，switch 翻译枚举**：

```cpp
ENetMode NetMode = NM_Standalone;
for (const UObject* TestObject = WorldContextObject; TestObject != nullptr; TestObject = TestObject->GetOuter())
{
    if (const UActorComponent* Component = Cast<const UActorComponent>(WorldContextObject))  // ★ 源项目 bug，照抄
    {
        NetMode = Component->GetNetMode();
        break;
    }
    else if (const AActor* Actor = Cast<const AActor>(WorldContextObject))                  // ★ 同上
    {
        NetMode = Actor->GetNetMode();
        break;
    }
}
switch (NetMode) { case NM_Client: return Client; ... default: ensure(false); return Standalone; }
```

---

## 最简单的例子（蓝图里长啥样）

```text
拖一个 SwitchOnNetMode 节点：
┌────────────────────────┐
│ SwitchOnNetMode        │
│  WorldContext (隐藏)    │
├────────────────────────┤
│ Standalone ────┐        │
│ DedicatedServer ├──── 四条执行线直接接
│ ListenServer    │        │
│ Client ────────┘        │
└────────────────────────┘

→ 只有客户端那条线接"弹提示"，服务器那条线接"生成怪物"
```

**C++ 侧也能直接调**：

```cpp
EBlueprintExposedNetMode Mode = ULyraActorUtilities::SwitchOnNetMode(this);
```

**没这个文件**：蓝图得自己 GetGameMode → Cast → 比字符串，或者写 C++；每个蓝图重复一遍。

---

## 这个文件教的知识点

| 知识点 | 在这文件里体现在哪 |
|---|---|
| `UENUM()` | 第 12 行——让蓝图认识这个枚举类型 |
| `enum class : uint8` | 第 13 行——强类型；★ uint8 是 UHT 硬要求，不写会报错 |
| `UCLASS()` 空括号 | 第 32 行——函数库不需要 BlueprintType/Blueprintable |
| `UBlueprintFunctionLibrary` | 第 33 行——只有它的子类里的 static UFUNCTION 才显示在蓝图节点里 |
| `ExpandEnumAsExecs=ReturnValue` | 第 41 行——★ 把返回枚举展开成四个执行引脚，本文件最关键 |
| `WorldContext="WorldContextObject"` | 第 41 行——蓝图自动隐藏这个引脚，从当前蓝图取 World |
| `static` + `const UObject*` | 第 42 行——无实例调用；一个参数既能接 Actor 也能接 Component |
| `GetOuter()` 循环 | `.cpp:12`——沿外层链往上爬找 Actor |
| ⚠️ 源项目 bug | `.cpp:14/19`——`Cast` 用的是 `WorldContextObject` 而非 `TestObject`，照抄 |
| `ensure(false)` | `.cpp:37`——"不该走到这里"，开发期断点 + 兜底返回 |

---

## 一句话记住

> **这个文件 = 蓝图里的"网络模式分岔路"节点**：拖下来就四条执行线（单机/专用服/监听服/客户端），接谁哪条线跑，后面全自动。

---

**下一个**：07 `LyraSystemStatics.h/.cpp`（系统级静态工具函数）