# 激昂金狮子招式总表（Furious Rajang，Monster = 92）

- 数据来源：本机实测导出的 `actions_dump.txt`（共 349 个动作，**序号 = ID**）。
- 绑定状态来自 `Rajang.ini`（普通 / 进怒 / 红手 三张表）。
- 连招链按动作名规律与实测日志整理；`TO_` 为衔接段，`_L/_R` 为左右变体，`_START/_MAIN/_END` 为起手/主体/收尾。

## 一、已绑定招式（26 个）

| 序号 | ID | 中文名称 | 英文名称 | 绑定表 | 按键 | 所属连招 |
|---|---|---|---|---|---|---|
| 52 | 52 | 气功波 | KIAI_BEAM | L2/L4 | - / Mouse1 | — |
| 54 | 54 | 跳跃回旋攻击 | JUMP_ROLLING_ATTACK | FLY/L2/L4 | - / N | 跳跃回旋攻击 |
| 61 | 61 | 连打 | DEMPSEY_ATTACK | FLY/L2/L4 | - / X | 连打（Dempsey） |
| 70 | 70 | 回旋攻击 | SPIN_ATTACK | L2/L4 | - / E | — |
| 72 | 72 | Z 字步 | ZIGZAG_STEP | FLY/L2/L4 | - / C | Z 字步 |
| 75 | 75 | 泰山压顶 | BODY_PRESS | FLY/L2/L4 | - / Shift+E | 泰山压顶 |
| 78 | 78 | 三连拳 | TRIPLE_PUNCH_B | L2/L4 | - / Mouse2 | 三连拳 / 四连拳 |
| 80 | 80 | 后踢 | BACK_KICK | FLY/L2/L4 | - / G | — |
| 81 | 81 | 特殊跳跃攻击 | SPECIAL_JUMP_ATTACK | FLY/L2/L4 | - / M | 特殊跳跃攻击 |
| 86 | 86 | 转身钩（左） | TURN_HOOK_L | FLY/L2/L4 | - / Q | — |
| 87 | 87 | 转身钩（右） | TURN_HOOK_R | FLY/L2/L4 | - / Z | — |
| 88 | 88 | 长角冲撞 | RUSH_LONG_HORN | FLY/L2/L4 | - / Space | 长角冲撞 |
| 94 | 94 | 头槌 | HEAD_BUTT | FLY/L2/L4 | - / F | — |
| 95 | 95 | 掘地 | DIG_UP_GROUND_STRAIGHT | FLY/L2/L4 | - / L | — |
| 96 | 96 | 进红手（蓄力） | PUMP_UP | L4 | - / K | — |
| 97 | 97 | 捕食 | CATCH_ATTACK | FLY/L2/L4 | - / Shift+F | 捕食 |
| 197 | 197 | 退红手（红手被打掉） | DAMAGE_PUMP_UP_OFF | FLY | - / K | — |
| 307 | 307 | 跳跃气功连弹（起手） | JUMP_KIAI_MULTI_BULLET_START | FLY/L2/L4 | - / R | 跳跃气功连弹 |
| 309 | 309 | 俯冲拳（起手） | DIVE_PUNCH_START | FLY/L2/L4 | - / Shift+R | 俯冲拳 |
| 316 | 316 | 五向雷击 | JUMP_PUNCH_5WAY_THUNDER | FLY/L2/L4 | - / B | — |
| 325 | 325 | 激昂气功波 | EX_KIAI_BEAM | FLY | - / Mouse1 | — |
| 326 | 326 | 四连拳 | QUADRUPLE_PUNCH_B | FLY/L2/L4 | - / Mouse2、- / Shift+Mouse2 | 三连拳 / 四连拳 |
| 327 | 327 | 四连拳（下） | QUADRUPLE_PUNCH_D | FLY | - / E | 三连拳 / 四连拳 |
| 328 | 328 | 激昂回旋攻击 | EX_JUMP_ROLLING_ATTACK | FLY/L2/L4 | - / Shift+Mouse1 | 激昂回旋攻击 |
| 343 | 343 | 扶墙激光（左） | GRAB_WALL_SWING_KIAI_BEAM_L | FLY/L2/L4 | - / Y | 扶墙激光 |
| 344 | 344 | 扶墙激光（右） | GRAB_WALL_SWING_KIAI_BEAM_R | FLY/L2/L4 | - / U | 扶墙激光 |

## 二、连招链一览

### 跳跃回旋攻击

| 序号 | ID | 中文名称 | 英文名称 | 角色 |
|---|---|---|---|---|
| 54 | 54 | 跳跃回旋攻击 | JUMP_ROLLING_ATTACK | 起手 |
| 55 | 55 | 衔接跳跃回旋（左） | TO_JUMP_ROLLING_ATTACK_L | 衔接 |
| 58 | 58 | 衔接跳跃回旋（右） | TO_JUMP_ROLLING_ATTACK_R | 衔接 |
| 56 | 56 | 二段衔接跳跃回旋（左） | TO_TO_JUMP_ROLLING_ATTACK_L | 二段衔接 |
| 59 | 59 | 二段衔接跳跃回旋（右） | TO_TO_JUMP_ROLLING_ATTACK_R | 二段衔接 |
| 57 | 57 | 三段衔接跳跃回旋（左） | TO_TO_TO_JUMP_ROLLING_ATTACK_L | 三段衔接 |
| 60 | 60 | 三段衔接跳跃回旋（右） | TO_TO_TO_JUMP_ROLLING_ATTACK_R | 三段衔接 |

### 激昂回旋攻击

| 序号 | ID | 中文名称 | 英文名称 | 角色 |
|---|---|---|---|---|
| 328 | 328 | 激昂回旋攻击 | EX_JUMP_ROLLING_ATTACK | 起手 |
| 329 | 329 | 激昂衔接回旋（左） | EX_TO_JUMP_ROLLING_ATTACK_L | 衔接 |
| 330 | 330 | 激昂衔接回旋（右） | EX_TO_JUMP_ROLLING_ATTACK_R | 衔接 |
| 331 | 331 | 激昂回旋收尾 | EX_JUMP_ROLLING_ATTACK_END | 收尾 |

### 连打（Dempsey）

| 序号 | ID | 中文名称 | 英文名称 | 角色 |
|---|---|---|---|---|
| 61 | 61 | 连打 | DEMPSEY_ATTACK | 起手 |
| 62 | 62 | 衔接连打（左） | TO_DEMPSEY_ATTACK_L | 衔接 |
| 63 | 63 | 衔接连打（右） | TO_DEMPSEY_ATTACK_R | 衔接 |
| 64 | 64 | 连打二段 | DEMPSEY_ATTACK_2 | 二段 |
| 65 | 65 | 衔接连打二段（左） | TO_DEMPSEY_ATTACK_2_L | 衔接 |
| 66 | 66 | 衔接连打二段（右） | TO_DEMPSEY_ATTACK_2_R | 衔接 |
| 67 | 67 | 连打三段 | DEMPSEY_ATTACK_3 | 三段 |
| 68 | 68 | 衔接连打三段（左） | TO_DEMPSEY_ATTACK_3_L | 衔接 |
| 69 | 69 | 衔接连打三段（右） | TO_DEMPSEY_ATTACK_3_R | 衔接 |

### 泰山压顶

| 序号 | ID | 中文名称 | 英文名称 | 角色 |
|---|---|---|---|---|
| 75 | 75 | 泰山压顶 | BODY_PRESS | 起手 |
| 76 | 76 | 衔接泰山压顶（左） | TO_BODY_PRESS_L | 衔接 |
| 77 | 77 | 衔接泰山压顶（右） | TO_BODY_PRESS_R | 衔接 |

### 特殊跳跃攻击

| 序号 | ID | 中文名称 | 英文名称 | 角色 |
|---|---|---|---|---|
| 81 | 81 | 特殊跳跃攻击 | SPECIAL_JUMP_ATTACK | 起手 |
| 82 | 82 | 衔接特殊跳跃（左） | TO_SPECIAL_JUMP_ATTACK_L | 衔接 |
| 84 | 84 | 衔接特殊跳跃（右） | TO_SPECIAL_JUMP_ATTACK_R | 衔接 |
| 83 | 83 | 二段衔接特殊跳跃（左） | TO_TO_SPECIAL_JUMP_ATTACK_L | 二段衔接 |
| 85 | 85 | 二段衔接特殊跳跃（右） | TO_TO_SPECIAL_JUMP_ATTACK_R | 二段衔接 |

### 长角冲撞

| 序号 | ID | 中文名称 | 英文名称 | 角色 |
|---|---|---|---|---|
| 88 | 88 | 长角冲撞 | RUSH_LONG_HORN | 起手 |
| 89 | 89 | 衔接长角冲撞（左） | TO_RUSH_LONG_HORN_L | 衔接 |
| 90 | 90 | 衔接长角冲撞（右） | TO_RUSH_LONG_HORN_R | 衔接 |
| 91 | 91 | 长角冲撞二段 | RUSH_LONG_HORN_2 | 二段 |
| 92 | 92 | 衔接长角冲撞二段（左） | TO_RUSH_LONG_HORN_2_L | 衔接 |
| 93 | 93 | 衔接长角冲撞二段（右） | TO_RUSH_LONG_HORN_2_R | 衔接 |

### 捕食

| 序号 | ID | 中文名称 | 英文名称 | 角色 |
|---|---|---|---|---|
| 97 | 97 | 捕食 | CATCH_ATTACK | 起手 |
| 98 | 98 | 捕食（直） | CATCH_ATTACK_STRAIGHT | 起手 |
| 99 | 99 | 衔接捕食（左） | TO_CATCH_ATTACK_L | 衔接 |
| 100 | 100 | 衔接捕食（右） | TO_CATCH_ATTACK_R | 衔接 |
| 101 | 101 | 衔接捕食中段（左） | TO_CATCH_ATTACK_MEDIATE_L | 衔接 |
| 102 | 102 | 衔接捕食中段（右） | TO_CATCH_ATTACK_MEDIATE_R | 衔接 |
| 103 | 103 | 捕食落空（左） | CATCH_ATTACK_MISS_L | 左变体 |
| 104 | 104 | 捕食落空（右） | CATCH_ATTACK_MISS_R | 右变体 |
| 105 | 105 | 捕食成功（左） | CATCH_ATTACK_SUCCESS_L | 左变体 |
| 106 | 106 | 捕食成功（右） | CATCH_ATTACK_SUCCESS_R | 右变体 |
| 107 | 107 | 衔接捕食成功（左） | TO_CATCH_ATTACK_SUCCESS_L | 衔接 |
| 108 | 108 | 衔接捕食成功（右） | TO_CATCH_ATTACK_SUCCESS_R | 衔接 |
| 109 | 109 | 衔接捕食冲刺（左） | TO_CATCH_DASH_L | 衔接 |
| 110 | 110 | 衔接捕食冲刺（右） | TO_CATCH_DASH_R | 衔接 |
| 111 | 111 | 衔接捕食投掷（左） | TO_CATCH_THROW_L | 衔接 |
| 112 | 112 | 衔接捕食投掷（右） | TO_CATCH_THROW_R | 衔接 |
| 113 | 113 | 捕食终结拳（左） | CATCH_FINISH_PUNCH_L | 左变体 |
| 114 | 114 | 捕食终结拳（右） | CATCH_FINISH_PUNCH_R | 右变体 |

### 捕食爪击

| 序号 | ID | 中文名称 | 英文名称 | 角色 |
|---|---|---|---|---|
| 115 | 115 | 捕食爪击（左） | CATCH_CLAW_ATTACK_L | 左变体 |
| 116 | 116 | 捕食爪击（右） | CATCH_CLAW_ATTACK_R | 右变体 |
| 117 | 117 | 捕食爪击落空（左） | CATCH_CLAW_ATTACK_MISS_L | 左变体 |
| 118 | 118 | 捕食爪击落空（右） | CATCH_CLAW_ATTACK_MISS_R | 右变体 |
| 119 | 119 | 捕食爪击成功（左） | CATCH_CLAW_ATTACK_SUCCESS_L | 左变体 |
| 120 | 120 | 捕食爪击成功（右） | CATCH_CLAW_ATTACK_SUCCESS_R | 右变体 |
| 121 | 121 | 衔接捕食爪击成功（左） | TO_CATCH_CLAW_ATTACK_SUCCESS_L | 衔接 |
| 122 | 122 | 衔接捕食爪击成功（右） | TO_CATCH_CLAW_ATTACK_SUCCESS_R | 衔接 |

### 跳跃气功连弹

| 序号 | ID | 中文名称 | 英文名称 | 角色 |
|---|---|---|---|---|
| 307 | 307 | 跳跃气功连弹（起手） | JUMP_KIAI_MULTI_BULLET_START | 起手 |
| 308 | 308 | 跳跃气功连弹（主体） | JUMP_KIAI_MULTI_BULLET_MAIN | 主体 |

### 俯冲拳

| 序号 | ID | 中文名称 | 英文名称 | 角色 |
|---|---|---|---|---|
| 309 | 309 | 俯冲拳（起手） | DIVE_PUNCH_START | 起手 |
| 310 | 310 | 俯冲拳（起手二） | DIVE_PUNCH_START2 | 起手 |
| 311 | 311 | 俯冲拳（起手三） | DIVE_PUNCH_START3 | 起手 |
| 312 | 312 | 俯冲拳主体（左） | DIVE_PUNCH_MAIN_L | 左变体 |
| 313 | 313 | 俯冲拳主体（右） | DIVE_PUNCH_MAIN_R | 右变体 |
| 314 | 314 | 俯冲拳收尾（左） | DIVE_PUNCH_END_L | 左变体 |
| 315 | 315 | 俯冲拳收尾（右） | DIVE_PUNCH_END_R | 右变体 |

