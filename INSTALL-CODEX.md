# 给 Codex 的安装说明：TrafficMonitor + 独立 Codex 插件

这是在其他 Windows 电脑上安装这两个 fork 的执行说明。默认目标是 x64 标准版宿主、独立 Codex 插件，以及本仓库的首选配置。请实际执行安装和检查；不要只向用户复述步骤。

## 仓库和职责

两个仓库都使用 `codex/codex-usage-plugin` 分支，不要使用上游默认分支代替。

- 宿主：`https://github.com/wang-yichun/TrafficMonitor.git`
- 插件：`https://github.com/wang-yichun/TrafficMonitorPlugins.git`
- 插件唯一源码：插件仓库的 `Plugins/CodexUsage`。不要在宿主仓库恢复一份插件镜像。
- 宿主的 `config-presets/preferred` 是用户选定的安装后配置，包含便携模式和 `CodexUsageQuota9` 显示项。
- 宿主的 `InstallFromRepos.ps1` 会分别构建宿主和插件，自动把独立插件 DLL 安装到宿主安装目录的 `plugins` 下。
- 插件构建还生成 `bin/x64/Release/calendar/*.txt`；安装脚本自动复制到 `plugins/calendar`，只补充缺少的年份，不覆盖用户编辑过的年度表。2026 年已包含官方放假及补班数据；2027 年暂不提供预测表。

默认克隆到同一父目录，优先使用 `D:\Projects`。没有 D 盘时使用 `%USERPROFILE%\Projects`。默认直接在宿主仓库根目录运行：`D:\Projects\TrafficMonitor`，无 D 盘时为 `%USERPROFILE%\Projects\TrafficMonitor`。运行 EXE、DLL、配置和运行资源与源码同目录；宿主源码和构建输出仍位于各自子目录。安装脚本默认使用 `$PSScriptRoot`，无需指定 `-InstallDirectory`。

## 安装前检查

1. 确认 Windows x64、Git、Windows PowerShell 5.1 可用。此脚本暂不处理 x86/ARM64 原生安装。
2. 检查 Visual Studio 2022 或 Build Tools：C++ 桌面开发、MSVC v143 x86/x64、对应 MFC/ATL、Windows SDK。标准版还需要 .NET Framework 4.7.2 targeting pack（项目的 `TargetFrameworkVersion` 是 `v4.7.2`）。用 Visual Studio Installer 补齐缺失组件；不要因缺 SDK 随意修改项目工具集或目标框架。
3. 安装/修复与 x64 对应的 Visual C++ 运行库；宿主使用动态 MFC。标准版运行需要管理员权限和 .NET Framework 4.7.2 或兼容的新版本。Lite 可通过 `-Edition Lite` 安装，不提供温度监控。
4. 标准版硬件监控使用 LibreHardwareMonitor 0.9.6，不再携带旧版 WinRing0。若需读取 CPU/主板低层传感器，首次安装时添加 `-InstallPawnIO`，安装脚本会验证随仓库提供的 PawnIO 2.2.0 官方签名和 SHA-256，并执行一次性系统驱动安装；后续检测到 2.2.0 后会跳过。Lite 版无需 PawnIO。
5. 如果已有 TrafficMonitor，检查当前进程、安装目录、便携模式、AppData 配置和开机启动项。优先在原安装目录更新，保留历史数据和无关插件。不要另建一份默认配置让用户误以为原配置丢失。
6. 检查两个 Git 工作区。已有目录先确认远程 URL 和分支，保留未提交修改，正常 fetch 后按实际状态更新；不要 reset、强制 checkout、clean 或强制推送。

## 首次获取源码

下面以 D 盘为例；运行前替换为该电脑实际选定的目录。已有仓库不要重复 clone。

```powershell
New-Item -ItemType Directory -Path D:\Projects -Force | Out-Null
git clone --branch codex/codex-usage-plugin https://github.com/wang-yichun/TrafficMonitor.git D:\Projects\TrafficMonitor
git clone --branch codex/codex-usage-plugin https://github.com/wang-yichun/TrafficMonitorPlugins.git D:\Projects\TrafficMonitorPlugins
```

