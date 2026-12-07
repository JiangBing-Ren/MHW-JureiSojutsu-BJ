# MHWI咒灵操术（MHWI Jurei Sōjutsu）

《怪物猎人：世界 冰原》（PC 版 15.23.00）插件：**夺舍怪物，薄纱猎人**，将pve共斗变成非对称对抗pvp。

目前能操控的怪物：米拉波雷亚斯（黑龙）、激昂金狮子（Furious Rajang）。

由 [Stracker's Loader](https://www.nexusmods.com/monsterhunterworld/mods/1982) 加载。可以第三人称操控这两只怪，用键鼠或手柄释放它们的技能；
转阶段、劫火、进怒、硬直这些仍由游戏按原本的时机触发。

## 功能

- 手柄、键鼠都能操控：走路、转身、出招；黑龙分两足 / 四足 / 飞行 / 高台，金狮子按状态分普通 / 进怒 / 红手
- 黑龙招式按阶段（P1 / P2 / P3）和怒前怒后自动换版本；金狮子招式按普通 / 进怒 / 红手切表
- AI 放行：操控时游戏 AI 照常运行，只放行指定的动作（黑龙默认放行进怒吼叫、被动下压、转阶段、劫火、硬直倒地骑乘；金狮子放行 ROAR）
- 游戏内设置面板（手柄 Share+R3，键盘 F9）：怪物（选接管目标、招式表语言）、招式键位（手柄、键鼠各一列）、AI 放行、镜头、全队消息、猎人无敌等，改了马上生效并写回配置文件
- 开始操控时可以给全队发一条消息；操控时自己的猎人可以无敌

## 重要提示

- 仅房主可夺舍怪物，其余猎人无需下载模组即可与房主夺舍的怪物进行战斗
- 请在私密房间与朋友游玩此模组，切勿使用本模组控制怪物与陌生玩家进行战斗，因此发生的所有冲突本人概不负责

## 安装（玩家）

1. 先装好 Stracker's Loader（游戏根目录要有 `dinput8.dll` 和 `loader.dll`）。
2. 下载 Release 里的 `MHWI咒灵操术 vX.Y.Z.zip`，用狩技 MOD 盒子安装，或者直接解压到游戏根目录。
3. 进游戏，聊天框出现「咒灵操术 x.y.z 已加载」就装好了。

进黑龙或激昂金狮子任务后，手柄 L3+R3 或键盘 F6 开始 / 停止操控；Tab 显示 / 隐藏游戏内招式表。详细用法见 [dist/说明.txt](dist/说明.txt)。

设置存在 `nativePC\plugins\JureiSojutsu\`：黑龙用 `JureiSojutsu.ini`，金狮子用 `Rajang.ini`。
两份配置都由插件首次运行时自动生成，改完保存即生效。
日志 `JureiSojutsu.log`、动作表 `actions_dump.txt`、金狮子招式总表 `Rajang_Actions.md` 也在同目录。
招式名写成「中文 / English」时，按 `Lang` 只显示其中一种语言。

## 构建

需要 [w64devkit](https://github.com/skeeto/w64devkit)（MinGW-w64，静态链接），`build.sh` 里默认路径是 `D:\w64devkit`。

```sh
sh build.sh all            # 编译 out/JureiSojutsu.dll 并跑全部测试
sh tools/preview.sh        # 在游戏外把设置面板画成 PNG（out/preview_*.png），改界面时用
py -3 tools/make_zip.py    # 打发布包（狩技盒子能直接装）
```

默认配置写在 `src/config.cpp` 的 `kDefault` 里。插件也会把面板里改的设置按同样的格式写回去，
`tests/config_test.cpp` 会检查两者一字不差；`tests/gen_default.cpp` 能按写回格式重新排版默认配置。

## 目录

| 路径 | 内容 |
| --- | --- |
| `src/main.cpp` | 插件入口：挂钩、主循环、开关操控、设置面板的请求、猎人无敌、小地图、听者 |
| `src/control.*` | 操控逻辑：在目标怪的 AI 更新里替它做决定（走路、转身、出招、预输入、AI 放行） |
| `src/config.*` | 配置文件的读写、默认配置、老配置升级 |
| `src/pad.*` / `src/keys.*` | 读手柄、键鼠；操控时游戏只看得到转镜头的输入 |
| `src/kbmfilter.*` / `src/cursorfilter.*` | 操控时、面板开着时挡住游戏读键鼠、拽光标 |
| `src/overlay.*` | 挂 DXGI Present，用 Dear ImGui 画（D3D11 / D3D12），输入法拼音和候选词 |
| `src/panel.*` / `src/ui.*` | 游戏内招式表、当前怪物血条 / 五页设置面板 |
| `src/teamchat.*` | 往队伍聊天发消息 |
| `src/hook.*` | 往游戏代码里插跳转、按值换函数指针（和别的插件串成链） |
| `src/game.h` | 游戏地址（只认 15.23.00，挂钩前都会核对字节） |
| `tests/` | 单元测试（`build.sh all` 会跑） |
| `tools/` | 设置面板离屏预览、打包脚本 |

## 参考

- 地址和结构：SharpPluginLoader 的 AddressRecords、mhw-rng-fatalis、MHWI-FatalisOverlay、LuaEngine，以及运行时内存里的核对
- 猎人受击的位置：LuaEngine 的无敌功能
- 界面：[Dear ImGui](https://github.com/ocornut/imgui)（MIT，`third_party/imgui`）

## 许可

[MIT](LICENSE)。欢迎二次开发或拓展到更多怪物，只要标明原作者即可。
