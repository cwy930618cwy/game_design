# 标签为什么写在 cpp，而不是 ini

> 记录时间：2026-12-22
> 你的疑问："那我为什么不能写到 ini 里面？为什么要写到 GameplayTagsAutoTester.cpp？"

## 一、先纠正：你完全可以写 ini

**手写 ini 是合法的**，引擎源码明确支持（`GameplayTagsSettings.h:91`）：

> "Editing this in Project Settings will output changes to Config/DefaultGameplayTags.ini"
> （在项目设置里编辑，就是往 Config/DefaultGameplayTags.ini 写）

编辑器点 + 本质上就是帮你写这个文件。你手动写它，效果一样。

ini 写法（放在 `Config/DefaultGameplayTags.ini`）：

```ini
[/Script/GameplayTags.GameplayTagsSettings]
+GameplayTagList=(Tag="State.Alive",Comment="")
```

写完后重开编辑器，标签就进全局表了。

## 二、那为什么教程里写在 cpp

因为**你之前明确说"代码改""不要设置那套"**。我按你的要求给了代码方案。

换句话说：写 cpp 不是"必须"，是"按你要求"。ini 那条路一直都在，是我前面没讲清楚，让你以为只有一条路。

## 三、两种方式真正的区别

| | 写在 cpp（宏） | 写在 ini（配置） |
| --- | --- | --- |
| 改完要干嘛 | **重新编译** | 重启编辑器（不用编译） |
| 谁维护 | 程序 | 策划也能改 |
| 能不能用变量 | **能**，有 `TAG_State_Alive` 变量直接用 | 不能，代码里要靠字符串查询 |
| 提交代码时 | 改的是 .cpp | 改的是 .ini（纯文本好合并） |
| 适合 | 代码里频繁引用这个标签 | 配置型标签、策划自己加 |

最关键的区别是第三条：

- **写 cpp**：你得到一个 C++ 变量 `TAG_State_Alive`，代码里直接 `MyTags.AddTag(TAG_State_Alive)`，有 IDE 补全、改名能全局替换、拼错编译报错
- **写 ini**：没有变量，代码里只能这样写：

```cpp
FGameplayTag Tag = FGameplayTag::RequestGameplayTag(FName("State.Alive"));
MyTags.AddTag(Tag);
```

字符串 `"State.Alive"` 拼错了编译器不报错，要运行时才发现。

## 四、为什么"代码里用"更适合写 cpp

你的 demo 里标签是**写死在代码逻辑里用的**（`AddTag(TAG_State_Alive)`），不是给策划配的。这种情况写 cpp 的好处：

1. 有变量，不用每次写字符串
2. 拼错编译期就报错
3. 和逻辑代码放一起，改的时候不用两头找

如果标签是"策划要配的表"、"数据表里引用的"，那写 ini 更合适。

## 五、你现在该怎么选

| 你的情况 | 建议 |
| --- | --- |
| 标签写死在 C++ 逻辑里用 | 写 cpp（你现在这样，没问题） |
| 标签要策划配、改数值不改代码 | 写 ini |
| 纯蓝图项目 | 只能写 ini |

**你现在写 cpp 是对的**，不用改。ini 那条路知道就行，需要时再用。

## 六、一句话总结

- 你**能**写 ini，那是合法的，编辑器点 + 就是帮你写它
- 写 cpp 是**按你"代码改"的要求**给的，不是唯一选择
- 区别：cpp 有变量、编译期检查、要重新编译；ini 纯文本、策划能改、不用编译
- 标签写死在代码里用 → cpp；配置型标签 → ini
- 你现在这样写没问题，不用动

---

*本文件记录的是 2026-12-22 的概念答疑。*
