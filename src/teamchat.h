#pragma once
// ============================================================================
//  teamchat.h —— 往队伍聊天发消息（全队都看得见）
//
//  做法照搬「怪猎自定义模组制作器」（来自 eigeen/mhw-toolkit 的 send_chat_message，
//  和 LuaEngine 的 ghidra 导出交叉验证过）：不调游戏函数，把文字写进聊天输入缓冲区，
//  再把发送标志置上，游戏下一帧自己发出去。
//      b = [sMhGUI]          （EXE + 0x51C4640）
//      p = [b + 0x13FD0]     （uGUIChat）
//      缓冲区 = p + 0x28F8 + 0x165（128 字节）   发送标志 = p + 0x325E（u8，0 才能发）
// ============================================================================
#include <string>

namespace teamchat {

void Queue(const std::string& utf8);   // 排队，超过 127 字节按字符边界截断
void Pump();                           // 主循环线程里每帧调：在场景里、上一条已经发走时发下一条

} // namespace teamchat
