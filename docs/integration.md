# 整合台账（Integration Registry）

本文件记录「来源客户端功能 → 底座（BestClient）实现」的整合进度与验收状态。
项目结构与来源客户端约定见 [AGENTS.md](../AGENTS.md)。

## 状态图例

| 状态 | 含义 |
| --- | --- |
| 待评估 | 尚未做来源定位/移植评估 |
| 已评估 | 已有来源定位、改动点与风险清单，等待排期 |
| 移植中 | 有 owner 正在实现 |
| 待实机 | 已实现并本地构建，等待 verifier 复核 |
| 待实机 | verifier 已 PASS，等待用户实机验证 |
| 已完成 | 构建、verifier、实机验证全部通过 |
| 阻塞 | 有明确 blocker（记录在备注） |

> 所有 Ranbi 功能默认关闭（默认 0），关闭时与底座 BestClient 行为一致；
> 高风险功能（自动换肤 / 全图玩家 / 记分板改名 / AI）另带 UI 风险提示与二次确认。

> 独立 verifier 状态（2026-11-11）：task-3/task-6/task-7/task-8/task-9/task-10 均已完成；
> 最终 HEAD `583bb7f` 复验 **PASS**（全新 clean build 441/441、388/388 tests、
> clang-format 20、config/languages 幂等、F1 AI 接线与 F2 语言幂等均已修复）。
> 以上功能状态为「待实机」，等待用户实机验证后更新为「已完成」。
>
> 新增（2026-11-11，task-15）：DeepSeek 翻译 / 复读 / 武器辅助线 / 锁定地图完成名称
> 已由独立 verifier PASS（clean build 443/443、388 tests、style/languages 幂等、
> README 与实现一致），进入用户实机验证。


## 功能登记