## 自动构建和安装

先只检查路径和构建工具。下面命令以 D 盘为例；无 D 盘时把两个仓库路径改为 `%USERPROFILE%\Projects` 下的对应路径：

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File D:\Projects\TrafficMonitor\InstallFromRepos.ps1 -PluginRepository D:\Projects\TrafficMonitorPlugins -ValidateOnly
```

首次安装并明确应用用户的首选配置：

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File D:\Projects\TrafficMonitor\InstallFromRepos.ps1 -PluginRepository D:\Projects\TrafficMonitorPlugins -ApplyPreferredSettings -InstallPawnIO
```

参数说明：

- `-Edition Standard`：默认；构建宿主 `Release | x64`。
- `-Edition Lite`：构建宿主 `Release (lite) | x64`。
- 插件始终独立构建 `Release | x64`。
- `-ApplyPreferredSettings`：备份后覆盖安装目录的两个 INI 文件，应用仓库配置。
- `-InstallPawnIO`：仅用于标准版，安装随仓库固定的 PawnIO 2.2.0 官方签名驱动；只在首次缺少该驱动或版本过旧时执行，不会每次更新都重装。
- 升级时通常省略 `-ApplyPreferredSettings`，保留安装目录的现有配置。新安装目录没有两个 INI 时自动采用首选配置。若旧配置使用 AppData，继续保留该模式，未经用户要求不要强行切换。
- `-SkipBuild`：只在确认本机两个对应构建产物已存在且最新时使用，不要把其他架构或其他电脑的产物混入。
- `-SkipStart`：安装后暂不启动，便于静态检查。
- `-ValidateOnly`：检查前置条件，不构建、不复制、不关闭进程、不启动宿主。

脚本先构建两个仓库，成功后向当前 TrafficMonitor 主窗口发送 `WM_CLOSE`，等待正常保存配置并退出。默认目标是宿主仓库根目录；若宿主已提权，安装脚本也要在管理员 PowerShell 中运行；遇到拒绝访问时不要强杀，以免丢失设置和历史。若源码目录的旧构建宿主正在运行导致链接器锁文件，先正常退出它再构建。

默认安装到宿主仓库根目录时，脚本只备份根目录的 EXE、DLL、INI、`history*.dat*`、`TrafficMonitor.VisualElementsManifest.xml`，以及 `language`、`skins`、`Logo`、`plugins` 运行目录，保存到 `%LOCALAPPDATA%\TrafficMonitor-install-backups\时间戳`；`config-presets` 和源码不会进入这份备份。显式指定其他安装目录时仍执行原有整目录备份。更新采用合并复制，不覆盖流量历史，不删除其他插件；同时移除旧 LibreHardwareMonitor 遗留的 `TrafficMonitor.sys`。独立插件会自动复制，并核对 SHA256。语言和内置皮肤来自宿主仓库；标准版同时复制 LibreHardwareMonitor 0.9.6 及所需依赖 DLL。新安装使用便携模式后，`config.ini`、`global_cfg.ini` 与 EXE 同目录。

## 必须完成的验收

1. 检查构建退出码，并运行两个仓库的 `git diff --check`。不要把预先存在的修改当成本次安装改动。
2. 核对插件仓库 `bin\x64\Release\CodexUsage.dll` 与安装目录 `plugins\CodexUsage.dll` 的 SHA256 完全一致。
3. 启动后确认只运行一份 TrafficMonitor，实际进程路径是选定安装目录。管理员进程查不到路径时，用管理员终端确认，不要只根据进程名宣布成功。
4. 在插件管理器确认 Codex 插件加载成功，任务栏显示 `CodexUsageQuota9`，点击可查看详情。“合计”应含原始数值和“亿”换算。
5. 用当前电脑登录 Codex。插件读取该用户 `%CODEX_HOME%\auth.json`，未设置时读取 `%USERPROFILE%\.codex\auth.json`。不要复制另一台电脑的登录凭据，不要打印、提交或保存访问令牌。
6. 没有当天 Token 事件时为 0 是合理结果；执行一次真实 Codex 任务、等待插件刷新后再核验。配额网络请求失败与本地 Token 读取是不同问题，应分别检查。
7. 字体、网卡、硬盘和屏幕尺寸可能不同；保留首选样式，按新电脑情况调整硬件/位置。首选配置中的网卡是自动选择模式。
8. 不自动改开机启动。用户需要时再把启动任务或快捷方式指向 `D:\Projects\TrafficMonitor\TrafficMonitor.exe`（无 D 盘时使用 `%USERPROFILE%\Projects\TrafficMonitor\TrafficMonitor.exe`），避免旧版本仍从其他目录启动。

