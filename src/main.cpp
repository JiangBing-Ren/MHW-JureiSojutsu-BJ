// ============================================================================
//  咒灵操术 —— 作为房主操控目标怪物（黑龙 / 激昂金狮子），镜头跟着怪物走，朋友来打你
//
//  挂四个点：
//    sMhMain::move       主循环：开关操控、找目标怪物、执行调试命令
//    cThinkEm::update    怪物 AI：操控中跳过，换成 control::OnThink
//    LaunchAction        怪物发起动作：分辨插件发起的和游戏发起的（受击等）
//    镜头跟随点          算完跟随点之后换成目标怪物的位置
//
//  设置：plugins\JureiSojutsu\JureiSojutsu.ini（改完保存即生效），也可以在游戏里打开设置面板（ui.cpp）改
//  调试命令：plugins\JureiSojutsu\lab_cmd.txt（每 100ms 读一次，读完删除），见 Exec()
// ============================================================================
#include <windows.h>

#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <deque>
#include <memory>
#include <mutex>
#include <sstream>
#include <string>
#include <vector>

#include "config.h"
#include "control.h"
#include "cursorfilter.h"
#include "game.h"
#include "hook.h"
#include "kbmfilter.h"
#include "keys.h"
#include "log.h"
#include "overlay.h"
#include "pad.h"
#include "panel.h"
#include "teamchat.h"
#include "ui.h"

using namespace game;