### 摆动气功波

| 序号 | ID | 中文名称 | 英文名称 | 角色 |
|---|---|---|---|---|
| 303 | 303 | 摆动气功波（左） | SWING_KIAI_BEAM_L | 左变体 |
| 304 | 304 | 摆动气功波（右） | SWING_KIAI_BEAM_R | 右变体 |
| 305 | 305 | 摆动气功波二段（左） | SWING_KIAI_BEAM_L2 | 起手 |
| 306 | 306 | 摆动气功波二段（右） | SWING_KIAI_BEAM_R2 | 起手 |

### 扶墙激光

| 序号 | ID | 中文名称 | 英文名称 | 角色 |
|---|---|---|---|---|
| 343 | 343 | 扶墙激光（左） | GRAB_WALL_SWING_KIAI_BEAM_L | 左变体 |
| 344 | 344 | 扶墙激光（右） | GRAB_WALL_SWING_KIAI_BEAM_R | 右变体 |
| 345 | 345 | 扶墙激光回待机（左） | GRAB_WALL_SWING_KIAI_BEAM_TO_IDLE_L | 衔接 |
| 346 | 346 | 扶墙激光回待机（右） | GRAB_WALL_SWING_KIAI_BEAM_TO_IDLE_R | 衔接 |

### Z 字步

| 序号 | ID | 中文名称 | 英文名称 | 角色 |
|---|---|---|---|---|
| 72 | 72 | Z 字步 | ZIGZAG_STEP | 起手 |
| 73 | 73 | Z 字步二段 | ZIGZAG_STEP_2 | 二段 |
| 74 | 74 | Z 字步（直） | ZIGZAG_STEP_STRAIGHT | 起手 |

### 激昂捕食

| 序号 | ID | 中文名称 | 英文名称 | 角色 |
|---|---|---|---|---|
| 317 | 317 | 激昂捕食成功（左） | EX_CATCH_ATTACK_SUCCESS_L | 左变体 |
| 318 | 318 | 激昂捕食成功（右） | EX_CATCH_ATTACK_SUCCESS_R | 右变体 |
| 319 | 319 | 激昂捕食成功主体（左） | EX_CATCH_ATTACK_SUCCESS_MAIN_L | 左变体 |
| 320 | 320 | 激昂捕食成功主体（右） | EX_CATCH_ATTACK_SUCCESS_MAIN_R | 右变体 |
| 323 | 323 | 激昂捕食成功拳（左） | EX_CATCH_ATTACK_SUCCESS_PUNCH_L | 左变体 |
| 324 | 324 | 激昂捕食成功拳（右） | EX_CATCH_ATTACK_SUCCESS_PUNCH_R | 右变体 |

### 激昂 N 捕食

| 序号 | ID | 中文名称 | 英文名称 | 角色 |
|---|---|---|---|---|
| 332 | 332 | 激昂N捕食成功（左） | EX_N_CATCH_ATTACK_SUCCESS_L | 左变体 |
| 333 | 333 | 激昂N捕食成功（右） | EX_N_CATCH_ATTACK_SUCCESS_R | 右变体 |
| 334 | 334 | 激昂N捕食成功主体（左） | EX_N_CATCH_ATTACK_SUCCESS_MAIN_L | 左变体 |
| 335 | 335 | 激昂N捕食成功主体（右） | EX_N_CATCH_ATTACK_SUCCESS_MAIN_R | 右变体 |
| 336 | 336 | 激昂N捕食成功投掷（左） | EX_N_CATCH_ATTACK_SUCCESS_THROW_L | 左变体 |
| 337 | 337 | 激昂N捕食成功投掷（右） | EX_N_CATCH_ATTACK_SUCCESS_THROW_R | 右变体 |
| 340 | 340 | 激昂N捕食终结拳（左） | EX_N_CATCH_FINISH_PUNCH_L | 左变体 |
| 341 | 341 | 激昂N捕食终结拳（右） | EX_N_CATCH_FINISH_PUNCH_R | 右变体 |

### 三连拳 / 四连拳

| 序号 | ID | 中文名称 | 英文名称 | 角色 |
|---|---|---|---|---|
| 78 | 78 | 三连拳 | TRIPLE_PUNCH_B | 起手 |
| 79 | 79 | 三连拳（下） | TRIPLE_PUNCH_D | 起手 |
| 326 | 326 | 四连拳 | QUADRUPLE_PUNCH_B | 起手 |
| 327 | 327 | 四连拳（下） | QUADRUPLE_PUNCH_D | 起手 |

## 三、未绑定招式（323 个）

