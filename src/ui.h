#pragma once
// ============================================================================
//  ui.h —— 设置面板（样式照 Better-IN-Q：左侧栏切页，金色描边，手柄十字键 / 鼠标都能用）
//
//  五页：怪物（选接管目标、招式表语言）、招式（手柄、键鼠键位）、AI（放行哪些动作）、镜头、设置（全队消息、无敌、快捷键……）。
//  面板只改 Model 里的那份设置、提请求；生效和存盘由主循环做。
// ============================================================================
#include <string>
#include <vector>

#include "config.h"

namespace ui {

// 渲染线程画面板、主循环处理请求，两边都拿着同一把锁再碰它
struct Model {
    Config* cfg = nullptr;          // 正在编辑的设置
    std::string version;
    std::string status;             // 底部提示（最近一条）
    bool reqSave = false;           // 设置改了：马上生效，停手一会儿再存盘
    bool reqClose = false;

    // 录键：主循环每轮填现在按着的键
    unsigned padHeld = 0;           // 手柄（XINPUT_GAMEPAD_* 位 + pad::kLT / kRT）
    std::vector<int> keysHeld;      // 键鼠（只在录键时填）
    int capture = 0;                // 正在录：0 没有，1 招式的键鼠键，2 开关 / 面板的键盘键，3 手柄（主循环据此扫哪些键）
    bool wantIme = false;           // 正在打字（全队消息）：要输入法
    // 打字时输入法正在打的拼音和当前页的候选词（每帧由外面填），画在输入框下面
    std::string imeComp;
    std::vector<std::string> imeCands;
    int imeSel = -1;
};

void Init(float scale);             // ImGui 建好、字体载入之后（渲染线程）
void OnOpen(Model& m);              // 每次打开面板
void Draw(Model& m, float screenW, float screenH);

// 预览工具用：直接跳到某页（0 怪物 1 招式 2 AI 3 镜头 4 设置），招式页看哪个姿态
void DebugGo(int page, int stance);
void DebugFocusMessage();   // 下一帧把键盘焦点放到全队消息的输入框上（开始打字）

} // namespace ui
