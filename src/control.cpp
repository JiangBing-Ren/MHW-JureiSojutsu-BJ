#include "control.h"
#include "game.h"
#include "keys.h"
#include "log.h"
#include "pad.h"

#include <xinput.h>

#include <algorithm>
#include <atomic>
#include <bitset>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <vector>

using namespace game;

namespace control {

thread_local bool t_ourCall = false;

namespace {

const float kPi = 3.14159265f;
const float kGameCamDistance = 430;   // 游戏镜头离跟随点的距离（实测）

std::shared_ptr<const Config> g_cfg = std::make_shared<Config>();
std::mutex g_cfgMx;

std::atomic<std::uintptr_t> g_mon{0};
std::atomic<int> g_kind{kFatalis};    // 当前操控的怪物类型（渲染线程与 AI 线程都会读）
bool Rajang() { return g_kind == kFuriousRajang; }
std::recursive_timed_mutex g_mx;      // 操控状态：主循环线程（开关）和 AI 线程（每帧决定）都会碰
bool g_firstTick = false;
std::atomic<bool> g_paused{false};     // 菜单开着
std::atomic<int> g_stanceShown{kL2};   // 给面板看的姿态（渲染线程读）
std::atomic<int> g_phase{1};           // 阶段 1..3（转阶段动作发生时推进）
int g_specialWait = -1;               // AI 刚发起的转阶段 / 劫火，还没生效
int g_lastLaunched = -1;              // 插件最近发起的动作（自己按的吼叫不算 AI 的特殊动作）
double g_specialSince = 0;
std::atomic<int> g_blockedLogs{0};
std::atomic<int> g_lastBlocked{-1};
double g_curSince = 0;                // 当前动作从什么时候开始
// 游戏发起的动作（受击、招式自己接下一段、放行的转阶段）：LaunchAction 钩子里记下，OnThink 拿着锁时处理。
// 钩子里不能等 g_mx：OnThink 拿着它调 LaunchAction，游戏内部如果也有锁，两个线程会互等卡死
struct LaunchEvent {
    int id;
    bool special;                     // AI 发起、放行的（转阶段 / 劫火 / 进怒吼叫）
};
std::mutex g_evMx;                    // 只在压入 / 取出时短暂持有，持有期间不调游戏函数
std::vector<LaunchEvent> g_events;
double g_flyLogAt = 0;
int g_flyLogs = 0;
std::atomic<bool> g_enraged{false};
std::atomic<bool> g_panelVisible{true};
std::atomic<bool> g_panelOk{true};
std::atomic<bool> g_kbm{false};        // 最近用的是键鼠（出招表显示键鼠的键）
bool g_high = false;                   // 高台招式（两足时切过去，招式表换成 [High]）
std::atomic<ULONGLONG> g_aiWantsAt{0}; // AI 最近一次想发新动作（被拦下）：说明当前动作在它看来已经结束了
double g_moveRestart = 0;              // 上次重新起步（走路 / 飞行移动自己停了）
float g_turnFrom = 0;                  // 转身动作开始时的朝向
double g_turnOffUntil = 0;             // 转身动作没转过去：这之前急转弯也只边走边转
int g_restartLogs = 0;
std::vector<std::string> g_names;     // 动作编号 → ACTION::L2_IDLE 这样的名字
int g_namesKind = 0;                  // g_names 属于哪只怪（换怪必须重读，动作数可能刚好一样）
int g_stance = kL2;

// 正在连放的一串动作
struct Run {
    std::vector<int> seq;
    std::size_t idx = 0;
    bool active = false;
    double segStart = 0;
};
Run g_run;
std::vector<int> g_queued;            // 出招途中按下的下一招
bool g_queuedEnrage = false;
int g_waitFor = -1;                   // 刚发起、还没生效的动作
double g_waitSince = 0;
double g_lastLaunchAt = 0;           // 我们最近一次发起动作的时间（用来区分「自己招式的后续段」和「AI 新起的招」）
int g_waitStartCur = -1;             // 发起动作那一刻的当前动作（动作一变就算生效，不用死等 0.5 秒）
bool g_chainActive = false;          // 我们发起的招式还在连段里（期间放行游戏自己接的后续段）
bool g_pump = false;                 // 金狮子「红手」（蓄力 PUMP_UP 之后，直到被 PUMP_UP_OFF 打掉）
double g_pumpSeenAt = 0;             // 最近一次见到 PUMP_* 动作的时间（长时间没再见到就兜底清零）
bool g_aimLocked = false;            // 招式进行中：瞄准点已锁定，不再逐帧改（否则跳跃类会越飞越远）
double g_releaseUntil = 0;           // 这之前把决策交还给游戏 AI（进怒吼叫、捕食成功判定等要靠 AI 自己跑）
double g_noEnrageUntil = 0;          // 手动退怒后短暂抑制 AI 立即重新进怒
int g_noEnrageLogs = 0;
bool g_needRelease = false;          // 招式键还没松开：不接受新的出招（防止焦点抖动导致自己复读）
std::vector<int> g_lastKeys;         // 上一次出招用的键鼠键
unsigned g_lastCombo = 0;            // 上一次出招用的手柄组合
float g_lastFrame = -1;
double g_frameSince = 0;
int g_lastCur = -1;
double g_endSince = 0;                // 停在最后一帧从什么时候开始
double g_lastTick = 0;

double Now()
{
    static LARGE_INTEGER f{};
    if (!f.QuadPart) ::QueryPerformanceFrequency(&f);
    LARGE_INTEGER c;
    ::QueryPerformanceCounter(&c);
    return (double)c.QuadPart / (double)f.QuadPart;
}

std::shared_ptr<const Config> Cfg()
{
    std::lock_guard<std::mutex> lk(g_cfgMx);
    return g_cfg;
}

const std::string& Name(int id)
{
    static const std::string empty;
    return (id >= 0 && id < (int)g_names.size()) ? g_names[id] : empty;
}

bool Has(const std::string& s, const char* part) { return s.find(part) != std::string::npos; }

int PrefixStance(const std::string& n, int fallback)
{
    if (n.compare(0, 11, "ACTION::L2_") == 0) return kL2;
    if (n.compare(0, 11, "ACTION::L4_") == 0) return kL4;
    if (n.compare(0, 12, "ACTION::FLY_") == 0 || n.compare(0, 13, "ACTION::GLIDE") == 0) return kFly;
    return fallback;
}

// 这个动作做完之后是什么姿态
int AfterStance(const std::string& n, int fallback)
{
    // P1 蓄力火飞天的俯冲段自己带着落地（名字里没写转四足）
    if (n == "ACTION::FLY_ZERO_RANGE_GROUND_RUSH_L" || n == "ACTION::FLY_ZERO_RANGE_GROUND_RUSH_R") return kL4;
    if (Has(n, "SWITCH_FLY")) return kFly;
    if (Has(n, "SWITCH_L4")) return kL4;
    if (Has(n, "SWITCH_L2")) return kL2;
    return PrefixStance(n, fallback);
}

// 随时可以打断的动作：待机、走路、威吓、索敌、转身、滑翔
bool Interruptible(const std::string& n)
{
    if (Rajang()) {
        // 金狮子的动作名没有 L2_/L4_ 前缀（ACTION::IDLE、ACTION::WALK、ACTION::TURN……），
        // 原来的后缀 + 前缀判定全部落空，会一直卡在「不可打断」里原地发呆。
        // 按动作名里的词判定：只要是待机/走/冲/转身/踏步/搜索/威吓，随时可以接手。
        static const char* const kTok[] = {"IDLE", "WALK", "DASH", "TURN", "STEP", "SEARCH", "SNIFF",
                                           "THREAT", "INTIMIDATION", "ROAR", "FOX_WALK", "ZIGZAG"};
        for (const char* s : kTok)
            if (Has(n, s)) return true;
        return false;
    }
    static const char* const kSuffix[] = {"_IDLE", "_THREAT", "_WALK", "_SEARCH", "_TURN"};
    if (n.compare(0, 13, "ACTION::GLIDE") == 0) return true;
    for (const char* s : kSuffix) {
        const std::size_t l = std::strlen(s);
        if (n.size() > l && n.compare(n.size() - l, l, s) == 0 && PrefixStance(n, -1) >= 0 &&
            std::count(n.begin(), n.end(), '_') <= 2)
            return true;
    }
    return false;
}

bool IsLoop(const std::string& n) { return Has(n, "_LOOP"); }
// 自己会循环播放、不会停在最后一帧的动作
bool Loops(const std::string& n)
{
    if (Rajang()) return Has(n, "IDLE") || Has(n, "WALK") || Has(n, "DASH") || Has(n, "FOX_WALK");   // 待机 / 走 / 冲 自己循环
    if (n.compare(0, 13, "ACTION::GLIDE") == 0 || IsLoop(n)) return true;
    const bool idle = n.size() > 5 && n.compare(n.size() - 5, 5, "_IDLE") == 0;
    const bool walk = n.size() > 5 && n.compare(n.size() - 5, 5, "_WALK") == 0;
    return (idle || walk) && std::count(n.begin(), n.end(), '_') == 1;
}
bool IsDead(const std::string& n) { return Rajang() ? Has(n, "DIE") : Has(n, "_DIE"); }
// 受击反应：硬直、倒地、骑乘、抓钩、死亡（放完等它做完再接手，期间按的招可以预输入）
bool Reaction(const std::string& n) { return Has(n, "DAMAGE") || Has(n, "RIDE") || IsDead(n); }
// 连段后续段不需要靠名字判断：游戏内部接的段是 fromAi=false，在 OnLaunch 里本来就放行。
// 之前用名字猜「是不是我们的后续段」既会误伤连招、又会误放行受击衔接，已移除。
const int kIdle[3] = {1, 2, 3};
const int kWalk[3] = {9, 10, 0};   // 飞行移动用的动作在配置里（FlyMove）
const int kTurn[3] = {23, 24, 25};  // 转身（朝瞄准点转）：急转弯时用
const char* const kStanceName[4] = {"两足", "四足", "飞行", "高台"};

// 非黑龙怪物的待机/走路/转身动作编号不固定：按动作名后缀在它的动作表里找。
// 找不到就退回黑龙的编号，至少不会崩（会看到日志里的动作名对不上）。
int FindAction(int stance, const char* suffix)
{
    const std::size_t n = suffix ? std::strlen(suffix) : 0;
    if (!n) return -1;
    for (std::size_t i = 0; i < g_names.size(); ++i) {
        const std::string& s = g_names[i];
        if (s.size() <= n || s.compare(s.size() - n, n, suffix) != 0) continue;
        if (PrefixStance(s, -1) == stance || PrefixStance(s, -1) < 0) return (int)i;
    }
    return -1;
}
int FindActionAny(const char* token)
{
    for (std::size_t i = 0; i < g_names.size(); ++i)
        if (Has(g_names[i], token)) return (int)i;
    return -1;
}
int FindActionExact(const char* exact)
{
    for (std::size_t i = 0; i < g_names.size(); ++i)
        if (g_names[i] == exact) return (int)i;
    return -1;
}
int IdleId()
{
    if (Rajang()) {
        int v = FindActionExact("ACTION::IDLE");
        if (v < 0) v = FindActionExact("ACTION::IDLE_COMBAT");
        if (v < 0) v = FindActionAny("IDLE");
        return v >= 0 ? v : 1;
    }
    const int v = FindAction(g_stance, "_IDLE");
    return v >= 0 ? v : kIdle[g_stance];
}
int WalkId()
{
    if (Rajang()) {
        // 战斗移动（WALK_COMBAT）比普通走路快得多；先精确匹配，别命中 FOX_WALK
        int v = FindActionExact("ACTION::WALK_COMBAT");
        if (v < 0) v = FindActionExact("ACTION::WALK");
        if (v < 0) v = FindActionExact("ACTION::DASH");
        return v >= 0 ? v : 6;
    }
    const int v = FindAction(g_stance, "_WALK");
    return v >= 0 ? v : kWalk[g_stance];
}
int DashId()
{
    if (!Rajang()) return WalkId();
    int v = FindActionExact("ACTION::DASH");
    if (v < 0) v = FindActionExact("ACTION::DASH_COMBAT");
    return v >= 0 ? v : WalkId();
}
int TurnId()
{
    if (Rajang()) {
        // 只用普通转身 ACTION::TURN（43）；QUICK_TURN（44）配合瞄准点会来回抖
        int v = FindActionExact("ACTION::TURN");
        if (v < 0) v = FindActionExact("ACTION::QUICK_TURN");
        return v >= 0 ? v : 43;
    }
    const int v = FindAction(g_stance, "_TURN");
    return v >= 0 ? v : kTurn[g_stance];
}

// 现在用哪一张招式表：两足时可以切到高台招式（金狮子没有高台/飞行）
int Table()
{
    // 金狮子三张表：红手（PUMP_UP 蓄力之后）> 进怒（发怒中）> 普通
    if (Rajang()) return g_pump ? kFly : (g_enraged.load() ? kL4 : kL2);
    return (!Rajang() && g_high && g_stance == kL2) ? kHigh : g_stance;
}

void Launch(std::uintptr_t m, int id)
{
    if (id < 0 || id >= (int)g_names.size()) {   // 编号越界会写坏动作控制器，直接不发起
        Log("操控：动作 %d 超出动作表范围（%zu），已忽略", id, g_names.size());
        return;
    }
    using Fn = bool (*)(std::uintptr_t, std::uint32_t);
    g_waitStartCur = Rd<int>(m + kActCur + 4);   // 动作一变就算我们的招生效了
    g_chainActive = true;
    t_ourCall = true;
    const bool ok = reinterpret_cast<Fn>(kLaunchAction)(m, (std::uint32_t)id);
    t_ourCall = false;
    g_waitFor = id;
    g_waitSince = Now();
    g_lastLaunched = id;
    g_lastLaunchAt = g_waitSince;
    Log("操控：发起动作 %d（%s），姿态 %s，返回 %d", id, Name(id).c_str(), kStanceName[g_stance], ok);
}

void SetYaw(std::uintptr_t m, float deg)
{
    const float r = deg * kPi / 180.0f;
    Wr<float>(m + kRot, 0.0f);
    Wr<float>(m + kRot + 4, std::sin(r / 2));
    Wr<float>(m + kRot + 8, 0.0f);
    Wr<float>(m + kRot + 12, std::cos(r / 2));
}

float YawOf(std::uintptr_t m)
{
    const float x = Rd<float>(m + kRot), y = Rd<float>(m + kRot + 4), z = Rd<float>(m + kRot + 8),
                w = Rd<float>(m + kRot + 12);
    return std::atan2(2 * (x * z + w * y), 1 - 2 * (x * x + y * y)) * 180.0f / kPi;
}

float Wrap(float a)
{
    while (a > 180) a -= 360;
    while (a < -180) a += 360;
    return a;
}

// 镜头水平朝向（度）；拿不到返回 false
bool CameraYaw(float& yaw)
{
    const std::uintptr_t self = Self();
    const std::uintptr_t cam = self ? P(self + kPlayerCamera) : 0;
    if (!cam || !Readable(cam + kCamPos, 0x30)) return false;
    const float dx = Rd<float>(cam + kCamTarget) - Rd<float>(cam + kCamPos);
    const float dz = Rd<float>(cam + kCamTarget + 8) - Rd<float>(cam + kCamPos + 8);
    if (dx * dx + dz * dz < 1e-4f) return false;
    yaw = std::atan2(dx, dz) * 180.0f / kPi;
    return true;
}

// 招式的瞄准点（目标点 0）：黑龙前方 aimDistance
void Aim(std::uintptr_t m, float yawDeg, float dist, bool ground = false)
{
    const float r = yawDeg * kPi / 180.0f;
    // ground：把瞄准点放到地面高度（跳跃/俯冲类招式用）。放在怪物当前高度的话，
    // 它会朝那个高度飞——实测表现为「打不到地上，往墙上飞」
    const float y = ground ? Rd<float>(m + kCollisionPos + 4) : Rd<float>(m + kPos + 4);
    Wr<float>(m + kTargetPoint0, Rd<float>(m + kPos) + std::sin(r) * dist);
    Wr<float>(m + kTargetPoint0 + 4, y);
    Wr<float>(m + kTargetPoint0 + 8, Rd<float>(m + kPos + 8) + std::cos(r) * dist);
}

// 自动瞄准：离黑龙最近的别的猎人（自己停在原地，不算）。联机时猎人在玩家表里挨着排
bool NearestHunter(std::uintptr_t m, float out[3])
{
    const std::uintptr_t self = Self();
    if (!self) return false;
    const float mx = Rd<float>(m + kPos), mz = Rd<float>(m + kPos + 8);
    float best = 0;
    bool found = false;
    for (int k = -3; k <= 3; ++k) {
        if (k == 0) continue;
        const std::uintptr_t e = self + (std::intptr_t)k * (std::intptr_t)kPlayerStride;
        if (!Readable(e, kPos + 12) || P(e) != kVtPlayer) continue;
        const float x = Rd<float>(e + kPos), y = Rd<float>(e + kPos + 4), z = Rd<float>(e + kPos + 8);
        const float d = (x - mx) * (x - mx) + (z - mz) * (z - mz);
        if (!found || d < best) {
            best = d;
            out[0] = x;
            out[1] = y;
            out[2] = z;
            found = true;
        }
    }
    return found;
}

// 这个动作要在什么姿态下放（落地动作名以 L2_/L4_ 开头，但要在飞行中放）
int NeedStance(int id)
{
    const std::string& n = Name(id);
    return Has(n, "LANDING") ? kFly : PrefixStance(n, g_stance);
}

// 退怒：游戏没有提供「退出愤怒」的函数，只能把发怒标志清零。
// 注意：kRageActive 是按黑龙实测的偏移，金狮子沿用（尚未独立验证）；
// 清零后 AI 可能在下一帧又进怒，所以再开一个短抑制窗口，连续几帧把标志压住。
void Unenrage(std::uintptr_t m)
{
    if (!g_enraged.load()) { Log("操控：当前没有发怒"); return; }
    if (!Wr<int>(m + kRageActive, 0)) { Log("操控：退怒失败（写不进去）"); return; }
    g_enraged = false;
    g_pump = false;
    g_noEnrageUntil = Now() + 1.5;
    g_noEnrageLogs = 0;
    Log("操控：退怒成功（1.5 秒内抑制 AI 立即重新进怒）");
}

// 开始放一串。姿态对不上就不放（不自动切换姿态：在空中放地面动作会陷进地里）
// 调游戏自己的进怒函数（红眼愤怒）。已经在怒的不再调
void Enrage(std::uintptr_t m)
{
    g_noEnrageUntil = 0;   // 玩家主动进怒：取消刚才退怒时的抑制窗口
    g_noEnrageLogs = 0;
    if (g_enraged.load()) return;
    if (!CodeIs(kEnrage, {0x48, 0x83, 0xEC, 0x28, 0x48, 0x8B, 0x81, 0x28, 0x01, 0x00, 0x00})) {
        Log("操控：进怒函数字节不匹配，未调用");
        return;
    }
    using Fn = bool (*)(std::uintptr_t);
    const bool ok = reinterpret_cast<Fn>(kEnrage)(m + kRageState);
    Log("操控：进怒%s", ok ? "成功" : "失败，当前状态不允许");
}

// 同一招的两个版本：按目标（瞄准点）在左边还是右边、离得近还是远，选一个。
// side：a = 目标在左，b = 目标在右；不是 side 的：a = 近，b = 远（名字里的 NEAR / FAR）
struct Variant { int a, b; bool side; };
const Variant kVariants[] = {
    {84, 86, true},    // 四足正面地毯火 L / R
    {156, 155, true},  // 360度火 左 / 右
    {33, 34, false},   // 小拍：近（后退）/ 远（原地）
    {35, 36, false},   // 大拍
    {79, 80, false},   // 大咬
};

int PickVariant(std::uintptr_t m, int id, float nearDist)
{
    for (const Variant& v : kVariants) {
        if (id != v.a && id != v.b) continue;
        const float dx = Rd<float>(m + kTargetPoint0) - Rd<float>(m + kPos);
        const float dz = Rd<float>(m + kTargetPoint0 + 8) - Rd<float>(m + kPos + 8);
        if (v.side) {
            const float yaw = YawOf(m) * kPi / 180.0f;
            const float right = -dx * std::cos(yaw) + dz * std::sin(yaw);   // 黑龙的右边是 (-cos, sin)（和走路时摇杆往右一致）
            if (std::fabs(right) < 1.0f) return id;                          // 正前方：按配置里写的
            return right < 0 ? v.a : v.b;
        }
        return std::sqrt(dx * dx + dz * dz) < nearDist ? v.a : v.b;
    }
    return id;
}

void StartRun(std::uintptr_t m, std::vector<int> seq, bool enrage = false)
{
    g_run = Run();
    if (seq.empty()) return;
    if (!Rajang() && NeedStance(seq[0]) != g_stance) {
        Log("操控：动作 %d（%s）与当前姿态 %s 不符，已忽略", seq[0], Name(seq[0]).c_str(), kStanceName[g_stance]);
        return;
    }
    const auto cfg = Cfg();
    const std::string& n0 = Name(seq[0]);
    // 只有金狮子的跳跃 / 俯冲类招式需要锁定瞄准点：原版是「前方一段距离的地面」当落点，
    // 逐帧跟着怪物位置往前推会越飞越远（实测往墙上飞）。其他招式、黑龙一律继续逐帧自动瞄准。
    const bool jumpAtk = Rajang() && (Has(n0, "JUMP") || Has(n0, "DIVE"));
    if (jumpAtk) {
        float hunter[3];
        if (cfg->autoAim && NearestHunter(m, hunter)) {
            Wr<float>(m + kTargetPoint0, hunter[0]);
            Wr<float>(m + kTargetPoint0 + 4, hunter[1]);
            Wr<float>(m + kTargetPoint0 + 8, hunter[2]);
        } else {
            Aim(m, YawOf(m), cfg->aimDistance, true);
        }
        g_aimLocked = true;
    } else {
        // OnThink 本帧已经按摇杆 / 自动瞄准算好了目标点，这里不覆盖，之后继续逐帧更新
        g_aimLocked = false;
    }

    // 左右 / 远近版本替换必须在瞄准点更新之后做，才用得到这一帧的目标位置。
    // 该表按黑龙编号写，金狮子同编号是完全不同的招式（86 = TURN_HOOK_L，84 = TO_SPECIAL_JUMP_ATTACK_R），必须跳过。
    const int picked = Rajang() ? seq[0] : PickVariant(m, seq[0], cfg->nearDistance);
    if (picked != seq[0]) {
        Log("操控：动作 %d 按目标位置替换为 %d（%s）", seq[0], picked, Name(picked).c_str());
        seq[0] = picked;
    }
    // 金狮子：只发起起手动作，后续段交给游戏自己接（它会按目标位置选 L/R 变体）
    if (Rajang() && seq.size() > 1) seq.resize(1);

    g_run.seq = seq;
    g_run.active = true;
    g_run.segStart = Now();
    Launch(m, g_run.seq[0]);
    if (Rajang()) {
        g_run.active = false;   // 金狮子不跟踪连段：后续段由游戏自己接，不再报「连放中断」
        if (Has(Name(seq[0]), "CATCH")) {
            // 捕食能不能成功、成功后接哪一段，都由 AI 判定：交给它跑，否则永远落空
            g_releaseUntil = Now() + 6.0;
            Log("操控：捕食交给 AI 判定（6 秒）");
        }
    }
    if (enrage) Enrage(m);
}

// 这一条键位现在能不能用：阶段、怒
bool Usable(const Binding& b)
{
    // 金狮子没有黑龙那样的 P1/P2/P3，阶段位不参与筛选；怒前/怒后照常生效
    if (!Rajang() && !(b.phases & (1u << (g_phase.load() - 1)))) return false;
    return b.rage < 0 || (b.rage == 1) == g_enraged.load();
}

// 出招表：当前姿态的按键 → 招式名，发到聊天框（一行一组，太长分几行）
void ShowMoves(const Config& c)
{
    std::vector<const Binding*> list;
    for (const Binding& b : c.keys[Table()])
        if (Usable(b)) list.push_back(&b);
    std::sort(list.begin(), list.end(), [](const Binding* a, const Binding* b) { return a->order < b->order; });
    static const char* const kRajState[4] = {"\xE6\x99\xAE\xE9\x80\x9A", "\xE8\xBF\x9B\xE6\x80\x92", "\xE7\xBA\xA2\xE6\x89\x8B", ""};   // 普通 / 进怒 / 红手
    std::string line = std::string("出招表（") + (Rajang() ? kRajState[Table()] : kStanceName[Table()]) +
                      (Rajang() ? "" : " P" + std::to_string(g_phase.load())) + "）：";
    int items = 0;
    for (const Binding* b : list) {
        const std::string key = g_kbm.load() ? keys::Text(b->keys) : ComboText(b->spec, c.psButtons);
        if (key.empty()) continue;
        const std::string item = key + " " + (!b->label.empty() ? DisplayLabel(b->label, c.lang)
                                                                : b->seq.empty() ? std::string() : std::to_string(b->seq[0]));
        if (items >= 6) {
            Chat(line);
            line.clear();
            items = 0;
        }
        line += (items ? "　" : "") + item;
        ++items;
    }
    if (!line.empty()) Chat(line);
}

// 新按下的键对上哪一招：手柄、键鼠各自比，组合里的键越多越优先（L1+✕ 先于 ✕，Shift+左键 先于 左键）
const Binding* Match(const Config& c, unsigned held, unsigned pressed, const std::bitset<256>& kp)
{
    const Binding* best = nullptr;
    int bestN = 0;
    for (const Binding& b : c.keys[Table()]) {
        if (!Usable(b)) continue;
        int n = 0;
        if (b.combo && (held & b.combo) == b.combo && (pressed & b.combo)) n = __builtin_popcount(b.combo);
        if (!b.keys.empty()) {
            bool all = true, any = false;
            for (int vk : b.keys) {
                all &= keys::Held(vk) || kp.test(vk);   // 刚点了一下就松开的也算
                any |= kp.test(vk);
            }
            if (all && any) n = std::max(n, (int)b.keys.size());
        }
        if (n > bestN) { best = &b; bestN = n; }
    }
    return best;
}

bool Allowed(const Config& c, int id)
{
    for (const auto& r : c.aiAllow)
        if (id >= r.first && id <= r.second) return true;
    return false;
}

} // namespace

void SetConfig(std::shared_ptr<const Config> c)
{
    std::lock_guard<std::mutex> lk(g_cfgMx);
    g_cfg = std::move(c);
}

std::uintptr_t Monster() { return g_mon.load(); }
bool Live() { return g_mon.load() && pad::Live(); }

// 转阶段 / 劫火动作发生时推进阶段（P1转P2：157~167，P2转P3 和 P3 劫火：168~197）
void NotePhase(int id)
{
    if (Rajang()) return;   // 金狮子没有转阶段动作，阶段恒为 P1
    int p = g_phase.load();
    if (id >= 157 && id <= 167 && p < 2) p = 2;
    if (id >= 168 && id <= 197) p = 3;
    if (p != g_phase.load()) {
        g_phase = p;
        Log("阶段：进入 P%d（动作 %d）", p, id);
    }
}

void ResetPhase() { g_phase = 1; }

std::shared_ptr<const Config> CurrentConfig() { return Cfg(); }
int Stance() { return g_stanceShown.load(); }
int Phase() { return g_phase.load(); }
bool Enraged() { return g_enraged.load(); }
bool BindingUsable(const Binding& b) { return Usable(b); }
bool PanelVisible() { return g_panelVisible.load(); }
bool UsingKeyboard() { return g_kbm.load(); }
void SetUsingKeyboard(bool kbm) { g_kbm = kbm; }

bool Health(float& cur, float& max)
{
    const std::uintptr_t m = g_mon.load();
    const std::uintptr_t hp = m ? P(m + kHealth) : 0;
    if (!hp || !Readable(hp + 0x60, 8)) return false;
    max = Rd<float>(hp + 0x60);
    cur = Rd<float>(hp + 0x64);
    return max > 0;
}
void SetPanelAvailable(bool ok) { g_panelOk = ok; }
const char* MonsterName() { return Rajang() ? "\xE6\xBF\x80\xE6\x98\x82\xE9\x87\x91\xE7\x8B\xAE\xE5\xAD\x90" : "\xE9\xBB\x91\xE9\xBE\x99"; }   // 激昂金狮子 / 黑龙
bool IsRajang() { return Rajang(); }

void SetPaused(bool paused)
{
    if (g_paused.exchange(paused) == paused) return;
    std::lock_guard<std::recursive_timed_mutex> lk(g_mx);
    g_queued.clear();
    Log(paused ? "操控：菜单已打开，暂停" : "操控：菜单已关闭，继续");
}

bool Start(std::uintptr_t m, int monsterType, std::string& err)
{
    std::lock_guard<std::recursive_timed_mutex> lk(g_mx);
    g_kind = monsterType;
    const std::uintptr_t ctrl = m + kActionCtrl;
    const std::uintptr_t list = P(ctrl + 0x78);   // 动作集 1
    const int n = Rd<int>(ctrl + 0x80);
    if (!list || n <= 0 || n > 4096) { err = "动作表读取失败"; return false; }
    // 每次接管都现读动作名：同类型、动作数相同的不同任务也可能内容不同（E4）。
    // LaunchAction 钩子只读 shared_ptr 指向的稳定字符串，重读时 swap 整个 vector 是安全的。
    std::vector<std::string> names(n);
    for (int i = 0; i < (int)names.size(); ++i) {
        const std::uintptr_t a = P(list + i * 8);
        const std::uintptr_t s = a ? P(a + 0x20) : 0;
        if (s && Readable(s, 1)) {
            char buf[96] = {};
            for (int k = 0; k < 95 && Readable(s + k, 1); ++k) {
                buf[k] = Rd<char>(s + k);
                if (!buf[k]) break;
            }
            names[i] = buf;
        }
    }
    if (!names.empty()) { g_names.swap(names); g_namesKind = monsterType; }
    const int cur = Rd<int>(m + kActCur + 4);
    g_stance = AfterStance(Name(cur), kL2);
    if (Rajang()) { g_stance = kL2; g_phase = 1; }   // 金狮子按两足处理，没有阶段
    g_run = Run();
    g_queued.clear();
    g_waitFor = -1;
    g_waitStartCur = -1;
    g_chainActive = false;
    g_aimLocked = false;
    g_releaseUntil = 0;
    g_noEnrageUntil = 0;
    g_noEnrageLogs = 0;
    g_pump = false;
    g_pumpSeenAt = 0;
    g_needRelease = false;
    g_lastKeys.clear();
    g_lastCombo = 0;
    g_lastFrame = -1;
    g_lastTick = 0;
    g_firstTick = true;
    g_stanceShown = g_stance;
    {   // 阶段不按血量推：血量过了线、AI 还没转阶段时仍是上一阶段（见 NotePhase）
        const std::uintptr_t hp = P(m + kHealth);
        const float cur = hp ? Rd<float>(hp + 0x64) : 0, max = hp ? Rd<float>(hp + 0x60) : 0;
        Log("操控：血量 %.0f%%，当前 P%d", max > 0 ? cur / max * 100 : 0.0f, g_phase.load());
    }
    // F1：kRageActive 是按黑龙实测的偏移，金狮子沿用未独立验证。
    // 接管时记一次读数，进怒 / 退怒对照日志即可判断该偏移对这只怪是否有效。
    if (Readable(m + kRageActive, 4))
        Log("操控：%s 发怒字段读数 %d（偏移 0x%X，待实机核对）", MonsterName(), Rd<int>(m + kRageActive), (unsigned)kRageActive);
    g_specialWait = -1;
    g_high = false;
    g_aiWantsAt = 0;
    g_moveRestart = 0;
    g_turnOffUntil = 0;
    g_restartLogs = 0;
    g_blockedLogs = 0;
    g_lastBlocked = -1;
    g_flyLogs = 0;
    {
        std::lock_guard<std::mutex> ek(g_evMx);
        g_events.clear();
    }
    pad::TakePressed();
    keys::Poll();
    keys::TakePressed();
    pad::Beat();
    g_mon = m;
    pad::SetCapture(true);
    Log("操控：开始，怪物 %p，动作 %d 个，当前动作 %d（%s），姿态 %d", (void*)m, n, cur, Name(cur).c_str(), g_stance);
    return true;
}

void Stop()
{
    if (!g_mon.load()) return;
    pad::SetCapture(false);   // 先放开手柄：下面就算拿不到锁，输入也不会一直被拦着
    g_mon = 0;
    std::unique_lock<std::recursive_timed_mutex> lk(g_mx, std::chrono::milliseconds(500));
    if (!lk.owns_lock()) {
        Log("操控：停止（状态锁 0.5 秒内未释放）");
        return;
    }
    // 与 Start() 对称清理，避免快速停止再接管时残留交还窗口 / 抑制窗口（E1）
    g_run = Run();
    g_queued.clear();
    g_queuedEnrage = false;
    g_waitFor = -1;
    g_chainActive = false;
    g_aimLocked = false;
    g_releaseUntil = 0;
    g_noEnrageUntil = 0;
    g_noEnrageLogs = 0;
    g_pump = false;
    g_pumpSeenAt = 0;
    g_needRelease = false;
    g_lastKeys.clear();
    g_lastCombo = 0;
    pad::TakePressed();
    keys::TakePressed();
    Log("操控：停止");
}

bool OnLaunch(std::uintptr_t m, std::uint32_t id, bool ours, bool fromAi)
{
    if (!m || m != g_mon.load() || ours) return false;
    const auto cfg = Cfg();
    if (Rajang()) {
        // aiFilter=0 时 AI 决策整个被跳过（见 main.cpp 的 OnThinkEm），本就不该有 AI 发起的招；
        // 此时一律放行，避免面板关掉开关后拦截行为还残留。
        if (!cfg->aiFilter) return false;
        // aiFilter=1：AI 照常运行，只拦 AI 自己发起的、不在放行名单里的招。
        // 受击 / 倒地 / 骑乘由 Reaction() 放行；游戏内部接的后续段（fromAi=false）也一律放行。
        // 不再用名字猜「是不是后续段」——那会误伤真实连招，也会误放行受击衔接。
        const std::string& n = Name((int)id);
        const bool reaction = Reaction(n);
        if (fromAi && !reaction && !Allowed(*cfg, (int)id)) {
            g_aiWantsAt = ::GetTickCount64();
            if ((int)id != g_lastBlocked.load() && g_blockedLogs.load() < 300) {
                ++g_blockedLogs;
                g_lastBlocked = (int)id;
                Log("操控：已拦截 AI 动作 %u（%s）", id, n.c_str());
            }
            return true;
        }
        return false;
    }
    const bool special = fromAi && cfg->aiFilter;
    if (special && !Allowed(*cfg, (int)id)) {
        g_aiWantsAt = ::GetTickCount64();
        if ((int)id != g_lastBlocked.load() && g_blockedLogs.load() < 300) {
            ++g_blockedLogs;
            g_lastBlocked = (int)id;
            Log("操控：已拦截 AI 动作 %u（%s）", id, Name((int)id).c_str());
        }
        return true;
    }
    std::lock_guard<std::mutex> ek(g_evMx);
    if (g_events.size() < 64) g_events.push_back({(int)id, special});
    return false;
}

namespace {

// 处理 OnLaunch 记下的游戏发起的动作（拿着 g_mx 调）
void HandleLaunches(double now)
{
    std::vector<LaunchEvent> evs;
    {
        std::lock_guard<std::mutex> ek(g_evMx);
        evs.swap(g_events);
    }
    for (const LaunchEvent& e : evs) {
        // 游戏自己重新发起同一个动作（循环段一遍遍重放）：从这次重新计时
        g_curSince = now;
        g_endSince = 0;
        const std::string& n = Name(e.id);
        if (e.special && !Reaction(n)) {
            Log("操控：放行 AI 动作 %d（%s）", e.id, n.c_str());
            g_run.active = false;
            g_queued.clear();
            g_waitFor = -1;
            g_specialWait = e.id;
            g_specialSince = now;
            continue;
        }
        Log("操控：游戏发起动作 %d（%s）", e.id, n.c_str());
        // 受击、倒地、骑乘、死亡：连放中的招式作废，等它做完再接手。别的（招式自己接下一段）不管
        if (!Reaction(n)) continue;
        g_run.active = false;
        g_queued.clear();
        g_waitFor = -1;
    }
}

} // namespace

bool OnThink(std::uintptr_t m)
{
    if (!m || m != g_mon.load()) return false;
    std::lock_guard<std::recursive_timed_mutex> lk(g_mx);
    if (m != g_mon.load()) return false;
    const auto cfg = Cfg();
    const double now = Now();
    pad::Beat();   // 交还 AI 期间也要维持「存活」心跳，否则相机跟随会被判定失效而切回猎人
    keys::Poll();
    // 状态刷新放在交还判断之前：交还 AI 的 2.5 / 6 秒内血条名、招式表标题也要跟着怪变
    {
        const int curNow = Rd<int>(m + kActCur + 4);
        const std::string& nameNow = Name(curNow);
        g_enraged = Rd<int>(m + kRageActive) != 0;
        if (now < g_noEnrageUntil && g_enraged.load()) {
            // AI 在退怒后立刻又进怒：继续压住标志，避免退怒看起来无效
            if (Wr<int>(m + kRageActive, 0)) {
                g_enraged = false;
                g_pump = false;
                if (g_noEnrageLogs < 5) {
                    ++g_noEnrageLogs;
                    Log("操控：抑制 AI 立即重新进怒（剩余 %.1f 秒）", g_noEnrageUntil - now);
                }
            }
        }
        if (Rajang()) {
            if (Has(nameNow, "PUMP_UP")) { g_pump = true; g_pumpSeenAt = now; }
            if (Has(nameNow, "PUMP_UP_OFF")) { g_pump = false; g_pumpSeenAt = now; }
            // 兜底：游戏可能在换区 / 异常结束时清掉红手却没走 PUMP_UP_OFF，
            // 长时间（3 分钟）再没见到任何 PUMP_* 就清掉标志，避免招式表卡在红手
            if (g_pump && g_pumpSeenAt > 0 && now - g_pumpSeenAt > 180.0) {
                g_pump = false;
                Log("操控：长时间未见 PUMP_UP_OFF，红手状态兜底清零");
            }
            if (!g_enraged.load()) g_pump = false;
        }
        g_stanceShown = Table();
    }
    if (now < g_releaseUntil) {
        // 交还给游戏 AI：进怒/退怒的吼叫动作与音效、捕食的成功判定与后续段都要 AI 自己跑
        g_run = Run();
        g_queued.clear();
        g_aimLocked = false;
        g_chainActive = false;
        g_waitFor = -1;
        // 交还期间按下的键不能攒到回来那一帧，否则会莫名其妙自己出一招
        keys::TakePressed();
        pad::TakePressed();
        g_lastTick = now;
        return false;   // false = 这一帧不替 AI 做决定
    }
    const float dt = g_lastTick > 0 ? (float)std::fmin(0.1, now - g_lastTick) : 0.0f;
    g_lastTick = now;
    pad::Beat();
    keys::Poll();
    HandleLaunches(now);

    const int cur = Rd<int>(m + kActCur + 4);
    const std::string& name = Name(cur);
    const std::uintptr_t al = P(m + kAnimLayer);
    const float frame = al ? Rd<float>(al + 0x10C) : 0, end = al ? Rd<float>(al + 0x114) : 0;
    if (frame != g_lastFrame) { g_lastFrame = frame; g_frameSince = now; }
    if (cur != g_lastCur) { g_lastCur = cur; g_endSince = 0; g_curSince = now; }
    // 怒 / 红手状态已在交还判断之前刷新，这里不再重复读
    const bool atEnd = end > 0 && frame >= end - 0.01f;
    if (!atEnd) g_endSince = 0;
    else if (g_endSince == 0) g_endSince = now;
    // AI 放行的转阶段 / 劫火：名字带 LOOP 的段落也会放完（最后一段放完就停在空中等 AI 的下一招），
    // 不能当成永远循环，不然一直等下去就卡住了
    // 金狮子的吼叫由 AiAllow=41 放行，但它不是黑龙那种需要独占的长演出；
    // 计入 special 会让吼叫期间玩家按键被 TakePressed 丢掉（E3）。
    const bool special = !Rajang() && Allowed(*cfg, cur) && !Reaction(name) && cur != g_lastLaunched;
    // 打完 = 停在最后一帧一小会儿（游戏自己接下一段时，这一瞬间也会停在最后一帧，别误判）
    bool finished = (special || !Loops(name)) && end > 0 && ((atEnd && now - g_endSince >= 0.08) || now - g_frameSince > 0.3);
    // 按时长兜底（动画 60 帧 / 秒）：起飞放完可能进入悬停、到不了最后一帧；转阶段的循环段同理
    if (!finished && end > 0 && (Has(name, "TAKE_OFF") || (special && IsLoop(name))) && now - g_curSince > end / 60.0 + 1.0)
        finished = true;
    // 诊断：飞行相关动作每 0.5 秒记一次高度和帧
    if ((g_stance == kFly || Has(name, "FLY") || Has(name, "TAKE_OFF") || Has(name, "LANDING")) && now - g_flyLogAt >= 0.5 &&
        g_flyLogs < 400) {
        g_flyLogAt = now;
        ++g_flyLogs;
        Log("飞行：动作 %d（%s），帧 %.1f/%.1f，高度 %.0f，已持续 %.1f 秒，判定结束 %d", cur, name.c_str(), frame, end,
            Rd<float>(m + kPos + 4), now - g_curSince, finished);
    }

    // 卡住自愈：我们发起的招式长时间不推进（帧不动）就回待机，避免一直卡在原地。
    // 但不能打断游戏放行的特殊动作（黑龙转阶段 / 劫火），它们本来就会长时间停帧等 AI 接下一段。
    if (!Reaction(name) && !Interruptible(name) && !special && g_specialWait < 0 &&
        now - g_curSince > 4.0 && now - g_frameSince > 0.6) {
        Log("操控：动作 %d（%s）卡住 %.1f 秒，回待机", cur, name.c_str(), now - g_curSince);
        g_run = Run();
        g_queued.clear();
        g_aimLocked = false;
        g_chainActive = false;
        Launch(m, IdleId());
        return true;
    }
    if (IsDead(name)) {   // 倒下了：任务要结束了，手柄交还猎人（剥取、结算）
        Stop();
        Chat("咒灵操术：已停止");
        return false;
    }
    // 俯冲着地之后的收尾段（落地、转回地面姿态）游戏不会自己接，原本是 AI 发的：俯冲打完就接上它。
    // 不接的话按动作名会当成还在飞，接上飞行待机就又飞起来了
    if (finished && g_waitFor < 0 && !Rajang()) {
        // 飞天俯冲（转两足）、蓄力火飞天的俯冲段自己就播完了落地，再发收尾会落两次（实测：冲刺段 117 依次
        // 播 60、31、143 帧，最后 143 帧就是落地，收尾 118 又是同样 143 帧）；它们打完直接按落地后的姿态接手。
        // 不转姿态的飞天俯冲（112、113）没见过，还按原来的接收尾
        static const struct { int from, to; } kRushEnd[] = {
            {112, 114}, {113, 114},
        };
        for (const auto& r : kRushEnd)
            if (cur == r.from) {
                g_run.active = false;
                Launch(m, r.to);
                return true;
            }
    }
    // AI 放行的转阶段 / 劫火：生效前和放的过程中都不插手，打完再接回来
    if (g_specialWait >= 0) {
        if (cur == g_specialWait || now - g_specialSince > 1.0) g_specialWait = -1;
        else return true;
    }
    if (special && !finished) {
        g_run.active = false;
        g_queued.clear();
        pad::TakePressed();
        keys::TakePressed();
        return true;
    }
    // 刚接手：开场睡觉、AI 选的招式之类直接换成待机（受击、倒地除外）
    if (g_firstTick) {
        g_firstTick = false;
        if (!Interruptible(name) && !Has(name, "DAMAGE")) { Launch(m, IdleId()); return true; }
    }

    // 刚发起的动作还没生效：这一帧不做决定（按键留到下一帧再取）
    if (g_waitFor >= 0) {
        // 动作编号变了就算生效（游戏常常直接接到下一段，不会停在我们要的那一段）
        const bool took = (cur == g_waitFor) || (cur != g_waitStartCur);
        if (took || now - g_waitSince > 0.5) g_waitFor = -1;
        else return true;
    }
    pad::State ps = pad::Read();
    unsigned pressed = pad::TakePressed();
    std::bitset<256> kp = keys::TakePressed();
    float kx = (keys::Held('D') ? 1.0f : 0.0f) - (keys::Held('A') ? 1.0f : 0.0f);
    float ky = (keys::Held('W') ? 1.0f : 0.0f) - (keys::Held('S') ? 1.0f : 0.0f);
    if (g_paused.load()) {   // 菜单、设置面板开着：按键是给它们的，黑龙原地待机
        ps = pad::State();
        pressed = 0;
        kp.reset();
        kx = ky = 0;
    }
    // 出招表跟着最近用的设备显示
    if (pressed || ps.lx != 0 || ps.ly != 0) g_kbm = false;
    else if (kp.any() || kx != 0 || ky != 0) g_kbm = true;
    // 键盘走路：摇杆没推时用 WASD（斜着走按单位长度）
    if (ps.lx == 0 && ps.ly == 0 && (kx != 0 || ky != 0)) {
        const float l = std::sqrt(kx * kx + ky * ky);
        ps.lx = kx / l;
        ps.ly = ky / l;
    }

    if (finished || Interruptible(name)) g_stance = finished ? AfterStance(name, g_stance) : PrefixStance(name, g_stance);
    if (g_high && g_stance != kL2) {
        g_high = false;
        Log("操控：离开两足，高台招式关闭");
    }
    g_stanceShown = Table();

    float camYaw = YawOf(m);
    CameraYaw(camYaw);
    const bool moving = ps.lx != 0 || ps.ly != 0;
    const float wantYaw = moving ? Wrap(camYaw - std::atan2(ps.lx, ps.ly) * 180.0f / kPi) : camYaw;
    // 出招瞄准：自动瞄准最近的猎人；没有别的猎人（或关了）就朝摇杆方向，没推摇杆朝镜头方向。走路时下面改成正前方
    // 飞行中没在出招：瞄准点放正前方、和自己一样高。飞行时黑龙会往瞄准点的高度飞，
    // 放在地面上（猎人脚下）它就一路往下、关着碰撞直接陷进地里
    const bool airborne = g_stance == kFly || Has(name, "FLY") || Has(name, "TAKE_OFF");
    float hunter[3];
    if (g_aimLocked) {
        // 招式进行中：瞄准点已在起手时锁定，不再逐帧改
    } else if (airborne && !g_run.active) {
        Aim(m, YawOf(m), cfg->aimDistance);
    } else if (cfg->autoAim && NearestHunter(m, hunter)) {
        Wr<float>(m + kTargetPoint0, hunter[0]);
        Wr<float>(m + kTargetPoint0 + 4, hunter[1]);
        Wr<float>(m + kTargetPoint0 + 8, hunter[2]);
    } else {
        // 金狮子的跳跃/俯冲类招式：瞄准点放地面，否则它会朝自己当前高度飞（往墙上飞）
        const bool jumpAtk = Rajang() && (Has(name, "JUMP") || Has(name, "DIVE") ||
                                          Has(Name(g_waitFor), "JUMP") || Has(Name(g_waitFor), "DIVE"));
        Aim(m, wantYaw, cfg->aimDistance, jumpAtk);
    }

    if ((pressed & XINPUT_GAMEPAD_BACK) || kp.test(VK_TAB)) {   // Share / Tab：出招表显示 / 隐藏（画不出面板时在聊天框列出）
        if (g_panelOk.load()) g_panelVisible = !g_panelVisible.load();
        else ShowMoves(*cfg);
    }

    // 松开上一次出招的键之前不接受新出招：窗口焦点抖动会把同一按键反复当成「新按下」，
    // 表现就是松开后招式自己复读
    if (g_needRelease) {
        bool stillHeld = false;
        for (int vk : g_lastKeys)
            if (keys::Held(vk)) { stillHeld = true; break; }
        if (!stillHeld && g_lastCombo && (ps.held & g_lastCombo)) stillHeld = true;
        if (!stillHeld) g_needRelease = false;
    }

    // 新按下的招式：正在出招就排队，排着的还没打出来之前，新按的覆盖它
    if (const Binding* b = (!g_needRelease && (pressed || kp.any())) ? Match(*cfg, ps.held, pressed, kp) : nullptr) {
        g_needRelease = true;
        g_lastKeys = b->keys;
        g_lastCombo = b->combo;
        // 退怒后的抑制窗口内玩家主动按 PUMP_UP：取消抑制，否则红手标志会被压掉（E5）
        if (!b->seq.empty() && Has(Name(b->seq[0]), "PUMP_UP") && !Has(Name(b->seq[0]), "PUMP_UP_OFF")) {
            g_noEnrageUntil = 0;
            g_noEnrageLogs = 0;
        }
        if (b->mode == kRage) {   // 进退怒：进怒放带吼叫音效的短威吓；退怒只改状态
            if (g_enraged.load()) {
                Unenrage(m);   // 退怒：游戏没有专属动作，不再放 18（那其实是进怒的吼叫）
            } else {
                Enrage(m);
                // 实测：18 THREAT_SHORT 才是带进怒吼叫音效的动作；41 ROAR 只有动作没声音。
                // kEnrage 只改状态、不播动作，所以进怒要显式放 18。
                const int roar = FindActionExact("ACTION::THREAT_SHORT");
                if (roar >= 0) Launch(m, roar);
            }
            g_releaseUntil = Now() + 2.5;
            g_run = Run();
            g_queued.clear();
            g_aimLocked = false;
            g_stanceShown = Table();
            Log("操控：进退怒后交给 AI 2.5 秒（吼叫动作与音效由游戏播放）");
        } else if (b->mode >= 0) {   // 切换招式表（高台），不放招；金狮子没有高台表
            g_high = !Rajang() && b->mode == kHigh;
            g_stanceShown = Table();
            Log("操控：%s", g_high ? "切换为高台招式" : "切换为两足招式");
        } else if (g_run.active || !(finished || Interruptible(name))) {
            if (!g_queued.empty() && g_queued != b->seq) Log("操控：预输入 %s，已覆盖上一条", b->label.c_str());
            g_queued = b->seq;
            g_queuedEnrage = b->enrage;
        } else {
            StartRun(m, b->seq, b->enrage);
            return true;
        }
    }

    // 连放中的一串
    if (g_run.active) {
        const std::size_t n = g_run.seq.size();
        if (g_run.idx + 1 < n && cur == g_run.seq[g_run.idx + 1]) {   // 游戏自己接上了下一段
            ++g_run.idx;
            g_run.segStart = now;
        }
        const bool segDone = finished || (IsLoop(name) && now - g_run.segStart > cfg->loopTime);
        if (cur != g_run.seq[g_run.idx]) {
            Log("操控：连放中断（预期动作 %d，当前 %d）", g_run.seq[g_run.idx], cur);
            g_run.active = false;
        } else if (!segDone) {
            return true;
        } else if (g_run.idx + 1 < n) {
            ++g_run.idx;
            g_run.segStart = now;
            Launch(m, g_run.seq[g_run.idx]);
            return true;
        } else {
            g_run.active = false;
        }
    }
    if (!(finished || Interruptible(name))) return true;   // 受击、倒地等：等它做完
    if (!g_run.active && Interruptible(name)) { g_chainActive = false; g_aimLocked = false; }   // 回到待机/走路：我们的连段结束了

    if (!g_queued.empty()) {
        std::vector<int> q;
        q.swap(g_queued);
        StartRun(m, q, g_queuedEnrage);
        g_queuedEnrage = false;
        return true;
    }

    // 走路 / 待机
    if (moving) {
        const int fly = cfg->flyMove;
        // 金狮子：按住 Ctrl 用冲刺（DASH）赶路，否则普通走路（WALK）
        const bool sprint = Rajang() && keys::Held(VK_CONTROL);
        int walk = g_stance == kFly ? (fly > 0 ? fly : kIdle[kFly]) : (sprint ? DashId() : WalkId());   // 飞行移动设成 0：悬停原地转向
        // 急转弯：黑龙超过 100° 就放转身动作；金狮子靠直接改朝向转，只有掉头（>135°）才放，避免来回抖
        const int turn = TurnId();
        const float turnNeed = Rajang() ? 135.0f : 100.0f;
        if (cur == turn) {
            Aim(m, wantYaw, cfg->aimDistance);
            if (!finished) return true;
            if (std::fabs(Wrap(YawOf(m) - g_turnFrom)) < 30.0f) {   // 没往瞄准点转：先不用它
                g_turnOffUntil = now + 2.0;
                Log("操控：转身动作未完成，2 秒内改用边走边转");
            }
        }
        if (std::fabs(Wrap(wantYaw - YawOf(m))) > turnNeed && (cur != turn || finished) && now >= g_turnOffUntil) {
            Aim(m, wantYaw, cfg->aimDistance);
            g_turnFrom = YawOf(m);
            Launch(m, turn);
            return true;
        }
        // 金狮子：已经在走路/冲刺的任意变体里就别再重发，否则会在 WALK / WALK_COMBAT 之间来回抖
        const bool walkingAlready = Rajang() && (Has(name, "WALK") || Has(name, "DASH") || Has(name, "FOX_WALK"));
        if (cur != walk && !walkingAlready) { Launch(m, walk); return true; }
        // 走路 / 飞行移动自己结束了（急转弯时常这样：它停下来等 AI 发转身，AI 被拦着，就一直停着）：重新起步。
        // 看三样：AI 想发新动作、停在最后一帧、帧不走了
        const bool aiNext = ::GetTickCount64() - g_aiWantsAt.load() < 200;
        const bool stuck = aiNext || (atEnd && now - g_endSince >= 0.15) || now - g_frameSince > 0.25;
        if (walk != IdleId() && stuck && now - g_moveRestart > 0.4 && now - g_curSince > 0.3) {
            g_moveRestart = now;
            g_aiWantsAt = 0;
            if (g_restartLogs < 60) {
                ++g_restartLogs;
                Log("操控：%s已中止（%s），重新起步", g_stance == kFly ? "飞行移动" : "行走",
                    aiNext ? "AI 请求新动作" : (atEnd ? "停在末帧" : "帧未推进"));
            }
            Launch(m, walk);
            return true;
        }
        const float yaw = YawOf(m);
        const float diff = Wrap(wantYaw - yaw);
        const float step = cfg->turnSpeed * dt;
        const float next = std::fabs(diff) <= step ? wantYaw : Wrap(yaw + (diff > 0 ? step : -step));
        SetYaw(m, next);
        // 瞄准点放在正前方：走路动作自己会朝瞄准点转（90° 一档），放正前方它就不转，只按我们给的朝向走
        Aim(m, next, cfg->aimDistance);
    } else {
        const int idle = IdleId();
        // 金狮子：IDLE / IDLE_TIRED / IDLE_COMBAT 都算「已经在待机」，别反复重发
        const bool idlingAlready = Rajang() && Has(name, "IDLE");
        if (cur != idle && !idlingAlready && (finished || Loops(name))) Launch(m, idle);
    }
    return true;
}

bool Position(float out[3])
{
    const std::uintptr_t m = g_mon.load();
    if (!m || !Readable(m + kPos, 12)) return false;
    out[0] = Rd<float>(m + kPos);
    out[1] = Rd<float>(m + kPos + 4);
    out[2] = Rd<float>(m + kPos + 8);
    return true;
}

bool EarPosition(float out[3])
{
    const std::uintptr_t m = g_mon.load();
    if (!m || !Readable(m + kPos, 32)) return false;
    const auto cfg = Cfg();
    const float yaw = YawOf(m) * kPi / 180.0f;
    out[0] = Rd<float>(m + kPos) + std::sin(yaw) * cfg->earForward;
    out[1] = Rd<float>(m + kPos + 4) + cfg->earHeight;
    out[2] = Rd<float>(m + kPos + 8) + std::cos(yaw) * cfg->earForward;
    return true;
}

bool CameraFollow(std::uintptr_t cam, float out[3])
{
    const std::uintptr_t m = g_mon.load();
    if (!m || !Readable(m + kPos, 12) || !Readable(cam + kCamPos, 0x30)) return false;
    const auto cfg = Cfg();
    float dx = Rd<float>(cam + kCamTarget) - Rd<float>(cam + kCamPos);
    float dy = Rd<float>(cam + kCamTarget + 4) - Rd<float>(cam + kCamPos + 4);
    float dz = Rd<float>(cam + kCamTarget + 8) - Rd<float>(cam + kCamPos + 8);
    const float len = std::sqrt(dx * dx + dy * dy + dz * dz);
    if (len > 1e-3f) { dx /= len; dy /= len; dz /= len; }
    else { dx = dy = dz = 0; }
    // 转动中心：黑龙身体中部
    const float yaw = YawOf(m) * kPi / 180.0f;
    const float fx = std::sin(yaw), fz = std::cos(yaw);   // 黑龙前方（水平）
    const float cx = Rd<float>(m + kPos) + fx * cfg->camForward;
    const float cy = Rd<float>(m + kPos + 4) + cfg->camHeight;
    const float cz = Rd<float>(m + kPos + 8) + fz * cfg->camForward;
    // 镜头在中心的哪个方向（-视线），按水平夹角算椭圆半径：前后用身长，左右用身宽
    float hx = -dx, hz = -dz;
    const float hl = std::sqrt(hx * hx + hz * hz);
    float r = cfg->bodyBack;
    if (hl > 1e-3f) {
        hx /= hl;
        hz /= hl;
        const float along = hx * fx + hz * fz;   // cos：和身体前后轴的夹角
        const float side = hx * fz - hz * fx;    // sin
        const float a = std::fmax(1.0f, along >= 0 ? cfg->bodyFront : cfg->bodyBack), b = std::fmax(1.0f, cfg->bodyWidth);
        r = 1.0f / std::sqrt((along * along) / (a * a) + (side * side) / (b * b));
    }
    const float dist = r + cfg->camMargin - kGameCamDistance;   // 游戏自己会再往后放 kGameCamDistance
    // 越肩：沿视线右侧偏移（正数往右）
    const float rx = -dz, rz = dx;   // 视线的右边（和走路时摇杆往右一致）
    const float rl = std::sqrt(rx * rx + rz * rz);
    const float sx = rl > 1e-3f ? rx / rl * cfg->camShoulder : 0, sz = rl > 1e-3f ? rz / rl * cfg->camShoulder : 0;
    out[0] = cx - dx * dist + sx;
    out[1] = cy - dy * dist;
    out[2] = cz - dz * dist + sz;
    return true;
}

void DumpActions(const std::wstring& path)
{
    std::lock_guard<std::recursive_timed_mutex> lk(g_mx);
    std::vector<std::string> names = g_names;
    int kind = g_kind.load();
    if (names.empty()) {
        // 没在操控时也能导出：直接从怪物表里找目标怪物现读
        const std::uintptr_t arr = P(P(pMonsterArray) + 0x38);
        for (int i = 0; arr && i < 128 && names.empty(); ++i) {
            const std::uintptr_t c = P(arr + i * 8);
            const std::uintptr_t m = c ? P(c + 0x138) : 0;
            const int t = m ? (int)Rd<std::uint32_t>(m + kMonType) : 0;
            if (t != kFatalis && t != kFuriousRajang) continue;
            const std::uintptr_t ctrl = m + kActionCtrl;
            const std::uintptr_t list = P(ctrl + 0x78);
            const int n = Rd<int>(ctrl + 0x80);
            if (!list || n <= 0 || n > 4096) continue;
            kind = t;
            names.resize(n);
            for (int k = 0; k < n; ++k) {
                const std::uintptr_t a = P(list + (std::size_t)k * 8);
                const std::uintptr_t s = a ? P(a + 0x20) : 0;
                if (!s || !Readable(s, 1)) continue;
                char buf[96] = {};
                for (int j = 0; j < 95 && Readable(s + j, 1); ++j) {
                    buf[j] = Rd<char>(s + j);
                    if (!buf[j]) break;
                }
                names[k] = buf;
            }
        }
    }
    std::string out = "monster=" + std::to_string(kind) + "\ncount=" + std::to_string(names.size()) + "\n";
    for (std::size_t i = 0; i < names.size(); ++i)
        out += std::to_string(i) + "\t" + names[i] + "\n";
    HANDLE f = ::CreateFileW(path.c_str(), GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS,
                             FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) { Log("动作表导出失败：打不开文件"); return; }
    DWORD w = 0;
    ::WriteFile(f, out.data(), (DWORD)out.size(), &w, nullptr);
    ::CloseHandle(f);
    Log("动作表已导出：%zu 个动作", names.size());
}

} // namespace control
