# 为什么点了「同步更改 1↑」还是失败？Git 推送 HTTP 500 与 UE 大文件

**你的代码已经提交到本机。GitHub 上的 `main` 还没收到这次提交。** 这次把学习代码和约 11 GiB 的 UE 素材放在了同一个提交里。仅 `Downtown_West` 就有 13 个文件超过 GitHub 的普通 Git 单文件上限。继续点「同步更改」还会遇到这个限制。

如果只想先把代码和学习笔记发上去，直接看 [方案 A](#code)。想连场景素材一起保存，看 [方案 B](#lfs)。两种方案选一种即可。

## 1. 截图里的 1↑ 是什么意思？

| 你看到的操作 | Git 在做什么 | 这次进行到了哪里 |
| --- | --- | --- |
| 保存文件 | 把编辑器里的内容写到磁盘 | 已保存 |
| 暂存 `git add` | 选出这一次准备提交的文件 | 原提交已完成这一步 |
| 提交 `git commit` | 在本地仓库记录这一次选择的内容 | 成功，提交号 `f7557dc` |
| 推送 `git push` | 把本地提交传到远端，并请求更新远端分支 | 失败，GitHub 的 `main` 仍为 `e884183` |

`1↑` 表示有 **1 个本地提交** 等待发出去。一个提交可以包含很多文件。这次实际改动了 **1,328 个文件**，其中新增 1,326 个、修改 2 个。截图左边的更改列表是空的，因为当时改动已经记进本地提交。右边打开着 `SKILL.md`，和 Git 这次要传哪些文件没有直接关系。

```text
e884183  忽略文件                          ← GitHub 上的 main
    └── f7557dc  1.地编素材2.学习插件        ← 你电脑上的 main
```

还可以直接核对代码有没有进本地提交。以下命令在 PowerShell 里运行。**仓库根目录是 `E:\ue5\game_design`**，Nexus 是下面的 `code/Nexus` 子目录。

```powershell
Set-Location -LiteralPath 'E:\ue5\game_design'
git status -sb
git log -1 --oneline
git ls-remote --heads origin refs/heads/main
git diff --name-status e884183 f7557dc -- code/Nexus/Source
```

最后一条列出了新增的 `HelloAbilityDemo.h`、`HelloAbilityDemo.cpp` 和修改过的 `Nexus.Build.cs`。`A` 表示新增，`M` 表示修改。`ls-remote` 直接向 GitHub 查询分支位置，这次也核实了远端确实还停在上一条提交。你之后看到本篇新建的 Markdown 出现在「更改」里是正常的，它写在 `f7557dc` 之后。

## 2. HTTP 500 到底说明了什么？

编辑器的 Git 日志里有三次相同的失败，分别耗时约 14 分 57 秒、14 分 02 秒和 13 分 06 秒。可以在截图的弹窗里点「打开 GIT 日志」，搜索 `git push origin main:main`。

```text
git push origin main:main
error: RPC failed; HTTP 500 curl 22 The requested URL returned error: 500
send-pack: unexpected disconnect while reading sideband packet
fatal: the remote end hung up unexpectedly
```

- `RPC failed` 和 `HTTP 500` 表示这次通过 HTTPS 发送的 Git 请求收到了服务器错误响应。`curl 22` 是传输工具报告 HTTP 请求失败的编号。
- 后两行说明 Git 还在等待远端反馈，连接已经断开。日志没有给出具体是哪台服务器或中间代理返回了 500，单凭弹窗无法认定是哪个环节触发。
- **能够从提交本身确认的阻碍**是普通 Git 文件超限。即使连接恢复，原提交仍然包含这些大文件，必须先处理。

### 这次的提交到底有多大？

我对比了 `e884183..f7557dc` 中新出现的 Git 文件对象，按目录统计如下。

| 目录 | 文件数 | 大小或内容 |
| --- | ---: | --- |
| `code/Nexus/Content/Downtown_West` | 1,252 | 11,262.91 MiB，包含 1,246 个 `.uasset` 和 6 个 `.umap` |
| `code/Nexus/Content/Fab` | 48 | 31.82 MiB |
| `code/Nexus/AI_Skills` | 19 | 约 1.07 MiB，含笔记、插图和示例 |
| `code/Nexus/Source` | 3 | 两份 C++ 文件和模块配置 |
| `Config`、`SourceArt` 和外部 Actor 文件 | 6 | 其余配置和资源 |

合计约 **11.03 GiB**，这是文件内容加起来的体积。Git 推送会打包压缩，日志没有记录最终发送的包大小。

GitHub 对普通 Git [单文件超过 100 MiB 的情况会阻止接收](https://docs.github.com/en/repositories/working-with-files/managing-large-files/about-large-files-on-github)，另有[单次推送 2 GiB 的上限](https://docs.github.com/en/get-started/using-git/troubleshooting-the-2-gb-push-limit)。这次已确认有 13 个文件超过单文件上限，整包大小也有很高的超限风险。就算分批传，单个超过 100 MiB 的普通 Git 文件仍然要另外处理。

### 具体是哪 13 个文件？

它们全在 `code/Nexus/Content/Downtown_West/Textures/` 下。以下大小取自提交本身，按从大到小排列。

| MiB | 相对路径 |
| ---: | --- |
| 110.09 | `Decals/T_grunge_decal_a_normal.uasset` |
| 106.89 | `Building_Cafe_A/Plaster_B/T_plaster_b_normal.uasset` |
| 105.09 | `Asphalt/T_asphalt_damaged_normal.uasset` |
| 104.91 | `Building_F/Stucco/T_stucco_normal.uasset` |
| 104.67 | `Decals/T_grunge_decal_a_albedo.uasset` |
| 104.38 | `Asphalt/T_asphalt_base_normal.uasset` |
| 104.35 | `Building_Cafe_A/Plaster_A/T_plaster_a_normal.uasset` |
| 102.86 | `Ground_Landscape/T_sand_normal.uasset` |
| 101.01 | `Building_Cafe_A/Bricks_B/T_bricks_b_v2_normal.uasset` |
| 100.95 | `Building_Cafe_A/Bricks_B/T_bricks_b_normal.uasset` |
| 100.64 | `Detail_Rocks/T_rocknoise_normal.uasset` |
| 100.35 | `Building_F/Bricks_Chunky/T_chunky_brick_normal.uasset` |
| 100.17 | `Building_Cafe_A/Bricks_A/T_Bricks_a_normal.uasset` |

## 3. 为什么删了素材再提交一次也不够？

```text
远端已有 e884183 → 本地 f7557dc（含大文件）→ 新提交（把大文件删掉）
```

Git 要把中间缺少的提交也传过去。只在最新版本删除文件，前一个提交里仍有大文件。`.gitignore` 只能帮助防止以后误加未跟踪的文件，无法从之前的提交里移走它们。

同理，只把 `f7557dc` 放在新分支上，或只执行一次 `git lfs track` 再新增提交，都会保留那份超限历史。下面两种方案都会保留原来的本地 `main`，另外准备一条可以检查的分支。**这里是操作说明，实际项目还没有执行这些命令。**

<a id="code"></a>

## 4. 方案 A，先发代码和笔记，素材留在原项目

**只想先保存这次学习成果时，推荐这个办法。** 让 Git 在旁边建一个独立工作目录，从 GitHub 已有的版本出发，只取回 `f7557dc` 里的 `Source` 和 `AI_Skills`。原来的项目文件和 `main` 不动。

先确认 `git ls-remote` 返回的提交号仍以 `e884183` 开头。如果远端已有新提交，先重新核对差异。下面的路径和提交号只对应这一次截图。

```powershell
Set-Location -LiteralPath 'E:\ue5\game_design'
git worktree add -b publish-code ..\game_design-code e884183
git -C ..\game_design-code restore --source=f7557dc --staged --worktree -- code/Nexus/Source code/Nexus/AI_Skills
git -C ..\game_design-code diff --cached --stat
```

| 写法 | 在做什么 |
| --- | --- |
| `worktree add -b publish-code` | 新建分支和工作目录 `E:\ue5\game_design-code`，从尚未加入大素材的版本开始 |
| `-C ..\game_design-code` | 接下来的 Git 命令在旁边的新目录执行，当前终端仍停在原仓库 |
| `restore --source=f7557dc` | 从那份本地提交里取出指定目录，写入新工作目录 |
| `--staged --worktree` | 同时更新新目录里的文件和暂存区 |
| `diff --cached --stat` | 查看下一次提交将包含哪些改动 |

按这次快照应该看到 **22 个改动文件**，其中 3 个来自 `Source`，19 个来自 `AI_Skills`。本方案有意不带本次的 `Content`、`Config`、`SourceArt` 变化，无法靠这条分支还原新场景。本篇排障笔记也是在原提交之后才写的，不在这 22 个文件中。

**代码检查。** `f7557dc` 里的 `HelloAbilityDemo.h` 有一处单独的 `protected`，需要写成 `protected:` 才是正确语法。这会影响 C++ 编译，和 Git 返回 HTTP 500 是两件事。若在新目录里修正了这行，记得只把刚修改的文件重新暂存。

```powershell
git -C ..\game_design-code add -- code/Nexus/Source/Nexus/GameplayAbilitySystem/GameplayAbilitiesDemo/HelloAbilityDemo.h
git -C ..\game_design-code diff --cached --stat
```

确认清单后，下面第一行在新分支创建本地提交，第二行才会把它发送到 GitHub。

```powershell
git -C ..\game_design-code commit -m "保存 Nexus 学习代码和笔记"
git -C ..\game_design-code push -u origin publish-code
```

<a id="lfs"></a>

## 5. 方案 B，代码和 Downtown West 素材都要保留

Git LFS 会把大文件内容单独上传，普通 Git 提交里只保存一份很小的指针。以后拉取项目的机器也需要安装 Git LFS 才能拿到完整资源。本机已有 `git-lfs 3.6.0`，原提交里的超限文件仍是普通 Git 对象。

本次只把整个 `Downtown_West` 目录交给 LFS 管理。这里有约 11 GiB 数据，先核对 GitHub 仓库所有者的 [LFS 存储和流量额度](https://docs.github.com/en/billing/concepts/product-billing/git-lfs)，并确认素材适合放在目标仓库、磁盘还有空间容纳 LFS 本地副本。迁移后仍需上传素材本身。

### 第一步，保留本地 main，在新分支重做这一次提交

本例能这样操作有两个前提。`main` 仅领先远端 **1** 个提交，而且旧版本 `e884183` 中没有 `Downtown_West`。若已经有更多提交，不能只改最后一个，需要重新确定[迁移的历史范围](https://docs.github.com/en/repositories/working-with-files/managing-large-files/moving-a-file-in-your-repository-to-git-large-file-storage)。

先保存编辑中的内容，避免 UE 正在写资源。检查 `git status -sb`，确认没有其他已暂存或尚未保存到提交的项目改动。本篇新建的 `??` 笔记可以留在原处，下面没有使用 `git add .`。

```powershell
Set-Location -LiteralPath 'E:\ue5\game_design'
git status -sb
git switch -c publish-ue-lfs f7557dc
git branch --show-current
```

**确认最后一行显示 `publish-ue-lfs` 再继续。** 如果创建分支失败，先停在这里。原 `main` 应当仍指向 `f7557dc`。

### 第二步，转换已提交的素材

```powershell
git lfs install --local
git lfs track "code/Nexus/Content/Downtown_West/**"
git add -- .gitattributes
git add --renormalize -- code/Nexus/Content/Downtown_West
git diff --cached --name-only | Where-Object { $_ -notmatch '^code/Nexus/Content/Downtown_West/' }
git branch --show-current
```

- `git lfs install --local` 设置本仓库的 LFS 过滤器和推送钩子。若提示已有冲突钩子，先检查已有配置，不要强制覆盖。
- `git lfs track` 把该目录的规则写入 `.gitattributes`。这份规则也要提交。可对照 [GitHub 的 LFS 配置说明](https://docs.github.com/en/repositories/working-with-files/managing-large-files/configuring-git-large-file-storage)。
- `git add --renormalize` 让已跟踪的文件重新按规则进入暂存区。这一步把素材在 Git 里的表示转换成 LFS 指针。见 [Git 的 add 文档](https://git-scm.com/docs/git-add)。

上面的筛选会隐藏目标素材目录，正常只剩 `.gitattributes`。检查所有命令执行成功，且当前分支仍是 `publish-ue-lfs`。确认暂存内容只涉及目标目录和 `.gitattributes` 后，再执行下面的命令。

```powershell
git commit --amend --no-edit
git log --oneline origin/main..HEAD
git lfs ls-files | Select-Object -First 5
git cat-file -s "HEAD:code/Nexus/Content/Downtown_West/Textures/Decals/T_grunge_decal_a_normal.uasset"
git rev-parse --short main
```

`--amend` 会把**当前新分支的最后一次提交**替换为带 LFS 指针的新提交。`log` 应只显示一个新的提交号，原来的 `main` 仍是 `f7557dc`。`cat-file -s` 的单位是字节，成功转换后这个文件在 Git 中应只占一百多字节。磁盘上的 UE 贴图仍然是完整的。

### 第三步，核对额度和分支后再上传

```powershell
git push -u origin publish-ue-lfs
```

## 6. 最后怎么判断真的传上去了？

如果选了方案 A，在原仓库根目录运行下面两行，比较本地和远端的提交号。方案 B 把两处 `publish-code` 都换成 `publish-ue-lfs`。

```powershell
git rev-parse publish-code
git ls-remote --heads origin refs/heads/publish-code
```

两个完整提交号一致，说明 GitHub 已经收到了这条新分支。要让远端 `main` 包含这些改动，再从选定的新分支创建拉取请求（Pull Request）并合并。**原项目的本地 `main` 仍保留着含大文件的旧提交。** 在整理它之前请从新分支继续工作，别回到旧 `main` 反复点「同步更改」，也不要把旧 `main` 直接合并进修好的分支。

这次无需清空项目、删除 `.git` 或强制推送。网上常见的调大 `http.postBuffer` 也不能改变 GitHub 的文件大小上限。[Git 官方说明](https://git-scm.com/docs/git-config#Documentation/git-config.txt-httppostBuffer) 提到，这个选项主要针对某些不兼容分块传输的服务器或代理。

> 验证范围。本次对真实仓库只做了读取和远端分支查询，新增了这篇答疑。两套方案的本地步骤在一个没有远端的临时仓库中用小样本验证过，真实项目未转换素材、未改写提交、未推送。
