// PC host: the Thor's bottom-screen panel (PanelView.java) as a corner
// overlay over the 16:9 view, the owner's layout for one window: the party's
// status windows (name, HP, MP, level, a poison or curse tag) and the gold
// with the play time (and a walking effect's steps), then the chosen
// member's details (HP and MP out of their maximum, EXP to the next level
// and what it brings, equipment, status) or, while a shop or the equipment
// menu shows an item, who can equip it and their stats with it. The windows
// are the game's, see-through. The party's windows are the one display of the
// party, always at this place: also over the game's menus and shops (whose
// windows start below them, strip_bottom) and in battles (without the level
// and the gold), where they stay with the panel off. Hidden at the title and
// over full-screen pictures. The Panel key (P) cycles full, compact (no
// details), off; a click on a card chooses it.
#include "pc_panel.h"
#include "pc_settings.h"

#include "hud/canvas.h"
#include "hud/dq_style.h"
#include "hud/game_font.h"
#include "pc_text.h"
#include "hud/hud_native.h"

#include "dqv_eur.h"
#include "rt.h"

#include <windows.h>

#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

namespace pcpanel {
namespace {

using namespace pchud;

Canvas* g_canvas;
int g_mode = -1;  // 0 full, 1 compact, 2 off (settings.ini [pc] panel; compact at first)
int g_chosen;
bool g_shown;
bool g_battle;
std::wstring g_mark;  // battle: the member choosing a command or targeted

// what the game reports (PanelView.refresh), read a few times a second
struct Data {
    std::vector<int32_t> party;  // count, then level hp hpMax mp mpMax next per member
    std::wstring names[4], equipment[4];
    int status[4] = {}, nextLevel[4] = {};
    std::wstring nextNames[4];
    std::vector<std::pair<std::wstring, std::wstring>> effects;
    std::wstring previewItem;
    bool previewCan[4] = {};
    std::wstring previewStats[4];
    int gold = -1, seconds = 0;
    bool operator==(const Data& o) const {
        for (int i = 0; i < 4; i++)
            if (names[i] != o.names[i] || equipment[i] != o.equipment[i] || status[i] != o.status[i] ||
                nextLevel[i] != o.nextLevel[i] || nextNames[i] != o.nextNames[i] || previewCan[i] != o.previewCan[i] ||
                previewStats[i] != o.previewStats[i])
                return false;
        return party == o.party && effects == o.effects && previewItem == o.previewItem && gold == o.gold &&
               seconds / 60 == o.seconds / 60;
    }
} g;
int g_refresh;
int g_reads;  // counts the data's changes
int g_gen;    // a new picture each time it is drawn (present.cpp uploads it then only)
RectF g_cards[4];
using pctext::W;
using pctext::split;

std::wstring no_breaks(std::wstring s) {
    s.erase(std::remove(s.begin(), s.end(), L';'), s.end());
    return s;
}

void refresh() {
    const Data before = g;
    std::string names[4];
    g.party = native_party(names);
    int n = g.party.empty() ? 0 : g.party[0];
    for (int i = 0; i < 4; i++) {
        g.names[i] = W(names[i]);
        g.equipment[i] = i < n ? no_breaks(W(party::equipment(i))) : L"";
        g.status[i] = g.nextLevel[i] = 0;
        g.nextNames[i].clear();
        g.previewCan[i] = false;
        g.previewStats[i].clear();
    }
    g.effects.clear();
    g.previewItem.clear();
    for (const std::string& line : split(party::extras(), '\n')) {  // PanelView.readExtras
        std::vector<std::string> f = split(line, '\t');
        if (f[0] == "M" && f.size() >= 5) {
            int i = atoi(f[1].c_str());
            if (i < 0 || i >= 4) continue;
            g.status[i] = atoi(f[2].c_str());
            g.nextLevel[i] = atoi(f[3].c_str());
            g.nextNames[i] = no_breaks(W(f[4]));
        } else if (f[0] == "E" && f.size() >= 3) {
            g.effects.push_back({no_breaks(W(f[1])), W(f[2])});
        } else if (f[0] == "S" && f.size() >= 2) {
            g.previewItem = no_breaks(W(f[1]));
        } else if (f[0] == "C" && f.size() >= 4) {
            int i = atoi(f[1].c_str());
            if (i < 0 || i >= 4) continue;
            g.previewCan[i] = f[2] == "1";
            g.previewStats[i] = W(f[3]);
        }
    }
    // the gold and the play time (MainActivity.nativeInfo): none before a log is loaded
    if (hw::frames() && dqv::adventure_loaded()) {
        g.gold = static_cast<int>(mem::at<u32>(dqv::g_Party + dqv::PARTY_GOLD));
        g.seconds = static_cast<int>(mem::at<u32>(dqv::GamePlayTime) / 60);
    } else {
        g.gold = -1;
    }
    if (!(before == g)) g_reads++;
}

// ---- PanelView's drawing, k view pixels a DS pixel
GameFont& font() { return GameFont::shared(); }
int lh() { return font().cellH + 2; }

uint32_t hpColor(int hp, int hpMax) {
    return hp == 0 ? DqStyle::RED : hp * 4 <= hpMax ? DqStyle::ORANGE : DqStyle::TEXT;
}
const wchar_t* statusTag(int bits) {
    if (bits & 4) return L"CRS";
    if (bits & 3) return L"PSN";
    return nullptr;
}
uint32_t statusColor(int bits) {
    if (bits & 4) return 0xffc080f8;  // cursed: purple
    if (bits & 2) return 0xff60c8a0;  // badly poisoned: deep green
    return 0xff88e070;                // poisoned: green
}

void fit(Canvas& c, const std::wstring& t, float x, float y, float xr, float k) {
    if (x + font().width(t, k) <= xr) {
        font().draw(c, t, x, y, k);
        return;
    }
    int end = static_cast<int>(t.size());
    while (end > 1 && x + font().width(t, 0, end, k) + font().width(L"...", k) > xr) end--;
    font().draw(c, t.substr(0, end) + L"...", x, y, k);
}

// ---- the party's windows (the strip), DS pixels
constexpr int STRIP_M = 6, CARD_W = 72;
int cardH() { return 15 + (g_battle ? 3 : 4) * lh(); }
// In a battle two by two: the monsters stand across the middle of the picture, flying ones
// at its top, and four in a row would cover them. (The rows apart: the status tab between.)
int columns() { return g_battle ? 2 : 4; }
int stepY() { return cardH() + 10; }

void drawCard(Canvas& c, int i, const RectF& r, float k) {
    const auto& p = g.party;
    int lv = p[1 + 6 * i], hp = p[2 + 6 * i], hpMax = p[3 + 6 * i], mp = p[4 + 6 * i],
        mpMax = p[5 + 6 * i];
    const bool marked = g_battle && !g_mark.empty() && g_mark == g.names[i];
    DqStyle::window(c, r, k, DqStyle::FILL_SEE);
    float x = r.left + 6 * k, xr = r.right - 6 * k, y = r.top + 5 * k;
    const wchar_t* tag = statusTag(g.status[i]);
    font().setColor(marked || (!g_battle && i == g_chosen && g_mode == 0) ? DqStyle::GOLD : hpColor(hp, hpMax));
    fit(c, g.names[i], x, y, xr, k);
    DqStyle::divider(c, r, k, 7 + lh());
    y = r.top + (12 + lh()) * k;
    font().setColor(hpColor(hp, hpMax));
    font().draw(c, L"HP", x, y, k);
    font().drawRight(c, std::to_wstring(hp) + L"/" + std::to_wstring(hpMax), xr, y, k);
    y += lh() * k;
    font().draw(c, L"MP", x, y, k);
    font().drawRight(c, std::to_wstring(mp) + L"/" + std::to_wstring(mpMax), xr, y, k);
    y += lh() * k;
    if (!g_battle) {  // the level, and the status on its line (the name keeps its room)
        font().draw(c, L"Lv. " + std::to_wstring(lv), x, y, k);
        if (tag) {
            font().setColor(statusColor(g.status[i]));
            font().drawRight(c, tag, xr, y, k);
        }
    } else if (tag) {  // a battle's shorter window: on a tab over its lower edge
        float tw = font().width(tag, k), th = font().cellH * k;
        RectF t(r.right - 14 * k - tw, r.bottom - 5 * k, r.right - 4 * k, r.bottom - 5 * k + th + 4 * k);
        Paint back;
        back.setColor(0xff101418);
        c.drawRect(t, back);
        font().setColor(statusColor(g.status[i]));
        font().draw(c, tag, t.left + 5 * k, t.top + 2 * k, k);
    }
    if (marked) DqStyle::pointer(c, x - 0 * k, r.top + 5 * k + font().cellH * k / 2, k);
}

void drawGold(Canvas& c, RectF r, float k, float cardsBottom) {
    if (!g.effects.empty()) r.bottom = cardsBottom;  // a walking effect: as tall as the cards
    DqStyle::window(c, r, k, DqStyle::FILL_SEE);
    float x = r.left + 6 * k, xr = r.right - 6 * k, y = r.top + 6 * k;
    font().setColor(DqStyle::TEXT);
    static const std::wstring COIN(1, static_cast<wchar_t>(0x246A));  // the game's coin
    float gw = font().width(COIN, k);
    font().drawRight(c, std::to_wstring(g.gold), xr - gw - 2 * k, y, k);
    font().setColor(DqStyle::GOLD);
    font().draw(c, COIN, xr - gw, y, k);
    y += lh() * k;
    font().setColor(DqStyle::DIM);
    wchar_t t[32];
    swprintf(t, 32, L"%d:%02d", g.seconds / 3600, g.seconds / 60 % 60);
    font().drawRight(c, t, xr, y, k);
    if (!g.effects.empty()) {  // the walking effect (holy water and its kin) and its steps left
        y += lh() * k;
        font().setColor(DqStyle::GOLD);
        fit(c, DqStyle::title(g.effects[0].first), x, y, xr, k);
        y += lh() * k;
        font().setColor(DqStyle::TEXT);
        int steps = g.effects[0].second.empty() ? -1 : _wtoi(g.effects[0].second.c_str());
        font().drawRight(c, steps < 0 ? L"On" : std::to_wstring(steps) + L" steps", xr, y, k);
    }
}

void drawDetails(Canvas& c, const RectF& r, float k) {
    const auto& p = g.party;
    int i = g_chosen;
    int lv = p[1 + 6 * i], hp = p[2 + 6 * i], hpMax = p[3 + 6 * i], mp = p[4 + 6 * i], mpMax = p[5 + 6 * i],
        next = p[6 + 6 * i];
    DqStyle::window(c, r, k, DqStyle::FILL_SEE);
    float x = r.left + 7 * k, xr = r.right - 7 * k, y = r.top + 6 * k;
    font().setColor(DqStyle::TEXT);
    font().draw(c, g.names[i], x, y, k);
    font().drawRight(c, L"Lv. " + std::to_wstring(lv), xr, y, k);
    DqStyle::divider(c, r, k, 8 + lh());
    y = r.top + (13 + lh()) * k;
    font().setColor(hpColor(hp, hpMax));
    font().draw(c, L"HP " + std::to_wstring(hp) + L"/" + std::to_wstring(hpMax), x, y, k);
    font().setColor(DqStyle::TEXT);
    font().drawRight(c, L"MP " + std::to_wstring(mp) + L"/" + std::to_wstring(mpMax), xr, y, k);
    y += lh() * k;
    if (lv < 99) {
        font().setColor(DqStyle::DIM);
        font().draw(c, L"Next", x, y, k);
        font().setColor(DqStyle::TEXT);
        std::wstring exp = std::to_wstring(next) + L" EXP";
        float nx = x + font().width(L"Next ", k);
        font().draw(c, exp, nx, y, k);
        if (g.nextLevel[i] > 0 && !g.nextNames[i].empty()) {  // the next actions learned, and at what level
            std::wstring at = L" " + std::to_wstring(g.nextLevel[i]);
            float atW = font().width(at, k), left = nx + font().width(exp, k) + 6 * k;
            font().setColor(DqStyle::DIM);
            font().drawRight(c, at, xr, y, k);
            font().setColor(DqStyle::GOLD);
            std::wstring name = DqStyle::title(g.nextNames[i]);
            if (font().width(name, k) <= xr - atW - left)
                font().drawRight(c, name, xr - atW, y, k);
            else
                fit(c, name, left, y, xr - atW, k);
        }
        y += lh() * k;
    }
    int div = static_cast<int>(std::lround((y - r.top) / k)) + 1;
    DqStyle::divider(c, r, k, div);
    y = r.top + (div + 5) * k;
    // the equipment: "type \t name \t cursed" lines
    std::wstring eq = g.equipment[i];
    size_t pos = 0;
    while (pos < eq.size()) {
        size_t nl = eq.find(L'\n', pos);
        std::wstring line = eq.substr(pos, nl == std::wstring::npos ? std::wstring::npos : nl - pos);
        pos = nl == std::wstring::npos ? eq.size() : nl + 1;
        size_t t1 = line.find(L'\t'), t2 = t1 == std::wstring::npos ? t1 : line.find(L'\t', t1 + 1);
        if (t2 == std::wstring::npos) continue;
        std::wstring name = line.substr(t1 + 1, t2 - t1 - 1);
        bool cursed = line.substr(t2 + 1) == L"1";
        if (name.empty()) continue;
        if (y + font().cellH * k > r.bottom - 4 * k) break;
        font().setColor(DqStyle::GOLD);
        font().draw(c, L"E", x, y, k);
        font().setColor(cursed ? DqStyle::RED : DqStyle::TEXT);
        fit(c, DqStyle::title(name), x + 10 * k, y, xr, k);
        y += lh() * k;
    }
    if (y + font().cellH * k <= r.bottom - 4 * k && g.status[i] != 0) {
        int s = g.status[i];
        const wchar_t* what = (s & 4) ? ((s & 3) ? L"Cursed, poisoned" : L"Cursed") : (s & 2) ? L"Badly poisoned" : L"Poisoned";
        font().setColor(statusColor(s));
        font().draw(c, what, x, y, k);
    }
}

// the item a shop or the equipment menu shows: who can equip it, their stats with it
void drawPreview(Canvas& c, const RectF& r, float k) {
    DqStyle::window(c, r, k, DqStyle::FILL_SEE);
    float x = r.left + 7 * k, xr = r.right - 7 * k, y = r.top + 6 * k;
    font().setColor(DqStyle::GOLD);
    fit(c, DqStyle::title(g.previewItem), x, y, xr, k);
    DqStyle::divider(c, r, k, 8 + lh());
    y = r.top + (13 + lh()) * k;
    int n = g.party.empty() ? 0 : g.party[0];
    for (int i = 0; i < n && i < 4; i++) {
        if (y + font().cellH * k > r.bottom - 4 * k) break;
        font().setColor(DqStyle::TEXT);
        float nameR = x + 44 * k;
        fit(c, g.names[i], x, y, nameR, k);
        float sx = nameR + 4 * k;
        if (!g.previewCan[i]) {
            font().setColor(DqStyle::DIM);
            font().draw(c, L"Cannot equip", sx, y, k);
        } else if (g.previewStats[i].empty()) {
            font().setColor(DqStyle::DIM);
            font().draw(c, L"No change", sx, y, k);
        } else {
            std::string st(g.previewStats[i].begin(), g.previewStats[i].end());
            for (const std::string& one : split(st, ',')) {
                std::vector<std::string> f = split(one, ':');
                if (f.size() < 3) continue;
                int now = atoi(f[1].c_str()), then = atoi(f[2].c_str());
                std::wstring t = W(f[0]) + L" " + std::to_wstring(then) + L" " + (then > now ? L"+" : L"") +
                                 std::to_wstring(then - now);
                float tw = font().width(t, k);
                if (sx + tw > xr) {
                    y += lh() * k;
                    sx = nameR + 4 * k;
                    if (y + font().cellH * k > r.bottom - 4 * k) break;
                }
                font().setColor(then > now ? 0xff88e070 : DqStyle::RED);
                font().draw(c, t, sx, y, k);
                sx += tw + 5 * k;
            }
        }
        y += lh() * k;
    }
}

int mode() {
    if (g_mode < 0) g_mode = std::max(0, std::min(2, atoi(pcsettings::text("pc", "panel", "1").c_str())));
    return g_mode;
}

}  // namespace

void toggle() {  // compact, full, off, compact...
    static const int next[3] = {2, 0, 1};
    g_mode = next[mode()];
    pcsettings::set_text("pc", "panel", std::to_string(g_mode));
}

void frame(bool any_menu, bool battle, bool hidden) {
    // (a battle's HP changes at once)
    if (++g_refresh % (battle ? 4 : 15) == 0 || g.party.empty()) refresh();
    int n = g.party.empty() ? 0 : g.party[0];
    if (g_chosen >= n) g_chosen = 0;
    g_battle = battle;
    // walking with the panel off: nothing; menus and battles always need the party
    g_shown = n > 0 && g.gold >= 0 && !hidden && (mode() != 2 || any_menu || battle);
}

float strip_bottom(int h) {
    if (!g_shown) return 0;
    float k = std::max(1.0f, std::floor(h / 360.0f));
    int n = std::min(4, g.party.empty() ? 0 : g.party[0]);
    return (STRIP_M + (n > columns() ? stepY() : 0) + cardH()) * k;
}

float strip_right(int h) {
    if (!g_shown) return 0;
    float k = std::max(1.0f, std::floor(h / 360.0f));
    int n = std::min(4, g.party.empty() ? 0 : g.party[0]);
    return (STRIP_M + std::min(n, columns()) * (CARD_W + 2)) * k;
}

void mark(const std::wstring& name) { g_mark = name; }

bool visible() { return g_shown; }

void draw(int w, int h, bool any_menu, bool talking) {
    if (!g_canvas) g_canvas = new Canvas();
    // drawn again only when something in it can have changed (its data is read
    // every 15 frames): drawing it costs 3-6 ms, a frame has 16.7
    static int s_key[9] = {-1};
    static std::wstring s_mark;
    int key[9] = {w, h, talking, any_menu, g_shown, mode(), g_chosen, g_reads, g_battle};
    if (std::equal(key, key + 9, s_key) && s_mark == g_mark && g_canvas->getWidth() == w) return;
    std::copy(key, key + 9, s_key);
    s_mark = g_mark;
    g_gen++;
    g_canvas->resize(w, h);
    if (!g_shown) return;
    Canvas& c = *g_canvas;
    float k = std::max(1.0f, std::floor(h / 360.0f));
    int n = g.party[0];
    const float m = STRIP_M;
    float x = m * k, y = m * k;
    int lhh = lh(), cardW = CARD_W, cardH = pcpanel::cardH();
    {
        for (int i = 0; i < n && i < 4; i++) {
            float cx = x + i % columns() * (cardW + 2) * k, cy = y + i / columns() * stepY() * k;
            g_cards[i].set(cx, cy, cx + cardW * k, cy + cardH * k);
            drawCard(c, i, g_cards[i], k);
        }
        float gx = x + n * (cardW + 2) * k;
        if (!g_battle) drawGold(c, RectF(gx, y, gx + 60 * k, y + (12 + 2 * lhh) * k), k, y + cardH * k);
        y += (cardH + 3) * k;
    }
    const bool preview = !g.previewItem.empty();
    // (the details not while someone talks: they would stand over them)
    if (mode() == 0 && !g_battle && (preview || (!any_menu && !talking))) {
        // as tall as its lines: the name, HP and MP, the next level, the equipment, the status
        int lines = 0;
        if (!g.previewItem.empty()) {
            lines = n;
        } else {
            const std::wstring& eq = g.equipment[g_chosen];
            for (size_t i = 0; i < eq.size(); i++) lines += eq[i] == L'\n';
            lines += !eq.empty() && eq.back() != L'\n';
            lines += 1 + (g.party[1 + 6 * g_chosen] < 99) + (g.status[g_chosen] != 0);
        }
        float dw = 4 * (cardW + 2) * k - 2 * k, dh = (24 + lhh + lines * lhh) * k;
        RectF r(x, y, x + dw, y + dh);
        if (any_menu) r.offsetTo(w - m * k - dw, h - m * k - dh);  // (the menus' windows are below the party's)
        if (!g.previewItem.empty())
            drawPreview(c, r, k);
        else if (!any_menu)
            drawDetails(c, r, k);
    }
}

bool click(float x, float y) {
    if (!g_shown) return false;
    int n = g.party.empty() ? 0 : g.party[0];
    for (int i = 0; i < n && i < 4; i++)
        if (x >= g_cards[i].left && x < g_cards[i].right && y >= g_cards[i].top && y < g_cards[i].bottom) {
            g_chosen = i;
            return true;
        }
    return false;
}

const uint32_t* pixels() { return g_canvas && g_canvas->getWidth() ? g_canvas->pixels() : nullptr; }
int generation() { return g_gen; }
int width() { return g_canvas ? g_canvas->getWidth() : 0; }
int height() { return g_canvas ? g_canvas->getHeight() : 0; }

}  // namespace pcpanel