构建和哈希检查不等同于真实任务栏、弹窗或新电脑干净安装验收。最后报告已完成项和仍需用户交互的项目，不要声称未做过的 UI 检查已通过。

## 任务栏顺序与三行显示

2026-12-18（Windows x64）。首次加载旧配置或在「显示设置」里恢复默认顺序时，宿主将七个监控项按 Codex quota、WorkBuddyCN、MiniMaxCodeCN、TraeCN、Qoder、QoderCN、WorkBuddy 排列，保留其他项目的位置和勾选。常规更新保留 `config.ini`。宿主按 `[task_bar]` 的 `item_order_keys` 恢复后续手动排序，同时写入旧版数字 `item_order`。暂时缺少的插件仍保留排序位置。

右键任务栏监控 → 显示设置 → 每列三行（`three_rows`）。勾选后关闭「水平排列」，取消后恢复两行。横向任务栏每列最多排三个普通项目，Codex 独占一列并居中。三行列最高 42 DIP，上下各预留约 3 DIP，空间不足时回退两行。新配置默认两行，本机已启用三行。AIUsage 按行高调整文字，保留 2 DIP 进度条。

本机 Release x64 构建、备份部署及宿主 SHA256 核对通过。两次启动确认加载 CodexUsage 和 AIUsage，顺序及勾选保留。144 DPI 实测任务栏高 72 px，监控高 63 px，上下留白 4 / 5 px，实际画面确认三行顺序。96 / 120 / 144 / 192 DPI 布局与 GDI 绘制测试通过，其他 DPI 未做真机验收。可在 VS 开发者命令行用 `cl /EHsc /std:c++17 tests\TaskbarColumnsTests.cpp` 编译并运行布局和排序测试。

## 后续更新与回滚

2026-12-10（Windows）：重启脚本提权后只等待 PowerShell 子脚本退出，避免把常驻的 TrafficMonitor 进程也纳入等待。主窗口仍遵循安装目录 `config.ini` 的 `hide_main_window` 设置。

更新两个仓库后，再运行同一安装命令，通常不带 `-ApplyPreferredSettings`。`RestartTrafficMonitor.cmd` 默认启动宿主仓库根目录的 `TrafficMonitor.exe`，并安装相邻插件仓库最新编译的 DLL；它不启动 `Bin\x64\Release` 中的构建副本。独立指定目录的更新使用 `InstallFromRepos.ps1` 的 `-InstallDirectory` 参数。

回滚前正常退出宿主，把相应备份中的旧 EXE、依赖 DLL、Codex 插件和配置恢复到安装目录，再启动。保留更新期间产生的流量历史，除非用户明确要求回滚历史数据。

## 下次可以直接交给 Codex 的提示

“请读取 TrafficMonitor 仓库的 INSTALL-CODEX.md，在这台 Windows 电脑上从两个 fork 的 codex/codex-usage-plugin 分支安装宿主和独立 Codex 插件，使用首选配置。保留已有配置和流量历史的备份，自动构建、安装插件并验收实际进程路径与 DLL 哈希。”

2026-12-18：非水平任务栏布局中，上传、下载和总速度按 C/M/G 内置项目的最大预估宽度分配。内置项目文字超出各自区域时独立缩小字体，插件继续自行绘制。Windows x64 Release 构建通过，实际任务栏显示需观察。