namespace {

const char* const kVersion = "1.1.0-rajang";

HMODULE g_module = nullptr;
HANDLE g_workerThread = nullptr;    // DLL 卸载时等它退出，避免它还在写日志 / 配置文件
std::wstring g_dir;
volatile LONG g_stop = 0;

std::mutex g_cmdMx;
std::deque<std::string> g_cmds;

std::atomic<std::uintptr_t> g_fatalis{0};
std::atomic<bool> g_logActs{false};
std::atomic<int> g_dumpEvery{0};
std::shared_ptr<const Config> g_cfg = std::make_shared<Config>();        // 黑龙配置
std::shared_ptr<const Config> g_cfgRajang = std::make_shared<Config>();  // 激昂金狮子配置（Rajang.ini）
int g_foundType = kFatalis;                    // FindTarget 最近一次找到的怪物类型（游戏线程）
std::atomic<int> g_activeType{kFatalis};       // 当前操控的怪物类型（面板存盘用；跨线程读写）
std::mutex g_cfgMx;
std::uint64_t g_frame = 0;
int g_missing = 0;                   // 目标怪物连续几次不在怪物表里
std::atomic<bool> g_prevKey{false};
std::atomic<bool> g_menu{false};     // 有菜单开着（带 0.25 秒的关闭延迟）
ULONGLONG g_menuClosedAt = 0;
std::atomic<ULONGLONG> g_mainBeat{0};   // 主循环最近一次走到（后台线程据此判断主循环停没停）
std::atomic<bool> g_prevPanelKey{false};
std::atomic<bool> g_panelReq{false};   // 键盘按了打开设置（主循环每帧查，后台线程处理）
std::atomic<bool> g_panelOpen{false};  // 设置面板开着
std::atomic<bool> g_capturing{false};  // 面板正在录键：开关、面板的快捷键都不认

// 设置面板：渲染线程画、后台线程处理请求，都拿着 g_uiMx
std::mutex g_uiMx;
Config g_edit;                         // 面板正在改的那份设置
ui::Model g_model;

// 按指定怪物类型取配置（带锁）。接管时必须用「任务里找到的类型」，不能用面板上次的 g_activeType
std::shared_ptr<const Config> CfgFor(int type)
{
    std::lock_guard<std::mutex> lk(g_cfgMx);
    return type == kFuriousRajang ? g_cfgRajang : g_cfg;
}
std::shared_ptr<const Config> Cfg() { return CfgFor(g_activeType.load()); }

int MonsterTypeAt(std::uintptr_t m)
{
    return m && Readable(m + kMonType, 4) ? (int)Rd<std::uint32_t>(m + kMonType) : 0;
}
const char* MonsterLabel(int type) { return type == kFuriousRajang ? "激昂金狮子" : "黑龙"; }

bool IsTarget(std::uintptr_t m)
{
    const int t = MonsterTypeAt(m);
    return t == kFatalis || t == kFuriousRajang;
}

std::uintptr_t FindTarget()
{
    const std::uintptr_t arr = P(P(pMonsterArray) + 0x38);
    if (!arr) return 0;
    for (int i = 0; i < 128; ++i) {
        const std::uintptr_t c = P(arr + i * 8);
        const std::uintptr_t m = c ? P(c + 0x138) : 0;
        if (IsTarget(m)) { g_foundType = MonsterTypeAt(m); return m; }
    }
    return 0;
}

void DumpMonster(std::uintptr_t m)
{
    const std::uintptr_t al = P(m + kAnimLayer);
    Log("状态：位置 (%.0f, %.0f, %.0f)，当前动作 %d/%d，下一动作 %d/%d，帧 %.1f/%.1f",
        Rd<float>(m + kPos), Rd<float>(m + kPos + 4), Rd<float>(m + kPos + 8), Rd<int>(m + kActCur),
        Rd<int>(m + kActCur + 4), Rd<int>(m + kActNext), Rd<int>(m + kActNext + 4),
        al ? Rd<float>(al + 0x10C) : -1.0f, al ? Rd<float>(al + 0x114) : -1.0f);
}

// 键盘的键刚按下（游戏窗口在前台时）
bool KeyEdge(int vk, std::atomic<bool>& prevState)
{
    const bool key = vk && keys::Foreground() && (::GetAsyncKeyState(vk) & 0x8000);
    const bool prev = prevState.exchange(key);
    return key && !prev;
}
bool KeyEdge(const Config& cfg) { return KeyEdge(cfg.toggleKey, g_prevKey); }

void Toggle(bool byKeyboard = false)
{
    if (control::Monster()) {
        control::Stop();
        Chat("咒灵操术：已停止");
        return;
    }
    const std::uintptr_t m = g_fatalis.load();
    if (!m) { Chat("咒灵操术：未找到目标怪物"); return; }
    const int type = g_foundType;
    const auto cfg = CfgFor(type);   // 必须是任务里这只怪的配置，不能是面板上次选的那只
    control::SetConfig(cfg);
    std::string err;
    if (control::Start(m, type, err)) {
        g_activeType = type;
        control::SetUsingKeyboard(byKeyboard);
        Chat(std::string("咒灵操术：开始操控") + MonsterLabel(type) + "（" +
             (byKeyboard ? "Tab" : (cfg->psButtons ? "Share" : "View")) + " 显示 / 隐藏出招表）");
        if (cfg->partyMessage && !cfg->partyText.empty()) teamchat::Queue(cfg->partyText);
    } else {
        Chat("咒灵操术：" + err);
    }
}

// 调试命令（开发用）
void Exec(const std::string& line)
{
    std::istringstream in(line);
    std::string op, a;
    in >> op >> a;
    if (op.empty() || op[0] == '#') return;
    Log("命令：%s", line.c_str());
    const std::uintptr_t m = g_fatalis.load();
    if (op == "toggle") { Toggle(); return; }
    if (op == "log") { g_logActs = a == "on"; return; }
    if (op == "dumpacts") { control::DumpActions(g_dir + L"actions_dump.txt"); Log("动作表已导出：actions_dump.txt"); return; }
    if (op == "dump") { g_dumpEvery = a.empty() ? 0 : std::atoi(a.c_str()); if (m) DumpMonster(m); return; }
    if (!m) { Log("命令：执行失败，未找到目标怪物"); return; }
    if (op == "hp") {   // hp [百分比]：把目标怪物当前血量设为最大血量的这个百分比（测试转阶段用）；不带参数只记录
        const std::uintptr_t hp = P(m + kHealth);
        if (!hp || !Writable(hp + 0x60, 8)) { Log("血量：读取失败"); return; }
        const float max = Rd<float>(hp + 0x60), cur = Rd<float>(hp + 0x64);
        if (!a.empty()) {
            const float pct = (float)std::atof(a.c_str());
            if (max > 0 && pct > 0 && pct <= 100) {
                Wr<float>(hp + 0x64, max * pct / 100.0f);
                Log("血量：%.0f → %.0f（%.1f%%）", cur, max * pct / 100.0f, pct);
                return;
            }
        }
        Log("血量：%.0f / %.0f（%.1f%%）", cur, max, max > 0 ? cur / max * 100 : 0);
        return;
    }
    if (op == "act") {
        using Fn = bool (*)(std::uintptr_t, std::uint32_t);
        control::t_ourCall = true;
        const bool ok = reinterpret_cast<Fn>(kLaunchAction)(m, (std::uint32_t)std::atoi(a.c_str()));
        control::t_ourCall = false;
        Log("LaunchAction(%s)：返回 %d", a.c_str(), ok);
        return;
    }
    Log("命令：未知命令 %s", op.c_str());
}

// 声音放大：操控时把听者的距离缩放调大（听到的声音像是近了），停止操控还原。
// 黑龙个头太大，身上各处的发声点离耳朵比猎人平时站位远得多，光挪耳朵还是偏小
float g_soundApplied = 1.0f;
void UpdateSound(const Config& cfg)
{
    const float want = control::Live() ? std::fmax(1.0f, cfg.soundBoost / 100.0f) : 1.0f;
    if (std::fabs(want - g_soundApplied) < 0.001f) return;
    if (!CodeIs(kSetListenerScaling, {0x40, 0x53, 0x48, 0x83, 0xEC, 0x30, 0x8B, 0xD9})) {
        static bool logged = false;
        if (!logged) { logged = true; Log("声音：听者缩放函数字节不匹配，未调用"); }
        return;
    }
    using Fn = int (*)(std::uint32_t, float);
    const int r = reinterpret_cast<Fn>(kSetListenerScaling)(0, want);
    Log("声音：听者距离缩放 %.2f（返回 %d）", want, r);
    g_soundApplied = want;
}

// ---- 游戏线程里的钩子 ----
void OnMainUpdate(hook::Ctx*)
{
    ++g_frame;
    g_mainBeat = ::GetTickCount64();
    if (g_frame % 30 == 0) {
        // 每次都查怪物表：内存里残留的旧怪物也算离开，新的一只从 P1 开始
        const std::uintptr_t m = g_fatalis.load();
        const std::uintptr_t f = FindTarget();
        if (f && f != m) {
            g_fatalis = f;
            g_missing = 0;
            control::ResetPhase();
            Log("%s：已找到 %p（类型 %d）", MonsterLabel(g_foundType), (void*)f, g_foundType);
        } else if (f) {
            g_missing = 0;
        } else if (m && ++g_missing >= 3) {   // 连续 3 次（约 1.5 秒）不在表里
            g_fatalis = 0;
            g_missing = 0;
            Log("%s：已离开", MonsterLabel(g_foundType));
        }
        // 目标怪物没了（任务结束、换场景）：停止操控
        const std::uintptr_t c = control::Monster();
        if (c && (c != g_fatalis.load() || !InScene())) { control::Stop(); Log("操控：目标已失效，已停止"); }
    }

    // 菜单：开着时手柄全部交给游戏、操控暂停。关掉后要持续 0.25 秒没界面才恢复（翻菜单页时会短暂清零）
    const bool menuNow = MenuOpen(Self());
    const ULONGLONG nowMs = ::GetTickCount64();
    if (menuNow) {
        g_menu = true;
        g_menuClosedAt = 0;
    } else if (g_menu) {
        if (!g_menuClosedAt) g_menuClosedAt = nowMs;
        else if (nowMs - g_menuClosedAt >= 250) g_menu = false;
    }
    const bool controlling = control::Monster() != 0;
    const bool panelOpen = g_panelOpen.load();
    pad::SetPassAll(controlling && g_menu && !panelOpen);
    control::SetPaused(controlling && (g_menu || panelOpen));

    // 开关：手柄组合、键盘（菜单、设置面板开着时不认，免得在菜单里按到）
    const auto cfg = Cfg();
    const bool padToggle = pad::TakeToggle();
    const bool keyToggle = KeyEdge(*cfg);
    if (!g_menu && !panelOpen && !g_capturing.load() && (padToggle || keyToggle)) Toggle(keyToggle && !padToggle);
    // 打开设置：键盘这里每帧查（后台线程隔得久，快速点一下会漏），手柄由读手柄时记下
    if (KeyEdge(cfg->panelKey, g_prevPanelKey) && !g_capturing.load()) g_panelReq = true;
    teamchat::Pump();
    UpdateSound(*cfg);

    std::deque<std::string> todo;
    {
        std::lock_guard<std::mutex> lk(g_cmdMx);
        todo.swap(g_cmds);
    }
    for (const auto& c : todo) Exec(c);
    const int every = g_dumpEvery.load();
    if (every > 0 && g_frame % (std::uint64_t)every == 0 && g_fatalis.load()) DumpMonster(g_fatalis.load());
}

bool OnThinkEm(hook::Ctx* c)
{
    if (!control::OnThink(P(c->rcx + 8))) return false;
    return !control::CurrentConfig()->aiFilter;
}

bool OnLaunchAction(hook::Ctx* c)
{
    const std::uintptr_t m = c->rcx;
    if (!m || m != g_fatalis.load()) return false;
    const std::uint32_t id = (std::uint32_t)c->rdx;
    // 进函数时栈顶是返回地址，钩子把寄存器压在它下面：紧挨着 Ctx 之后。
    // 这个布局依赖钩子的压栈顺序；读到的值必须是游戏 .text 里的地址才算可信。
    const std::uintptr_t ret = *reinterpret_cast<const std::uintptr_t*>(reinterpret_cast<const char*>(c) + sizeof(hook::Ctx));
    std::uintptr_t tb = 0;
    std::size_t tl = 0;
    const bool retValid = hook::TextRange(EXE, tb, tl) && ret >= tb && ret < tb + tl;
    if (!retValid) {
        static int bad = 0;
        if (bad++ < 5) Log("LaunchAction：返回地址 %p 不在 .text 内，按非 AI 处理", (void*)ret);
    }
    if (g_logActs.load()) Log("LaunchAction：%u%s，返回地址 %p", id, control::t_ourCall ? "（插件）" : "", (void*)ret);
    if (control::OnLaunch(m, id, control::t_ourCall, retValid && ret == kAiLaunchReturn)) {
        c->rax = 0;   // 拦下：当作没发起成功
        return true;
    }
    control::NotePhase((int)id);   // 不管在不在操控，转阶段都记下
    return false;
}

// 猎人受击：操控中、开了无敌，自己的猎人受击时直接返回（原函数本来就总是返回 0）
std::atomic<int> g_hitLogs{0};
bool OnPlayerHit(hook::Ctx* c)
{
    if (!control::Monster() || c->rcx != Self() || !Cfg()->invincible) return false;
    if (g_hitLogs.load() < 20) {
        ++g_hitLogs;
        Log("无敌：已拦截一次受击");
    }
    c->rax = 0;
    return true;
}

void OnCamFollow(hook::Ctx* c)
{
    const std::uintptr_t cam = c->rsi;
    const std::uintptr_t self = Self();
    if (!control::Live() || !self || cam != P(self + kPlayerCamera) || !Writable(cam + kCamFollow, 12)) return;
    float p[3];
    if (!control::CameraFollow(cam, p)) return;
    Wr<float>(cam + kCamFollow, p[0]);
    Wr<float>(cam + kCamFollow + 4, p[1]);
    Wr<float>(cam + kCamFollow + 8, p[2]);
}

// 声音：游戏的听者（耳朵）跟着猎人走。操控时猎人留在原地、离黑龙很远，打斗的声音全被衰减没了。
// 操控时把听者的位置换成镜头位置（看到哪就听到哪）。AkTransform 是三个向量（位置、前方、头顶，
// 顺序随 Wwise 版本不同），方向向量长度是 1，长度远大于 1 的那个是位置。
thread_local float t_listener[9];
std::atomic<int> g_listenerLogs{0};
std::atomic<bool> g_listenerSwapped{false};

void OnListener(hook::Ctx* c)
{
    const std::uintptr_t src = c->rcx;
    if (!Readable(src, sizeof(t_listener))) return;
    float v[9];
    std::memcpy(v, reinterpret_cast<const void*>(src), sizeof(v));
    if (g_listenerLogs.load() < 2) {
        ++g_listenerLogs;
        Log("声音：SetListenerPosition #%u (%.1f, %.1f, %.1f) (%.2f, %.2f, %.2f) (%.2f, %.2f, %.2f)", (unsigned)c->rdx,
            v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7], v[8]);
    }
    if (!control::Live()) { g_listenerSwapped = false; return; }
    float ear[3];
    if (!control::EarPosition(ear)) return;
    int pos = -1;
    for (int i = 0; i < 3; ++i) {
        const float l = std::sqrt(v[3 * i] * v[3 * i] + v[3 * i + 1] * v[3 * i + 1] + v[3 * i + 2] * v[3 * i + 2]);
        if (l > 2.0f) pos = i;
    }
    if (pos < 0) return;
    v[3 * pos] = ear[0];
    v[3 * pos + 1] = ear[1];
    v[3 * pos + 2] = ear[2];
    std::memcpy(t_listener, v, sizeof(v));
    c->rcx = reinterpret_cast<std::uint64_t>(t_listener);
    if (!g_listenerSwapped.exchange(true)) Log("声音：听者位置已改为怪物头部附近（第 %d 组）", pos);
}

