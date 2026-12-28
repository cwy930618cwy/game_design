# GameplayAbilities 常用 API

UE 5.6.1 · C++　`[入]` 由调用方传入，`[出]` 由函数写回。带默认值的参数可省略。`void` 表示无返回值。

## UAbilitySystemComponent · 技能组件

`AbilitySystemComponent.h` · 公开接口。下文的 ASC 指当前技能组件。

### 初始化与授予

```cpp
// 1551  设置技能所属对象和执行动作的对象，更新 ActorInfo。
virtual void InitAbilityActorInfo(
    AActor* InOwnerActor,   // [入] 逻辑上持有 ASC 的 Actor，不可为空。
    AActor* InAvatarActor   // [入] 执行动作的 Actor。可与 Owner 相同，尚未绑定时可传 nullptr。
);

// 977  在权威端登记一条技能记录。授予本身不触发施放。
FGameplayAbilitySpecHandle GiveAbility(
    const FGameplayAbilitySpec& AbilitySpec  // [入] 含技能类、等级等信息的授予记录，见下一节。
);
```

**GiveAbility 返回值**　成功时返回这一次授予的句柄，后续查询、激活和移除都传这个值。技能类无效或调用端没有授予权限时，返回无效句柄，`IsValid()` 为 `false`。

### 查询与激活

```cpp
// 1143  按句柄查询技能记录。
FGameplayAbilitySpec* FindAbilitySpecFromHandle(
    FGameplayAbilitySpecHandle Handle,  // [入] GiveAbility 返回的句柄。
    // [入] 查询范围。默认包括待移除记录，排除尚未加入的记录。
    EConsiderPending ConsiderPending = EConsiderPending::PendingRemove
) const;

// 1068  按某一次授予的句柄请求激活。
bool TryActivateAbility(
    FGameplayAbilitySpecHandle AbilityToActivate,  // [入] 要激活的那条记录的句柄。
    bool bAllowRemoteActivation = true            // [入] 允许向对端请求激活。false 仅在本端尝试。
);

// 1060  按技能类查找已授予的第一条匹配记录，再请求激活。
bool TryActivateAbilityByClass(
    TSubclassOf<UGameplayAbility> InAbilityToActivate,  // [入] 已授予的技能类，传类而非实例。
    bool bAllowRemoteActivation = true                 // [入] true 允许远程请求，false 仅在本端尝试。
);
```

| 返回接口 | 结果含义 |
| --- | --- |
| `FindAbilitySpecFromHandle` | 找到时返回组件内部记录的指针，未找到返回 `nullptr`。后续调用 ASC 时指针可能失效，长期保留句柄即可。 |
| 两个 `TryActivate...` 接口 | `true` 表示本地激活流程报告成功，或已向对端发送请求。后续仍可能失败。`false` 表示此次请求未能启动，原因可能是未授予、激活条件不满足或不允许远程请求。 |

### 取消与移除

```cpp
// 1083  请求中断当前施放。技能仍保留在 ASC 中，不可取消阶段可能拒绝中断。
void CancelAbilityHandle(
    const FGameplayAbilitySpecHandle& AbilityHandle  // [入] 正在施放的技能所对应的授予句柄。
);

// 1030  权威端移除技能授予记录。列表被锁定时可能延后移除。
void ClearAbility(
    const FGameplayAbilitySpecHandle& Handle  // [入] 要收回的技能句柄。
);
```

## FGameplayAbilitySpec · 技能授予记录

`GameplayAbilitySpec.h` · 第 184 行为按技能类构造的重载。构造函数初始化记录，无独立返回值。

```cpp
FGameplayAbilitySpec(
    TSubclassOf<UGameplayAbility> InAbilityClass,  // [入] 要授予的技能类，必填。
    int32 InLevel = 1,                             // [入] 技能等级，默认 1 级。
    int32 InInputID = INDEX_NONE,                  // [入] 项目分配的输入编号。默认不绑定编号。
    UObject* InSourceObject = nullptr              // [入] 授予该技能的来源对象，默认无来源。
);
```

| 成员或接口 | 说明 |
| --- | --- |
| `FGameplayAbilitySpecHandle Handle` · 194 | 这条授予记录的标识。同一技能类可对应不同的授予记录。 |
| `TObjectPtr<UGameplayAbility> Ability` · 198 | 技能类的默认对象。运行中的技能实例可能是另一个对象。 |
| `int32 Level` · 202、`int32 InputID` · 206 | 当前等级和输入编号，分别由 `InLevel` 和 `InInputID` 初始化。 |
| `bool IsActive() const` · 285 | 无入参。`true` 表示这条记录当前有技能在执行，`false` 表示没有。 |

## UGameplayAbility · 技能生命周期

`Abilities/GameplayAbility.h` · 这三个虚函数的前 3 个参数相同。引擎调用 `ActivateAbility` 时传入，提交和结束技能时沿用同一次激活的数据。

