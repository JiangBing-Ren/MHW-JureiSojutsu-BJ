#pragma once
// ============================================================================
//  kbmfilter.h —— 游戏读键盘、鼠标时经过这里（做法和 Better-IN-Q 的一样）
//
//  游戏读键鼠有三条路：DirectInput（GetDeviceState / GetDeviceData）、按键查询
//  （GetAsyncKeyState / GetKeyState）、窗口消息（WM_KEYDOWN、WM_INPUT 这些）。
//  前两条在这里换指针 / 虚表；窗口消息由 overlay 的窗口过程问 SwallowMessage。
//
//  设置面板开着：游戏什么都读不到。
//  操控黑龙时：键盘只放 pass 里的键（Esc、回车、F1~F12 这类，菜单和聊天要用），
//    鼠标只放移动（转镜头），按键和滚轮都挡 —— 猎人留在原地不动。
//  两种状态结束后，期间按着的键要等松开才放行，免得漏给猎人。
//
//  我们自己读键（keys.cpp）用的是自己 DLL 导入的函数，不受影响。
// ============================================================================
#include <string>
#include <vector>

namespace kbmfilter {

// dinput8 还没加载、或者游戏模块里还没有按键查询函数的指针时返回 false，可以过一会儿再试
bool Install(std::string& info);
bool Installed();

void SetBlock(bool block);                                    // 设置面板开着
void SetControl(bool on, const std::vector<int>& passVks);    // 操控中（pass = 照常给游戏的虚拟键）
// 窗口消息：true = 别给游戏（overlay 的窗口过程在面板关着时问）
bool SwallowMessage(unsigned msg, unsigned long long wparam, long long lparam);

} // namespace kbmfilter