// 小地图以目标怪物为中心：雷达每次都现读主玩家的 mWorldPos（+0x240），没有单独存中心。
// 在它读的地方把「玩家」换成一个假对象，假对象 +0x240 放黑龙的位置。只改寄存器，猎人和怪物本身的数据不动
std::atomic<bool> g_radarOn{false};   // 后台线程每 100ms 更新：操控中且开关打开
alignas(16) std::uint8_t g_radarFake[0x260];
thread_local std::uint64_t t_radarR13 = 0;

bool FillRadarFake()
{
    float p[3];
    if (!g_radarOn.load() || !control::Position(p)) return false;
    std::memcpy(g_radarFake + kWorldPos, p, sizeof(p));
    return true;
}

// 图标（怪物、队友等）：相对位置 = 目标 - [玩家+0x240]。搬走的 mov r8,rdi 会把换过的 rdi 带进去，rdi 之后只被 pop
void OnRadarBeacon(hook::Ctx* c)
{
    if (FillRadarFake()) c->rdi = reinterpret_cast<std::uint64_t>(g_radarFake);
}

// 底图滚动：两次读 [r13+0x240/0x248] 之间把 r13 换成假对象，读完换回来（后面 r13 还当玩家用）
void OnRadarMapStart(hook::Ctx* c)
{
    t_radarR13 = 0;
    if (!FillRadarFake()) return;
    t_radarR13 = c->r13;
    c->r13 = reinterpret_cast<std::uint64_t>(g_radarFake);
}

