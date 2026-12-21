# 搜 UE 资产，最好用 `Class=`

> 记一份最常用的：内容浏览器搜资产，直接搜类名。

---

## 就一步

```
内容浏览器 → 顶部搜索框 → 输入：Class=类名
```

例子：

```
Class=PhysicalMaterialWithTags   ← 搜出所有这个类的材质
Class=StaticMesh                 ← 搜出所有静态网格
Class=Blueprint                  ← 搜出所有蓝图
```

---

## 为什么用它

| 工具 | 能不能搜自定义类 |
|---|---|
| 过滤器菜单（漏斗） | ❌ 只有引擎大类（Material、Texture） |
| `Class=` 搜索 | ✅ 直接按类名，自定义类也行 |

引擎源码 `AssetTextFilter.cpp:18,585-598`：搜索框支持 `Class` 关键字，按资产的真实类名匹配。

---

## 搜不到时的三步

```
1. 搜父类名验证：Class=PhysicalMaterial
2. 直接搜名字：PhysicalMaterialWithTags
3. 完整路径：Class=/Script/LyraGame.PhysicalMaterialWithTags
```

**注意**：资产在插件里（如 ShooterCore）时，内容浏览器左侧要勾 **Show Plugin Content** 才看得到。

---

## 一句话记住

> **搜资产用 `Class=类名`，比过滤器菜单强——过滤器只有大类，`Class=` 能搜自定义类。**
