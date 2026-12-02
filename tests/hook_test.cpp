// InstallEntryHook 的测试：在本进程里摆一段和游戏一样的函数开头（push rbx ; push rsi ; push rdi ; sub rsp,40 ...），
// 挂上「先判断」钩子，看跳过时返回值对不对、不跳过时原函数照常跑、参数拿得到。
#include "../src/hook.h"

#include <windows.h>
#include <cstdio>
#include <cstring>
#include <vector>

static int g_fail = 0;
#define CHECK(c, ...) do { if (c) { std::printf("  ok   "); } else { std::printf("  FAIL "); ++g_fail; } std::printf(__VA_ARGS__); std::printf("\n"); } while (0)

static std::uint64_t g_seenRcx = 0;
static bool g_skip = false;

static bool Handler(hook::Ctx* c)
{
    g_seenRcx = c->rcx;
    if (!g_skip) return false;
    c->rax = 0x1234;
    return true;
}

int main()
{
    // 函数：push rbx ; push rsi ; push rdi ; sub rsp,40 ; lea rax,[rcx+1] ; add rsp,40 ; pop rdi ; pop rsi ; pop rbx ; ret
    static const std::uint8_t code[] = {0x40, 0x53, 0x56, 0x57, 0x48, 0x83, 0xEC, 0x40, 0x48, 0x8D, 0x41, 0x01,
                                        0x48, 0x83, 0xC4, 0x40, 0x5F, 0x5E, 0x5B, 0xC3};
    auto* fn = static_cast<std::uint8_t*>(::VirtualAlloc(nullptr, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    std::memcpy(fn, code, sizeof(code));
    const std::uintptr_t lo = reinterpret_cast<std::uintptr_t>(fn);
    CHECK(hook::InitArena(lo, lo + 0x1000), "arena");
    std::vector<std::uint8_t> disp;
    const std::size_t len = hook::CopyPrologue(lo, 5, disp);
    CHECK(len == 8, "函数开头搬 8 字节（%zu）", len);
    CHECK(hook::InstallEntryHook(lo, len, Handler, disp.data(), disp.size()), "装钩子");

    using F = std::uint64_t (*)(std::uint64_t);
    F f = reinterpret_cast<F>(fn);
    g_skip = false;
    const std::uint64_t r1 = f(41);
    CHECK(r1 == 42 && g_seenRcx == 41, "不跳过：原函数照常执行（%llu），参数拿得到", (unsigned long long)r1);
    g_skip = true;
    const std::uint64_t r2 = f(7);
    CHECK(r2 == 0x1234 && g_seenRcx == 7, "跳过：直接返回 handler 给的值（%llx）", (unsigned long long)r2);
    g_skip = false;
    const std::uint64_t r3 = f(99);
    CHECK(r3 == 100, "之后再调照常（%llu）", (unsigned long long)r3);
    for (int i = 0; i < 100000; ++i) { g_skip = (i & 1); f(i); }
    CHECK(true, "交替调用十万次，栈没坏");

    // 游戏里要挂的几处函数开头（从运行中的游戏内存里读出来的原始字节）
    struct Site { const char* name; std::vector<std::uint8_t> bytes; std::size_t want; };
    const Site sites[] = {
        {"LaunchAction", {0x89, 0x54, 0x24, 0x10, 0x53, 0x48, 0x83, 0xEC, 0x20, 0x48, 0x8B, 0xD9}, 5},
        {"sMhMain::move", {0x40, 0x53, 0x48, 0x81, 0xEC, 0x80, 0x00, 0x00, 0x00, 0x48, 0x8B, 0xD9}, 9},
        {"cThinkEm::update", {0x40, 0x53, 0x56, 0x57, 0x48, 0x83, 0xEC, 0x40, 0x48, 0x8B, 0x79, 0x08}, 8},
        // 猎人受击：+0xB 处是 LuaEngine 的跳转，只能搬前两条（11 字节）
        {"猎人受击", {0x48, 0x83, 0xEC, 0x28, 0x48, 0x8B, 0x89, 0x58, 0x76, 0x00, 0x00, 0xE9, 0x91, 0xF6, 0x06, 0xFE}, 11},
    };
    for (const Site& s : sites) {
        std::memcpy(fn + 0x200, s.bytes.data(), s.bytes.size());
        std::vector<std::uint8_t> d;
        const std::size_t n = hook::CopyPrologue(lo + 0x200, 5, d);
        CHECK(n == s.want && d.size() == n, "%s 开头搬 %zu 字节（应为 %zu）", s.name, n, s.want);
    }

    std::printf("\n%s（%d 项失败）\n", g_fail ? "有失败" : "全部通过", g_fail);
    return g_fail ? 1 : 0;
}