void OnRadarMapEnd(hook::Ctx* c)
{
    if (!t_radarR13) return;
    c->r13 = t_radarR13;
    t_radarR13 = 0;
}

// ---- 安装 ----
bool BytesAre(std::uintptr_t a, std::initializer_list<std::uint8_t> want)
{
    if (!Readable(a, want.size())) return false;
    return std::memcmp(reinterpret_cast<const void*>(a), want.begin(), want.size()) == 0;
}

bool BytesAre(std::uintptr_t a, const std::uint8_t* want, std::size_t n)
{
    return Readable(a, n) && std::memcmp(reinterpret_cast<const void*>(a), want, n) == 0;
}

void HookRadar()
{
    static const std::uint8_t beacon[] = {0x4C, 0x8B, 0xC7, 0x48, 0x8B, 0xD0};
    static const std::uint8_t mapStart[] = {0xF3, 0x41, 0x0F, 0x10, 0xB5, 0x48, 0x02, 0x00, 0x00};
    static const std::uint8_t mapEnd[] = {0x48, 0x8B, 0x4F, 0x58, 0x0F, 0x28, 0xCE};
    if (!BytesAre(kRadarBeacon, beacon, sizeof(beacon)) || !BytesAre(kRadarMapStart, mapStart, sizeof(mapStart)) ||
        !BytesAre(kRadarMapEnd, mapEnd, sizeof(mapEnd))) {
        Log("小地图：字节不匹配，未挂钩");
        return;
    }
    // 先挂「换回来」那一处，保证换掉 r13 的那一处生效时它已经在了
    const bool ok = hook::InstallCtxHook(kRadarBeacon, sizeof(beacon), OnRadarBeacon, beacon, sizeof(beacon)) &&
                    hook::InstallCtxHook(kRadarMapEnd, sizeof(mapEnd), OnRadarMapEnd, mapEnd, sizeof(mapEnd)) &&
                    hook::InstallCtxHook(kRadarMapStart, sizeof(mapStart), OnRadarMapStart, mapStart, sizeof(mapStart));
    Log("小地图：%s", ok ? "挂钩成功" : "挂钩失败");
}