| 功能 | 来源（客户端 / 位置） | 底座目标位置 | 状态 | 负责人 | 备注（commit） |
| --- | --- | --- | --- | --- | --- |
| UI/品牌改造：自动更新移除、主菜单按钮清理、启动页四行版本、Ranbi 顶级设置页签框架 | 本项目需求 | `menus_start.cpp`、`menus_bestclient.cpp`、`settings_nav.*`、`components/ranbi/menus_ranbi.cpp` 等 | 待实机 | ui-porter | `9d04017`；verifier PASS（task-6） |
| Info 恢复原样 + 新增顶级 IntegratedClient 设置页签 | 用户修正 | `bestclient/menus_bestclient.cpp`、`settings_nav.*`、`components/integratedclient/menus_integratedclient.cpp` | 待实机 | ui-porter | `3ea5625`；verifier PASS（task-8） |
| Ranbi 批次 0：`RANBI`/`RANBIWEAPONS` 配置域、60 个 `rc_*`、`RCLocalize` | RanbiClient 1.0.2 / `config_variables_ranbi.h`、`config_domains.h` | `src/engine/shared/config_variables_ranbi.h` 等 | 待实机 | ranbi-porter | `64bd03a` |
| Ranbi 批次 1：分身切换修复（`rc_hammer_fix` / `rc_cursor_copy`） | RanbiClient / `controls.cpp`、`gameclient.cpp` | `components/controls.cpp`、`gameclient.cpp` | 待实机 | ranbi-porter | `64bd03a`；默认关闭 |
| Ranbi 批次 2：表情/辅助线滞后渲染 | RanbiClient / `render_proxy.cpp`、`players.cpp`、`nameplates.cpp` | `components/ranbi/render_proxy.*` 等 | 待实机 | ranbi-porter | `2848a6a`；与来源有意差异 D1 已记录 |
| Ranbi 批次 3：武器角度标记 + 最近武器 | RanbiClient / `weapons.cpp` | `components/ranbi/weapons.*` | 待实机 | ranbi-porter | `c5a517e`；`RANBIWEAPONS` 保存回调 |
| Ranbi 批次 4：Nameplates 扩展 + matched 高亮 | RanbiClient / `nameplates.cpp`、`bestclient/show_points.*` | `components/nameplates.cpp`、`bestclient/show_points.*` | 待实机 | ranbi-porter | `7b23bc5`；分数复用底座 CShowPoints |
| Ranbi 批次 5：Ranbi 设置页 GUI 内容填充 | RanbiClient / `menus_ranbi.cpp` | `components/ranbi/menus_ranbi.cpp`、`settings_search_catalog.inl` | 待实机 | ranbi-porter | `486f94a`；含 35 条搜索登记 |
| Ranbi 批次 6：聊天历史去重/聊天分数/旁观皮肤名/三格水提示 | RanbiClient / `chat.cpp`、`hud.cpp` | `components/chat.cpp`、`hud.cpp` 等 | 待实机 | ranbi-porter | `213a3cd`；三格水为独立实现 |
| Ranbi 批次 7：高风险功能（自动换肤/全图玩家/记分板改名） | RanbiClient / `gameclient.cpp`、`scoreboard.cpp` | `gameclient.cpp`、`scoreboard.cpp` | 待实机 | ranbi-porter | `57f1ffb`；默认关闭 + 风险提示 + 二次确认 |
| Ranbi 批次 8：AI 自动回复（默认关闭） | RanbiClient / `ai_client.cpp` | `components/ranbi/ai_client.*`、`RANBI_TAB_AI` | 待实机 | ranbi-porter | `0593901`；Token 明文/隐私/规则警告；仅建议测试服务器验证 |
| R3：`CShowPoints` 并发获取加速 + 并发上限输入框（**已于 task-47 移除**） | RanbiClient `points.cpp` 思路 + 用户需求 | `bestclient/show_points.*`、`menus_bestclient.cpp` | 已回退 | ranbi-porter | `7aa938a` 已由 `d6cd3f4` 回退：并发配置/GUI 删除，恢复 `MAX_CONCURRENT=3` |
| Ranbi 分数获取替换（BC 计分板/nameplate/chat，所有服务器 ddnet.org 数据） | RanbiClient 1.0.2 `points.{h,cpp}` | `components/ranbi/points.*`、`bestclient/show_points.*`、`menus_ranbi.cpp` | 待实机 | ranbi-porter | `d6cd3f4`；`rc_replace_bc_points` 默认 0；开关开启时所有服务器（含 EGO/Legit）走 Ranbi/DDNet 取数；verifier task-49（docs 修复后复验） |
| Fast Practice 开关残留真实 fire 修复（底座 BestClient 问题） | 用户实机/A-B 结论 | `components/bestclient/fast_practice.cpp/.h`、`controls.cpp` | 待实机 | ranbi-porter | `3d30063`；发送层 fire guard/even 状态同步/菜单吞 fire；verifier PASS（task-48） |
| 本地 GitHub Actions 复刻（Linux + Windows） | CI 配额问题 | `scripts/ci-local/` | 已完成 | ci-validator | `35b042c`；act + catthehacker/扩展 runner，Linux/Windows PASS |
| DeepSeek 翻译后端（OpenAI 兼容 /chat/completions + Model 设置） | 本项目新功能 | `bestclient/translate.*`、`chat.cpp`、`config_variables_tclient.h` | 待实机 | translate-porter | `7b93601`；默认后端仍为 google |
| 复读上一个玩家（快捷键 + Ranbi GUI） | 本项目新功能 | `components/ranbi/ranbi_repeat.*`、`menus_ranbi.cpp` | 待实机 | ranbi-porter | `6b2d953`；无消息静默 no-op，同频道复读 |
| 武器辅助线（真实 CLaser/CProjectile 物理、复用原版发射后渲染） | 本项目新功能 | `components/ranbi/ranbi_aim_lines.*`、`components/items.cpp/.h`、`menus_ranbi.cpp` | 待实机 | ranbi-porter | `6b2d953` → `c164e20`/`3ce2b8c`/`b7429fd`/`d672604`；移除自定义样式；激光/霰弹复用 `CItems::RenderLaser`、榴弹/vanilla 霰弹复用原版投射物尾迹；预览宽度 0.5×；verifier PASS（task-19/22/24/30/37/41/44） |
| Fast Practice 虚影坐标（HUD Position/Speed/Angle + TClient statusbar） | 本项目新功能 | `hud.cpp`、`components/tclient/statusbar.cpp`、`config_variables_ranbi.h`、`menus_ranbi.cpp` | 待实机 | ranbi-porter + ui-porter | `475a7b2`/`94d6e35`；`rc_fast_practice_ghost_coords` 默认 0；verifier PASS（task-20/35/40） |
| Fast Practice 恢复 BC 原始实现（修复开关瞬间误攻击） | 用户 A/B 结论 | `components/bestclient/fast_practice.cpp/.h`、`controls.cpp` | 待实机 | ranbi-porter | `1a7be78` + `85a06fa`；移除自定义诊断/fire guard；verifier PASS（task-42/43） |
| BC 客户端标识“只接收不发送”用户开关 + ClientVer 中性化 | 用户需求 | `clientindicator/`、`client.cpp/.h`、`gameclient.cpp`、`menus_bestclient.cpp`、`config_variables_bestclient.h` | 待实机 | browser-porter + ui-porter | `38ea0c4`/`2b3a4c3`/`ce844ce`/`c54fa70`；`bc_send_client_identity` 默认 0，关闭时 BC 服务器功能不可用（GUI 警告）；verifier PASS（task-29/42） |
| 锁定官方服务器列表地图完成名称（ID 查询） | 本项目新功能 | `engine/client/client.cpp/.h`、`menus_ranbi.cpp` | 待实机 | browser-porter + ranbi-porter | `6b2d953`；`rc_lock_finished_name*`，依赖 `br_indicate_finished` |
| DDFile Viewer：游戏内回放查看器（Esc → Viewer、0.6 游戏内 Demos、Local / DDNet Watch / DDFile 来源） | DDFile Viewer 0.1.37 / BestClient 预览分支 `f6ac1475b` | `src/game/client/components/ddfile_viewer.*`、`components/viewer/official_catalog.*`、`components/menus*.cpp`、`engine/client/client.*`、`engine/http.*` 等 | 待实机 | viewer-porter + lead | 本次集成；保留 IntegratedClient 自动更新、Ranbi、Nameplates Y；独立 verifier（task-134）PASS，等用户实机 |