| 序号 | ID | 中文名称 | 英文名称 | 分类 | 所属连招 |
|---|---|---|---|---|---|
| 0 | 0 | （空） |  | 空 | — |
| 1 | 1 | 待机 | IDLE | 移动/待机 | — |
| 2 | 2 | 疲惫待机 | IDLE_TIRED | 移动/待机 | — |
| 3 | 3 | 战斗待机 | IDLE_COMBAT | 移动/待机 | — |
| 4 | 4 | 战斗疲惫待机 | IDLE_COMBAT_TIRED | 移动/待机 | — |
| 5 | 5 | 走路 | WALK | 移动/待机 | — |
| 6 | 6 | 战斗走路 | WALK_COMBAT | 移动/待机 | — |
| 7 | 7 | 疲惫走路 | WALK_TIRED | 移动/待机 | — |
| 8 | 8 | 搜索走路 | WALK_SERACH | 移动/待机 | — |
| 9 | 9 | 冲刺 | DASH | 移动/待机 | — |
| 10 | 10 | 战斗冲刺 | DASH_COMBAT | 移动/待机 | — |
| 11 | 11 | 疲惫冲刺 | DASH_TIRED | 移动/待机 | — |
| 12 | 12 | 狭窄冲刺 | DASH_TIGHT | 移动/待机 | — |
| 13 | 13 | 隧道冲刺 | DASH_TUNNEL | 移动/待机 | — |
| 14 | 14 | 狐狸步（特殊步态） | FOX_WALK | 移动/待机 | — |
| 15 | 15 | 濒死行走 | DYING_WALK | 移动/待机 | — |
| 16 | 16 | 破门 | GATE_BREAK | 攻击 | — |
| 17 | 17 | 威吓 | THREAT | 移动/待机 | — |
| 18 | 18 | 短威吓 | THREAT_SHORT | 移动/待机 | — |
| 19 | 19 | 恐吓 | INTIMIDATION | 移动/待机 | — |
| 20 | 20 | 起跳 | JUMP_UP | 攻击 | — |
| 21 | 21 | 落下 | JUMP_DOWN | 攻击 | — |
| 22 | 22 | 高处起跳 | JUMP_UP_HIGH | 攻击 | — |
| 23 | 23 | 高处落下 | JUMP_DOWN_HIGH | 攻击 | — |
| 24 | 24 | 墙面跳上攻击 | JUMP_ATTACK_WALL_UP | 攻击 | — |
| 25 | 25 | 墙面跳下攻击 | JUMP_ATTACK_WALL_DOWN | 攻击 | — |
| 26 | 26 | 双层地板跳上 | DOUBLE_FLOOR_JUMP_UP | 攻击 | — |
| 27 | 27 | 双层地板跳下 | DOUBLE_FLOOR_JUMP_DOWN | 攻击 | — |
| 28 | 28 | 生命搜索一 | LIFE_SEARCH_1 | 移动/待机 | — |
| 29 | 29 | 生命搜索二 | LIFE_SEARCH_2 | 移动/待机 | — |
| 30 | 30 | 生命搜索三 | LIFE_SEARCH_3 | 移动/待机 | — |
| 31 | 31 | 生命搜索四 | LIFE_SEARCH_4 | 移动/待机 | — |
| 32 | 32 | 生命搜索五 | LIFE_SEARCH_5 | 移动/待机 | — |
| 33 | 33 | 丢失目标搜索 | LOST_SEARCH | 移动/待机 | — |
| 34 | 34 | 半丢失搜索（前） | HALF_LOST_SEARCH_FRONT | 移动/待机 | — |
| 35 | 35 | 半丢失搜索（后） | HALF_LOST_SEARCH_BACK | 移动/待机 | — |
| 36 | 36 | 嗅探（短） | SNIFF_S | 移动/待机 | — |
| 37 | 37 | 嗅探（长） | SNIFF_L | 移动/待机 | — |
| 38 | 38 | 战斗嗅探（短） | SNIFF_COMBAT_S | 移动/待机 | — |
| 39 | 39 | 战斗嗅探（长） | SNIFF_COMBAT_L | 移动/待机 | — |
| 40 | 40 | 草丛窥视搜索 | PEEP_GRASS_SEARCH | 移动/待机 | — |
| 41 | 41 | 吼叫 | ROAR | 移动/待机 | — |
| 42 | 42 | 攻击机会 | ATTACK_CHANCE | 攻击 | — |
| 43 | 43 | 转身 | TURN | 移动/待机 | — |
| 44 | 44 | 快速转身 | QUICK_TURN | 移动/待机 | — |
| 45 | 45 | 后转身 | BACK_TURN | 移动/待机 | — |
| 46 | 46 | 后转身（直） | BACK_TURN_STRAIGHT | 移动/待机 | — |
| 47 | 47 | 后转身（短） | BACK_TURN_SHORT | 移动/待机 | — |
| 48 | 48 | 后转身（短直） | BACK_TURN_SHORT_STRAIGHT | 移动/待机 | — |
| 49 | 49 | 左踏步 | STEP_L | 移动/待机 | — |
| 50 | 50 | 右踏步 | STEP_R | 移动/待机 | — |
| 51 | 51 | 前踏步 | STEP_FRONT | 移动/待机 | — |
| 53 | 53 | 跳跃气功弹 | JUMP_KIAI_BULLET | 攻击 | — |
| 55 | 55 | 衔接跳跃回旋（左） | TO_JUMP_ROLLING_ATTACK_L | 攻击 | 跳跃回旋攻击 |
| 56 | 56 | 二段衔接跳跃回旋（左） | TO_TO_JUMP_ROLLING_ATTACK_L | 攻击 | 跳跃回旋攻击 |
| 57 | 57 | 三段衔接跳跃回旋（左） | TO_TO_TO_JUMP_ROLLING_ATTACK_L | 攻击 | 跳跃回旋攻击 |
| 58 | 58 | 衔接跳跃回旋（右） | TO_JUMP_ROLLING_ATTACK_R | 攻击 | 跳跃回旋攻击 |
| 59 | 59 | 二段衔接跳跃回旋（右） | TO_TO_JUMP_ROLLING_ATTACK_R | 攻击 | 跳跃回旋攻击 |
| 60 | 60 | 三段衔接跳跃回旋（右） | TO_TO_TO_JUMP_ROLLING_ATTACK_R | 攻击 | 跳跃回旋攻击 |
| 62 | 62 | 衔接连打（左） | TO_DEMPSEY_ATTACK_L | 攻击 | 连打（Dempsey） |
| 63 | 63 | 衔接连打（右） | TO_DEMPSEY_ATTACK_R | 攻击 | 连打（Dempsey） |
| 64 | 64 | 连打二段 | DEMPSEY_ATTACK_2 | 攻击 | 连打（Dempsey） |
| 65 | 65 | 衔接连打二段（左） | TO_DEMPSEY_ATTACK_2_L | 攻击 | 连打（Dempsey） |
| 66 | 66 | 衔接连打二段（右） | TO_DEMPSEY_ATTACK_2_R | 攻击 | 连打（Dempsey） |
| 67 | 67 | 连打三段 | DEMPSEY_ATTACK_3 | 攻击 | 连打（Dempsey） |
| 68 | 68 | 衔接连打三段（左） | TO_DEMPSEY_ATTACK_3_L | 攻击 | 连打（Dempsey） |
| 69 | 69 | 衔接连打三段（右） | TO_DEMPSEY_ATTACK_3_R | 攻击 | 连打（Dempsey） |
| 71 | 71 | 回旋攻击（直） | SPIN_ATTACK_STRAIGHT | 攻击 | — |
| 73 | 73 | Z 字步二段 | ZIGZAG_STEP_2 | 移动/待机 | Z 字步 |
| 74 | 74 | Z 字步（直） | ZIGZAG_STEP_STRAIGHT | 移动/待机 | Z 字步 |
| 76 | 76 | 衔接泰山压顶（左） | TO_BODY_PRESS_L | 攻击 | 泰山压顶 |
| 77 | 77 | 衔接泰山压顶（右） | TO_BODY_PRESS_R | 攻击 | 泰山压顶 |
| 79 | 79 | 三连拳（下） | TRIPLE_PUNCH_D | 攻击 | 三连拳 / 四连拳 |
| 82 | 82 | 衔接特殊跳跃（左） | TO_SPECIAL_JUMP_ATTACK_L | 攻击 | 特殊跳跃攻击 |
| 83 | 83 | 二段衔接特殊跳跃（左） | TO_TO_SPECIAL_JUMP_ATTACK_L | 攻击 | 特殊跳跃攻击 |
| 84 | 84 | 衔接特殊跳跃（右） | TO_SPECIAL_JUMP_ATTACK_R | 攻击 | 特殊跳跃攻击 |
| 85 | 85 | 二段衔接特殊跳跃（右） | TO_TO_SPECIAL_JUMP_ATTACK_R | 攻击 | 特殊跳跃攻击 |
| 89 | 89 | 衔接长角冲撞（左） | TO_RUSH_LONG_HORN_L | 攻击 | 长角冲撞 |
| 90 | 90 | 衔接长角冲撞（右） | TO_RUSH_LONG_HORN_R | 攻击 | 长角冲撞 |
| 91 | 91 | 长角冲撞二段 | RUSH_LONG_HORN_2 | 攻击 | 长角冲撞 |
| 92 | 92 | 衔接长角冲撞二段（左） | TO_RUSH_LONG_HORN_2_L | 攻击 | 长角冲撞 |
| 93 | 93 | 衔接长角冲撞二段（右） | TO_RUSH_LONG_HORN_2_R | 攻击 | 长角冲撞 |
| 98 | 98 | 捕食（直） | CATCH_ATTACK_STRAIGHT | 攻击 | 捕食 |
| 99 | 99 | 衔接捕食（左） | TO_CATCH_ATTACK_L | 攻击 | 捕食 |
| 100 | 100 | 衔接捕食（右） | TO_CATCH_ATTACK_R | 攻击 | 捕食 |
| 101 | 101 | 衔接捕食中段（左） | TO_CATCH_ATTACK_MEDIATE_L | 攻击 | 捕食 |
| 102 | 102 | 衔接捕食中段（右） | TO_CATCH_ATTACK_MEDIATE_R | 攻击 | 捕食 |
| 103 | 103 | 捕食落空（左） | CATCH_ATTACK_MISS_L | 攻击 | 捕食 |
| 104 | 104 | 捕食落空（右） | CATCH_ATTACK_MISS_R | 攻击 | 捕食 |
| 105 | 105 | 捕食成功（左） | CATCH_ATTACK_SUCCESS_L | 攻击 | 捕食 |
| 106 | 106 | 捕食成功（右） | CATCH_ATTACK_SUCCESS_R | 攻击 | 捕食 |
| 107 | 107 | 衔接捕食成功（左） | TO_CATCH_ATTACK_SUCCESS_L | 攻击 | 捕食 |
| 108 | 108 | 衔接捕食成功（右） | TO_CATCH_ATTACK_SUCCESS_R | 攻击 | 捕食 |
| 109 | 109 | 衔接捕食冲刺（左） | TO_CATCH_DASH_L | 移动/待机 | 捕食 |
| 110 | 110 | 衔接捕食冲刺（右） | TO_CATCH_DASH_R | 移动/待机 | 捕食 |
| 111 | 111 | 衔接捕食投掷（左） | TO_CATCH_THROW_L | 攻击 | 捕食 |
| 112 | 112 | 衔接捕食投掷（右） | TO_CATCH_THROW_R | 攻击 | 捕食 |
| 113 | 113 | 捕食终结拳（左） | CATCH_FINISH_PUNCH_L | 攻击 | 捕食 |
| 114 | 114 | 捕食终结拳（右） | CATCH_FINISH_PUNCH_R | 攻击 | 捕食 |
| 115 | 115 | 捕食爪击（左） | CATCH_CLAW_ATTACK_L | 攻击 | 捕食爪击 |
| 116 | 116 | 捕食爪击（右） | CATCH_CLAW_ATTACK_R | 攻击 | 捕食爪击 |
| 117 | 117 | 捕食爪击落空（左） | CATCH_CLAW_ATTACK_MISS_L | 攻击 | 捕食爪击 |
| 118 | 118 | 捕食爪击落空（右） | CATCH_CLAW_ATTACK_MISS_R | 攻击 | 捕食爪击 |
| 119 | 119 | 捕食爪击成功（左） | CATCH_CLAW_ATTACK_SUCCESS_L | 攻击 | 捕食爪击 |
| 120 | 120 | 捕食爪击成功（右） | CATCH_CLAW_ATTACK_SUCCESS_R | 攻击 | 捕食爪击 |
| 121 | 121 | 衔接捕食爪击成功（左） | TO_CATCH_CLAW_ATTACK_SUCCESS_L | 攻击 | 捕食爪击 |
| 122 | 122 | 衔接捕食爪击成功（右） | TO_CATCH_CLAW_ATTACK_SUCCESS_R | 攻击 | 捕食爪击 |
| 123 | 123 | 睡眠 | SLEEP | 移动/待机 | — |
| 124 | 124 | 睡眠结束 | SLEEP_END | 移动/待机 | — |
| 125 | 125 | 濒死睡眠 | DYING_SLEEP | 移动/待机 | — |
| 126 | 126 | 濒死睡眠结束 | DYING_SLEEP_END | 移动/待机 | — |
| 127 | 127 | 标记 | MARKING | 移动/待机 | — |
| 128 | 128 | 饮水 | DRINK | 移动/待机 | — |
| 129 | 129 | 进食 | EAT | 移动/待机 | — |
| 130 | 130 | 进食恢复 | EAT_TO_RECOVER | 移动/待机 | — |
| 131 | 131 | 捕食者进食 | PREDATOR_EAT | 移动/待机 | — |
| 132 | 132 | 捕食者放弃 | PREDATOR_GIVE_UP | 攻击 | — |
| 133 | 133 | 捕食者攻击 | PREDATOR_ATTACK | 攻击 | — |
| 134 | 134 | 捕食者攻击二段 | PREDATOR_ATTACK2 | 攻击 | — |
| 135 | 135 | 捕食者攻击三段 | PREDATOR_ATTACK3 | 攻击 | — |
| 136 | 136 | 食尸 | CORPSE_EAT | 移动/待机 | — |
| 137 | 137 | 晒太阳 | SUNBATH | 移动/待机 | — |
| 138 | 138 | 晒太阳结束 | SUNBATH_END | 移动/待机 | — |
| 139 | 139 | 晒太阳二段 | SUNBATH2 | 移动/待机 | — |
| 140 | 140 | 晒太阳二段结束 | SUNBATH2_END | 移动/待机 | — |
| 141 | 141 | 放松 | REFRESH | 移动/待机 | — |
| 142 | 142 | 轻受击 | DAMAGE_LOW | 受击 | — |
| 143 | 143 | 轻受击倒地判定 | DAMAGE_LOW_DOWN_AVOID_CHECK | 受击 | — |
| 144 | 144 | 轻受击倒地判定二 | DAMAGE_LOW_DOWN_AVOID_CHECK2 | 受击 | — |
| 145 | 145 | 重受击 | DAMAGE_HIGH | 受击 | — |
| 146 | 146 | 重受击倒地判定 | DAMAGE_HIGH_DOWN_AVOID_CHECK | 受击 | — |
| 147 | 147 | 重受击倒地判定二 | DAMAGE_HIGH_DOWN_AVOID_CHECK2 | 受击 | — |
| 148 | 148 | 断尾受击 | DAMAGE_TAIL_BREAK | 受击 | — |
| 149 | 149 | 倒地 | DAMAGE_DOWN | 受击 | — |
| 150 | 150 | 倒地判定 | DAMAGE_DOWN_DOWN_AVOID_CHECK | 受击 | — |
| 151 | 151 | 接受骑乘 | DAMAGE_RIDE_ACCEPT | 受击 | — |
| 152 | 152 | 骑乘倒地 | DAMAGE_RIDE_DOWN | 受击 | — |
| 153 | 153 | 坠落地面 | DAMAGE_DROP_TO_GROUND | 受击 | — |
| 154 | 154 | 坠落地面判定 | DAMAGE_DROP_TO_GROUND_DOWN_AVOID_CHECK | 受击 | — |
| 155 | 155 | 闪光受击 | DAMAGE_FLASH | 受击 | — |
| 156 | 156 | 闪光受击（飞行） | DAMAGE_FLASH_FLY | 受击 | — |
| 157 | 157 | 麻痹 | DAMAGE_PARALYSE | 受击 | — |
| 158 | 158 | 麻痹（飞行） | DAMAGE_PARALYSE_FLY | 受击 | — |
| 159 | 159 | 麻痹循环（飞行） | DAMAGE_PARALYSE_FLY_LOOP | 受击 | — |
| 160 | 160 | 睡眠受击 | DAMAGE_SLEEP | 受击 | — |
| 161 | 161 | 睡眠结束 | DAMAGE_SLEEP_END | 受击 | — |
| 162 | 162 | 睡眠（飞行） | DAMAGE_SLEEP_FLY | 受击 | — |
| 163 | 163 | 睡眠循环（飞行） | DAMAGE_SLEEP_FLY_LOOP | 受击 | — |
| 164 | 164 | 眩晕 | DAMAGE_STUN | 受击 | — |
| 165 | 165 | 眩晕（飞行） | DAMAGE_STUN_FLY | 受击 | — |
| 166 | 166 | 眩晕循环（飞行） | DAMAGE_STUN_FLY_LOOP | 受击 | — |
| 167 | 167 | 落地摔落 | DAMAGE_FLOOR_FALL | 受击 | — |
| 168 | 168 | 落地摔落拳 | DAMAGE_FLOOR_FALL_PUNCH | 受击 | — |
| 169 | 169 | 陷阱坠落 | DAMAGE_TRAP_FALL | 受击 | — |
| 170 | 170 | 陷阱坠落拳 | DAMAGE_TRAP_FALL_PUNCH | 受击 | — |
| 171 | 171 | 陷阱回避 | DAMAGE_TRAP_AVOID | 受击 | — |
| 172 | 172 | 坠落状态结束 | DAMAGE_FALL_CONDITION_END | 受击 | — |
| 173 | 173 | 陷阱坠落麻痹 | DAMAGE_TRAP_FALL_PARALYSE | 受击 | — |
| 174 | 174 | 陷阱坠落睡眠 | DAMAGE_TRAP_FALL_SLEEP | 受击 | — |
| 175 | 175 | 陷阱坠落眩晕 | DAMAGE_TRAP_FALL_STUN | 受击 | — |
| 176 | 176 | 陷阱麻痹 | DAMAGE_TRAP_PARALYSE | 受击 | — |
| 177 | 177 | 陷阱麻痹解除 | DAMAGE_TRAP_PARALYSE_BREAK | 受击 | — |
| 178 | 178 | 音爆受击 | DAMAGE_SOUND | 受击 | — |
| 179 | 179 | 藤蔓受击 | DAMAGE_IVY | 受击 | — |
| 180 | 180 | 猫陷阱受击 | DAMAGE_TRAP_CAT | 受击 | — |
| 181 | 181 | 面具陷阱受击 | DAMAGE_TRAP_MASK | 受击 | — |
| 182 | 182 | 面具陷阱受击（飞行） | DAMAGE_TRAP_MASK_FLY | 受击 | — |
| 183 | 183 | 随从地雷受击 | DAMAGE_OTOMO_MINE | 受击 | — |
| 184 | 184 | 击龙枪受击 | DAMAGE_DRAGON_CANNON | 受击 | — |
| 185 | 185 | 击龙枪受击（飞行） | DAMAGE_DRAGON_CANNON_FLY | 受击 | — |
| 186 | 186 | 落石受击 | DAMAGE_ROCK | 受击 | — |
| 187 | 187 | 落石受击（飞行） | DAMAGE_ROCK_FLY | 受击 | — |
| 188 | 188 | 水滑 | DAMAGE_WATER_SLIDE | 受击 | — |
| 189 | 189 | 水滑坠落 | DAMAGE_WATER_SLIDE_FALL | 受击 | — |
| 190 | 190 | 流沙滑 | DAMAGE_QUICKSAND_SLIDE | 受击 | — |
| 191 | 191 | 流沙滑坠落 | DAMAGE_QUICKSAND_SLIDE_FALL | 受击 | — |
| 192 | 192 | 雪崩预兆 | DAMAGE_AVALANCHE_OMEN | 受击 | — |
| 193 | 193 | 雪崩滑落 | DAMAGE_AVALANCHE_SLIDE | 受击 | — |
| 194 | 194 | 雪崩滑落倒地 | DAMAGE_AVALANCHE_SLIDE_DOWN | 受击 | — |
| 195 | 195 | 捕获 | DAMAGE_CAPTURE | 受击 | — |
| 196 | 196 | 捕获倒地 | DAMAGE_CAPTURE_FALLED | 受击 | — |
| 198 | 198 | 倒地回避开始 | DAMAGE_DOWN_AVOID_START | 受击 | — |
| 199 | 199 | 倒地回避开始（积分重置） | DAMAGE_DOWN_AVOID_START_SCORE_RESET | 受击 | — |
| 200 | 200 | TO_DAMAGE_DOWN_AVOID_SUCCESS | TO_DAMAGE_DOWN_AVOID_SUCCESS | 攻击 | — |
| 201 | 201 | TO_DAMAGE_DOWN_AVOID_FAILED | TO_DAMAGE_DOWN_AVOID_FAILED | 攻击 | — |
| 202 | 202 | 倒地回避成功攻击 | DAMAGE_DOWN_AVOID_SUCCESS_ATTACK | 受击 | — |
| 203 | 203 | TO_DAMAGE_DOWN_AVOID_SUCCESS_ATTACK | TO_DAMAGE_DOWN_AVOID_SUCCESS_ATTACK | 攻击 | — |
| 204 | 204 | TO_TO_DAMAGE_DOWN_AVOID_SUCCESS_ATTACK | TO_TO_DAMAGE_DOWN_AVOID_SUCCESS_ATTACK | 攻击 | — |
| 205 | 205 | 死亡 | DIE | 死亡 | — |
| 206 | 206 | 死亡（飞行） | DIE_FLY | 死亡 | — |
| 207 | 207 | 死亡（反击） | DIE_COUNTER | 死亡 | — |
| 208 | 208 | 死亡（陷阱坠落） | DIE_TRAP_FALL | 死亡 | — |
| 209 | 209 | 死亡（倒地） | DIE_DOWN | 死亡 | — |
| 210 | 210 | 死亡（水滑坠落） | DIE_WATER_SLIDE_FALL | 死亡 | — |
| 211 | 211 | 落回地面 | RETURN_FALL_FLOOR | 移动/待机 | — |
| 212 | 212 | 头部骑乘愤怒 | RIDE_RAGE_HEAD | 骑乘 | — |
| 213 | 213 | 头部骑乘愤怒二段 | RIDE_RAGE_HEAD_LV2 | 骑乘 | — |
| 214 | 214 | 身体骑乘愤怒 | RIDE_RAGE_BODY | 骑乘 | — |
| 215 | 215 | 身体骑乘愤怒二段 | RIDE_RAGE_BODY_LV2 | 骑乘 | — |
| 216 | 216 | 骑乘：RAGE_CRASH_HEAD | RIDE_RAGE_CRASH_HEAD | 骑乘 | — |
| 217 | 217 | 骑乘：RAGE_CRASH_HEAD_LV2 | RIDE_RAGE_CRASH_HEAD_LV2 | 骑乘 | — |
| 218 | 218 | 骑乘：RAGE_CRASH_BODY | RIDE_RAGE_CRASH_BODY | 骑乘 | — |
| 219 | 219 | 骑乘：RAGE_CRASH_BODY_LV2 | RIDE_RAGE_CRASH_BODY_LV2 | 骑乘 | — |
| 220 | 220 | 骑乘疲惫 | RIDE_TIRED | 骑乘 | — |
| 221 | 221 | 骑乘等待 | RIDE_WAIT | 骑乘 | — |
| 222 | 222 | 飞翔爪：INITIATE | CLAW_GRAB_INITIATE | 飞翔爪 | — |
| 223 | 223 | 飞翔爪：CARRY | CLAW_GRAB_CARRY | 飞翔爪 | — |
| 224 | 224 | 飞翔爪：TURN_L | CLAW_GRAB_TURN_L | 飞翔爪 | — |
| 225 | 225 | 飞翔爪：TURN_R | CLAW_GRAB_TURN_R | 飞翔爪 | — |
| 226 | 226 | 飞翔爪：HIT_WALL | CLAW_GRAB_HIT_WALL | 飞翔爪 | — |
| 227 | 227 | 飞翔爪：HIT_GIMMICK | CLAW_GRAB_HIT_GIMMICK | 飞翔爪 | — |
| 228 | 228 | 飞翔爪：FALL_DOWN | CLAW_GRAB_FALL_DOWN | 飞翔爪 | — |
| 229 | 229 | 飞翔爪：CHANCE | CLAW_GRAB_CHANCE | 飞翔爪 | — |
| 230 | 230 | 飞翔爪：CHANCE_EXTEND | CLAW_GRAB_CHANCE_EXTEND | 飞翔爪 | — |
| 231 | 231 | 与 EM002 缠斗：调停 | GRAPPLE_WITH_EM002_MEDIATION | 缠斗 | — |
| 232 | 232 | 与 EM002 缠斗：第一段 | GRAPPLE_WITH_EM002_FIRST | 缠斗 | — |
| 233 | 233 | 与 EM002 缠斗：第二段 | GRAPPLE_WITH_EM002_SECOND | 缠斗 | — |
| 234 | 234 | 与 EM002 缠斗：结束 | GRAPPLE_WITH_EM002_END | 缠斗 | — |
| 235 | 235 | 与 EM018 缠斗：调停 | GRAPPLE_WITH_EM018_MEDIATION | 缠斗 | — |
| 236 | 236 | 与 EM018 缠斗：第一段 | GRAPPLE_WITH_EM018_FIRST | 缠斗 | — |
| 237 | 237 | 与 EM018 缠斗：第二段 | GRAPPLE_WITH_EM018_SECOND | 缠斗 | — |
| 238 | 238 | 与 EM018 缠斗：结束 | GRAPPLE_WITH_EM018_END | 缠斗 | — |
| 239 | 239 | 与 EM102 缠斗：调停 | GRAPPLE_WITH_EM102_MEDIATION | 缠斗 | — |
| 240 | 240 | 与 EM102 缠斗：第一段 | GRAPPLE_WITH_EM102_FIRST | 缠斗 | — |
| 241 | 241 | 与 EM102 缠斗：第二段 | GRAPPLE_WITH_EM102_SECOND | 缠斗 | — |
| 242 | 242 | 与 EM102 缠斗：结束 | GRAPPLE_WITH_EM102_END | 缠斗 | — |
| 243 | 243 | 与 EM110 缠斗：调停 | GRAPPLE_WITH_EM110_MEDIATION | 缠斗 | — |
| 244 | 244 | 与 EM110 缠斗：第一段 | GRAPPLE_WITH_EM110_FIRST | 缠斗 | — |
| 245 | 245 | 与 EM110 缠斗：第二段 | GRAPPLE_WITH_EM110_SECOND | 缠斗 | — |
| 246 | 246 | 与 EM110 缠斗：结束 | GRAPPLE_WITH_EM110_END | 缠斗 | — |
| 247 | 247 | 与 EM111 缠斗：调停 | GRAPPLE_WITH_EM111_MEDIATION | 缠斗 | — |
| 248 | 248 | 与 EM111 缠斗：第一段 | GRAPPLE_WITH_EM111_FIRST | 缠斗 | — |
| 249 | 249 | 与 EM111 缠斗：第二段 | GRAPPLE_WITH_EM111_SECOND | 缠斗 | — |
| 250 | 250 | 与 EM111 缠斗：结束 | GRAPPLE_WITH_EM111_END | 缠斗 | — |
| 251 | 251 | 与 EM043 缠斗：调停 | GRAPPLE_WITH_EM043_MEDIATION | 缠斗 | — |
| 252 | 252 | 与 EM043 缠斗：被调停 | GRAPPLE_WITH_EM043_MEDIATION_RECEIVER | 缠斗 | — |
| 253 | 253 | 与 EM043 缠斗：第一段 | GRAPPLE_WITH_EM043_FIRST | 缠斗 | — |
| 254 | 254 | 与 EM043 缠斗：第二段 | GRAPPLE_WITH_EM043_SECOND | 缠斗 | — |
| 255 | 255 | 与 EM043 缠斗：结束 | GRAPPLE_WITH_EM043_END | 缠斗 | — |
| 256 | 256 | 与 EM011 缠斗：调停 | GRAPPLE_WITH_EM011_MEDIATION | 缠斗 | — |
| 257 | 257 | 与 EM011 缠斗：第一段 | GRAPPLE_WITH_EM011_FIRST | 缠斗 | — |
| 258 | 258 | 与 EM011 缠斗：第二段 | GRAPPLE_WITH_EM011_SECOND | 缠斗 | — |
| 259 | 259 | 与 EM011 缠斗：第三段 | GRAPPLE_WITH_EM011_THIRD | 缠斗 | — |
| 260 | 260 | 与 EM011 缠斗：第四段 | GRAPPLE_WITH_EM011_FOURTH | 缠斗 | — |
| 261 | 261 | 与 EM011 缠斗：第五段 | GRAPPLE_WITH_EM011_FIFTH | 缠斗 | — |
| 262 | 262 | 与 EM011 缠斗：第六段 | GRAPPLE_WITH_EM011_SIXTH | 缠斗 | — |
| 263 | 263 | 与 EM011 缠斗：结束（角） | GRAPPLE_WITH_EM011_END_HORN | 缠斗 | — |
| 264 | 264 | 与 EM011 缠斗：结束 | GRAPPLE_WITH_EM011_END | 缠斗 | — |
| 265 | 265 | 与 EM103 缠斗：调停 | GRAPPLE_WITH_EM103_MEDIATION | 缠斗 | — |
| 266 | 266 | 与 EM103 缠斗：被调停 | GRAPPLE_WITH_EM103_MEDIATION_RECEIVER | 缠斗 | — |
| 267 | 267 | 与 EM103 缠斗：第一段 | GRAPPLE_WITH_EM103_FIRST | 缠斗 | — |
| 268 | 268 | 与 EM103 缠斗：第二段 | GRAPPLE_WITH_EM103_SECOND | 缠斗 | — |
| 269 | 269 | 与 EM103 缠斗：结束 | GRAPPLE_WITH_EM103_END | 缠斗 | — |
| 270 | 270 | 与 EM024 缠斗：调停 | GRAPPLE_WITH_EM024_MEDIATION | 缠斗 | — |
| 271 | 271 | 与 EM024 缠斗：被调停 | GRAPPLE_WITH_EM024_MEDIATION_RECEIVER | 缠斗 | — |
| 272 | 272 | 与 EM024 缠斗：调整等待 | GRAPPLE_WITH_EM024_ADJUST_WAIT | 缠斗 | — |
| 273 | 273 | 与 EM024 缠斗：开始 | GRAPPLE_WITH_EM024_START | 缠斗 | — |
| 274 | 274 | 与 EM024 缠斗：持续 | GRAPPLE_WITH_EM024_CONST | 缠斗 | — |
| 275 | 275 | 与 EM024 缠斗：结束 | GRAPPLE_WITH_EM024_END | 缠斗 | — |
| 276 | 276 | 与 EM027 缠斗：调停 | GRAPPLE_WITH_EM027_MEDIATION | 缠斗 | — |
| 277 | 277 | 与 EM027 缠斗：被调停 | GRAPPLE_WITH_EM027_MEDIATION_RECEIVER | 缠斗 | — |
| 278 | 278 | 与 EM027 缠斗：开始 | GRAPPLE_WITH_EM027_START | 缠斗 | — |
| 279 | 279 | 与 EM027 缠斗：持续 | GRAPPLE_WITH_EM027_CONST | 缠斗 | — |
| 280 | 280 | 与 EM027 缠斗：结束 | GRAPPLE_WITH_EM027_END | 缠斗 | — |
| 281 | 281 | 与 EM026 缠斗：调停 | GRAPPLE_WITH_EM026_MEDIATION | 缠斗 | — |
| 282 | 282 | 与 EM026 缠斗：被调停 | GRAPPLE_WITH_EM026_MEDIATION_RECEIVER | 缠斗 | — |
| 283 | 283 | 与 EM026 缠斗：开始 | GRAPPLE_WITH_EM026_START | 缠斗 | — |
| 284 | 284 | 与 EM026 缠斗：持续 | GRAPPLE_WITH_EM026_CONST | 缠斗 | — |
| 285 | 285 | 与 EM026 缠斗：结束 | GRAPPLE_WITH_EM026_END | 缠斗 | — |
| 286 | 286 | 与 EM115 缠斗：调停 | GRAPPLE_WITH_EM115_MEDIATION | 缠斗 | — |
| 287 | 287 | 与 EM115 缠斗：被调停 | GRAPPLE_WITH_EM115_MEDIATION_RECEIVER | 缠斗 | — |
| 288 | 288 | 与 EM115 缠斗：开始 | GRAPPLE_WITH_EM115_START | 缠斗 | — |
| 289 | 289 | 与 EM115 缠斗：持续 | GRAPPLE_WITH_EM115_CONST | 缠斗 | — |
| 290 | 290 | 与 EM115 缠斗：结束 | GRAPPLE_WITH_EM115_END | 缠斗 | — |
| 291 | 291 | 与 EM124 缠斗：调停 | GRAPPLE_WITH_EM124_MEDIATION | 缠斗 | — |
| 292 | 292 | 与 EM124 缠斗：被调停 | GRAPPLE_WITH_EM124_MEDIATION_RECEIVER | 缠斗 | — |
| 293 | 293 | 与 EM124 缠斗：调整等待 | GRAPPLE_WITH_EM124_ADJUST_WAIT | 缠斗 | — |
| 294 | 294 | 与 EM124 缠斗：开始 | GRAPPLE_WITH_EM124_START | 缠斗 | — |
| 295 | 295 | 与 EM124 缠斗：持续 | GRAPPLE_WITH_EM124_CONST | 缠斗 | — |
| 296 | 296 | 与 EM124 缠斗：结束 | GRAPPLE_WITH_EM124_END | 缠斗 | — |
| 297 | 297 | 与 EM125 缠斗：调停 | GRAPPLE_WITH_EM125_MEDIATION | 缠斗 | — |
| 298 | 298 | 与 EM125 缠斗：被调停 | GRAPPLE_WITH_EM125_MEDIATION_RECEIVER | 缠斗 | — |
| 299 | 299 | 与 EM125 缠斗：调整等待 | GRAPPLE_WITH_EM125_ADJUST_WAIT | 缠斗 | — |
| 300 | 300 | 与 EM125 缠斗：开始 | GRAPPLE_WITH_EM125_START | 缠斗 | — |
| 301 | 301 | 与 EM125 缠斗：持续 | GRAPPLE_WITH_EM125_CONST | 缠斗 | — |
| 302 | 302 | 与 EM125 缠斗：结束 | GRAPPLE_WITH_EM125_END | 缠斗 | — |
| 303 | 303 | 摆动气功波（左） | SWING_KIAI_BEAM_L | 攻击 | 摆动气功波 |
| 304 | 304 | 摆动气功波（右） | SWING_KIAI_BEAM_R | 攻击 | 摆动气功波 |
| 305 | 305 | 摆动气功波二段（左） | SWING_KIAI_BEAM_L2 | 攻击 | 摆动气功波 |
| 306 | 306 | 摆动气功波二段（右） | SWING_KIAI_BEAM_R2 | 攻击 | 摆动气功波 |
| 308 | 308 | 跳跃气功连弹（主体） | JUMP_KIAI_MULTI_BULLET_MAIN | 攻击 | 跳跃气功连弹 |
| 310 | 310 | 俯冲拳（起手二） | DIVE_PUNCH_START2 | 攻击 | 俯冲拳 |
| 311 | 311 | 俯冲拳（起手三） | DIVE_PUNCH_START3 | 攻击 | 俯冲拳 |
| 312 | 312 | 俯冲拳主体（左） | DIVE_PUNCH_MAIN_L | 攻击 | 俯冲拳 |
| 313 | 313 | 俯冲拳主体（右） | DIVE_PUNCH_MAIN_R | 攻击 | 俯冲拳 |
| 314 | 314 | 俯冲拳收尾（左） | DIVE_PUNCH_END_L | 攻击 | 俯冲拳 |
| 315 | 315 | 俯冲拳收尾（右） | DIVE_PUNCH_END_R | 攻击 | 俯冲拳 |
| 317 | 317 | 激昂捕食成功（左） | EX_CATCH_ATTACK_SUCCESS_L | 红手专属 | 激昂捕食 |
| 318 | 318 | 激昂捕食成功（右） | EX_CATCH_ATTACK_SUCCESS_R | 红手专属 | 激昂捕食 |
| 319 | 319 | 激昂捕食成功主体（左） | EX_CATCH_ATTACK_SUCCESS_MAIN_L | 红手专属 | 激昂捕食 |
| 320 | 320 | 激昂捕食成功主体（右） | EX_CATCH_ATTACK_SUCCESS_MAIN_R | 红手专属 | 激昂捕食 |
| 321 | 321 | 激昂捕食爪击成功（左） | EX_CATCH_CLAW_ATTACK_SUCCESS_L | 红手专属 | — |
| 322 | 322 | 激昂捕食爪击成功（右） | EX_CATCH_CLAW_ATTACK_SUCCESS_R | 红手专属 | — |
| 323 | 323 | 激昂捕食成功拳（左） | EX_CATCH_ATTACK_SUCCESS_PUNCH_L | 红手专属 | 激昂捕食 |
| 324 | 324 | 激昂捕食成功拳（右） | EX_CATCH_ATTACK_SUCCESS_PUNCH_R | 红手专属 | 激昂捕食 |
| 329 | 329 | 激昂衔接回旋（左） | EX_TO_JUMP_ROLLING_ATTACK_L | 红手专属 | 激昂回旋攻击 |
| 330 | 330 | 激昂衔接回旋（右） | EX_TO_JUMP_ROLLING_ATTACK_R | 红手专属 | 激昂回旋攻击 |
| 331 | 331 | 激昂回旋收尾 | EX_JUMP_ROLLING_ATTACK_END | 红手专属 | 激昂回旋攻击 |
| 332 | 332 | 激昂N捕食成功（左） | EX_N_CATCH_ATTACK_SUCCESS_L | 红手专属 | 激昂 N 捕食 |
| 333 | 333 | 激昂N捕食成功（右） | EX_N_CATCH_ATTACK_SUCCESS_R | 红手专属 | 激昂 N 捕食 |
| 334 | 334 | 激昂N捕食成功主体（左） | EX_N_CATCH_ATTACK_SUCCESS_MAIN_L | 红手专属 | 激昂 N 捕食 |
| 335 | 335 | 激昂N捕食成功主体（右） | EX_N_CATCH_ATTACK_SUCCESS_MAIN_R | 红手专属 | 激昂 N 捕食 |
| 336 | 336 | 激昂N捕食成功投掷（左） | EX_N_CATCH_ATTACK_SUCCESS_THROW_L | 红手专属 | 激昂 N 捕食 |
| 337 | 337 | 激昂N捕食成功投掷（右） | EX_N_CATCH_ATTACK_SUCCESS_THROW_R | 红手专属 | 激昂 N 捕食 |
| 338 | 338 | 激昂N捕食爪击成功（左） | EX_N_CATCH_CLAW_ATTACK_SUCCESS_L | 红手专属 | — |
| 339 | 339 | 激昂N捕食爪击成功（右） | EX_N_CATCH_CLAW_ATTACK_SUCCESS_R | 红手专属 | — |
| 340 | 340 | 激昂N捕食终结拳（左） | EX_N_CATCH_FINISH_PUNCH_L | 红手专属 | 激昂 N 捕食 |
| 341 | 341 | 激昂N捕食终结拳（右） | EX_N_CATCH_FINISH_PUNCH_R | 红手专属 | 激昂 N 捕食 |
| 342 | 342 | 攻击机会二 | ATTACK_CHANCE2 | 攻击 | — |
| 345 | 345 | 扶墙激光回待机（左） | GRAB_WALL_SWING_KIAI_BEAM_TO_IDLE_L | 移动/待机 | 扶墙激光 |
| 346 | 346 | 扶墙激光回待机（右） | GRAB_WALL_SWING_KIAI_BEAM_TO_IDLE_R | 移动/待机 | 扶墙激光 |
| 347 | 347 | 退红手（受击二） | DAMAGE_PUMP_UP_OFF2 | 受击 | — |
| 348 | 348 | 假动作 | DUMMY | 攻击 | — |