bool HookEntry(std::uintptr_t site, hook::Handler h, const char* name)
{
    std::vector<std::uint8_t> disp;
    const std::size_t len = hook::CopyPrologue(site, 5, disp);
    const bool ok = len && hook::InstallCtxHook(site, len, h, disp.data(), disp.size());
    Log("%s：%s", name, ok ? "挂钩成功" : "挂钩失败");
    return ok;
}

bool HookSkip(std::uintptr_t site, hook::SkipHandler h, const char* name)
{
    std::vector<std::uint8_t> disp;
    const std::size_t len = hook::CopyPrologue(site, 5, disp);
    const bool ok = len && hook::InstallEntryHook(site, len, h, disp.data(), disp.size());
    Log("%s：%s", name, ok ? "挂钩成功" : "挂钩失败");
    return ok;
}

void ReadCommands()
{
    const std::wstring path = g_dir + L"lab_cmd.txt";
    HANDLE f = ::CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                             nullptr, OPEN_EXISTING, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE) return;
    std::string text;
    char buf[4096];
    DWORD n = 0;
    while (::ReadFile(f, buf, sizeof(buf), &n, nullptr) && n) text.append(buf, n);
    ::CloseHandle(f);
    ::DeleteFileW(path.c_str());
    std::istringstream in(text);
    std::string line;
    std::lock_guard<std::mutex> lk(g_cmdMx);
    while (std::getline(in, line)) {
        while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) line.pop_back();
        if (!line.empty()) g_cmds.push_back(line);
    }
}

// 两份配置各自记时间戳：只改 Rajang.ini 也要能热加载，不能被主 ini 的 mtime 挡住
FILETIME g_cfgTimeFatalis{}, g_cfgTimeRajang{};

void ReloadConfig(bool force)
{
    const std::wstring path = g_dir + L"JureiSojutsu.ini";
    const std::wstring rpath = g_dir + L"Rajang.ini";
    WIN32_FILE_ATTRIBUTE_DATA fa{}, rfa{};
    const bool mainExists = ::GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &fa) != FALSE;
    const bool rajExists = ::GetFileAttributesExW(rpath.c_str(), GetFileExInfoStandard, &rfa) != FALSE;
    const bool needMain = force || !mainExists || ::CompareFileTime(&fa.ftLastWriteTime, &g_cfgTimeFatalis) != 0;
    const bool needRaj = force || !rajExists || ::CompareFileTime(&rfa.ftLastWriteTime, &g_cfgTimeRajang) != 0;
    if (!needMain && !needRaj) return;

    if (needMain) {
        auto c = std::make_shared<Config>();
        std::string err;
        if (!LoadConfig(path, *c, err)) {
            Log("配置：%s", err.c_str());
        } else {
            if (!err.empty()) { Log("配置：%s", err.c_str()); Chat("咒灵操术：" + err); }
            // 老版本的配置文件：补上新加的招式再存回去（别的设置原样保留）
            if (UpgradeConfig(*c)) Log(SaveConfig(path, *c) ? "配置：已升级，已补充新招式" : "配置：已升级，但保存失败");
            if (::GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &fa)) g_cfgTimeFatalis = fa.ftLastWriteTime;
            {
                std::lock_guard<std::mutex> lk(g_cfgMx);
                g_cfg = c;
            }
            Log("配置：已加载（两足 %zu 个、四足 %zu 个、飞行 %zu 个、高台 %zu 个招式键）", c->keys[kL2].size(), c->keys[kL4].size(),
                c->keys[kFly].size(), c->keys[kHigh].size());
        }
    }

    if (needRaj) {
        auto r = std::make_shared<Config>();
        std::string rerr;
        // 金狮子没有内置默认表：缺文件就报错，绝不拿黑龙的键位顶替
        if (LoadConfig(rpath, *r, rerr, false)) {
            r->monster = kFuriousRajang;
            if (::GetFileAttributesExW(rpath.c_str(), GetFileExInfoStandard, &rfa)) g_cfgTimeRajang = rfa.ftLastWriteTime;
            {
                std::lock_guard<std::mutex> lk(g_cfgMx);
                g_cfgRajang = r;
            }
            Log("配置：金狮子已加载（两足 %zu 个、进怒 %zu 个、红手 %zu 个招式键）", r->keys[kL2].size(), r->keys[kL4].size(),
                r->keys[kFly].size());
        } else {
            // ReloadConfig 每 500ms 跑一次，缺文件时 needRaj 恒为真；只在首次或错误变化时报，避免刷屏
            static std::string lastRajErr;
            if (rerr != lastRajErr) {
                lastRajErr = rerr;
                Log("配置：金狮子读取失败：%s（不生成黑龙默认配置）", rerr.c_str());
                Chat("咒灵操术：Rajang.ini 缺失或无效，金狮子操控不可用");
            }
        }
    }

    // 当前生效的一份：带锁取快照，避免和 ApplyEdit / SaveEdit 抢配置对象
    std::shared_ptr<const Config> active;
    {
        std::lock_guard<std::mutex> lk(g_cfgMx);
        active = (g_activeType.load() == kFuriousRajang) ? g_cfgRajang : g_cfg;
    }
    // 操控中不能换控制侧配置：面板目标怪物可能和实际接管的不一致，换掉会让招式表与按键错乱（D2）。
    // 只在没接管时才同步，下次 Toggle() 会用「任务里找到的类型」重新取配置。
    if (!control::Monster()) control::SetConfig(active);
    pad::SetToggleCombo(active->toggle);
    pad::SetPanelCombo(active->panel);
    // 面板开着时有人直接改了配置文件：面板里那份也换成新的（正在录键时不动，录完下次保存会覆盖）
    if (g_panelOpen.load() && !g_capturing.load()) {
        std::lock_guard<std::mutex> lk(g_uiMx);
        g_edit = *active;
    }
}