## 整合批次

- **批次 0（基础设施）**：Ranbi 配置域/配置变量、`RCLocalize`、翻译并入 `data/languages`、构建登记 — `64bd03a`。
- **批次 1（分身切换修复）**：`rc_hammer_fix` + `rc_cursor_copy` — `64bd03a`。
- **批次 2（渲染）**：表情/辅助线滞后渲染 — `2848a6a`。
- **批次 3（武器）**：武器角度标记 + 最近武器 — `c5a517e`。
- **批次 4（Nameplates）**：分数/完成/状态/范围隐藏 + matched 高亮 — `7b23bc5`。
- **批次 5（Ranbi GUI）**：设置页内容 + 搜索登记 + 中文翻译 — `486f94a`。
- **批次 6（聊天/HUD）**：历史去重、聊天分数、旁观皮肤名、三格水提示 — `213a3cd`。
- **批次 7（高风险，默认关闭）**：自动换肤、全图玩家、记分板改名 — `57f1ffb`。
- **批次 8（AI，默认关闭）**：AI 自动回复 + `RANBI_TAB_AI` — `0593901`。
- **R3（分数并发，已回退）**：并发加速 — `7aa938a`；由 `d6cd3f4` 移除，恢复 BC 原并发 3。
- **Ranbi 分数替换（task-47）**：移植 Ranbi `CPoints`，`rc_replace_bc_points` 默认关闭；开启后 BC 计分板/nameplate/chat 在所有服务器使用 ddnet.org 分数 — `d6cd3f4`。
- **Fast Practice 发送层 fire 修复（task-46/48）**：开关练习不再残留真实 fire 攻击 — `3d30063`。

- **按键管理 / Bind Manager（task-36~50）**：RanbiClient GUI 新增按键管理页；配置/条目、初始化命令、命令循环、每条命令调色、启用开关、拖拽排序、配置新建/删除/重命名、Windows 原生 zip 导入导出；进服/手动 Load 只执行初始化并安装绑定，第一次按键执行命令1；单命令直接 bind，多命令 exec 循环。

