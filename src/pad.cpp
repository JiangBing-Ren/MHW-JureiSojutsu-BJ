#include "pad.h"
#include "hook.h"
#include "log.h"

#include <windows.h>
#include <xinput.h>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <mutex>

namespace pad {
namespace {

typedef DWORD(WINAPI* GetStateFn)(DWORD, XINPUT_STATE*);
constexpr int kSlots = 12;
GetStateFn g_api[kSlots] = {};
GetStateFn g_orig[kSlots] = {};
int g_slots = 0;
bool g_installed = false;

std::mutex g_mx;
State g_state;
unsigned g_prevHeld = 0;
unsigned g_pressed = 0;
DWORD g_user = 0xFFFFFFFF;          // 认的是哪个手柄（第一个读到有输入的）

std::atomic<bool> g_capture{false};
std::atomic<bool> g_muted{false};   // 关掉操控后：等全部松开再恢复
std::atomic<bool> g_passAll{false}; // 游戏菜单开着：输入全部交给游戏
std::atomic<bool> g_block{false};   // 设置面板开着：游戏什么都读不到
std::atomic<ULONGLONG> g_beat{0};   // 黑龙最近一次更新（GetTickCount64）
std::atomic<unsigned> g_toggleCombo{0};
std::atomic<bool> g_toggleHit{false};
std::atomic<unsigned> g_panelCombo{0};
std::atomic<bool> g_panelHit{false};

bool BeatFresh() { return ::GetTickCount64() - g_beat.load() < 1000; }

unsigned Mask(const XINPUT_GAMEPAD& g)
{
    return g.wButtons | (g.bLeftTrigger > XINPUT_GAMEPAD_TRIGGER_THRESHOLD ? kLT : 0) |
           (g.bRightTrigger > XINPUT_GAMEPAD_TRIGGER_THRESHOLD ? kRT : 0);
}

float Axis(SHORT v)
{
    const float f = v / 32767.0f;
    return f < -1 ? -1 : (f > 1 ? 1 : f);
}

void Record(DWORD i, const XINPUT_STATE& s)
{
    const unsigned held = Mask(s.Gamepad);
    float lx = Axis(s.Gamepad.sThumbLX), ly = Axis(s.Gamepad.sThumbLY);
    const float mag = std::sqrt(lx * lx + ly * ly);
    const float dz = 0.24f;   // XInput 推荐的左摇杆死区（7849 / 32767）
    if (mag < dz) { lx = ly = 0; }
    else {
        const float k = std::fmin(1.0f, (mag - dz) / (1 - dz)) / mag;
        lx *= k;
        ly *= k;
    }
    std::lock_guard<std::mutex> lk(g_mx);
    if (g_user == 0xFFFFFFFF && (held || lx || ly)) g_user = i;
    if (i != g_user && g_user != 0xFFFFFFFF) return;
    g_state.connected = true;
    g_state.held = held;
    g_state.lx = lx;
    g_state.ly = ly;
    const unsigned tc = g_toggleCombo.load();
    if (tc && (held & tc) == tc && (g_prevHeld & tc) != tc) g_toggleHit = true;
    const unsigned pc = g_panelCombo.load();
    if (pc && (held & pc) == pc && (g_prevHeld & pc) != pc) g_panelHit = true;
    g_pressed |= held & ~g_prevHeld;
    g_prevHeld = held;
}

// 只留右摇杆（转镜头）：扣死区，摇杆轻微漂移时游戏收到的是 0，不会一直认定「正在用手柄」而不理键鼠
void KeepRightStick(XINPUT_GAMEPAD& g, WORD keepButtons)
{
    SHORT rx = g.sThumbRX, ry = g.sThumbRY;
    if ((int)rx * rx + (int)ry * ry < XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE * XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE) rx = ry = 0;
    const WORD keep = g.wButtons & keepButtons;
    std::memset(&g, 0, sizeof(g));
    g.sThumbRX = rx;
    g.sThumbRY = ry;
    g.wButtons = keep;
}

void Filter(XINPUT_STATE* s)
{
    XINPUT_GAMEPAD& g = s->Gamepad;
    if (g_block.load()) {   // 设置面板开着：全挡（面板自己用 ImGui 读手柄，不经过这里）
        g_muted = true;
        std::memset(&g, 0, sizeof(g));
        return;
    }
    if (g_passAll.load()) return;   // 菜单开着：全部交给游戏
    if (g_capture.load()) {
        // 黑龙停止更新（任务结束、过场、单人暂停）：不拦，否则结算画面按不了确定
        if (!BeatFresh()) return;
        g_muted = true;
        KeepRightStick(g, XINPUT_GAMEPAD_START);
        return;
    }
    if (g_muted.load()) {
        if (Mask(g) == 0) { g_muted = false; return; }
        KeepRightStick(g, 0);
    }
}

template <int K> DWORD WINAPI HkGetState(DWORD i, XINPUT_STATE* s)
{
    const DWORD r = g_orig[K] ? g_orig[K](i, s) : ERROR_DEVICE_NOT_CONNECTED;
    if (r == ERROR_SUCCESS && s) {
        Record(i, *s);
        Filter(s);
    }
    return r;
}

typedef DWORD(WINAPI* HookFn)(DWORD, XINPUT_STATE*);
const HookFn kHooks[kSlots] = {HkGetState<0>, HkGetState<1>, HkGetState<2>, HkGetState<3>,
                               HkGetState<4>, HkGetState<5>, HkGetState<6>, HkGetState<7>,
                               HkGetState<8>, HkGetState<9>, HkGetState<10>, HkGetState<11>};

} // namespace

bool Install(std::string& info)
{
    if (g_installed) return true;
    static const wchar_t* const kDlls[] = {L"xinput9_1_0.dll", L"xinput1_4.dll", L"xinput1_3.dll",
                                           L"xinput1_2.dll", L"xinput1_1.dll"};
    int n = 0;
    bool anyModule = false;
    for (const wchar_t* d : kDlls) {
        HMODULE m = ::GetModuleHandleW(d);
        if (!m) continue;
        anyModule = true;
        const FARPROC fns[2] = {::GetProcAddress(m, "XInputGetState"), ::GetProcAddress(m, reinterpret_cast<LPCSTR>(100))};
        for (int k = 0; k < 2; ++k) {
            GetStateFn fn = reinterpret_cast<GetStateFn>(fns[k]);
            if (!fn || g_slots >= kSlots) continue;
            bool dup = false;
            for (int s = 0; s < g_slots; ++s) dup |= (g_api[s] == fn);
            if (dup) continue;
            const int slot = g_slots;
            std::string where;
            const int hit = hook::ReplaceChained(reinterpret_cast<std::uintptr_t>(::GetModuleHandleW(nullptr)),
                                                 reinterpret_cast<void*>(fn), reinterpret_cast<void*>(kHooks[slot]),
                                                 reinterpret_cast<void**>(&g_orig[slot]), &where);
            if (hit) {
                Log("手柄：已替换 %s处的 %ls!%s", where.c_str(), d, k == 0 ? "XInputGetState" : "#100");
                g_api[slot] = fn;
                ++g_slots;
                n += hit;
            } else {
                g_orig[slot] = nullptr;
            }
        }
    }
    if (!anyModule) { info = "XInput 尚未加载"; return false; }
    if (n == 0) { info = "游戏模块中未找到 XInputGetState 指针"; return false; }
    g_installed = true;
    info = "替换 " + std::to_string(n) + " 处";
    return true;
}

bool Installed() { return g_installed; }

State Read()
{
    std::lock_guard<std::mutex> lk(g_mx);
    return g_state;
}

unsigned TakePressed()
{
    std::lock_guard<std::mutex> lk(g_mx);
    const unsigned p = g_pressed;
    g_pressed = 0;
    return p;
}

void SetCapture(bool on) { g_capture = on; }
void SetPassAll(bool on) { g_passAll = on; }
void SetBlock(bool on) { g_block = on; }
void Beat() { g_beat = ::GetTickCount64(); }
bool Live() { return BeatFresh(); }
void SetToggleCombo(unsigned combo) { g_toggleCombo = combo; }
bool TakeToggle() { return g_toggleHit.exchange(false); }
void SetPanelCombo(unsigned combo) { g_panelCombo = combo; }
bool TakePanel() { return g_panelHit.exchange(false); }

void* ChainFor(void* api) { return hook::ChainHookFor(api); }

} // namespace pad
