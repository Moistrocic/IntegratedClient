# IntegratedClient

以 **BestClient** 为底座的整合客户端项目，在 DDNet / TClient 生态基础上整合 **RanbiClient** 的功能，并新增本项目特性。当前版本：**1.3.2**。

## 来源仓库

- [**DDNet**](https://github.com/ddnet/ddnet) — 上游游戏/引擎基础
- [**TClient**](https://github.com/TaterClient/TClient) — 客户端基础功能
- [**BestClient**](https://github.com/BestProjectTeam/BestClient) — 本项目底座
- [**RanbiClient**](https://github.com/Moistrocic/RanbiClient) — 部分功能来源
- [**DDFile Viewer**](https://github.com/ddfile/ddfile-viewer) — 游戏内回放查看器功能来源

## 改动/新增功能

### UI

- 自动更新由 IntegratedClient 自有更新器接管：优先从 GitHub 下载，失败时可手动重试或切换到备用服务器；启动时弹出更新提示
- 移除主菜单左侧 “Try Light / 使用Light” 按钮
- 启动页右下角显示四行版本：`DDNet` / `TClient` / `BestClient` / `IntegratedClient`
- 启动页 `IntegratedClient` 版本右侧的 **NEW 徽标**：检测到 GitHub 最新 Release 版本更高时显示；点击打开 GitHub Release 页面（更新安装由独立更新弹窗负责）
- 设置新增 **RanbiClient** 顶级页签（General / Nameplates / Chat & Scoreboard / Notify / Weapons / 按键管理 / AI）
- 设置新增 **IntegratedClient** 顶级页签，展示项目信息、版本、来源客户端与仓库/整合台账链接
- BestClient 仅移除自动更新相关按钮

### DDFile Viewer（游戏内回放查看器）

集成 [DDFile Viewer](https://github.com/ddfile/ddfile-viewer) 0.1.37 的 BestClient 预览分支功能：

- 在 0.6 连接中按 `Esc → Viewer` 可观看当前地图的玩家录制回放，无需离开服务器；回放会从当前 tee 或相机位置附近开始，关闭后返回原服务器会话
- 支持三个回放来源：**Local**（本地录制与 `demos/auto/viewer`）、**DDNet Watch** 公共回放、**DDFile** 玩家上传回放（按网站提示用浏览器授权登录）
- 回放中左键/右键切换下一条或上一条录制，可在 Free-View 移动相机后从对应位置查看，并支持录制比较、回放内聊天与画面导出
- 0.6 连接或主菜单中可从 `Esc → Demos` 使用同一游戏内回放播放器；关闭后返回原会话或主菜单
- 可在 **Settings → DDNet → Demo** 中分别关闭 DDNet / DDFile 在线来源，Local 来源始终可用

## BestClient

- 添加了是否向 BC 服务器发送身份的开关，关闭后你将无法使用和 BC 服务器相关功能。开启则会被 BC 服务器标记为 Fake 玩家（非官方构建 BC 端）。
- **角落指示最大范围**：BestClient → Visuals → Corner indicator 可设置 `Max range (blocks)`（0 = 不限制，单位格）；超出范围的队友不显示角落图标
- Fast Practice 虚影坐标：HUD 与 TClient statusbar 的 Position / Speed / Angle 可在练习时显示当前操控虚影的数据，而不是固定的实体值。

### RanbiClient 功能整合（默认关闭，关闭时与底座行为一致）

- 分身切换修复：切换分身不再意外出锤、保留准星
- 表情 / 辅助线滞后渲染（不被水面与透明方块遮挡）
- 武器角度标记 + 最近武器切换（`+switch_recent_weapon`）
- Nameplates 扩展：DDNet 分数、完成标记、Dummy Copy / Hammer Fly / Dummy Reset 状态、范围隐藏、同 X 位置高亮
- 聊天历史去重、聊天显示分数、旁观者皮肤名、跳过三格水提示
- 信息获取功能（默认关闭 + UI 风险提示）：碰撞自动换肤、全图玩家信息、计分板“获取名称”
- **`rc_show_all_players` 位置接收优化**：开启“接收视野外所有玩家”时仍保留所有玩家位置（TClient Tee 状态栏 / BC 角落指示 / demo 回放可用），但跳过视野外玩家/地图实体的无关预测、anti-ping 平滑、渲染与事件粒子，显著降低掉帧
- AI 自动回复（默认关闭 + Token/隐私/规则警告；支持 0.6/0.7）
  - 回复末尾追加内容开关（可空，开启时追加到每条 AI 消息末尾）
  - 每次回答最多 3 条消息，每条不超过“最大消息长度”字符；超限自动反馈给 AI 重写
  - `ranbi/knowledge/required.md` 每次必读；其他 `.md` 按文件名或描述按需读取
  - 系统提示词上限 1024 字符，支持多行内容持久化
- **分数获取替换**：RanbiClient → Chat & Scoreboard 开关“替换bc的分数获取逻辑”（默认关闭）。开启后 BC 计分板 / nameplate / chat 的分数统一使用 Ranbi 的 ddnet.org 取数逻辑，**所有服务器**（含 EGO / Legit）显示 DDNet 分数；关闭则完全使用 BC 原 provider 逻辑。

### 本项目新增功能

- **冻结 Tee 灰色滤镜**：TClient 冻结 Tee 状态栏图标与 BC 角落指示中的冻结图标可做灰度处理；RanbiClient → General → Render 的 `Frozen tee gray filter` 可调 0–100%（0 = 原色，100 = 完全灰）
- **DeepSeek 翻译后端**：翻译设置新增 DeepSeek（OpenAI 兼容 API），支持 Endpoint / API Key / Model 配置
- **复读上一个玩家**：RanbiClient → Chat & Scoreboard 绑定快捷键，按下后复读其他玩家最近一条消息（无消息时不动作，团队消息按团队频道复读）
- **武器辅助线**：RanbiClient → Weapons 开关；激光枪 / 霰弹枪 / 榴弹炮使用真实 CLaser / CProjectile 物理模拟轨迹，并复用原版发射后的光束 / 投射物尾迹渲染；不发射也会显示，随渲染帧更新
- **锁定地图完成名称**：RanbiClient → General 设置；官方服务器列表的地图完成查询固定使用指定玩家名称，不受当前游戏内名称影响
- **按键管理（Bind Manager）**：RanbiClient → 按键管理；按配置/条目管理绑键与命令循环，支持初始化命令、每条命令调色、启用开关、长按拖拽排序、Windows 原生导入导出 zip；进入服务器或手动 Load 只执行初始化命令并安装绑定，第一次按键才执行命令1

## 构建与运行

依赖：Visual Studio 2022（C++ 桌面开发）、CMake、Ninja、Rust stable、Python 3。

```powershell
git submodule update --init ddnet-libs
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug -DDEV=ON -DDOWNLOAD_GTEST=ON -DVULKAN=ON
cmake --build build --target everything -j 8
.\build\DDNet.exe
```

> 默认构建目录为 `build`，使用 **Vulkan** 后端，并同时构建客户端（`DDNet.exe`）与服务器（`DDNet-Server.exe`）。

> 本地并行度请保持在 8 核以内（详见 `AGENTS.md`）。

## 文档

- 开发约定与团队流程：[AGENTS.md](AGENTS.md)
- 整合台账（功能来源/状态/commit）：[docs/integration.md](docs/integration.md)
- DDFile Viewer 集成说明：[docs/integration.md](docs/integration.md#ddfile-viewer-集成说明)
- 本地复刻 GitHub Actions：[scripts/ci-local/README.md](scripts/ci-local/README.md)