// ---- 设置面板 ----
void ApplyEdit()   // 拿着 g_uiMx 调：面板改的设置马上生效
{
    if (g_edit.monster != g_activeType.load()) {   // 面板里换了目标怪物：换成那只怪的配置文件
        const int want = g_edit.monster;
        const std::wstring path = g_dir + (want == kFuriousRajang ? L"Rajang.ini" : L"JureiSojutsu.ini");
        auto nc = std::make_shared<Config>();
        std::string err;
        if (LoadConfig(path, *nc, err)) {
            nc->monster = want;
            {
                std::lock_guard<std::mutex> lk(g_cfgMx);
                if (want == kFuriousRajang) g_cfgRajang = nc;
                else g_cfg = nc;
            }
            g_activeType = want;   // 加载成功后才提交，失败时保持原来的类型和配置
            g_edit = *nc;          // 面板换成新怪物的配置
            // 操控中只换面板目标，不动控制侧配置（D2）：正在打的这只怪不能换成别的配置
            if (!control::Monster()) control::SetConfig(nc);
            pad::SetToggleCombo(nc->toggle);
            pad::SetPanelCombo(nc->panel);
            Log("配置：已切换到 %s", MonsterLabel(want));
            return;                // 内容来自对应文件，不用再写盘
        }
        Log("配置：切换失败（%s），保持当前怪物", err.c_str());
        g_edit.monster = g_activeType.load();   // 面板恢复到实际生效的那只，避免下次又触发切换
    }
    auto c = std::make_shared<Config>(g_edit);
    {
        std::lock_guard<std::mutex> lk(g_cfgMx);
        if (g_activeType.load() == kFuriousRajang) g_cfgRajang = c;
        else g_cfg = c;
    }
    control::SetConfig(c);
    pad::SetToggleCombo(c->toggle);
    pad::SetPanelCombo(c->panel);
}

void SaveEdit(const Config& c)
{
    const bool raj = g_activeType.load() == kFuriousRajang;
    const std::wstring path = g_dir + (raj ? L"Rajang.ini" : L"JureiSojutsu.ini");
    if (!SaveConfig(path, c)) { Log("配置：保存失败"); return; }
    WIN32_FILE_ATTRIBUTE_DATA fa{};
    // 记到对应文件的时间戳上，别让两份配置互相干扰
    if (::GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &fa)) {
        if (raj) g_cfgTimeRajang = fa.ftLastWriteTime;
        else g_cfgTimeFatalis = fa.ftLastWriteTime;
    }
    Log("配置：已保存");
}

void SetPanel(bool open)
{
    if (open) {
        std::lock_guard<std::mutex> lk(g_uiMx);
        g_edit = *Cfg();
        g_model.cfg = &g_edit;
    }
    overlay::SetOpen(open);
    const bool on = overlay::IsOpen();
    g_panelOpen = on;
    pad::SetBlock(on);
    cursorfilter::SetBlock(on);
    kbmfilter::SetBlock(on);
    if (!on) g_capturing = false;
    if (open && !on) Chat("咒灵操术：设置面板打不开，详见 JureiSojutsu.log");
    else Log(on ? "面板：打开" : "面板：关闭");
}

void OnOverlayInit(float scale)
{
    panel::Init(scale);
    std::lock_guard<std::mutex> lk(g_uiMx);
    ui::Init(scale);
}

void OnOverlayOpened()
{
    std::lock_guard<std::mutex> lk(g_uiMx);
    ui::OnOpen(g_model);
}

void OnOverlayDraw(float w, float h)
{
    std::lock_guard<std::mutex> lk(g_uiMx);
    if (g_model.wantIme) {   // 在打字：输入法的拼音和候选词拿来给面板画
        overlay::ImeText t = overlay::GetImeText();
        g_model.imeComp = std::move(t.comp);
        g_model.imeCands = std::move(t.cands);
        g_model.imeSel = t.sel;
    } else if (!g_model.imeComp.empty() || !g_model.imeCands.empty()) {
        g_model.imeComp.clear();
        g_model.imeCands.clear();
        g_model.imeSel = -1;
    }
    ui::Draw(g_model, w, h);
    overlay::SetImeWanted(g_model.wantIme);   // 在打全队消息：把输入法挂回来，能打中文
}

// 操控中照常给游戏的键：菜单、聊天、截图、系统键，除非被招式占用了
std::vector<int> PassKeys(const Config& c)
{
    std::vector<int> used = {'W', 'A', 'S', 'D', VK_TAB};
    for (const auto& list : c.keys)
        for (const Binding& b : list) used.insert(used.end(), b.keys.begin(), b.keys.end());
    auto isUsed = [&](int vk) {
        if (vk == VK_LMENU || vk == VK_RMENU) vk = VK_MENU;
        return std::find(used.begin(), used.end(), vk) != used.end();
    };
    std::vector<int> pass;
    for (int vk : {VK_ESCAPE, VK_RETURN, VK_SNAPSHOT, VK_LWIN, VK_RWIN, VK_APPS, VK_CAPITAL, VK_NUMLOCK, VK_SCROLL, VK_MENU,
                   VK_LMENU, VK_RMENU})
        if (!isUsed(vk)) pass.push_back(vk);
    for (int vk = VK_F1; vk <= VK_F12; ++vk)
        if (!isUsed(vk)) pass.push_back(vk);
    return pass;
}

