# `SHitMarkerConfirmationWidget` 怎么变成蓝图能用的

> 疑问：`SHitMarkerConfirmationWidget.cpp:1-106`（`S` 开头的 Slate Widget），问"这文件咋生成蓝图可用？"
>
> **一句话答案**：它自己**不能直接进蓝图**——靠旁边一个 `U` 开头的包装类 `UHitMarkerConfirmationWidget` 套一层，蓝图里拖的是那个 `U` 类。

---

## 为什么不能直接给蓝图用

UE 有两套 UI 系统：

| | `S` 开头（Slate） | `U` 开头（UMG） |
|---|---|---|
| 例子 | `SHitMarkerConfirmationWidget` | `UUserWidget`、`UHitMarkerConfirmationWidget` |
| 谁用 | **C++ 程序员**，纯代码画 UI | **蓝图/编辑器**，能拖进界面 |
| 能不能进蓝图 | ❌ 不能 | ✅ 能 |

`SHitMarkerConfirmationWidget` 是纯 C++ 的 Slate 控件——**蓝图根本不认识它**。所以要包一层。

---

## 包装类怎么写的（就 3 块）

`HitMarkerConfirmationWidget.h`：

```cpp
// ① 一个 U 类，继承 UWidget（蓝图认这个）
UCLASS()
class UHitMarkerConfirmationWidget : public UWidget
{
    GENERATED_BODY()

protected:
    virtual TSharedRef<SWidget> RebuildWidget() override;   // ② 关键：在这里造 S 控件

public:
    // ③ 把 S 类需要的参数做成 UPROPERTY，蓝图/编辑器里能填
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    float HitNotifyDuration = 0.4f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FSlateBrush PerHitMarkerImage;

private:
    TSharedPtr<SHitMarkerConfirmationWidget> MyMarkerWidget;  // 存那个 S 控件
};
```

`HitMarkerConfirmationWidget.cpp:27-39`——`RebuildWidget` 里造出 S 控件：

```cpp
TSharedRef<SWidget> UHitMarkerConfirmationWidget::RebuildWidget()
{
    MyMarkerWidget = SNew(SHitMarkerConfirmationWidget, ...)   // 造 S 控件
        .PerHitMarkerImage(&PerHitMarkerImage)                 // 把蓝图填的值传进去
        .HitNotifyDuration(HitNotifyDuration);
    return MyMarkerWidget.ToSharedRef();                       // 交给 UMG
}
```

---

## 最简单的例子（结果）

```
蓝图里拖一个 UHitMarkerConfirmationWidget 到界面
  ↓ 在细节面板填：图标、持续时间 0.4 秒（都是 UPROPERTY，编辑器可填）
  ↓ UMG 调 RebuildWidget()
  ↓ 里面 SNew 造出 SHitMarkerConfirmationWidget（你问的那个 S 类）
  ↓ S 类用 OnPaint 画命中标记（你上一份看的）
  → 玩家看到准星 X
```

**一句话**：`U` 类是"蓝图的壳"，`S` 类是"里面干活的发动机"。蓝图操作壳，壳在 `RebuildWidget` 里造发动机。

---

## 这个文件（S 类）在包装里的角色

回顾你问的 `SHitMarkerConfirmationWidget.cpp`：
- `Construct`（13-22）——接收壳传来的参数
- `OnPaint`（24-83）——**真正画标记的地方**
- `Tick`（90-105）——算透明度（渐隐）

它就是**被包装的发动机**：不碰蓝图，只管画。

---

## 教的知识点

| 知识点 | 在哪 |
|---|---|
| `UWidget` 包装 `SWidget` | `.h:16` 继承 `UWidget`，`.cpp:33` `SNew` 造 S 类 |
| `RebuildWidget` | `.cpp:27`——UMG 创建时调，返回 S 控件 |
| `SNew` + 链式参数 | `.cpp:33-36`——`.PerHitMarkerImage(...)` 传值 |
| `UPROPERTY(EditAnywhere, BlueprintReadOnly)` | `.h:35-48`——编辑器可填的参数 |
| `ReleaseSlateResources` | `.cpp:20-25`——销毁时释放 S 控件 |
| `TSharedPtr` / `TSharedRef` | Slate 用智能指针管理 S 控件 |

---

## 一句话记住

> **`S` 类 = 干活的发动机（纯 C++），`U` 类 = 蓝图的壳。** 壳在 `RebuildWidget` 里 `SNew` 造发动机，蓝图拖壳就能用。

---

## 依据清单

- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\UI\Weapons\SHitMarkerConfirmationWidget.cpp:1-106` —— 疑问处（S 类）
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\UI\Weapons\HitMarkerConfirmationWidget.h:15-53` —— U 包装类
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\UI\Weapons\HitMarkerConfirmationWidget.cpp:27-39` —— `RebuildWidget` 造 S 控件
