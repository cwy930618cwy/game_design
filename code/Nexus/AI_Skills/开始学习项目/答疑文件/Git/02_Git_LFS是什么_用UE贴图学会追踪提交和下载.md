# Git LFS 到底是什么？用一张 110 MiB 的 UE 贴图学会它

**Git LFS 是 Git Large File Storage 的缩写，意思是 Git 大文件存储。** 它让 Git 在提交里记录一张很小的“指针”，把大文件内容交给专门的存储服务。你照常打开 UE、修改素材、提交和推送，Git LFS 负责在背后传输大文件。

**你这台电脑已经安装了 Git LFS 3.6.0。** 现在缺的是告诉 Git 哪些文件要交给它，以及处理已经提交过的大文件。可以先做 [4 KiB 小实验](#practice)，再看 [你的 Nexus 项目](#nexus) 和 [以后每天怎么用](#daily)。

## 1. 先看你自己的一张贴图

上次推送失败的文件里有这一张。

```text
code/Nexus/Content/Downtown_West/Textures/Decals/T_grunge_decal_a_normal.uasset
```

它在电脑上占 **115,438,247 字节，约 110.09 MiB**。UE 需要完整的贴图数据才能打开它。假如把这张图交给 LFS，下面三个位置分别有什么？

| 去哪里看 | 里面是什么 |
| --- | --- |
| 电脑上项目的 `Content` 目录 | 正常取回后，仍是 110.09 MiB 的完整 `.uasset`。UE 读这里 |
| Git 提交记录里的同一路径 | 一份大约 130 字节的文本，写着这个版本的文件标识和大小 |
| GitHub 的 LFS 存储 | 推送成功后，保存那份完整的贴图数据。下载时按指针中的标识找回来 |

我用本机的 `git lfs pointer` 只读预览了这张图会生成的指针。它只有三行。

```text
version https://git-lfs.github.com/spec/v1
oid sha256:4bbf775c88ceb4478e55cf77cd1d682b41c127e200ee54dcbfacf2d24fd01968
size 115438247
```

- `version` 表示指针遵循的格式。这里的网址描述格式，点它不能下载你的贴图。
- `oid` 是根据文件内容算出来的标识。即使文件名没变，保存了不同内容就会得到不同标识，旧提交还能指向旧版素材。
- `size` 写的是原始贴图的字节数。指针本身要小得多。

**110 MiB 去哪了？** 在你电脑上，工作目录有供 UE 使用的完整文件，Git LFS 通常还会在 `.git/lfs/objects` 里留一份本地缓存。推送时还得把完整内容传给远端。LFS 解决的是大文件怎么存、怎么传、怎么对应历史版本，依然会占用磁盘、带宽和远端空间。

### 点提交、推送、下载时，它分别做了什么？

```text
你在 UE 保存了贴图
        ↓ git add   读取 .gitattributes，发现这类文件交给 LFS
本地 LFS 缓存保存完整内容，Git 暂存区拿到指针
        ↓ git commit
本地提交记录了指针。到这里，GitHub 还没有收到任何新内容
        ↓ git push
LFS 的推送前钩子先上传缺少的大文件，Git 再推送包含指针的提交
        ↓ 换一台已安装并配置 LFS 的电脑，正常克隆或拉取
Git 取得这一版指针，LFS 按标识取回完整文件，UE 就能打开了
```

“钩子”就是 Git 在某个时机自动运行的一小段程序。正常配置好以后，日常推送用原来的 `git push` 就行。GitHub 的[指针示例及存储方式](https://docs.github.com/en/repositories/working-with-files/managing-large-files/about-git-large-file-storage)也可以对照着看。

## 2. 安装、启用、指定文件，分成三步理解

| 你想问什么 | 命令 | 会发生什么 |
| --- | --- | --- |
| 电脑上有没有 LFS 程序？ | `git lfs version` | 打印版本，说明程序能运行 |
| 怎么让这个仓库用上它？ | `git lfs install --local` | 在当前仓库配置文件转换方式，并安装推送前钩子，已有钩子冲突时先检查 |
| 怎么告诉 Git 哪些文件归 LFS 管？ | `git lfs track "*.uasset"` | 把匹配规则写进当前目录的 `.gitattributes` 文件 |

你可以把 `.gitattributes` 看成一份**跟项目一起提交的文件处理规则**。例如在仓库根目录设置下面这两条规则，子目录里的同类文件也会匹配。

```gitattributes
*.uasset filter=lfs diff=lfs merge=lfs -text
*.umap filter=lfs diff=lfs merge=lfs -text
```

`*.uasset` 表示文件名以 `.uasset` 结尾。`filter=lfs` 告诉 Git 在暂存和取出文件时调用 LFS。`-text` 让 Git 不对这些二进制文件做文本换行转换。这里展示的是规则文件内容，终端里用 `git lfs track` 生成即可。

| 放在哪里 | 实际含义 |
| --- | --- |
| `.gitignore` 里写 `*.uasset` | 让 Git 默认忽略尚未跟踪的这类文件，其他人也拿不到这些未提交的素材 |
| `.gitattributes` 里设为 `filter=lfs` | 仍然对素材做版本管理，完整数据走 LFS，提交里存指针 |

只安装程序不会自动挑出所有大于 100 MiB 的文件。规则按你指定的路径或类型匹配，哪怕只有 4 KiB 也可以走 LFS。设置完规则要把 `.gitattributes` 一起提交，其他电脑才知道该怎么处理。见 [GitHub 的跟踪规则说明](https://docs.github.com/en/repositories/working-with-files/managing-large-files/configuring-git-large-file-storage)。

<a id="practice"></a>

## 3. 先做一次小实验，亲眼看同一个文件的两种大小

这段 PowerShell 会在 Windows 临时目录里建一个独立小仓库，不需要 GitHub，不会在 Nexus 里创建提交。用一个假的 `stone.bin` 练手，不会读取或修改 UE 素材。下面几段在同一个终端按顺序运行。

### 第一步，建立练习目录

```powershell
$demo = Join-Path $env:TEMP ("LFS-Demo-" + [guid]::NewGuid().ToString("N"))
git init -b main "$demo"
Set-Location -LiteralPath $demo
git rev-parse --show-toplevel
git lfs install --local
```

`$demo` 保存刚生成的路径。`git rev-parse` 打印出来的路径应该包含 `LFS-Demo-`。如果终端还在 `game_design`，先停下来检查目录。

### 第二步，告诉它管理 bin 文件，再创建一个 4 KiB 文件

```powershell
git lfs track "*.bin"
Get-Content -LiteralPath .gitattributes
[IO.File]::WriteAllBytes((Join-Path $PWD 'stone.bin'), [byte[]]::new(4096))
git add -- .gitattributes stone.bin
git lfs status
```

`WriteAllBytes` 这一行只用来生成 4,096 字节的测试数据。真正做项目时，保存贴图或模型的步骤由 UE 完成。`git add` 后，预期 `.gitattributes` 旁边显示 `Git`，`stone.bin` 旁边显示 `LFS`。

### 第三步，量一次，再提交

```powershell
(Get-Item -LiteralPath .\stone.bin).Length
git cat-file -s :stone.bin
git commit -m "用一个小文件学习 Git LFS"
git lfs ls-files
git show HEAD:stone.bin
```

| 看到的结果 | 为什么 |
| --- | --- |
| `4096` | 第一行询问 Windows，磁盘上的文件有多大 |
| `129` | 第二行询问 Git，暂存区里这份内容有多大。`:stone.bin` 前面的冒号表示查看暂存区 |
| `ad7facb258 * stone.bin` | 这个版本已由 LFS 管理，星号表示完整对象可用 |
| 三行文本，最后是 `size 4096` | `HEAD:stone.bin` 指向刚提交的版本，里面存了指针 |

本机用同样的 4 KiB 样例验证过，还额外推送到一个只在本机的测试仓库，再从另一份副本执行 `git lfs pull`。文件从 129 字节的指针恢复到 4,096 字节，取回文件与原始文件的 SHA-256 一致。

**只在这个小实验里用 `git show` 查看文件内容。** 真实项目里如果还没确认大文件已经转成指针，先用 `git cat-file -s` 看大小，避免把二进制贴图打到终端里。

<a id="nexus"></a>

## 4. 回到你的 Nexus，这次该怎么选？

先把 PowerShell 切回真正的 Git 仓库根目录。下面都是查看命令。

```powershell
Set-Location -LiteralPath 'E:\ue5\game_design'
$asset = 'code/Nexus/Content/Downtown_West/Textures/Decals/T_grunge_decal_a_normal.uasset'
git status -sb
git lfs version
git check-attr filter -- "$asset"
git cat-file -s "HEAD:$asset"
```

写这篇时，最后两条命令分别返回 `filter: unspecified` 和 `115438247`。第一项说明这张图当前没有匹配到 LFS 过滤规则，第二项说明当前提交直接保存了完整的贴图。正常转换后再检查，应分别看到 `filter: lfs` 和约 `134` 字节。

### 决定什么值得放进 LFS

| 项目里的文件 | 建议 |
| --- | --- |
| `.cpp`、`.h`、`.cs`、`.ini`、`.md` | 用普通 Git，方便直接看每次修改了哪些行 |
| 必须随项目交付的大贴图、模型、关卡 | 考虑用 LFS，先确定协作者需要哪些资源、仓库允许存哪些资源 |
| 能重新下载的整套环境素材 | 只备份学习代码时，可以先把它们留在本机。若关卡用到了它们，需记录来源、版本和放置目录，否则换电脑后可能缺资源 |
| `Intermediate`、`Saved`、`DerivedDataCache` 等生成目录 | 通常交给 `.gitignore`，无需用 LFS 备份 |

**先看额度再决定是否整包上传。** `Downtown_West` 的 1,252 个文件合计 11,810,016,165 字节，约 **11.00 GiB**。按 [GitHub LFS 用量与计费说明](https://docs.github.com/en/billing/concepts/product-billing/git-lfs)，GitHub Free 和 Pro 各自包含 10 GiB 的 LFS 存储和 10 GiB 的下载流量。如果仓库所有者使用其中一个套餐，即使此前完全没用过，整包也已经超出包含的存储额度。具体能否继续上传、是否会产生费用，取决于仓库所有者的套餐、已有用量和预算设置。

素材以后还会更新。比如一份 110 MiB 的贴图，改动后又上传了一份内容不同、大小相近的新版本，两份版本的存储用量可能接近 220 MiB。只把工作目录里的旧文件删掉，也不会自动释放远端历史版本占用。

### 新项目和你现在的项目，操作顺序有一点不同

**新项目，还没提交过素材。** 假设你希望整个新仓库的 `.uasset` 和 `.umap` 都由 LFS 管理，可以先在那个仓库的根目录运行以下命令，再导入素材。

```powershell
git lfs install --local
git lfs track "*.uasset"
git lfs track "*.umap"
git add -- .gitattributes
git commit -m "让 Git LFS 管理 UE 资产和地图"
```

如果只想管一个文件夹，可用一条 `git lfs track "code/Nexus/Content/Downtown_West/**"` 来代替两条扩展名规则。`**` 表示这个目录下各层的文件，路径从仓库根目录算起。全仓库规则和单目录规则按需要选一种。

**你现在的项目，素材已经在 `f7557dc` 里。** 这时只加规则再提交一次，旧提交依然带着大文件。推送新提交时 Git 仍然要把缺少的旧提交一并送过去。下面是上次排障笔记里两条路径的区别。

| 你的目的 | 具体怎么做 |
| --- | --- |
| 先把学习代码和笔记发到 GitHub | 读 [上一篇的方案 A](./01_Git本地已提交但推送失败_HTTP500与UE大文件.md#code)。从远端已有版本取回代码和笔记，用独立分支发布，暂时不用 LFS |
| 确认有额度，整套素材也要上传 | 读 [上一篇的方案 B](./01_Git本地已提交但推送失败_HTTP500与UE大文件.md#lfs)。保留原来的 `main`，在新分支上把那次尚未推送的提交换成含 LFS 指针的版本 |

方案 B 里最容易看不懂的是这三步。

1. `git lfs track` 写规则，告诉 Git 今后哪些文件需要转换。
2. `git add --renormalize` 让已经跟踪的文件按新规则重新进入暂存区。这时暂存区才有了指针。
3. `git commit --amend` 用新的暂存内容替换当前分支的最后一次提交。上次是因为超限文件只出现在唯一一个未推送的提交里，才可以在**新分支**这样处理。不要把它当成每天使用的命令。

如果已经积累了多个包含大文件的提交，只重做最后一个就不够了。要先核对历史范围，再参考 GitHub 的[旧文件迁移说明](https://docs.github.com/en/repositories/working-with-files/managing-large-files/moving-a-file-in-your-repository-to-git-large-file-storage)。

<a id="daily"></a>

## 5. 配好以后，每天还要敲这些命令吗？

只要规则没变，日常操作仍然是**保存 → 暂存 → 提交 → 推送**。下面假设你已完成素材转换，正在使用已设置上游的发布分支，并且刚刚在 UE 修改了这张贴图。

```powershell
Set-Location -LiteralPath 'E:\ue5\game_design'
$asset = 'code/Nexus/Content/Downtown_West/Textures/Decals/T_grunge_decal_a_normal.uasset'
git status -sb
git add -- "$asset"
git lfs status
git commit -m "调整地面贴图"
git push
```

- 在编辑器的「源代码管理」面板里，也可以选中贴图暂存，写提交说明，再推送。先确认当前分支是准备发布的分支。完成上次的方案 B 后，它叫 `publish-ue-lfs`，旧 `main` 仍保留原来的大提交。
- `git lfs status` 用来检查哪些 LFS 文件要提交或上传。`git lfs ls-files` 用来查看哪些文件已经受 LFS 管理。
- 不必每次导入素材都执行 `install` 和 `track`。只有新增文件类型或希望更改追踪范围时，才需要改规则并再次提交 `.gitattributes`。

### 换电脑后，怎么把素材拿回来？

在新电脑先按 [GitHub 的安装说明](https://docs.github.com/en/repositories/working-with-files/managing-large-files/installing-git-large-file-storage) 装好 Git LFS，运行一次 `git lfs install` 完成当前用户的初始化，然后正常克隆仓库并切到存放素材的分支。正常情况下，检出时会自动还原完整文件。

如果 UE 打不开贴图，发现文件只有一百多字节，先别覆盖它。在克隆好的仓库中切到正确分支，执行下面两行。

```powershell
git lfs pull
git lfs ls-files | Select-Object -First 10
```

`git lfs pull` 按当前检出的版本取回 LFS 内容。列表中 `*` 表示完整对象可用，`-` 表示指针。如果下载仍失败，检查仓库访问权限、远端对象是否已上传，以及仓库所有者的 LFS 用量。

**最后用一个问题自测。** 你新增了一张 200 MiB 贴图，`git lfs version` 能打印版本号，能直接确定这张图会走 LFS 吗？

还不能。先用 `git check-attr filter -- 文件路径` 看它是否匹配 `lfs`。暂存后，再用 `git lfs status` 看实际被暂存的内容。一个检查规则，一个检查结果。