// 键鼠、光标过滤：游戏的 dinput8 可能晚一点才加载、光标函数的指针也是开局一阵子才写进去，
// 装不上就隔两秒再试，最多试 10 分钟
struct Retry {
    const char* name;
    bool (*install)(std::string&);
    bool (*installed)();
    int tries = 0;
    ULONGLONG last = 0;
    void Try(ULONGLONG now)
    {
        if (installed() || tries >= 300 || now - last <= 2000) return;
        last = now;
        ++tries;
        std::string info;
        const bool ok = install(info);
        if (ok || tries == 1 || tries == 30 || tries == 300) Log("%s：%s", name, info.c_str());
        if (ok && g_panelOpen.load()) {   // 面板已经开着：补上拦截
            kbmfilter::SetBlock(true);
            cursorfilter::SetBlock(true);
        }
    }
};

DWORD WINAPI Worker(LPVOID)
{
    wchar_t path[MAX_PATH] = {};
    ::GetModuleFileNameW(g_module, path, MAX_PATH);
    std::wstring dir(path);
    dir = dir.substr(0, dir.find_last_of(L"\\/") + 1) + L"JureiSojutsu\\";
    ::CreateDirectoryW(dir.c_str(), nullptr);
    g_dir = dir;
    LogInit(dir + L"JureiSojutsu.log");
    Log("咒灵操术 %s：启动", kVersion);
    ReloadConfig(true);

    // Steam 壳解开代码之前，挂钩点上的字节是乱的
    const ULONGLONG t0 = ::GetTickCount64();
    while (!BytesAre(kThinkEmUpdate, {0x40, 0x53, 0x56, 0x57, 0x48, 0x83, 0xEC, 0x40})) {
        if (g_stop || ::GetTickCount64() - t0 > 180000) { Log("启动：代码段等待超时"); return 0; }
        ::Sleep(200);
    }
    ::Sleep(1500);
    std::uintptr_t tb = 0;
    std::size_t tl = 0;
    if (!hook::TextRange(EXE, tb, tl) || !hook::InitArena(tb, tb + tl)) { Log("启动：可执行内存分配失败"); return 0; }

    bool ok = HookEntry(kMainUpdate, OnMainUpdate, "sMhMain::move");
    ok &= HookSkip(kThinkEmUpdate, OnThinkEm, "cThinkEm::update");
    ok &= HookSkip(kLaunchAction, OnLaunchAction, "LaunchAction");
    if (BytesAre(kSetListenerPosition, {0x48, 0x89, 0x5C, 0x24, 0x08, 0x48, 0x89, 0x74, 0x24, 0x10}))
        HookEntry(kSetListenerPosition, OnListener, "SetListenerPosition");
    else
        Log("SetListenerPosition：字节不匹配，未挂钩");
    static const std::uint8_t camDisp[] = {0xF3, 0x0F, 0x10, 0x96, 0x14, 0x03, 0x00, 0x00};
    if (BytesAre(kCamFollowDone, {0xF3, 0x0F, 0x10, 0x96, 0x14, 0x03, 0x00, 0x00})) {
        const bool c = hook::InstallCtxHook(kCamFollowDone, 8, OnCamFollow, camDisp, 8);
        Log("镜头跟随点：%s", c ? "挂钩成功" : "挂钩失败");
        ok &= c;
    } else {
        Log("镜头跟随点：字节不匹配，未挂钩");
        ok = false;
    }
    HookRadar();
    if (BytesAre(kPlayerHit, {0x48, 0x83, 0xEC, 0x28, 0x48, 0x8B, 0x89, 0x58, 0x76, 0x00, 0x00}))
        HookSkip(kPlayerHit, OnPlayerHit, "猎人受击");
    else
        Log("猎人受击：字节不匹配，未挂钩（无敌不可用）");
    Chat(ok ? std::string("咒灵操术 ") + kVersion + " 已加载" : "咒灵操术：安装失败，详见 JureiSojutsu.log");

    {
        std::lock_guard<std::mutex> lk(g_uiMx);
        g_edit = *Cfg();
        g_model.cfg = &g_edit;
        g_model.version = kVersion;
    }
    overlay::Callbacks cb;
    cb.init = OnOverlayInit;
    cb.opened = OnOverlayOpened;
    cb.draw = OnOverlayDraw;
    cb.fx = panel::Draw;
    std::string ovErr;
    const bool overlayOk = overlay::Install(cb, ovErr);
    if (!overlayOk) Log("面板：安装失败（%s）", ovErr.c_str());
    overlay::SetMessageFilter(kbmfilter::SwallowMessage);

    Retry filters[] = {{"键鼠", kbmfilter::Install, kbmfilter::Installed}, {"光标", cursorfilter::Install, cursorfilter::Installed}};
    ULONGLONG lastPad = 0, lastCfg = 0, lastCmd = 0, dirtyAt = 0;
    bool mainStalled = false, monIdle = false;
    int stallLogs = 0;
    while (!g_stop) {
        const ULONGLONG now = ::GetTickCount64();
        if (!pad::Installed() && now - lastPad > 2000) {
            lastPad = now;
            std::string info;
            if (pad::Install(info)) Log("手柄：安装成功（%s）", info.c_str());
        }
        for (Retry& f : filters) f.Try(now);
        if (now - lastCfg > 500) { lastCfg = now; ReloadConfig(false); }
        if (now - lastCmd > 100) { lastCmd = now; ReadCommands(); }

        // 设置面板：开关、录键要的按键、改了就生效，停手 0.4 秒再存盘
        if ((pad::TakePanel() || g_panelReq.exchange(false)) && !g_capturing.load()) {
            if (!g_panelOpen.load() && (!overlayOk || overlay::Failed())) Chat("咒灵操术：设置面板打不开，详见 JureiSojutsu.log");
            else SetPanel(!g_panelOpen.load());
        }
        if (overlay::Watchdog() && g_panelOpen.load()) {   // 开了好几秒还画不出来：先关掉，别一直挡着输入
            SetPanel(false);
            Chat("咒灵操术：设置面板没画出来，已关闭，可以再试一次");
        }
        if (g_panelOpen.load() && overlay::Failed()) SetPanel(false);
        std::unique_ptr<Config> toSave;
        bool closeReq = false;
        {
            std::lock_guard<std::mutex> lk(g_uiMx);
            ui::Model& m = g_model;
            m.padHeld = pad::Read().held;
            m.keysHeld = m.capture == 1 ? keys::HeldNow(false) : m.capture == 2 ? keys::HeldNow(true) : std::vector<int>();
            g_capturing = g_panelOpen.load() && m.capture != 0;
            if (m.reqSave) {
                m.reqSave = false;
                ApplyEdit();
                dirtyAt = now;
            }
            if (m.reqClose) {
                m.reqClose = false;
                closeReq = true;
            }
            if (dirtyAt && now - dirtyAt > 400) {
                dirtyAt = 0;
                toSave.reset(new Config(g_edit));
            }
            m.status = LastChat(6000);
        }
        if (closeReq) SetPanel(false);
        // 写盘放到锁外面：面板开着时画面那边每帧都等这把锁
        if (toSave) SaveEdit(*toSave);
        // 主循环超过 0.5 秒没走（读盘、结算画面或卡住）：开关键由这里处理（只管停止）
        const ULONGLONG mb = g_mainBeat.load();
        const bool stalled = mb && now - mb > 500;
        if (stalled != mainStalled) {
            mainStalled = stalled;
            if (stallLogs < 40) {
                ++stallLogs;
                Log(stalled ? "主循环：超过 0.5 秒未更新" : "主循环：恢复更新");
            }
        }
        if (stalled) {
            const bool padToggle = pad::TakeToggle();
            const bool keyToggle = KeyEdge(*Cfg());
            if ((padToggle || keyToggle) && control::Monster()) {
                control::Stop();
                Chat("咒灵操术：已停止");
            }
        }
        // 目标怪物停止更新（任务结束、过场、单人暂停）：手柄已交还游戏（见 pad 的 Filter），记一笔
        const bool ctl = control::Monster() != 0;
        const bool idle = ctl && !control::Live();
        if (idle != monIdle) {
            monIdle = idle;
            if (ctl) Log(idle ? "操控：目标停止更新，手柄交还游戏" : "操控：目标恢复更新");
        }
        // 怪物血条和出招表：操控中、没有菜单开着时画（不拦输入；出招表可用 Share / Tab 隐藏）。
        // 两样都关着也开着特效层：游戏窗口的消息过滤（挡猎人的键鼠）要靠它换上的窗口过程
        const auto pc = Cfg();
        const bool live = control::Live();
        overlay::SetFx(live && !g_menu.load());
        g_radarOn = live && pc->radarFollow;
        control::SetPanelAvailable(!overlay::Failed());
        // 操控中：猎人读不到键盘（菜单、聊天、F 键除外）和鼠标按键，鼠标移动照常转镜头
        const bool kbmCtl = live && !g_menu.load() && !g_panelOpen.load();
        kbmfilter::SetControl(kbmCtl, kbmCtl ? PassKeys(*pc) : std::vector<int>());
        FlushChat();
        ::Sleep(30);
    }
    return 0;
}

} // namespace

// 和别的插件（比如 Better-IN-Q）共用游戏里的输入函数指针时用（见 hook.h 的「串成一条链」）
extern "C" __declspec(dllexport) void* InputHookFor(void* api) { return pad::ChainFor(api); }

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID)
{
    if (reason == DLL_PROCESS_ATTACH) {
        g_module = module;
        ::DisableThreadLibraryCalls(module);
        HANDLE t = ::CreateThread(nullptr, 0, Worker, nullptr, 0, nullptr);
        if (t) g_workerThread = t;
    } else if (reason == DLL_PROCESS_DETACH) {
        ::InterlockedExchange(&g_stop, 1);
        if (g_workerThread) {
            // 进程正常卸载时 Worker 会看到 g_stop 退出；最多等 2 秒，避免卡住卸载。
            // Worker 可能正拿着 g_uiMx 等渲染线程，超时只记一笔，不无限等（F2）。
            const DWORD r = ::WaitForSingleObject(g_workerThread, 2000);
            if (r == WAIT_TIMEOUT) ::OutputDebugStringA("JureiSojutsu: Worker 未在 2 秒内退出，放弃等待\n");
            ::CloseHandle(g_workerThread);
            g_workerThread = nullptr;
        }
    }
    return TRUE;
}