- **AI 页增强（task-51~70）**：回复末尾追加内容开关（每条消息）、最多 3 条/每条最大字符、超限反馈 AI 重写、`ranbi/knowledge/required.md` 必读与按需 `.md`、系统提示词 1024 字符/多行持久化、删除最小句长设置。
- **DDFile Viewer（task-132~134）**：从 `ddfile/ddfile-viewer` 的 BestClient 预览分支（0.1.37，`f6ac1475b`）按文件三方合并集成游戏内回放查看器。保留本地自动更新器、版本与 Ranbi 功能，排除上游预览打包/品牌/DDFile updater 改动；新增 1 个配置域、4 个配置变量，并同步简繁中文文案。
- 来源分析报告：`_work/ranbi-inventory/report.md`（本地工作区，778 行）。
- 各批次移植报告：`_work/ranbi/batch*/report.md`（本地工作区）。

## DDFile Viewer 集成说明

### 提供的功能

- **Esc → Viewer**：在 0.6 连接中观看当前地图的玩家录制，无需离开服务器；回放查找当前 tee 或相机位置附近的画面，关闭后回到原服务器会话。
- **三类回放来源**：Local（本地录制、`demos/auto/viewer`）、DDNet Watch（公共回放）、DDFile（玩家上传回放，需要浏览器授权登录）。可在 **Settings → DDNet → Demo** 中分别关闭 DDNet / DDFile 在线来源。
- **游戏内回放**：0.6 连接及主菜单的 **Esc → Demos** 使用同一游戏内播放器；支持左右键切换录制、回放内聊天、消息提及提示、free-view 定点与画面导出。

### 来源与适配

- 来源：<https://github.com/ddfile/ddfile-viewer>，BestClient 预览提交 `f6ac1475b256d1842e29725d4d6e8b6c12bea6d6`（DDFile Viewer 0.1.37）；参考上游 `docs/INTEGRATION.md`。
- 基线与本地导入的 BestClient 3.1.1 相同，逐文件三方合并；9 个与本地功能重叠的文件手工适配，保留 IntegratedClient 自有自动更新器、Ranbi/AI/Bind Manager/FastPractice、Nameplates Y 和更新界面。
- 排除上游预览打包/品牌改动：不引入 DDFile updater、`bestclient-updater`、`AUTOUPDATE` 开关、README preview 段、版本号或 release workflow 改动。Windows 下按 Viewer 需要链接 `crypt32`（DDFile 登录票据使用 DPAPI 保存）。
- 新配置位于 `ddfile-viewer/settings.cfg` 配置域：`cl_ddfile_viewer_teamrank`、`cl_ddfile_viewer_source`、`cl_ddfile_viewer_use_ddnet`、`cl_ddfile_viewer_use_ddfile`（后两项默认开启）。
- 本地验证由独立 verifier 完成：clean build 580/580、388/388 tests、`fix_style.py --dry-run`、`scripts/languages/validate.py`、`scripts/check_config_variables.py` 均 PASS；构建日志与报告保留在 `_work/ddfile-viewer/verify/`（本地工作区）。

### 实机验证要点（尚待用户确认）

1. 启动客户端进入 0.6 服务器，按 Esc 确认工具栏出现 **Viewer**；点击后若该地图有 Local/DDNet/DDFile 录制，应进入游戏内回放。
2. 回放应尽量定位到当前 tee 或相机附近；按关闭回放应返回原服务器且保持原会话。
3. 切换 Local / DDNet / DDFile 来源（DDFile 按网页提示确认登录码）；在设置中关闭在线来源后，Local 和 Demos 仍可用。
4. 0.6 连接与主菜单的 **Esc → Demos** 使用同一播放器，主菜单关闭后回主菜单，游戏内关闭后回原服务器。
5. 回归检查：自动更新弹窗仍由 IntegratedClient 自有更新器处理；快速练习、AI、按键管理、Nameplates Y 等既有 Ranbi 功能正常。

## 流程

1. Lead 用 `team_task_create` 建任务（来源定位、目标位置、验收、write_scopes）。
2. `source-analyst` 分析来源实现，`porter` 移植，`verifier` 独立验证。
3. Lead 合并、构建、review 后自动 commit（不 push）。
4. 用户实机验证后，状态更新为「已完成」。