## 四、全量动作表（349 个）

| 序号 | ID | 中文名称 | 英文名称 | 分类 | 已绑定 | 所属连招 |
|---|---|---|---|---|---|---|
| 0 | 0 | （空） |  | 空 | 否 | — |
| 1 | 1 | 待机 | IDLE | 移动/待机 | 否 | — |
| 2 | 2 | 疲惫待机 | IDLE_TIRED | 移动/待机 | 否 | — |
| 3 | 3 | 战斗待机 | IDLE_COMBAT | 移动/待机 | 否 | — |
| 4 | 4 | 战斗疲惫待机 | IDLE_COMBAT_TIRED | 移动/待机 | 否 | — |
| 5 | 5 | 走路 | WALK | 移动/待机 | 否 | — |
| 6 | 6 | 战斗走路 | WALK_COMBAT | 移动/待机 | 否 | — |
| 7 | 7 | 疲惫走路 | WALK_TIRED | 移动/待机 | 否 | — |
| 8 | 8 | 搜索走路 | WALK_SERACH | 移动/待机 | 否 | — |
| 9 | 9 | 冲刺 | DASH | 移动/待机 | 否 | — |
| 10 | 10 | 战斗冲刺 | DASH_COMBAT | 移动/待机 | 否 | — |
| 11 | 11 | 疲惫冲刺 | DASH_TIRED | 移动/待机 | 否 | — |
| 12 | 12 | 狭窄冲刺 | DASH_TIGHT | 移动/待机 | 否 | — |
| 13 | 13 | 隧道冲刺 | DASH_TUNNEL | 移动/待机 | 否 | — |
| 14 | 14 | 狐狸步（特殊步态） | FOX_WALK | 移动/待机 | 否 | — |
| 15 | 15 | 濒死行走 | DYING_WALK | 移动/待机 | 否 | — |
| 16 | 16 | 破门 | GATE_BREAK | 攻击 | 否 | — |
| 17 | 17 | 威吓 | THREAT | 移动/待机 | 否 | — |
| 18 | 18 | 短威吓 | THREAT_SHORT | 移动/待机 | 否 | — |
| 19 | 19 | 恐吓 | INTIMIDATION | 移动/待机 | 否 | — |
| 20 | 20 | 起跳 | JUMP_UP | 攻击 | 否 | — |
| 21 | 21 | 落下 | JUMP_DOWN | 攻击 | 否 | — |
| 22 | 22 | 高处起跳 | JUMP_UP_HIGH | 攻击 | 否 | — |
| 23 | 23 | 高处落下 | JUMP_DOWN_HIGH | 攻击 | 否 | — |
| 24 | 24 | 墙面跳上攻击 | JUMP_ATTACK_WALL_UP | 攻击 | 否 | — |
| 25 | 25 | 墙面跳下攻击 | JUMP_ATTACK_WALL_DOWN | 攻击 | 否 | — |
| 26 | 26 | 双层地板跳上 | DOUBLE_FLOOR_JUMP_UP | 攻击 | 否 | — |
| 27 | 27 | 双层地板跳下 | DOUBLE_FLOOR_JUMP_DOWN | 攻击 | 否 | — |
| 28 | 28 | 生命搜索一 | LIFE_SEARCH_1 | 移动/待机 | 否 | — |
| 29 | 29 | 生命搜索二 | LIFE_SEARCH_2 | 移动/待机 | 否 | — |
| 30 | 30 | 生命搜索三 | LIFE_SEARCH_3 | 移动/待机 | 否 | — |
| 31 | 31 | 生命搜索四 | LIFE_SEARCH_4 | 移动/待机 | 否 | — |
| 32 | 32 | 生命搜索五 | LIFE_SEARCH_5 | 移动/待机 | 否 | — |
| 33 | 33 | 丢失目标搜索 | LOST_SEARCH | 移动/待机 | 否 | — |
| 34 | 34 | 半丢失搜索（前） | HALF_LOST_SEARCH_FRONT | 移动/待机 | 否 | — |
| 35 | 35 | 半丢失搜索（后） | HALF_LOST_SEARCH_BACK | 移动/待机 | 否 | — |
| 36 | 36 | 嗅探（短） | SNIFF_S | 移动/待机 | 否 | — |
| 37 | 37 | 嗅探（长） | SNIFF_L | 移动/待机 | 否 | — |
| 38 | 38 | 战斗嗅探（短） | SNIFF_COMBAT_S | 移动/待机 | 否 | — |
| 39 | 39 | 战斗嗅探（长） | SNIFF_COMBAT_L | 移动/待机 | 否 | — |
| 40 | 40 | 草丛窥视搜索 | PEEP_GRASS_SEARCH | 移动/待机 | 否 | — |
| 41 | 41 | 吼叫 | ROAR | 移动/待机 | 否 | — |
| 42 | 42 | 攻击机会 | ATTACK_CHANCE | 攻击 | 否 | — |
| 43 | 43 | 转身 | TURN | 移动/待机 | 否 | — |
| 44 | 44 | 快速转身 | QUICK_TURN | 移动/待机 | 否 | — |
| 45 | 45 | 后转身 | BACK_TURN | 移动/待机 | 否 | — |
| 46 | 46 | 后转身（直） | BACK_TURN_STRAIGHT | 移动/待机 | 否 | — |
| 47 | 47 | 后转身（短） | BACK_TURN_SHORT | 移动/待机 | 否 | — |
| 48 | 48 | 后转身（短直） | BACK_TURN_SHORT_STRAIGHT | 移动/待机 | 否 | — |
| 49 | 49 | 左踏步 | STEP_L | 移动/待机 | 否 | — |
| 50 | 50 | 右踏步 | STEP_R | 移动/待机 | 否 | — |
| 51 | 51 | 前踏步 | STEP_FRONT | 移动/待机 | 否 | — |
| 52 | 52 | 气功波 | KIAI_BEAM | 攻击 | 是 | — |
| 53 | 53 | 跳跃气功弹 | JUMP_KIAI_BULLET | 攻击 | 否 | — |
| 54 | 54 | 跳跃回旋攻击 | JUMP_ROLLING_ATTACK | 攻击 | 是 | 跳跃回旋攻击 |
| 55 | 55 | 衔接跳跃回旋（左） | TO_JUMP_ROLLING_ATTACK_L | 攻击 | 否 | 跳跃回旋攻击 |
| 56 | 56 | 二段衔接跳跃回旋（左） | TO_TO_JUMP_ROLLING_ATTACK_L | 攻击 | 否 | 跳跃回旋攻击 |
| 57 | 57 | 三段衔接跳跃回旋（左） | TO_TO_TO_JUMP_ROLLING_ATTACK_L | 攻击 | 否 | 跳跃回旋攻击 |
| 58 | 58 | 衔接跳跃回旋（右） | TO_JUMP_ROLLING_ATTACK_R | 攻击 | 否 | 跳跃回旋攻击 |
| 59 | 59 | 二段衔接跳跃回旋（右） | TO_TO_JUMP_ROLLING_ATTACK_R | 攻击 | 否 | 跳跃回旋攻击 |
| 60 | 60 | 三段衔接跳跃回旋（右） | TO_TO_TO_JUMP_ROLLING_ATTACK_R | 攻击 | 否 | 跳跃回旋攻击 |
| 61 | 61 | 连打 | DEMPSEY_ATTACK | 攻击 | 是 | 连打（Dempsey） |
| 62 | 62 | 衔接连打（左） | TO_DEMPSEY_ATTACK_L | 攻击 | 否 | 连打（Dempsey） |
| 63 | 63 | 衔接连打（右） | TO_DEMPSEY_ATTACK_R | 攻击 | 否 | 连打（Dempsey） |
| 64 | 64 | 连打二段 | DEMPSEY_ATTACK_2 | 攻击 | 否 | 连打（Dempsey） |
| 65 | 65 | 衔接连打二段（左） | TO_DEMPSEY_ATTACK_2_L | 攻击 | 否 | 连打（Dempsey） |
| 66 | 66 | 衔接连打二段（右） | TO_DEMPSEY_ATTACK_2_R | 攻击 | 否 | 连打（Dempsey） |
| 67 | 67 | 连打三段 | DEMPSEY_ATTACK_3 | 攻击 | 否 | 连打（Dempsey） |
| 68 | 68 | 衔接连打三段（左） | TO_DEMPSEY_ATTACK_3_L | 攻击 | 否 | 连打（Dempsey） |
| 69 | 69 | 衔接连打三段（右） | TO_DEMPSEY_ATTACK_3_R | 攻击 | 否 | 连打（Dempsey） |
| 70 | 70 | 回旋攻击 | SPIN_ATTACK | 攻击 | 是 | — |
| 71 | 71 | 回旋攻击（直） | SPIN_ATTACK_STRAIGHT | 攻击 | 否 | — |
| 72 | 72 | Z 字步 | ZIGZAG_STEP | 移动/待机 | 是 | Z 字步 |
| 73 | 73 | Z 字步二段 | ZIGZAG_STEP_2 | 移动/待机 | 否 | Z 字步 |
| 74 | 74 | Z 字步（直） | ZIGZAG_STEP_STRAIGHT | 移动/待机 | 否 | Z 字步 |
| 75 | 75 | 泰山压顶 | BODY_PRESS | 攻击 | 是 | 泰山压顶 |
| 76 | 76 | 衔接泰山压顶（左） | TO_BODY_PRESS_L | 攻击 | 否 | 泰山压顶 |
| 77 | 77 | 衔接泰山压顶（右） | TO_BODY_PRESS_R | 攻击 | 否 | 泰山压顶 |
| 78 | 78 | 三连拳 | TRIPLE_PUNCH_B | 攻击 | 是 | 三连拳 / 四连拳 |
| 79 | 79 | 三连拳（下） | TRIPLE_PUNCH_D | 攻击 | 否 | 三连拳 / 四连拳 |
| 80 | 80 | 后踢 | BACK_KICK | 攻击 | 是 | — |
| 81 | 81 | 特殊跳跃攻击 | SPECIAL_JUMP_ATTACK | 攻击 | 是 | 特殊跳跃攻击 |
| 82 | 82 | 衔接特殊跳跃（左） | TO_SPECIAL_JUMP_ATTACK_L | 攻击 | 否 | 特殊跳跃攻击 |
| 83 | 83 | 二段衔接特殊跳跃（左） | TO_TO_SPECIAL_JUMP_ATTACK_L | 攻击 | 否 | 特殊跳跃攻击 |
| 84 | 84 | 衔接特殊跳跃（右） | TO_SPECIAL_JUMP_ATTACK_R | 攻击 | 否 | 特殊跳跃攻击 |
| 85 | 85 | 二段衔接特殊跳跃（右） | TO_TO_SPECIAL_JUMP_ATTACK_R | 攻击 | 否 | 特殊跳跃攻击 |
| 86 | 86 | 转身钩（左） | TURN_HOOK_L | 移动/待机 | 是 | — |
| 87 | 87 | 转身钩（右） | TURN_HOOK_R | 移动/待机 | 是 | — |
| 88 | 88 | 长角冲撞 | RUSH_LONG_HORN | 攻击 | 是 | 长角冲撞 |
| 89 | 89 | 衔接长角冲撞（左） | TO_RUSH_LONG_HORN_L | 攻击 | 否 | 长角冲撞 |
| 90 | 90 | 衔接长角冲撞（右） | TO_RUSH_LONG_HORN_R | 攻击 | 否 | 长角冲撞 |
| 91 | 91 | 长角冲撞二段 | RUSH_LONG_HORN_2 | 攻击 | 否 | 长角冲撞 |
| 92 | 92 | 衔接长角冲撞二段（左） | TO_RUSH_LONG_HORN_2_L | 攻击 | 否 | 长角冲撞 |
| 93 | 93 | 衔接长角冲撞二段（右） | TO_RUSH_LONG_HORN_2_R | 攻击 | 否 | 长角冲撞 |
| 94 | 94 | 头槌 | HEAD_BUTT | 攻击 | 是 | — |
| 95 | 95 | 掘地 | DIG_UP_GROUND_STRAIGHT | 攻击 | 是 | — |
| 96 | 96 | 进红手（蓄力） | PUMP_UP | 攻击 | 是 | — |
| 97 | 97 | 捕食 | CATCH_ATTACK | 攻击 | 是 | 捕食 |
| 98 | 98 | 捕食（直） | CATCH_ATTACK_STRAIGHT | 攻击 | 否 | 捕食 |
| 99 | 99 | 衔接捕食（左） | TO_CATCH_ATTACK_L | 攻击 | 否 | 捕食 |
| 100 | 100 | 衔接捕食（右） | TO_CATCH_ATTACK_R | 攻击 | 否 | 捕食 |
| 101 | 101 | 衔接捕食中段（左） | TO_CATCH_ATTACK_MEDIATE_L | 攻击 | 否 | 捕食 |
| 102 | 102 | 衔接捕食中段（右） | TO_CATCH_ATTACK_MEDIATE_R | 攻击 | 否 | 捕食 |
| 103 | 103 | 捕食落空（左） | CATCH_ATTACK_MISS_L | 攻击 | 否 | 捕食 |
| 104 | 104 | 捕食落空（右） | CATCH_ATTACK_MISS_R | 攻击 | 否 | 捕食 |
| 105 | 105 | 捕食成功（左） | CATCH_ATTACK_SUCCESS_L | 攻击 | 否 | 捕食 |
| 106 | 106 | 捕食成功（右） | CATCH_ATTACK_SUCCESS_R | 攻击 | 否 | 捕食 |
| 107 | 107 | 衔接捕食成功（左） | TO_CATCH_ATTACK_SUCCESS_L | 攻击 | 否 | 捕食 |
| 108 | 108 | 衔接捕食成功（右） | TO_CATCH_ATTACK_SUCCESS_R | 攻击 | 否 | 捕食 |
| 109 | 109 | 衔接捕食冲刺（左） | TO_CATCH_DASH_L | 移动/待机 | 否 | 捕食 |
| 110 | 110 | 衔接捕食冲刺（右） | TO_CATCH_DASH_R | 移动/待机 | 否 | 捕食 |
| 111 | 111 | 衔接捕食投掷（左） | TO_CATCH_THROW_L | 攻击 | 否 | 捕食 |
| 112 | 112 | 衔接捕食投掷（右） | TO_CATCH_THROW_R | 攻击 | 否 | 捕食 |
| 113 | 113 | 捕食终结拳（左） | CATCH_FINISH_PUNCH_L | 攻击 | 否 | 捕食 |
| 114 | 114 | 捕食终结拳（右） | CATCH_FINISH_PUNCH_R | 攻击 | 否 | 捕食 |
| 115 | 115 | 捕食爪击（左） | CATCH_CLAW_ATTACK_L | 攻击 | 否 | 捕食爪击 |
| 116 | 116 | 捕食爪击（右） | CATCH_CLAW_ATTACK_R | 攻击 | 否 | 捕食爪击 |
| 117 | 117 | 捕食爪击落空（左） | CATCH_CLAW_ATTACK_MISS_L | 攻击 | 否 | 捕食爪击 |
| 118 | 118 | 捕食爪击落空（右） | CATCH_CLAW_ATTACK_MISS_R | 攻击 | 否 | 捕食爪击 |
| 119 | 119 | 捕食爪击成功（左） | CATCH_CLAW_ATTACK_SUCCESS_L | 攻击 | 否 | 捕食爪击 |
| 120 | 120 | 捕食爪击成功（右） | CATCH_CLAW_ATTACK_SUCCESS_R | 攻击 | 否 | 捕食爪击 |
| 121 | 121 | 衔接捕食爪击成功（左） | TO_CATCH_CLAW_ATTACK_SUCCESS_L | 攻击 | 否 | 捕食爪击 |
| 122 | 122 | 衔接捕食爪击成功（右） | TO_CATCH_CLAW_ATTACK_SUCCESS_R | 攻击 | 否 | 捕食爪击 |
| 123 | 123 | 睡眠 | SLEEP | 移动/待机 | 否 | — |
| 124 | 124 | 睡眠结束 | SLEEP_END | 移动/待机 | 否 | — |
| 125 | 125 | 濒死睡眠 | DYING_SLEEP | 移动/待机 | 否 | — |
| 126 | 126 | 濒死睡眠结束 | DYING_SLEEP_END | 移动/待机 | 否 | — |
| 127 | 127 | 标记 | MARKING | 移动/待机 | 否 | — |
| 128 | 128 | 饮水 | DRINK | 移动/待机 | 否 | — |
| 129 | 129 | 进食 | EAT | 移动/待机 | 否 | — |
| 130 | 130 | 进食恢复 | EAT_TO_RECOVER | 移动/待机 | 否 | — |
| 131 | 131 | 捕食者进食 | PREDATOR_EAT | 移动/待机 | 否 | — |
| 132 | 132 | 捕食者放弃 | PREDATOR_GIVE_UP | 攻击 | 否 | — |
| 133 | 133 | 捕食者攻击 | PREDATOR_ATTACK | 攻击 | 否 | — |
| 134 | 134 | 捕食者攻击二段 | PREDATOR_ATTACK2 | 攻击 | 否 | — |
| 135 | 135 | 捕食者攻击三段 | PREDATOR_ATTACK3 | 攻击 | 否 | — |
| 136 | 136 | 食尸 | CORPSE_EAT | 移动/待机 | 否 | — |
| 137 | 137 | 晒太阳 | SUNBATH | 移动/待机 | 否 | — |
| 138 | 138 | 晒太阳结束 | SUNBATH_END | 移动/待机 | 否 | — |
| 139 | 139 | 晒太阳二段 | SUNBATH2 | 移动/待机 | 否 | — |
| 140 | 140 | 晒太阳二段结束 | SUNBATH2_END | 移动/待机 | 否 | — |
| 141 | 141 | 放松 | REFRESH | 移动/待机 | 否 | — |
| 142 | 142 | 轻受击 | DAMAGE_LOW | 受击 | 否 | — |
| 143 | 143 | 轻受击倒地判定 | DAMAGE_LOW_DOWN_AVOID_CHECK | 受击 | 否 | — |
| 144 | 144 | 轻受击倒地判定二 | DAMAGE_LOW_DOWN_AVOID_CHECK2 | 受击 | 否 | — |
| 145 | 145 | 重受击 | DAMAGE_HIGH | 受击 | 否 | — |
| 146 | 146 | 重受击倒地判定 | DAMAGE_HIGH_DOWN_AVOID_CHECK | 受击 | 否 | — |
| 147 | 147 | 重受击倒地判定二 | DAMAGE_HIGH_DOWN_AVOID_CHECK2 | 受击 | 否 | — |
| 148 | 148 | 断尾受击 | DAMAGE_TAIL_BREAK | 受击 | 否 | — |
| 149 | 149 | 倒地 | DAMAGE_DOWN | 受击 | 否 | — |
| 150 | 150 | 倒地判定 | DAMAGE_DOWN_DOWN_AVOID_CHECK | 受击 | 否 | — |
| 151 | 151 | 接受骑乘 | DAMAGE_RIDE_ACCEPT | 受击 | 否 | — |
| 152 | 152 | 骑乘倒地 | DAMAGE_RIDE_DOWN | 受击 | 否 | — |
| 153 | 153 | 坠落地面 | DAMAGE_DROP_TO_GROUND | 受击 | 否 | — |
| 154 | 154 | 坠落地面判定 | DAMAGE_DROP_TO_GROUND_DOWN_AVOID_CHECK | 受击 | 否 | — |
| 155 | 155 | 闪光受击 | DAMAGE_FLASH | 受击 | 否 | — |
| 156 | 156 | 闪光受击（飞行） | DAMAGE_FLASH_FLY | 受击 | 否 | — |
| 157 | 157 | 麻痹 | DAMAGE_PARALYSE | 受击 | 否 | — |
| 158 | 158 | 麻痹（飞行） | DAMAGE_PARALYSE_FLY | 受击 | 否 | — |
| 159 | 159 | 麻痹循环（飞行） | DAMAGE_PARALYSE_FLY_LOOP | 受击 | 否 | — |
| 160 | 160 | 睡眠受击 | DAMAGE_SLEEP | 受击 | 否 | — |
| 161 | 161 | 睡眠结束 | DAMAGE_SLEEP_END | 受击 | 否 | — |
| 162 | 162 | 睡眠（飞行） | DAMAGE_SLEEP_FLY | 受击 | 否 | — |
| 163 | 163 | 睡眠循环（飞行） | DAMAGE_SLEEP_FLY_LOOP | 受击 | 否 | — |
| 164 | 164 | 眩晕 | DAMAGE_STUN | 受击 | 否 | — |
| 165 | 165 | 眩晕（飞行） | DAMAGE_STUN_FLY | 受击 | 否 | — |
| 166 | 166 | 眩晕循环（飞行） | DAMAGE_STUN_FLY_LOOP | 受击 | 否 | — |
| 167 | 167 | 落地摔落 | DAMAGE_FLOOR_FALL | 受击 | 否 | — |
| 168 | 168 | 落地摔落拳 | DAMAGE_FLOOR_FALL_PUNCH | 受击 | 否 | — |
| 169 | 169 | 陷阱坠落 | DAMAGE_TRAP_FALL | 受击 | 否 | — |
| 170 | 170 | 陷阱坠落拳 | DAMAGE_TRAP_FALL_PUNCH | 受击 | 否 | — |
| 171 | 171 | 陷阱回避 | DAMAGE_TRAP_AVOID | 受击 | 否 | — |
| 172 | 172 | 坠落状态结束 | DAMAGE_FALL_CONDITION_END | 受击 | 否 | — |
| 173 | 173 | 陷阱坠落麻痹 | DAMAGE_TRAP_FALL_PARALYSE | 受击 | 否 | — |
| 174 | 174 | 陷阱坠落睡眠 | DAMAGE_TRAP_FALL_SLEEP | 受击 | 否 | — |
| 175 | 175 | 陷阱坠落眩晕 | DAMAGE_TRAP_FALL_STUN | 受击 | 否 | — |
| 176 | 176 | 陷阱麻痹 | DAMAGE_TRAP_PARALYSE | 受击 | 否 | — |
| 177 | 177 | 陷阱麻痹解除 | DAMAGE_TRAP_PARALYSE_BREAK | 受击 | 否 | — |
| 178 | 178 | 音爆受击 | DAMAGE_SOUND | 受击 | 否 | — |
| 179 | 179 | 藤蔓受击 | DAMAGE_IVY | 受击 | 否 | — |
| 180 | 180 | 猫陷阱受击 | DAMAGE_TRAP_CAT | 受击 | 否 | — |
| 181 | 181 | 面具陷阱受击 | DAMAGE_TRAP_MASK | 受击 | 否 | — |
| 182 | 182 | 面具陷阱受击（飞行） | DAMAGE_TRAP_MASK_FLY | 受击 | 否 | — |
| 183 | 183 | 随从地雷受击 | DAMAGE_OTOMO_MINE | 受击 | 否 | — |
| 184 | 184 | 击龙枪受击 | DAMAGE_DRAGON_CANNON | 受击 | 否 | — |
| 185 | 185 | 击龙枪受击（飞行） | DAMAGE_DRAGON_CANNON_FLY | 受击 | 否 | — |
| 186 | 186 | 落石受击 | DAMAGE_ROCK | 受击 | 否 | — |
| 187 | 187 | 落石受击（飞行） | DAMAGE_ROCK_FLY | 受击 | 否 | — |
| 188 | 188 | 水滑 | DAMAGE_WATER_SLIDE | 受击 | 否 | — |
| 189 | 189 | 水滑坠落 | DAMAGE_WATER_SLIDE_FALL | 受击 | 否 | — |
| 190 | 190 | 流沙滑 | DAMAGE_QUICKSAND_SLIDE | 受击 | 否 | — |
| 191 | 191 | 流沙滑坠落 | DAMAGE_QUICKSAND_SLIDE_FALL | 受击 | 否 | — |
| 192 | 192 | 雪崩预兆 | DAMAGE_AVALANCHE_OMEN | 受击 | 否 | — |
| 193 | 193 | 雪崩滑落 | DAMAGE_AVALANCHE_SLIDE | 受击 | 否 | — |
| 194 | 194 | 雪崩滑落倒地 | DAMAGE_AVALANCHE_SLIDE_DOWN | 受击 | 否 | — |
| 195 | 195 | 捕获 | DAMAGE_CAPTURE | 受击 | 否 | — |
| 196 | 196 | 捕获倒地 | DAMAGE_CAPTURE_FALLED | 受击 | 否 | — |
| 197 | 197 | 退红手（红手被打掉） | DAMAGE_PUMP_UP_OFF | 受击 | 是 | — |
| 198 | 198 | 倒地回避开始 | DAMAGE_DOWN_AVOID_START | 受击 | 否 | — |
| 199 | 199 | 倒地回避开始（积分重置） | DAMAGE_DOWN_AVOID_START_SCORE_RESET | 受击 | 否 | — |
| 200 | 200 | TO_DAMAGE_DOWN_AVOID_SUCCESS | TO_DAMAGE_DOWN_AVOID_SUCCESS | 攻击 | 否 | — |
| 201 | 201 | TO_DAMAGE_DOWN_AVOID_FAILED | TO_DAMAGE_DOWN_AVOID_FAILED | 攻击 | 否 | — |
| 202 | 202 | 倒地回避成功攻击 | DAMAGE_DOWN_AVOID_SUCCESS_ATTACK | 受击 | 否 | — |
| 203 | 203 | TO_DAMAGE_DOWN_AVOID_SUCCESS_ATTACK | TO_DAMAGE_DOWN_AVOID_SUCCESS_ATTACK | 攻击 | 否 | — |
| 204 | 204 | TO_TO_DAMAGE_DOWN_AVOID_SUCCESS_ATTACK | TO_TO_DAMAGE_DOWN_AVOID_SUCCESS_ATTACK | 攻击 | 否 | — |
| 205 | 205 | 死亡 | DIE | 死亡 | 否 | — |
| 206 | 206 | 死亡（飞行） | DIE_FLY | 死亡 | 否 | — |
| 207 | 207 | 死亡（反击） | DIE_COUNTER | 死亡 | 否 | — |
| 208 | 208 | 死亡（陷阱坠落） | DIE_TRAP_FALL | 死亡 | 否 | — |
| 209 | 209 | 死亡（倒地） | DIE_DOWN | 死亡 | 否 | — |
| 210 | 210 | 死亡（水滑坠落） | DIE_WATER_SLIDE_FALL | 死亡 | 否 | — |
| 211 | 211 | 落回地面 | RETURN_FALL_FLOOR | 移动/待机 | 否 | — |
| 212 | 212 | 头部骑乘愤怒 | RIDE_RAGE_HEAD | 骑乘 | 否 | — |
| 213 | 213 | 头部骑乘愤怒二段 | RIDE_RAGE_HEAD_LV2 | 骑乘 | 否 | — |
| 214 | 214 | 身体骑乘愤怒 | RIDE_RAGE_BODY | 骑乘 | 否 | — |
| 215 | 215 | 身体骑乘愤怒二段 | RIDE_RAGE_BODY_LV2 | 骑乘 | 否 | — |
| 216 | 216 | 骑乘：RAGE_CRASH_HEAD | RIDE_RAGE_CRASH_HEAD | 骑乘 | 否 | — |
| 217 | 217 | 骑乘：RAGE_CRASH_HEAD_LV2 | RIDE_RAGE_CRASH_HEAD_LV2 | 骑乘 | 否 | — |
| 218 | 218 | 骑乘：RAGE_CRASH_BODY | RIDE_RAGE_CRASH_BODY | 骑乘 | 否 | — |
| 219 | 219 | 骑乘：RAGE_CRASH_BODY_LV2 | RIDE_RAGE_CRASH_BODY_LV2 | 骑乘 | 否 | — |
| 220 | 220 | 骑乘疲惫 | RIDE_TIRED | 骑乘 | 否 | — |
| 221 | 221 | 骑乘等待 | RIDE_WAIT | 骑乘 | 否 | — |
| 222 | 222 | 飞翔爪：INITIATE | CLAW_GRAB_INITIATE | 飞翔爪 | 否 | — |
| 223 | 223 | 飞翔爪：CARRY | CLAW_GRAB_CARRY | 飞翔爪 | 否 | — |
| 224 | 224 | 飞翔爪：TURN_L | CLAW_GRAB_TURN_L | 飞翔爪 | 否 | — |
| 225 | 225 | 飞翔爪：TURN_R | CLAW_GRAB_TURN_R | 飞翔爪 | 否 | — |
| 226 | 226 | 飞翔爪：HIT_WALL | CLAW_GRAB_HIT_WALL | 飞翔爪 | 否 | — |
| 227 | 227 | 飞翔爪：HIT_GIMMICK | CLAW_GRAB_HIT_GIMMICK | 飞翔爪 | 否 | — |
| 228 | 228 | 飞翔爪：FALL_DOWN | CLAW_GRAB_FALL_DOWN | 飞翔爪 | 否 | — |
| 229 | 229 | 飞翔爪：CHANCE | CLAW_GRAB_CHANCE | 飞翔爪 | 否 | — |
| 230 | 230 | 飞翔爪：CHANCE_EXTEND | CLAW_GRAB_CHANCE_EXTEND | 飞翔爪 | 否 | — |
| 231 | 231 | 与 EM002 缠斗：调停 | GRAPPLE_WITH_EM002_MEDIATION | 缠斗 | 否 | — |
| 232 | 232 | 与 EM002 缠斗：第一段 | GRAPPLE_WITH_EM002_FIRST | 缠斗 | 否 | — |
| 233 | 233 | 与 EM002 缠斗：第二段 | GRAPPLE_WITH_EM002_SECOND | 缠斗 | 否 | — |
| 234 | 234 | 与 EM002 缠斗：结束 | GRAPPLE_WITH_EM002_END | 缠斗 | 否 | — |
| 235 | 235 | 与 EM018 缠斗：调停 | GRAPPLE_WITH_EM018_MEDIATION | 缠斗 | 否 | — |
| 236 | 236 | 与 EM018 缠斗：第一段 | GRAPPLE_WITH_EM018_FIRST | 缠斗 | 否 | — |
| 237 | 237 | 与 EM018 缠斗：第二段 | GRAPPLE_WITH_EM018_SECOND | 缠斗 | 否 | — |
| 238 | 238 | 与 EM018 缠斗：结束 | GRAPPLE_WITH_EM018_END | 缠斗 | 否 | — |
| 239 | 239 | 与 EM102 缠斗：调停 | GRAPPLE_WITH_EM102_MEDIATION | 缠斗 | 否 | — |
| 240 | 240 | 与 EM102 缠斗：第一段 | GRAPPLE_WITH_EM102_FIRST | 缠斗 | 否 | — |
| 241 | 241 | 与 EM102 缠斗：第二段 | GRAPPLE_WITH_EM102_SECOND | 缠斗 | 否 | — |
| 242 | 242 | 与 EM102 缠斗：结束 | GRAPPLE_WITH_EM102_END | 缠斗 | 否 | — |
| 243 | 243 | 与 EM110 缠斗：调停 | GRAPPLE_WITH_EM110_MEDIATION | 缠斗 | 否 | — |
| 244 | 244 | 与 EM110 缠斗：第一段 | GRAPPLE_WITH_EM110_FIRST | 缠斗 | 否 | — |
| 245 | 245 | 与 EM110 缠斗：第二段 | GRAPPLE_WITH_EM110_SECOND | 缠斗 | 否 | — |
| 246 | 246 | 与 EM110 缠斗：结束 | GRAPPLE_WITH_EM110_END | 缠斗 | 否 | — |
| 247 | 247 | 与 EM111 缠斗：调停 | GRAPPLE_WITH_EM111_MEDIATION | 缠斗 | 否 | — |
| 248 | 248 | 与 EM111 缠斗：第一段 | GRAPPLE_WITH_EM111_FIRST | 缠斗 | 否 | — |
| 249 | 249 | 与 EM111 缠斗：第二段 | GRAPPLE_WITH_EM111_SECOND | 缠斗 | 否 | — |
| 250 | 250 | 与 EM111 缠斗：结束 | GRAPPLE_WITH_EM111_END | 缠斗 | 否 | — |
| 251 | 251 | 与 EM043 缠斗：调停 | GRAPPLE_WITH_EM043_MEDIATION | 缠斗 | 否 | — |
| 252 | 252 | 与 EM043 缠斗：被调停 | GRAPPLE_WITH_EM043_MEDIATION_RECEIVER | 缠斗 | 否 | — |
| 253 | 253 | 与 EM043 缠斗：第一段 | GRAPPLE_WITH_EM043_FIRST | 缠斗 | 否 | — |
| 254 | 254 | 与 EM043 缠斗：第二段 | GRAPPLE_WITH_EM043_SECOND | 缠斗 | 否 | — |
| 255 | 255 | 与 EM043 缠斗：结束 | GRAPPLE_WITH_EM043_END | 缠斗 | 否 | — |
| 256 | 256 | 与 EM011 缠斗：调停 | GRAPPLE_WITH_EM011_MEDIATION | 缠斗 | 否 | — |
| 257 | 257 | 与 EM011 缠斗：第一段 | GRAPPLE_WITH_EM011_FIRST | 缠斗 | 否 | — |
| 258 | 258 | 与 EM011 缠斗：第二段 | GRAPPLE_WITH_EM011_SECOND | 缠斗 | 否 | — |
| 259 | 259 | 与 EM011 缠斗：第三段 | GRAPPLE_WITH_EM011_THIRD | 缠斗 | 否 | — |
| 260 | 260 | 与 EM011 缠斗：第四段 | GRAPPLE_WITH_EM011_FOURTH | 缠斗 | 否 | — |
| 261 | 261 | 与 EM011 缠斗：第五段 | GRAPPLE_WITH_EM011_FIFTH | 缠斗 | 否 | — |
| 262 | 262 | 与 EM011 缠斗：第六段 | GRAPPLE_WITH_EM011_SIXTH | 缠斗 | 否 | — |
| 263 | 263 | 与 EM011 缠斗：结束（角） | GRAPPLE_WITH_EM011_END_HORN | 缠斗 | 否 | — |
| 264 | 264 | 与 EM011 缠斗：结束 | GRAPPLE_WITH_EM011_END | 缠斗 | 否 | — |
| 265 | 265 | 与 EM103 缠斗：调停 | GRAPPLE_WITH_EM103_MEDIATION | 缠斗 | 否 | — |
| 266 | 266 | 与 EM103 缠斗：被调停 | GRAPPLE_WITH_EM103_MEDIATION_RECEIVER | 缠斗 | 否 | — |
| 267 | 267 | 与 EM103 缠斗：第一段 | GRAPPLE_WITH_EM103_FIRST | 缠斗 | 否 | — |
| 268 | 268 | 与 EM103 缠斗：第二段 | GRAPPLE_WITH_EM103_SECOND | 缠斗 | 否 | — |
| 269 | 269 | 与 EM103 缠斗：结束 | GRAPPLE_WITH_EM103_END | 缠斗 | 否 | — |
| 270 | 270 | 与 EM024 缠斗：调停 | GRAPPLE_WITH_EM024_MEDIATION | 缠斗 | 否 | — |
| 271 | 271 | 与 EM024 缠斗：被调停 | GRAPPLE_WITH_EM024_MEDIATION_RECEIVER | 缠斗 | 否 | — |
| 272 | 272 | 与 EM024 缠斗：调整等待 | GRAPPLE_WITH_EM024_ADJUST_WAIT | 缠斗 | 否 | — |
| 273 | 273 | 与 EM024 缠斗：开始 | GRAPPLE_WITH_EM024_START | 缠斗 | 否 | — |
| 274 | 274 | 与 EM024 缠斗：持续 | GRAPPLE_WITH_EM024_CONST | 缠斗 | 否 | — |
| 275 | 275 | 与 EM024 缠斗：结束 | GRAPPLE_WITH_EM024_END | 缠斗 | 否 | — |
| 276 | 276 | 与 EM027 缠斗：调停 | GRAPPLE_WITH_EM027_MEDIATION | 缠斗 | 否 | — |
| 277 | 277 | 与 EM027 缠斗：被调停 | GRAPPLE_WITH_EM027_MEDIATION_RECEIVER | 缠斗 | 否 | — |
| 278 | 278 | 与 EM027 缠斗：开始 | GRAPPLE_WITH_EM027_START | 缠斗 | 否 | — |
| 279 | 279 | 与 EM027 缠斗：持续 | GRAPPLE_WITH_EM027_CONST | 缠斗 | 否 | — |
| 280 | 280 | 与 EM027 缠斗：结束 | GRAPPLE_WITH_EM027_END | 缠斗 | 否 | — |
| 281 | 281 | 与 EM026 缠斗：调停 | GRAPPLE_WITH_EM026_MEDIATION | 缠斗 | 否 | — |
| 282 | 282 | 与 EM026 缠斗：被调停 | GRAPPLE_WITH_EM026_MEDIATION_RECEIVER | 缠斗 | 否 | — |
| 283 | 283 | 与 EM026 缠斗：开始 | GRAPPLE_WITH_EM026_START | 缠斗 | 否 | — |
| 284 | 284 | 与 EM026 缠斗：持续 | GRAPPLE_WITH_EM026_CONST | 缠斗 | 否 | — |
| 285 | 285 | 与 EM026 缠斗：结束 | GRAPPLE_WITH_EM026_END | 缠斗 | 否 | — |
| 286 | 286 | 与 EM115 缠斗：调停 | GRAPPLE_WITH_EM115_MEDIATION | 缠斗 | 否 | — |
| 287 | 287 | 与 EM115 缠斗：被调停 | GRAPPLE_WITH_EM115_MEDIATION_RECEIVER | 缠斗 | 否 | — |
| 288 | 288 | 与 EM115 缠斗：开始 | GRAPPLE_WITH_EM115_START | 缠斗 | 否 | — |
| 289 | 289 | 与 EM115 缠斗：持续 | GRAPPLE_WITH_EM115_CONST | 缠斗 | 否 | — |
| 290 | 290 | 与 EM115 缠斗：结束 | GRAPPLE_WITH_EM115_END | 缠斗 | 否 | — |
| 291 | 291 | 与 EM124 缠斗：调停 | GRAPPLE_WITH_EM124_MEDIATION | 缠斗 | 否 | — |
| 292 | 292 | 与 EM124 缠斗：被调停 | GRAPPLE_WITH_EM124_MEDIATION_RECEIVER | 缠斗 | 否 | — |
| 293 | 293 | 与 EM124 缠斗：调整等待 | GRAPPLE_WITH_EM124_ADJUST_WAIT | 缠斗 | 否 | — |
| 294 | 294 | 与 EM124 缠斗：开始 | GRAPPLE_WITH_EM124_START | 缠斗 | 否 | — |
| 295 | 295 | 与 EM124 缠斗：持续 | GRAPPLE_WITH_EM124_CONST | 缠斗 | 否 | — |
| 296 | 296 | 与 EM124 缠斗：结束 | GRAPPLE_WITH_EM124_END | 缠斗 | 否 | — |
| 297 | 297 | 与 EM125 缠斗：调停 | GRAPPLE_WITH_EM125_MEDIATION | 缠斗 | 否 | — |
| 298 | 298 | 与 EM125 缠斗：被调停 | GRAPPLE_WITH_EM125_MEDIATION_RECEIVER | 缠斗 | 否 | — |
| 299 | 299 | 与 EM125 缠斗：调整等待 | GRAPPLE_WITH_EM125_ADJUST_WAIT | 缠斗 | 否 | — |
| 300 | 300 | 与 EM125 缠斗：开始 | GRAPPLE_WITH_EM125_START | 缠斗 | 否 | — |
| 301 | 301 | 与 EM125 缠斗：持续 | GRAPPLE_WITH_EM125_CONST | 缠斗 | 否 | — |
| 302 | 302 | 与 EM125 缠斗：结束 | GRAPPLE_WITH_EM125_END | 缠斗 | 否 | — |
| 303 | 303 | 摆动气功波（左） | SWING_KIAI_BEAM_L | 攻击 | 否 | 摆动气功波 |
| 304 | 304 | 摆动气功波（右） | SWING_KIAI_BEAM_R | 攻击 | 否 | 摆动气功波 |
| 305 | 305 | 摆动气功波二段（左） | SWING_KIAI_BEAM_L2 | 攻击 | 否 | 摆动气功波 |
| 306 | 306 | 摆动气功波二段（右） | SWING_KIAI_BEAM_R2 | 攻击 | 否 | 摆动气功波 |
| 307 | 307 | 跳跃气功连弹（起手） | JUMP_KIAI_MULTI_BULLET_START | 攻击 | 是 | 跳跃气功连弹 |
| 308 | 308 | 跳跃气功连弹（主体） | JUMP_KIAI_MULTI_BULLET_MAIN | 攻击 | 否 | 跳跃气功连弹 |
| 309 | 309 | 俯冲拳（起手） | DIVE_PUNCH_START | 攻击 | 是 | 俯冲拳 |
| 310 | 310 | 俯冲拳（起手二） | DIVE_PUNCH_START2 | 攻击 | 否 | 俯冲拳 |
| 311 | 311 | 俯冲拳（起手三） | DIVE_PUNCH_START3 | 攻击 | 否 | 俯冲拳 |
| 312 | 312 | 俯冲拳主体（左） | DIVE_PUNCH_MAIN_L | 攻击 | 否 | 俯冲拳 |
| 313 | 313 | 俯冲拳主体（右） | DIVE_PUNCH_MAIN_R | 攻击 | 否 | 俯冲拳 |
| 314 | 314 | 俯冲拳收尾（左） | DIVE_PUNCH_END_L | 攻击 | 否 | 俯冲拳 |
| 315 | 315 | 俯冲拳收尾（右） | DIVE_PUNCH_END_R | 攻击 | 否 | 俯冲拳 |
| 316 | 316 | 五向雷击 | JUMP_PUNCH_5WAY_THUNDER | 攻击 | 是 | — |
| 317 | 317 | 激昂捕食成功（左） | EX_CATCH_ATTACK_SUCCESS_L | 红手专属 | 否 | 激昂捕食 |
| 318 | 318 | 激昂捕食成功（右） | EX_CATCH_ATTACK_SUCCESS_R | 红手专属 | 否 | 激昂捕食 |
| 319 | 319 | 激昂捕食成功主体（左） | EX_CATCH_ATTACK_SUCCESS_MAIN_L | 红手专属 | 否 | 激昂捕食 |
| 320 | 320 | 激昂捕食成功主体（右） | EX_CATCH_ATTACK_SUCCESS_MAIN_R | 红手专属 | 否 | 激昂捕食 |
| 321 | 321 | 激昂捕食爪击成功（左） | EX_CATCH_CLAW_ATTACK_SUCCESS_L | 红手专属 | 否 | — |
| 322 | 322 | 激昂捕食爪击成功（右） | EX_CATCH_CLAW_ATTACK_SUCCESS_R | 红手专属 | 否 | — |
| 323 | 323 | 激昂捕食成功拳（左） | EX_CATCH_ATTACK_SUCCESS_PUNCH_L | 红手专属 | 否 | 激昂捕食 |
| 324 | 324 | 激昂捕食成功拳（右） | EX_CATCH_ATTACK_SUCCESS_PUNCH_R | 红手专属 | 否 | 激昂捕食 |
| 325 | 325 | 激昂气功波 | EX_KIAI_BEAM | 红手专属 | 是 | — |
| 326 | 326 | 四连拳 | QUADRUPLE_PUNCH_B | 攻击 | 是 | 三连拳 / 四连拳 |
| 327 | 327 | 四连拳（下） | QUADRUPLE_PUNCH_D | 攻击 | 是 | 三连拳 / 四连拳 |
| 328 | 328 | 激昂回旋攻击 | EX_JUMP_ROLLING_ATTACK | 红手专属 | 是 | 激昂回旋攻击 |
| 329 | 329 | 激昂衔接回旋（左） | EX_TO_JUMP_ROLLING_ATTACK_L | 红手专属 | 否 | 激昂回旋攻击 |
| 330 | 330 | 激昂衔接回旋（右） | EX_TO_JUMP_ROLLING_ATTACK_R | 红手专属 | 否 | 激昂回旋攻击 |
| 331 | 331 | 激昂回旋收尾 | EX_JUMP_ROLLING_ATTACK_END | 红手专属 | 否 | 激昂回旋攻击 |
| 332 | 332 | 激昂N捕食成功（左） | EX_N_CATCH_ATTACK_SUCCESS_L | 红手专属 | 否 | 激昂 N 捕食 |
| 333 | 333 | 激昂N捕食成功（右） | EX_N_CATCH_ATTACK_SUCCESS_R | 红手专属 | 否 | 激昂 N 捕食 |
| 334 | 334 | 激昂N捕食成功主体（左） | EX_N_CATCH_ATTACK_SUCCESS_MAIN_L | 红手专属 | 否 | 激昂 N 捕食 |
| 335 | 335 | 激昂N捕食成功主体（右） | EX_N_CATCH_ATTACK_SUCCESS_MAIN_R | 红手专属 | 否 | 激昂 N 捕食 |
| 336 | 336 | 激昂N捕食成功投掷（左） | EX_N_CATCH_ATTACK_SUCCESS_THROW_L | 红手专属 | 否 | 激昂 N 捕食 |
| 337 | 337 | 激昂N捕食成功投掷（右） | EX_N_CATCH_ATTACK_SUCCESS_THROW_R | 红手专属 | 否 | 激昂 N 捕食 |
| 338 | 338 | 激昂N捕食爪击成功（左） | EX_N_CATCH_CLAW_ATTACK_SUCCESS_L | 红手专属 | 否 | — |
| 339 | 339 | 激昂N捕食爪击成功（右） | EX_N_CATCH_CLAW_ATTACK_SUCCESS_R | 红手专属 | 否 | — |
| 340 | 340 | 激昂N捕食终结拳（左） | EX_N_CATCH_FINISH_PUNCH_L | 红手专属 | 否 | 激昂 N 捕食 |
| 341 | 341 | 激昂N捕食终结拳（右） | EX_N_CATCH_FINISH_PUNCH_R | 红手专属 | 否 | 激昂 N 捕食 |
| 342 | 342 | 攻击机会二 | ATTACK_CHANCE2 | 攻击 | 否 | — |
| 343 | 343 | 扶墙激光（左） | GRAB_WALL_SWING_KIAI_BEAM_L | 攻击 | 是 | 扶墙激光 |
| 344 | 344 | 扶墙激光（右） | GRAB_WALL_SWING_KIAI_BEAM_R | 攻击 | 是 | 扶墙激光 |
| 345 | 345 | 扶墙激光回待机（左） | GRAB_WALL_SWING_KIAI_BEAM_TO_IDLE_L | 移动/待机 | 否 | 扶墙激光 |
| 346 | 346 | 扶墙激光回待机（右） | GRAB_WALL_SWING_KIAI_BEAM_TO_IDLE_R | 移动/待机 | 否 | 扶墙激光 |
| 347 | 347 | 退红手（受击二） | DAMAGE_PUMP_UP_OFF2 | 受击 | 否 | — |
| 348 | 348 | 假动作 | DUMMY | 攻击 | 否 | — |
