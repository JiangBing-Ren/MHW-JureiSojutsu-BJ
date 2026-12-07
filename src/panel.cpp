#include "panel.h"
#include "config.h"
#include "control.h"
#include "keys.h"

#include <windows.h>
#include <algorithm>
#include <cfloat>
#include <cstdio>
#include <string>
#include <vector>

#include "imgui.h"

namespace panel {
namespace {

ImFont* g_reg = nullptr;
ImFont* g_bold = nullptr;

const ImU32 kBg = IM_COL32(14, 12, 10, 170);
const ImU32 kBorder = IM_COL32(226, 194, 122, 70);
const ImU32 kGold = IM_COL32(226, 194, 122, 255);
const ImU32 kText = IM_COL32(237, 230, 214, 255);
const ImU32 kLine = IM_COL32(226, 194, 122, 40);
const ImU32 kCover = IM_COL32(14, 12, 10, 235);     // 血条底板：要盖住猎人自己的血条，几乎不透明
const ImU32 kHpBack = IM_COL32(44, 16, 13, 255);
const ImU32 kHpTop = IM_COL32(222, 70, 50, 255);
const ImU32 kHpBottom = IM_COL32(150, 30, 22, 255);
const ImU32 kTrail = IM_COL32(236, 196, 120, 220);  // 刚掉的那段血，停一下再缩回去

float g_trail = -1;        // 掉血残影的长度（0..1）
float g_lastHp = -1;
double g_trailHold = 0;

void DrawHpBar(const Config& c, float S)
{
    float cur = 0, max = 0;
    if (!control::Health(cur, max)) return;
    const float pct = std::min(1.0f, std::max(0.0f, cur / max));
    const double now = ImGui::GetTime();
    if (g_lastHp >= 0 && cur < g_lastHp) g_trailHold = now + 0.6;
    g_lastHp = cur;
    if (g_trail < pct) g_trail = pct;
    else if (now > g_trailHold) g_trail = std::max(pct, g_trail - ImGui::GetIO().DeltaTime * 0.3f);

    const float x0 = c.hpBarX * S, y0 = c.hpBarY * S, w = c.hpBarWidth * S;
    const float pad = 8 * S, nameH = 18 * S, numH = 15 * S, barH = 14 * S;
    const float barY = y0 + pad + nameH + 5 * S;
    const float boxH = barY + barH + pad - y0;
    ImDrawList* dl = ImGui::GetForegroundDrawList();
    dl->AddRectFilled(ImVec2(x0 - pad, y0), ImVec2(x0 + w + pad, y0 + boxH), kCover, 8 * S);
    dl->AddRect(ImVec2(x0 - pad, y0), ImVec2(x0 + w + pad, y0 + boxH), kBorder, 8 * S, 0, 1.0f);
    dl->AddText(g_bold, nameH, ImVec2(x0, y0 + pad * 0.5f), kGold, control::MonsterName());   // 怪物名跟着接管的怪走
    char num[48];
    std::snprintf(num, sizeof(num), "%.0f / %.0f", cur, max);
    const float numW = g_reg->CalcTextSizeA(numH, FLT_MAX, 0, num).x;
    dl->AddText(g_reg, numH, ImVec2(x0 + w - numW, y0 + pad * 0.5f + (nameH - numH)), kText, num);
    dl->AddRectFilled(ImVec2(x0, barY), ImVec2(x0 + w, barY + barH), kHpBack, 3 * S);
    if (g_trail > pct) dl->AddRectFilled(ImVec2(x0 + w * pct, barY), ImVec2(x0 + w * g_trail, barY + barH), kTrail);
    if (pct > 0)
        dl->AddRectFilledMultiColor(ImVec2(x0, barY), ImVec2(x0 + w * pct, barY + barH), kHpTop, kHpTop, kHpBottom, kHpBottom);
    dl->AddRect(ImVec2(x0, barY), ImVec2(x0 + w, barY + barH), kBorder, 3 * S, 0, 1.0f);
}

ImFont* Load(ImGuiIO& io, const std::string& dir, std::initializer_list<const char*> names)
{
    ImFontConfig fc;
    fc.OversampleH = 1;
    fc.Flags |= ImFontFlags_NoLoadError;   // 字体文件不在：换下一个
    for (const char* n : names) {
        if (ImFont* f = io.Fonts->AddFontFromFileTTF((dir + n).c_str(), 18.0f, &fc)) {
            // ○ □ △ ↑ ↓ 这些符号雅黑里不一定有：从 Segoe UI Symbol 补
            ImFontConfig merge;
            merge.MergeMode = true;
            merge.Flags |= ImFontFlags_NoLoadError;
            io.Fonts->AddFontFromFileTTF((dir + "seguisym.ttf").c_str(), 18.0f, &merge);
            return f;
        }
    }
    return nullptr;
}

} // namespace

ImFont* Regular() { return g_reg; }
ImFont* Bold() { return g_bold; }

void Init(float)
{
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr;
    io.LogFilename = nullptr;
    wchar_t win[MAX_PATH] = {};
    ::GetWindowsDirectoryW(win, MAX_PATH);
    char buf[MAX_PATH * 3] = {};
    ::WideCharToMultiByte(CP_UTF8, 0, win, -1, buf, sizeof(buf), nullptr, nullptr);
    const std::string dir = std::string(buf) + "\\Fonts\\";
    g_reg = Load(io, dir, {"msyh.ttc", "msyh.ttf", "simhei.ttf", "simsun.ttc"});
    g_bold = Load(io, dir, {"msyhbd.ttc", "msyhbd.ttf"});
    if (!g_reg) g_reg = io.Fonts->AddFontDefault();
    if (!g_bold) g_bold = g_reg;
}

void Draw(float w, float h)
{
    const auto cfg = control::CurrentConfig();
    if (!cfg || !g_reg) return;
    const float S = std::max(0.6f, h / 1080.0f);
    if (cfg->hpBar) DrawHpBar(*cfg, S);
    if (!control::PanelVisible()) return;
    const int stance = control::Stance();

    const int phase = control::Phase();
    std::vector<const Binding*> list;
    for (const Binding& b : cfg->keys[stance])
        if (control::BindingUsable(b)) list.push_back(&b);   // 只列现在能用的（阶段、怒）
    std::sort(list.begin(), list.end(), [](const Binding* a, const Binding* b) { return a->order < b->order; });

    const float title = 22 * S, body = 18 * S, rowH = 25 * S, pad = 14 * S, gap = 18 * S;

    std::vector<std::pair<std::string, std::string>> rows;
    float keyW = 0, nameW = 0;
    const bool kbm = control::UsingKeyboard();
    for (const Binding* b : list) {
        const std::string k = kbm ? keys::Text(b->keys) : ComboText(b->spec, cfg->psButtons);
        if (k.empty()) continue;   // 这个设备上没设键
        const std::string n = !b->label.empty() ? DisplayLabel(b->label, cfg->lang)
                                               : b->seq.empty() ? std::string() : std::to_string(b->seq[0]);
        keyW = std::max(keyW, g_reg->CalcTextSizeA(body, FLT_MAX, 0, k.c_str()).x);
        nameW = std::max(nameW, g_reg->CalcTextSizeA(body, FLT_MAX, 0, n.c_str()).x);
        rows.emplace_back(k, n);
    }
    // 金狮子三种状态：普通 / 进怒 / 红手；黑龙才有姿态和阶段。
    // 类型取「实际操控的怪物」而不是配置里的，避免操控中切面板目标后标题与血条矛盾（E2）。
    const bool raj = control::IsRajang();
    static const char* const kRajState[4] = {"\xE6\x99\xAE\xE9\x80\x9A", "\xE8\xBF\x9B\xE6\x80\x92", "\xE7\xBA\xA2\xE6\x89\x8B", "\xE7\xBA\xA2\xE6\x89\x8B"};   // 普通 / 进怒 / 红手 / 越界兜底
    static const char* const kStanceSafe[4] = {"\xE4\xB8\xA4\xE8\xB6\xB3", "\xE5\x9B\x9B\xE8\xB6\xB3", "\xE9\xA3\x9E\xE8\xA1\x8C", "\xE9\xAB\x98\xE5\x8F\xB0"};
    const int si = (stance >= 0 && stance < 4) ? stance : 0;
    const std::string head = raj ? std::string(kRajState[si])
                                 : std::string(kStanceSafe[si]) + "  P" + std::to_string(phase) +
                                       (control::Enraged() ? "  \xE6\x80\x92" : "");   // 怒
    const float titleW = g_bold->CalcTextSizeA(title, FLT_MAX, 0, head.c_str()).x;
    const float panelW = std::max(titleW, keyW + gap + nameW) + pad * 2;
    const float panelH = pad + title + 8 * S + rows.size() * rowH + pad * 0.6f;
    const float x0 = w - panelW - 24 * S, y0 = 24 * S;

    ImDrawList* dl = ImGui::GetForegroundDrawList();
    dl->AddRectFilled(ImVec2(x0, y0), ImVec2(x0 + panelW, y0 + panelH), kBg, 12 * S);
    dl->AddRect(ImVec2(x0, y0), ImVec2(x0 + panelW, y0 + panelH), kBorder, 12 * S, 0, 1.0f);
    dl->AddText(g_bold, title, ImVec2(x0 + pad, y0 + pad * 0.8f), kGold, head.c_str());
    float y = y0 + pad + title + 8 * S;
    dl->AddLine(ImVec2(x0 + pad, y - 4 * S), ImVec2(x0 + panelW - pad, y - 4 * S), kLine, 1.0f);
    for (const auto& r : rows) {
        const float ty = y + (rowH - body) * 0.5f;
        dl->AddText(g_reg, body, ImVec2(x0 + pad, ty), kGold, r.first.c_str());
        dl->AddText(g_reg, body, ImVec2(x0 + pad + keyW + gap, ty), kText, r.second.c_str());
        y += rowH;
    }
}

} // namespace panel