| 顺序 | 入参声明 | 值的来源与含义 |
| --- | --- | --- |
| 1 | `const FGameplayAbilitySpecHandle Handle` | ASC 本次激活的授予记录句柄。 |
| 2 | `const FGameplayAbilityActorInfo* ActorInfo` | ASC 初始化的角色资料，包含所属对象、执行对象和组件。指针指向只读数据。 |
| 3 | `const FGameplayAbilityActivationInfo ActivationInfo` | 引擎为这次激活准备的执行模式和网络预测信息。 |

| 接口与访问级别 | 第 4 个及后续参数，按顺序排列 | 行为与返回值 |
| --- | --- | --- |
| `ActivateAbility` · `protected` · 598 | **[入]** `const FGameplayEventData* TriggerEventData`。事件触发时携带事件数据，普通激活可为 `nullptr`。 | `void`。引擎进入本次技能的执行逻辑。 |
| `CommitAbility` · `public` · 355 | **[出]** `FGameplayTagContainer* OptionalRelevantTags = nullptr`。传入可写容器的地址，检查失败时可能追加原因标签。省略时不收集。 | `bool`。`true` 表示检查通过并执行了已配置的消耗、冷却。`false` 表示提交失败，原因标签可能为空。 |
| `EndAbility` · `protected` · 628 | **[入]** `bool bReplicateEndAbility`，`true` 请求向网络对端同步结束，`false` 仅本端处理。**[入]** `bool bWasCancelled`，`true` 标记为取消，`false` 标记为正常结束。 | `void`。结束本次施放，清理相关任务并通知组件。 |

## 最简单的使用例子 · 从授予 Hello 到执行并结束

**谁调用谁？** Actor 调用 `TryActivateAbility()` 发出请求。通过激活检查后，GAS 自动调用你在技能类中重写的 `UGA_Hello::ActivateAbility()`。第 5 步由引擎调用，不需要在第 4 步后面手动调用它。

### 第 1～4 步 · Actor 的 BeginPlay() 里

假设 `AbilitySystem` 已初始化。下面只展示成功流程。

`FGameplayAbilitySpec NewSpec(...)` 是 C++ 的直接初始化写法。中间的 `NewSpec` 是变量名，括号里的值会传给上面的构造函数。下面把构造函数写在等号右边，方便逐项对照。

```cpp
// 1. 创建一条技能记录，取名 NewSpec。此时角色还没学会 Hello。
const FGameplayAbilitySpec NewSpec = FGameplayAbilitySpec(
    UGA_Hello::StaticClass(),  // InAbilityClass：要学的技能是 Hello
    1,                         // InLevel：技能等级为 1
    INDEX_NONE,                // InInputID：不绑定输入编号
    nullptr                    // InSourceObject：没有指定来源对象
);

// 2. 把刚创建的 NewSpec 交给组件，角色学会 Hello，返回这条记录的句柄。
const FGameplayAbilitySpecHandle HelloHandle = AbilitySystem->GiveAbility(NewSpec);

// 3. 用句柄查出组件里的技能记录，读取当前数据。
const FGameplayAbilitySpec* HelloSpec = AbilitySystem->FindAbilitySpecFromHandle(HelloHandle);
const int32 Level = HelloSpec->Level;          // 等级
const int32 InputID = HelloSpec->InputID;      // 输入编号
const bool bIsActive = HelloSpec->IsActive();  // 是否正在施放

// 4. 向组件请求激活 Hello。通过检查后，引擎会进入下面的第 5 步。
AbilitySystem->TryActivateAbility(HelloHandle);
```

原来只写了前两个参数，因为第 3、4 个参数的默认值正好是 `INDEX_NONE` 和 `nullptr`。两种写法创建的都是一条 1 级 Hello 技能记录。

### 第 5～7 步 · 技能类 UGA_Hello 的 .cpp 里

下面是另一个函数的定义，写在 `BeginPlay()` 的大括号外。假设 `UGA_Hello` 已在头文件中用 `override` 声明了这个函数。

```cpp
// 5. 引擎调用 ActivateAbility，进入 Hello 的技能逻辑。
void UGA_Hello::ActivateAbility(
    const FGameplayAbilitySpecHandle Handle,             // 第 4 步传入的 HelloHandle
    const FGameplayAbilityActorInfo* ActorInfo,          // 组件保存的角色和组件信息
    const FGameplayAbilityActivationInfo ActivationInfo, // GAS 为这次激活准备的执行信息
    const FGameplayEventData* TriggerEventData)          // 事件数据。本例按句柄直接激活，值为 nullptr
{
    // 6. 提交本次施放，应用已配置的消耗和冷却。这里假设提交成功。
    CommitAbility(Handle, ActorInfo, ActivationInfo);

    // Hello 的具体行为写在这里。你原来显示绿色文字的代码就在这个位置。

    // 7. 结束本次施放。第一个 false 表示不向对端同步结束，第二个表示正常结束。
    EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
}
```

你原代码里的失败分支处理的是另一种结果。如果 `CommitAbility()` 返回 `false`，就用 `EndAbility(..., false, true)` 标记取消并立即返回，跳过 Hello 的具体行为。
