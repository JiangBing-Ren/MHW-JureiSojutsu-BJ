#include "teamchat.h"

#include "game.h"
#include "log.h"

#include <windows.h>
#include <cstring>
#include <deque>
#include <mutex>

namespace teamchat {
namespace {

constexpr std::uintptr_t kChatOff = 0x13FD0;
constexpr std::uintptr_t kBufOff = 0x28F8 + 0x165;
constexpr std::uintptr_t kSendOff = 0x325E;
constexpr std::size_t kBufLen = 128;

std::mutex g_mx;
std::deque<std::string> g_queue;
ULONGLONG g_lastSent = 0;

// 按 UTF-8 字符边界截到 n 字节以内（别把汉字劈成半个）
std::string Clamp(const std::string& s, std::size_t n)
{
    if (s.size() <= n) return s;
    std::size_t lim = n;
    while (lim > 0 && ((unsigned char)s[lim] & 0xC0) == 0x80) --lim;
    return s.substr(0, lim);
}

} // namespace

void Queue(const std::string& utf8)
{
    if (utf8.empty()) return;
    std::lock_guard<std::mutex> lk(g_mx);
    if (g_queue.size() < 4) g_queue.push_back(Clamp(utf8, kBufLen - 1));
}

void Pump()
{
    std::string msg;
    {
        std::lock_guard<std::mutex> lk(g_mx);
        if (g_queue.empty()) return;
        msg = g_queue.front();
    }
    const ULONGLONG now = ::GetTickCount64();
    if (now - g_lastSent < 1200 || !game::InScene()) return;
    const std::uintptr_t b = game::P(game::pGui);
    const std::uintptr_t p = b > 0x10000 ? game::P(b + kChatOff) : 0;
    if (p <= 0x10000) return;
    const std::uintptr_t buf = p + kBufOff, flag = p + kSendOff;
    if (!game::Readable(flag, 1) || game::Rd<std::uint8_t>(flag) != 0) return;   // 上一条还没被游戏取走
    if (!game::Writable(buf, kBufLen) || !game::Writable(flag, 1)) return;
    char tmp[kBufLen] = {};
    std::memcpy(tmp, msg.data(), msg.size());
    std::memcpy(reinterpret_cast<void*>(buf), tmp, sizeof(tmp));
    game::Wr<std::uint8_t>(flag, 1);
    g_lastSent = now;
    {
        std::lock_guard<std::mutex> lk(g_mx);
        if (!g_queue.empty()) g_queue.pop_front();
    }
    Log("全队消息：已发送「%s」", msg.c_str());
}

} // namespace teamchat
