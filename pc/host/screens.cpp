// PC host: the Thor app's own screens, after its activities (android/src/
// com/dq5thor/app): SettingsActivity (a main page of links to pages of rows,
// each row a choice among a few values, or a link, or a one-off action),
// GiveItemActivity, TravelActivity, RenameActivity, RetroAchievementsActivity,
// BestiaryActivity with BookView, and the toasts, all in the game's own look
// (DqStyle windows, the gold pointer, GameFont; the Thor's SettingsActivity
// and BookView look the same, its other pages are still stock Android). The
// PC adds pages for the keyboard keys and the controller buttons (input.cpp's
// bindings) and a Monster book row on the main page.
//
// Keys: Up/Down choose, Left/Right change, Enter (or the A binding) opens or
// changes, Escape (or the B binding) goes back; on pages with a text field
// the letter keys type and only Enter and Escape act. The controller's D-pad,
// left stick, A and B work everywhere; the mouse clicks rows and its wheel
// scrolls.
#include "pc_text.h"
#include "pc_screens.h"
#include "pc_apply.h"
#include "pc_control.h"
#include "pc_update.h"
#include "pc_general.h"
#include "pc_input.h"
#include "pc_ra.h"
#include "pc_settings.h"
#include "pc_video.h"

#include "hud/canvas.h"
#include "hud/dq_style.h"
#include "hud/game_font.h"

#include "achievements.h"
#include "rt.h"
#include "version.h"

#include <windows.h>

#include <algorithm>
#include <cmath>
#include <memory>
#include <string>
#include <vector>

namespace pcscreens {
namespace {

using namespace pchud;
using pctext::W;
using pctext::U8;
using pctext::split;




std::wstring strip_breaks(std::wstring s) {  // ";": the game's optional line break, not shown
    s.erase(std::remove(s.begin(), s.end(), L';'), s.end());
    while (!s.empty() && s.back() == L' ') s.pop_back();
    while (!s.empty() && s.front() == L' ') s.erase(s.begin());
    return s;
}

u64 now_ms() { return GetTickCount64(); }

// the Thor's colours (its activities)
const uint32_t PAGE = Color::rgb(12, 14, 28), ROW_BG = Color::rgb(24, 28, 52), ROW_ON = Color::rgb(60, 80, 150),
               NOTE = Color::rgb(150, 160, 200), HINT_TEXT = Color::rgb(120, 130, 170), GAME_LINE = Color::rgb(230, 200, 120);

// A hint with the buttons of what is played on: {A} and {B} as the keys Enter and Esc, or as
// the controller's own names for the buttons that do the game's A and B
std::wstring keys(const std::wstring& t) {
    std::wstring out;
    for (size_t i = 0; i < t.size(); i++) {
        if (t[i] == L'{' && i + 2 < t.size() && t[i + 2] == L'}') {
            const bool a = t[i + 1] == L'A';
            std::string n = pcinput::pad_last() ? pcinput::pad_text(a ? 0 : 1) : a ? "Enter" : "Esc";
            out += W(n.empty() ? (a ? "Enter" : "Esc") : n);
            i += 2;
        } else {
            out += t[i];
        }
    }
    return out;
}

enum Nav { UP, DOWN, LEFT, RIGHT, ACCEPT, BACK };

// ----------------------------------------------------------------- drawing
// The game's look: its window frames (DqStyle), its font (GameFont), its gold
// pointer, in whole DS pixels of k window pixels each over a grid of about
// 640 x 360 (the game behind dimmed). Positions below are in DS pixels.
const uint32_t DIM_SCENE = Color::argb(170, 0, 0, 0), FIELD_FILL = 0xff101830, SEL_FILL = 0xff202848;

struct Ui {
    Canvas* c;
    float w, h;      // window pixels
    float k, ox, oy; // view pixels a DS pixel; the grid's origin
    int W, H, lh;    // the grid's size; a text line (DS pixels)
    GameFont& font = GameFont::shared();
    Paint p;

    void setup(Canvas* canvas, int pw, int ph) {
        c = canvas;
        w = static_cast<float>(pw), h = static_cast<float>(ph);
        k = std::max(1.0f, std::floor(std::min(w / 400.0f, h / 300.0f)));
        W = static_cast<int>(w / k), H = static_cast<int>(h / k);
        ox = (w - W * k) / 2, oy = (h - H * k) / 2;
        lh = font.cellH + 4;
    }
    float X(float x) const { return ox + x * k; }
    float Y(float y) const { return oy + y * k; }
    RectF R(float x, float y, float rw, float rh) const { return RectF(X(x), Y(y), X(x + rw), Y(y + rh)); }

    void dim() {
        p.setColor(DIM_SCENE);
        c->drawRect(0, 0, w, h, p);
    }
    RectF window(float x, float y, float rw, float rh, uint32_t fill = DqStyle::FILL) {
        RectF r = R(x, y, rw, rh);
        DqStyle::window(*c, r, k, fill);
        return r;
    }
    // text with its cell's top at (x, y), DS pixels; returns its width (DS pixels)
    float say(const std::wstring& s, float x, float y, uint32_t color) {
        font.setColor(color);
        return font.draw(*c, s, X(x), Y(y), k) / k;
    }
    float width(const std::wstring& s) { return font.width(s, k) / k; }
    void sayRight(const std::wstring& s, float xr, float y, uint32_t color) { say(s, xr - width(s), y, color); }
    void sayCentred(const std::wstring& s, float cx, float y, uint32_t color) { say(s, cx - width(s) / 2, y, color); }
    // s cut short with "..." to end before xr
    void fit(const std::wstring& s, float x, float y, float xr, uint32_t color) {
        if (x + width(s) <= xr) {
            say(s, x, y, color);
            return;
        }
        size_t end = s.size();
        while (end > 1 && x + width(s.substr(0, end) + L"...") > xr) end--;
        say(s.substr(0, end) + L"...", x, y, color);
    }
    // lines of s (by words) within maxW from (x, y); returns the lines used
    int wrap(const std::wstring& s, float x, float y, float maxW, uint32_t color) {
        std::vector<std::wstring> words;
        std::wstring cur;
        for (wchar_t ch : s) {
            if (ch == L' ') {
                if (!cur.empty()) words.push_back(cur);
                cur.clear();
            } else {
                cur += ch;
            }
        }
        if (!cur.empty()) words.push_back(cur);
        int lines = 0;
        std::wstring line;
        for (const std::wstring& wd : words) {
            std::wstring next = line.empty() ? wd : line + L" " + wd;
            if (!line.empty() && width(next) > maxW) {
                say(line, x, y + lines * lh, color);
                lines++;
                line = wd;
            } else {
                line = next;
            }
        }
        if (!line.empty()) say(line, x, y + lines++ * lh, color);
        return lines;
    }
    void pointer(float x, float cy) { DqStyle::pointer(*c, X(x), Y(cy), k); }
    // a small arrow head (the value's change marks), pointing left or right
    void arrow(float x, float cy, bool right, uint32_t color) {
        p.setColor(color);
        for (int i = 0; i < 4; i++) {
            float col = right ? x + i : x + 3 - i;
            c->drawRect(X(col), Y(cy - 3 + i), X(col + 1), Y(cy + 4 - i), p);
        }
    }
    // the game's five-step settings: five boxes, the value's lit (and with
    // `meter` those below it: a volume)
    void steps(float xr, float cy, int value, bool chosen, bool meter) {
        float x = xr - 5 * 9 - 4 * 2;
        for (int i = 0; i < 5; i++, x += 11) {
            RectF r = R(x, cy - 3, 9, 7);
            p.setColor(DqStyle::GREY);
            c->drawRect(r.left, r.top, r.right, r.bottom, p);
            bool lit = meter ? i <= value : i == value;
            p.setColor(lit ? (chosen ? DqStyle::GOLD : DqStyle::TEXT) : 0xff303040);
            c->drawRect(r.left + k, r.top + k, r.right - k, r.bottom - k, p);
        }
    }
    // the page: its title window top left, the main window under it (as tall
    // as `content` DS pixels needs, at most the room there is), the hint
    // window at the bottom; returns the main window's inside (x, y, w, h)
    void page(const std::wstring& title, const std::wstring& hint, float content, float& x, float& y, float& rw,
              float& rh) {
        dim();
        const float m = 8, th = lh + 10;
        float ww = std::min(W - 2 * m, 460.0f);
        window(m, m, std::max(96.0f, width(title) + 28), th);
        say(title, m + 14, m + 6, DqStyle::TEXT);
        window(m, H - m - th, W - 2 * m, th);
        fit(keys(hint), m + 14, H - m - th + 6, W - m - 10, DqStyle::DIM);
        float top = m + th + 4, bottom = std::min(H - m - th - 4, top + content + 12);
        window(m, top, ww, bottom - top);
        x = m + 6, y = top + 6, rw = ww - 12, rh = bottom - top - 12;
    }
};

// A list of rows in the main window: n rows from (x, y) in rh DS pixels, the
// chosen one kept in view; the rows shown (index, its rectangle in window
// pixels) for the mouse
struct RowList {
    int first = 0;
    std::vector<std::pair<int, RectF>> shown;
    // the rows that fit; calls row(i, top) for each shown
    template <typename F>
    void draw(Ui& ui, float x, float y, float rw, float rh, int n, int selected, float rowH, F row) {
        int fit = std::max(1, static_cast<int>(rh / rowH));
        if (selected < first) first = selected;
        if (selected >= first + fit) first = selected - fit + 1;
        first = std::max(0, std::min(first, std::max(0, n - fit)));
        shown.clear();
        for (int i = first; i < n && i < first + fit; i++) {
            float top = y + (i - first) * rowH;
            shown.push_back({i, ui.R(x, top, rw, rowH)});
            row(i, top);
        }
        if (n > fit) {  // where in the list: a thin bar at the right
            float track = rh, bar = std::max(8.0f, track * fit / n);
            float by = y + (track - bar) * first / std::max(1, n - fit);
            DqStyle::gauge(*ui.c, ui.X(x + rw - 2), ui.Y(by), ui.k, bar * ui.k, 1);
        }
    }
    int at(float px, float py) const {
        for (const auto& s : shown)
            if (px >= s.second.left && px < s.second.right && py >= s.second.top && py < s.second.bottom) return s.first;
        return -1;
    }
};

// ------------------------------------------------------------------ screens
struct Screen {
    virtual ~Screen() {}
    virtual void draw(Ui& ui) = 0;
    virtual void nav(Nav n) = 0;
    virtual bool text() { return false; }   // the letter keys type (Enter/Escape act)
    virtual void typed(wchar_t) {}
    virtual void key(int) {}                // other keys (Delete, Tab...)
    virtual void click(float, float) {}
    virtual void wheel(int) {}
    virtual void tick() {}                  // each 1/60 s while on top
    virtual bool capturing() { return false; }  // waiting for any key (a binding)
    bool closed = false;
    std::vector<std::unique_ptr<Screen>> opens;  // a screen to show over this one
};

std::vector<std::unique_ptr<Screen>> g_stack;
struct Toast {
    std::wstring text;
    u64 until;
};
std::vector<Toast> g_toasts;
Canvas* g_canvas;
bool (*g_redraw)();

void push(std::unique_ptr<Screen> s) { g_stack.push_back(std::move(s)); }

bool hit(const RectF& r, float x, float y) { return x >= r.left && x < r.right && y >= r.top && y < r.bottom; }

// ------------------------------------------------------------------ Settings
enum ItemKind { I_ROW, I_GAME, I_PAGE, I_SCREEN, I_ACTION, I_GENERAL };
enum ScreenId { S_GIVE, S_TRAVEL, S_RENAME, S_RA, S_KEYS, S_PAD, S_BOOK, S_UPDATE, S_DISPLAY, S_EXIT };
struct Item {
    ItemKind kind;
    const char* key;    // I_ROW: the setting
    const char* title;  // (I_ROW: the PC's own title, or null for the Thor's)
    int target;         // I_PAGE: the page; I_SCREEN: ScreenId; I_ACTION: play::action's what; I_GAME: the option;
                        // I_GENERAL: GeneralId
    const char* done;   // I_ACTION: the note
};
struct Page {
    const char* title;
    std::vector<Item> items;
};

enum PageId { P_MAIN, P_GAMEPLAY, P_CONTROLS, P_SOUND, P_CAMERA, P_PICTURE, P_CHEATS, P_BATTLE_CHEATS, P_TIME, P_GENERAL, P_COUNT };
enum GeneralId { G_EXPORT, G_FOLDER, G_REPORT, G_SETUP };

const std::vector<Page>& pages() {
    static const std::vector<Page> p = {
        {"Settings",
         // the game's own three (its Misc > Settings screen), then the app's pages
         {{I_GAME, nullptr, "Battle message speed", 0, nullptr},
          {I_GAME, nullptr, "Music volume", 1, nullptr},
          {I_GAME, nullptr, "Sound effects volume", 2, nullptr},
          {I_PAGE, nullptr, "Gameplay", P_GAMEPLAY, nullptr},
          {I_PAGE, nullptr, "Controls", P_CONTROLS, nullptr},
          {I_PAGE, nullptr, "Sound and vibration", P_SOUND, nullptr},
          {I_PAGE, nullptr, "Camera", P_CAMERA, nullptr},
          {I_SCREEN, nullptr, "Display", S_DISPLAY, nullptr},  // (window.cpp: the PC's alone)
          {I_PAGE, nullptr, "Picture", P_PICTURE, nullptr},
          {I_PAGE, nullptr, "Cheats", P_CHEATS, nullptr},
          {I_SCREEN, nullptr, "Monster book", S_BOOK, nullptr},
          {I_SCREEN, nullptr, "RetroAchievements", S_RA, nullptr},
          {I_PAGE, nullptr, "General", P_GENERAL, nullptr},
          {I_SCREEN, nullptr, "Exit game", S_EXIT, nullptr}}},  // (the PC's alone)
        {"Gameplay",
         {{I_ROW, "textSpeed"}, {I_ROW, "messageText"}, {I_ROW, "encounters"}, {I_ROW, "expMult"}, {I_ROW, "goldMult"},
          {I_ROW, "healOnLevel"}, {I_ROW, "alwaysDrops"}, {I_ROW, "equipSort"}, {I_ROW, "talkMark"},
          {I_ROW, "turnOrder"}, {I_ROW, "battleParty"}, {I_ROW, "battleSpeed"}}},
        {"Controls",
         {{I_SCREEN, nullptr, "Keyboard keys", S_KEYS, nullptr},
          {I_SCREEN, nullptr, "Controller buttons", S_PAD, nullptr},
          {I_ROW, "ffMode"},
          {I_ROW, "runMode"},
          {I_ROW, "runSpeed"}}},
        {"Sound and vibration",
         {{I_ROW, "haptics"},
          {I_ROW, "music"},
          {I_ROW, "effects"},
          {I_ROW, "fastMusic"},
          {I_ROW, "muteBackground"}}},  // (settings.cpp: the PC's alone)
        {"Camera",
         {{I_ROW, "zoom"}, {I_ROW, "tilt"}, {I_ROW, "smoothTurn"}, {I_ROW, "freeTurn"}}},
        {"Picture",
         {{I_ROW, "dof"}, {I_ROW, "water"}, {I_ROW, "waterReflections"}, {I_ROW, "hdLighting"}}},
        {"Cheats",
         {{I_SCREEN, nullptr, "Give items", S_GIVE, nullptr},
          {I_SCREEN, nullptr, "Travel", S_TRAVEL, nullptr},
          {I_SCREEN, nullptr, "Rename the hero", S_RENAME, nullptr},
          {I_ROW, "infiniteHp"},
          {I_ROW, "infiniteMp"},
          {I_ROW, "infiniteGold"},
          {I_ROW, "infiniteTokens"},
          {I_ROW, "throughWalls"},
          {I_ACTION, nullptr, "Full heal now", 1, "The party will be healed"},
          {I_ACTION, nullptr, "EXP to the next level", 2, "Done: the party levels up after the next battle"},
          {I_PAGE, nullptr, "Battle cheats", P_BATTLE_CHEATS, nullptr},
          {I_PAGE, nullptr, "Time of day", P_TIME, nullptr}}},
        {"Battle cheats", {{I_ROW, "weakMonsters"}, {I_ROW, "alwaysFlee"}, {I_ROW, "alwaysDrop"}, {I_ROW, "alwaysJoin"},
                           {I_ROW, "alwaysFirst"}}},
        {"Time of day",
         {{I_ACTION, nullptr, "Morning", 3, "It will be morning"},
          {I_ACTION, nullptr, "Day", 4, "It will be day"},
          {I_ACTION, nullptr, "Evening", 5, "It will be evening"},
          {I_ACTION, nullptr, "Night", 6, "It will be night"}}},
        {"General",  // (pc/host/general.cpp)
         {{I_GENERAL, nullptr, "Export your save", G_EXPORT, nullptr},
          {I_GENERAL, nullptr, "Open the data folder (save, log)", G_FOLDER, nullptr},
          {I_GENERAL, nullptr, "Copy a bug report", G_REPORT, nullptr},
          {I_GENERAL, nullptr, "Run the setup again (import a save, ROM)", G_SETUP, nullptr},
          {I_SCREEN, nullptr, "Check for updates", S_UPDATE, nullptr},
          {I_ROW, "gameInfo"}}},
    };
    return p;
}

int row_of(const char* key) {
    for (int r = 0; r < pcsettings::count(); r++)
        if (strcmp(pcsettings::key(r), key) == 0) return r;
    return -1;
}

std::wstring choice_text(const Item& it) {
    int r = row_of(it.key);
    return r < 0 ? L"?" : W(pcsettings::choice_label(r, pcsettings::index(it.key)));
}

// a message of the game's (its Settings screen's labels), or the fallback
std::wstring game_text(int msg, const wchar_t* fallback) {
    char buf[256];
    if (!PC_GameText(msg, buf, sizeof(buf)) || strncmp(buf, "E:", 2) == 0) return fallback;
    std::wstring t = strip_breaks(W(buf));
    return t.empty() ? fallback : t;
}

// the game's three rows: the ends of their scales, in its words
// (TownMenuScreens' settings screen: 0xe00001b3-ba)
const int kGameLow[3] = {static_cast<int>(0xe00001b7), static_cast<int>(0xe00001b9), static_cast<int>(0xe00001b9)};
const int kGameHigh[3] = {static_cast<int>(0xe00001b8), static_cast<int>(0xe00001ba), static_cast<int>(0xe00001ba)};

std::wstring item_title(const Item& it) {
    if (it.title) return W(it.title);
    int r = it.key ? row_of(it.key) : -1;
    return r < 0 ? L"?" : W(pcsettings::label(r));
}

void close_all() {
    for (auto& s : g_stack) s->closed = true;
}

std::unique_ptr<Screen> make(ScreenId id);

// a row's value at the right: "< value >" with the change marks
void draw_choice(Ui& ui, const std::wstring& v, float xr, float y, bool chosen) {
    float cy = y + ui.font.cellH / 2.0f;
    uint32_t mark = chosen ? DqStyle::GOLD : DqStyle::DIM;
    ui.arrow(xr - 4, cy, true, mark);
    float vw = ui.width(v);
    ui.say(v, xr - 10 - vw, y, DqStyle::TEXT);
    ui.arrow(xr - 10 - vw - 10, cy, false, mark);
}

struct Settings : Screen {
    int page = P_MAIN, selected = 0, mainSelected = 0, cheatsSelected = 0;
    RowList list;
    std::vector<Item> main;  // the main page: the game's three rows only with an adventure loaded (its log keeps them)

    Settings() {
        bool loaded = !play::hero_name().empty();
        for (const Item& it : pages()[P_MAIN].items)
            if (it.kind != I_GAME || loaded) main.push_back(it);
    }

    const std::vector<Item>& items() { return page == P_MAIN ? main : pages()[page].items; }

    void open(int p, int at) {
        page = p;
        selected = at;
        list.first = 0;
    }

    void draw(Ui& ui) override {
        float x, y, rw, rh;
        ui.page(W(pages()[page].title),
                hint(),
                items().size() * (ui.lh + 2.0f), x, y, rw, rh);
        if (page == P_MAIN) {  // the version (version.h), top right
            const std::wstring v = L"Version " + W(DQV_VERSION_TEXT);
            const float m = 8, vw = ui.width(v) + 28;
            ui.window(ui.W - m - vw, m, vw, ui.lh + 10.0f);
            ui.say(v, ui.W - m - vw + 14, m + 6, DqStyle::DIM);
        }
        const auto& it = items();
        list.draw(ui, x, y, rw, rh, static_cast<int>(it.size()), selected, static_cast<float>(ui.lh + 2),
                  [&](int i, float top) {
                      const Item& m = it[i];
                      bool on = i == selected;
                      float ty = top + 2, xl = x + 14, xr = x + rw - 8;
                      if (on) ui.pointer(xl - 3, ty + ui.font.cellH / 2.0f);
                      ui.say(item_title(m), xl, ty, on ? DqStyle::GOLD : DqStyle::TEXT);
                      if (m.kind == I_ROW) {
                          draw_choice(ui, choice_text(m), xr, ty, on);
                      } else if (m.kind == I_GAME) {  // low end, the five steps, high end (the game's screen)
                          std::wstring lo = game_text(kGameLow[m.target], L""), hi = game_text(kGameHigh[m.target], L"");
                          float hx = xr - ui.width(hi);
                          ui.say(hi, hx, ty, DqStyle::DIM);
                          ui.steps(hx - 6, ty + ui.font.cellH / 2.0f, PC_GameOption(m.target, -1), on, m.target != 0);
                          ui.sayRight(lo, hx - 6 - 53 - 6, ty, DqStyle::DIM);
                      } else if (m.kind != I_ACTION && m.kind != I_GENERAL) {  // (those: the hint says what A does)
                          ui.arrow(xr - 4, ty + ui.font.cellH / 2.0f, true, on ? DqStyle::GOLD : DqStyle::DIM);
                      }
                      // the game's three rows apart from the app's pages
                      if (page == P_MAIN && i == 2 && it[i].kind == I_GAME) DqStyle::divider(*ui.c, ui.R(x - 6, top, rw + 12, ui.lh + 6), ui.k, ui.lh - 1);
                  });
    }

    // what the chosen row does
    std::wstring hint() {
        const ItemKind kind = items()[selected].kind;
        return std::wstring(L"Up/Down: choose   ") +
               (kind == I_ROW || kind == I_GAME ? L"Left/Right: change" : kind == I_PAGE || kind == I_SCREEN ? L"{A}: open" : L"{A}: do it") +
               (page == P_MAIN ? L"   {B}: back to the game" : L"   {B}: back");
    }

    void change(int i, int step) {
        const Item& m = items()[i];
        switch (m.kind) {
        case I_PAGE:
            if (step > 0) {
                if (page == P_MAIN)
                    mainSelected = selected;
                else
                    cheatsSelected = selected;
                open(m.target, 0);
            }
            break;
        case I_SCREEN:
            if (step > 0) opens.push_back(make(static_cast<ScreenId>(m.target)));
            break;
        case I_ACTION:
            if (step > 0) {
                play::action(m.target);
                toast(m.done);
            }
            break;
        case I_GENERAL:
            if (step > 0) {
                std::string note = m.target == G_EXPORT   ? pcgeneral::export_save()
                                   : m.target == G_FOLDER ? pcgeneral::open_folder()
                                   : m.target == G_REPORT ? pcgeneral::copy_report()
                                                          : pcgeneral::setup_again();
                if (!note.empty()) toast(note);
            }
            break;
        case I_GAME: {  // (0-4, no wrap, as the game's screen)
            int v = PC_GameOption(m.target, -1) + step;
            if (v >= 0 && v <= 4) PC_GameOption(m.target, v);
            break;
        }
        case I_ROW: {
            int r = row_of(m.key);
            if (r < 0) break;
            int n = pcsettings::choices(r), k = (pcsettings::index(m.key) + step + n) % n;
            pcsettings::set_index(m.key, k);
            pcapply::settings();
            break;
        }
        }
    }

    void nav(Nav n) override {
        int count = static_cast<int>(items().size());
        switch (n) {
        case UP:
            selected = (selected + count - 1) % count;  // (the game's menus wrap)
            break;
        case DOWN:
            selected = (selected + 1) % count;
            break;
        case LEFT:
            change(selected, -1);
            break;
        case RIGHT:
            change(selected, 1);
            break;
        case ACCEPT:
            if (items()[selected].kind == I_GAME) break;  // (left and right change these)
            change(selected, 1);
            break;
        case BACK:
            if (page == P_BATTLE_CHEATS || page == P_TIME)
                open(P_CHEATS, cheatsSelected);
            else if (page != P_MAIN)
                open(P_MAIN, mainSelected);
            else
                closed = true;
            break;
        }
    }

    void click(float x, float y) override {
        int i = list.at(x, y);
        if (i < 0) return;
        selected = i;
        change(selected, 1);
    }
    void wheel(int d) override { nav(d > 0 ? UP : DOWN); }
};

// ----------------------------------------------------------------- updates
// A newer release offered, downloaded and installed (update.cpp)
struct Update : Screen {
    int selected = 0;
    pcupdate::State last = pcupdate::IDLE;
    RowList list;

    explicit Update(bool ask) {
        if (ask && pcupdate::enabled()) pcupdate::check();
    }

    static const wchar_t* yes(pcupdate::State s) {
        switch (s) {
        case pcupdate::AVAILABLE: return L"Download it";
        case pcupdate::DOWNLOAD_FAILED: return L"Try again";
        case pcupdate::READY: return L"Install it now (the game starts again)";
        default: return nullptr;
        }
    }
    static const wchar_t* no(pcupdate::State s) {
        return s == pcupdate::DOWNLOADING ? L"Cancel" : yes(s) ? L"Later" : L"Back";
    }

    void draw(Ui& ui) override {
        const pcupdate::Info i = pcupdate::info();
        if (i.state != last) selected = 0, last = i.state;
        float x, y, rw, rh;
        // (as tall as what it says: the notes of a new version, else a line or a few)
        const bool notes = i.state == pcupdate::AVAILABLE, more = i.state == pcupdate::READY || i.state == pcupdate::DOWNLOAD_FAILED;
        ui.page(L"Updates", yes(i.state) ? L"Up/Down: choose   {A}: select   {B}: back" : L"{A} or {B}: back",
                (notes ? 15.0f : more ? 8.0f : 3.5f) * ui.lh, x, y, rw, rh);
        const float tx = x + 14, tw = rw - 28;
        float ty = y + 2;
        auto say = [&](const std::string& s, uint32_t color) { ty += ui.wrap(W(s), tx, ty, tw, color) * ui.lh; };
        const std::string have = "You have version " DQV_VERSION ".";
        if (!pcupdate::enabled()) {
            say("This is a test build: it does not update itself.", DqStyle::TEXT);
        } else {
            switch (i.state) {
            case pcupdate::IDLE:
            case pcupdate::CHECKING:
                say("Looking for a newer version...", DqStyle::TEXT);
                break;
            case pcupdate::UP_TO_DATE:
                say("You have the latest version (" DQV_VERSION ").", DqStyle::TEXT);
                break;
            case pcupdate::CHECK_FAILED:
                say("Could not look for updates. Is this PC online?", DqStyle::TEXT);
                break;
            case pcupdate::AVAILABLE:
                say("Version " + i.version + " is out. " + have, DqStyle::GOLD);
                for (const std::string& l : split(i.notes, '\n'))
                    if (ty < y + rh - 4 * ui.lh) say(l, DqStyle::TEXT);
                break;
            case pcupdate::DOWNLOADING: {
                const int pc = i.total ? static_cast<int>(i.got * 100 / i.total) : 0;
                say("Downloading version " + i.version + ": " + std::to_string(pc) + "%", DqStyle::TEXT);
                break;
            }
            case pcupdate::DOWNLOAD_FAILED:
                say(i.error, DqStyle::TEXT);
                say("Nothing was changed.", DqStyle::TEXT);
                break;
            case pcupdate::READY:
                say("Version " + i.version + " is ready to install.", DqStyle::GOLD);
                say("Your saves and settings are kept. Anything since your last save in the game is lost, so save first.",
                    DqStyle::TEXT);
                break;
            }
        }
        const float rowH = ui.lh + 2.0f;
        const int n = yes(i.state) ? 2 : 1;
        list.draw(ui, x, y + rh - n * rowH, rw, n * rowH, n, selected, rowH, [&](int r, float top) {
            const bool on = r == selected;
            if (on) ui.pointer(tx - 3, top + 2 + ui.font.cellH / 2.0f);
            ui.say(r < n - 1 ? yes(i.state) : no(i.state), tx, top + 2, on ? DqStyle::GOLD : DqStyle::TEXT);
        });
    }

    void nav(Nav n) override {
        const pcupdate::State s = pcupdate::info().state;
        const bool two = yes(s) != nullptr;
        if (n == UP || n == DOWN) {
            if (two) selected = 1 - selected;
        } else if (n == ACCEPT && two && selected == 0) {
            if (s != last) return;  // (the words changed since they were drawn)
            if (s == pcupdate::READY) pcupdate::install();
            pcupdate::download();
        } else if (n == ACCEPT || n == BACK) {
            if (s == pcupdate::DOWNLOADING) {
                pcupdate::cancel();
                return;
            }
            if (n == ACCEPT && s == pcupdate::AVAILABLE) pcupdate::skip();
            closed = true;
        }
    }

    void click(float x, float y) override {
        int i = list.at(x, y);
        if (i < 0) return;
        selected = i;
        nav(ACCEPT);
    }
};

// ----------------------------------------------------------------- display
// How the game is shown (the PC's: window.cpp): the choices made first, then
// shown all at once by "Apply"
std::wstring size_text(const pcvideo::Size& s) { return std::to_wstring(s.w) + L" x " + std::to_wstring(s.h); }

// After a change to exclusive full screen: kept only when the player says so (a
// screen that shows nothing goes back by itself)
struct KeepDisplay : Screen {
    pcvideo::Display before, now;
    int selected = 0;
    u64 until = now_ms() + 15000;
    RowList list;
    explicit KeepDisplay(const pcvideo::Display& b) : before(b), now(pcvideo::display()) {}

    void draw(Ui& ui) override {
        float x, y, rw, rh;
        ui.page(L"Display", L"Up/Down: choose   {A}: select   {B}: go back", 5.5f * ui.lh, x, y, rw, rh);
        const u64 t = now_ms();
        const int left = until > t ? static_cast<int>((until - t + 999) / 1000) : 0;
        ui.say(L"Keep this display setting?", x + 14, y + 2, DqStyle::GOLD);
        ui.say(L"It goes back by itself in " + std::to_wstring(left) + (left == 1 ? L" second." : L" seconds."), x + 14, y + 2 + ui.lh,
               DqStyle::TEXT);
        const float rowH = ui.lh + 2.0f;
        list.draw(ui, x, y + rh - 2 * rowH, rw, 2 * rowH, 2, selected, rowH, [&](int i, float top) {
            const bool on = i == selected;
            if (on) ui.pointer(x + 11, top + 2 + ui.font.cellH / 2.0f);
            ui.say(i == 0 ? L"Keep it" : L"Go back", x + 14, top + 2, on ? DqStyle::GOLD : DqStyle::TEXT);
        });
    }
    void back() {
        pcvideo::set_display(before);
        closed = true;
    }
    void nav(Nav n) override {
        if (n == UP || n == DOWN) selected = 1 - selected;
        if (n == BACK || (n == ACCEPT && selected == 1)) {
            back();
        } else if (n == ACCEPT) {
            pcvideo::keep_display();
            closed = true;
        }
    }
    void click(float x, float y) override {
        const int i = list.at(x, y);
        if (i < 0) return;
        selected = i;
        nav(ACCEPT);
    }
    void tick() override {
        if (!(pcvideo::display() == now)) closed = true;  // (F11 meanwhile)
        else if (now_ms() >= until) back();
    }
};

// Out of the game, the way the window's close button goes
struct ExitGame : Screen {
    int selected = 0;
    RowList list;

    void draw(Ui& ui) override {
        float x, y, rw, rh;
        ui.page(L"Exit game", L"Up/Down: choose   {A}: select   {B}: back", 5.5f * ui.lh, x, y, rw, rh);
        ui.say(L"Exit the game?", x + 14, y + 2, DqStyle::GOLD);
        ui.wrap(L"Anything since your last save in the game is lost.", x + 14, y + 2 + ui.lh, rw - 24, DqStyle::TEXT);
        const float rowH = ui.lh + 2.0f;
        list.draw(ui, x, y + rh - 2 * rowH, rw, 2 * rowH, 2, selected, rowH, [&](int i, float top) {
            const bool on = i == selected;
            if (on) ui.pointer(x + 11, top + 2 + ui.font.cellH / 2.0f);
            ui.say(i == 0 ? L"Keep playing" : L"Exit game", x + 14, top + 2, on ? DqStyle::GOLD : DqStyle::TEXT);
        });
    }
    void nav(Nav n) override {
        if (n == UP || n == DOWN) selected = 1 - selected;
        if (n == BACK || (n == ACCEPT && selected == 0)) closed = true;
        else if (n == ACCEPT) pcvideo::close();
    }
    void click(float x, float y) override {
        const int i = list.at(x, y);
        if (i < 0) return;
        selected = i;
        nav(ACCEPT);
    }
};

struct DisplayPage : Screen {
    enum Row { R_MODE, R_SIZE, R_SCREEN, R_VSYNC, R_APPLY };
    pcvideo::Display is, want;  // as it is, as chosen here
    std::vector<std::wstring> screens = pcvideo::screen_names();
    std::vector<pcvideo::Size> sizes;
    std::vector<Row> rows;
    int selected = 0;
    RowList list;

    DisplayPage() {
        start();
        rows = {R_MODE, R_SIZE};
        if (screens.size() > 1) rows.push_back(R_SCREEN);
        rows.push_back(R_VSYNC);
        rows.push_back(R_APPLY);
    }
    void start() {
        is = want = pcvideo::display();
        offer();
    }
    // the sizes for the mode and the screen chosen, and the one chosen among them
    pcvideo::Size& size() { return want.mode == pcvideo::EXCLUSIVE ? want.full : want.window; }
    void offer() {
        sizes = pcvideo::sizes(want.mode, want.screen);
        if (want.mode == pcvideo::BORDERLESS) return;
        pcvideo::Size& s = size();
        if (want.mode == pcvideo::EXCLUSIVE && std::find(sizes.begin(), sizes.end(), s) == sizes.end()) {
            s = pcvideo::desktop_size(want.screen);
            if (std::find(sizes.begin(), sizes.end(), s) == sizes.end()) s = sizes.back();
        }
        if (want.mode == pcvideo::WINDOWED && std::find(sizes.begin(), sizes.end(), s) == sizes.end()) {  // (as the player dragged it)
            auto at = std::find_if(sizes.begin(), sizes.end(), [&](const pcvideo::Size& z) { return z.w > s.w || (z.w == s.w && z.h > s.h); });
            sizes.insert(at, s);
        }
    }
    bool changed() {
        pcvideo::Display a = want, b = is;
        if (a.mode != pcvideo::EXCLUSIVE) a.full = b.full;  // (the other mode's size changes nothing now)
        if (b.mode == pcvideo::EXCLUSIVE && b.full.w <= 0) b.full = pcvideo::desktop_size(b.screen);
        return !(a == b);
    }

    std::wstring value(Row r) {
        switch (r) {
        case R_MODE:
            return want.mode == pcvideo::WINDOWED ? L"Window" : want.mode == pcvideo::BORDERLESS ? L"Borderless full screen" : L"Exclusive full screen";
        case R_SIZE:
            if (want.mode == pcvideo::WINDOWED && want.maximized) return L"Maximized";
            if (want.mode == pcvideo::BORDERLESS) return size_text(sizes[0]) + L" (the desktop's)";
            return size_text(size()) +
                   (want.mode == pcvideo::EXCLUSIVE && size() == pcvideo::desktop_size(want.screen) ? L" (the desktop's)" : L"");
        case R_SCREEN:
            for (size_t i = 0; i < screens.size(); i++)
                if (screens[i] == want.screen) return std::to_wstring(i + 1) + (i == 0 ? L" (main)" : L"");
            return L"1 (main)";
        case R_VSYNC:
            return want.vsync ? L"On" : L"Off";
        default:
            return L"";
        }
    }
    const wchar_t* note(Row r) {
        switch (r) {
        case R_MODE:
            return want.mode == pcvideo::WINDOWED ? L"A window to move and resize. F11 or Alt+Enter: to full screen and back."
                   : want.mode == pcvideo::BORDERLESS
                       ? L"Fills the screen, and changes to other programs at once. F11 or Alt+Enter: to a window and back."
                       : L"Takes the screen over, at a resolution of its own. Alt+Tab puts the game away. F11 or Alt+Enter: to a window and back.";
        case R_SIZE:
            return want.mode == pcvideo::WINDOWED ? L"The size of the picture in the window."
                   : want.mode == pcvideo::BORDERLESS ? L"Always the desktop's. For another one choose Exclusive full screen."
                                                      : L"The screen's resolution while you play.";
        case R_SCREEN:
            return L"The screen the game is shown on.";
        case R_VSYNC:
            return L"No torn picture when things move fast; the buttons answer a little later.";
        default:
            return changed() ? L"Shows the game as chosen above." : L"This is how the game is shown now.";
        }
    }

    void draw(Ui& ui) override {
        float x, y, rw, rh;
        const float rowH = ui.lh + 2.0f, content = rows.size() * rowH;
        const Row on_row = rows[selected];
        ui.page(L"Display",
                on_row == R_APPLY ? L"Up/Down: choose   {A}: apply   {B}: back" : L"Up/Down: choose   Left/Right: change   {B}: back",
                content + 3 * ui.lh + 8, x, y, rw, rh);
        list.draw(ui, x, y, rw, content, static_cast<int>(rows.size()), selected, rowH, [&](int i, float top) {
            const bool on = i == selected;
            const float ty = top + 2, xl = x + 14, xr = x + rw - 8;
            if (on) ui.pointer(xl - 3, ty + ui.font.cellH / 2.0f);
            static const wchar_t* const kTitles[] = {L"Display mode", L"Resolution", L"Screen", L"V-sync", L"Apply"};
            const bool idle = rows[i] == R_APPLY && !changed();
            ui.say(kTitles[rows[i]], xl, ty, on ? DqStyle::GOLD : idle ? DqStyle::DIM : DqStyle::TEXT);
            if (rows[i] == R_SIZE && want.mode == pcvideo::BORDERLESS) ui.sayRight(value(R_SIZE), xr, ty, DqStyle::DIM);
            else if (rows[i] != R_APPLY) draw_choice(ui, value(rows[i]), xr, ty, on);
        });
        ui.wrap(note(on_row), x + 14, y + content + 6, rw - 24, DqStyle::DIM);
    }

    void change(int step) {
        switch (rows[selected]) {
        case R_MODE:
            want.mode = (want.mode + step + 3) % 3;
            offer();
            break;
        case R_SIZE: {
            if (want.mode == pcvideo::BORDERLESS) break;
            const int n = static_cast<int>(sizes.size());
            const int at = static_cast<int>(std::find(sizes.begin(), sizes.end(), size()) - sizes.begin());
            if (want.mode == pcvideo::WINDOWED && want.maximized) want.maximized = false;  // (first its size unmaximized)
            else size() = sizes[(at + step + n) % n];
            break;
        }
        case R_SCREEN: {
            const int n = static_cast<int>(screens.size());
            const int at = static_cast<int>(std::find(screens.begin(), screens.end(), want.screen) - screens.begin());
            want.screen = screens[((at < n ? at : 0) + step + n) % n];
            offer();
            break;
        }
        case R_VSYNC:
            want.vsync = !want.vsync;
            break;
        case R_APPLY:
            break;
        }
    }
    void apply() {
        if (!changed()) return;
        const pcvideo::Display before = is;
        if (!pcvideo::set_display(want)) {
            toast("The screen refused this resolution: nothing was changed");
            start();
            return;
        }
        if (want.mode == pcvideo::EXCLUSIVE) opens.push_back(std::unique_ptr<Screen>(new KeepDisplay(before)));
        else pcvideo::keep_display();
        start();
    }
    void nav(Nav n) override {
        const int count = static_cast<int>(rows.size());
        switch (n) {
        case UP:
            selected = (selected + count - 1) % count;
            break;
        case DOWN:
            selected = (selected + 1) % count;
            break;
        case LEFT:
            change(-1);
            break;
        case RIGHT:
            change(1);
            break;
        case ACCEPT:
            if (rows[selected] == R_APPLY) apply();
            else change(1);
            break;
        case BACK:
            closed = true;
            break;
        }
    }
    void click(float x, float y) override {
        const int i = list.at(x, y);
        if (i < 0) return;
        selected = i;
        nav(ACCEPT);
    }
    void wheel(int d) override { nav(d > 0 ? UP : DOWN); }
    void tick() override {  // (F11, or the window dragged, or a new setting not kept)
        if (!(pcvideo::display() == is)) start();
    }
};

// ------------------------------------------------- keys and controller buttons
// (the PC's: input.cpp's bindings, Settings > Controls)
struct Bindings : Screen {
    bool pad;
    int selected = 0, capture = -1;
    u64 captureUntil = 0;
    u32 padBefore = 0;
    RowList list;
    explicit Bindings(bool p) : pad(p) {}

    std::wstring bound(int a) {
        std::string n = pad ? pcinput::pad_text(a) : pcinput::key_text(a);
        return n.empty() ? L"None" : W(n);
    }

    void draw(Ui& ui) override {
        float x, y, rw, rh;
        ui.page(pad ? L"Controller buttons" : L"Keyboard keys",
                capture < 0 ? std::wstring(L"Up/Down: choose   {A}: change   {B}: back")
                            : (pad ? L"Press the new button (the same one keeps it)   Esc: cancel   Delete: none   "
                                   : L"Press the new key   Esc or a controller's button: cancel   Delete: none   ") +
                                  (L"Cancels in " + std::to_wstring((captureUntil - std::min(captureUntil, now_ms())) / 1000 + 1)),
                pcinput::actions() * (ui.lh + 1.0f), x, y, rw, rh);
        list.draw(ui, x, y, rw, rh, pcinput::actions(), selected, static_cast<float>(ui.lh + 1), [&](int i, float top) {
            bool on = i == selected;
            float ty = top + 1, xl = x + 14, xr = x + rw - 8;
            if (on) ui.pointer(xl - 3, ty + ui.font.cellH / 2.0f);
            ui.say(W(pcinput::action_label(i)), xl, ty, on ? DqStyle::GOLD : DqStyle::TEXT);
            bool waiting = i == capture && (now_ms() / 400) % 2 == 0;
            ui.sayRight(i == capture ? (waiting ? (pad ? L"Press a button" : L"Press a key") : L"") : bound(i), xr, ty,
                        i == capture ? DqStyle::GOLD : DqStyle::TEXT);
        });
    }

    void nav(Nav n) override {
        if (capture >= 0) return;  // (a key or button is being waited for)
        int count = pcinput::actions();
        switch (n) {
        case UP:
            selected = (selected + count - 1) % count;
            break;
        case DOWN:
            selected = (selected + 1) % count;
            break;
        case ACCEPT:
        case RIGHT:
            capture = selected;
            captureUntil = now_ms() + 6000;
            padBefore = pcinput::pad_raw();
            break;
        case BACK:
            closed = true;
            break;
        default:
            break;
        }
    }
    bool capturing() override { return capture >= 0; }  // (every key is the answer, none is a command)
    void key(int vk) override {
        if (capture < 0) return;
        if (vk == VK_ESCAPE) {
            capture = -1;
        } else if (vk == VK_DELETE) {
            if (pad)
                pcinput::bind_pad(capture, 0);
            else
                pcinput::bind_key(capture, 0);
            capture = -1;
        } else if (!pad && pcinput::key_bindable(vk)) {
            pcinput::bind_key(capture, vk);
            capture = -1;
        }
    }
    void tick() override {
        if (capture < 0) return;
        if (now_ms() > captureUntil) {
            capture = -1;
            return;
        }
        u32 raw = pcinput::pad_raw(), fresh = raw & ~padBefore;
        padBefore = raw;
        if (!pad) {  // (waiting for a key: a controller's button gives up)
            if (fresh) capture = -1;
            return;
        }
        if (fresh) {
            u32 bit = fresh & (~fresh + 1);  // the lowest new one
            pcinput::bind_pad(capture, static_cast<int>(bit));
            capture = -1;
        }
    }
    void click(float x, float y) override {
        if (capture >= 0) return;
        int i = list.at(x, y);
        if (i < 0) return;
        selected = i;
        nav(ACCEPT);
    }
    void wheel(int d) override { nav(d > 0 ? UP : DOWN); }
};

// a one-line text field (a window with the text and a blinking mark)
void draw_field(Ui& ui, float x, float y, float rw, const std::wstring& text, const wchar_t* hint, bool focused,
                bool secret, RectF* out = nullptr) {
    RectF r = ui.window(x, y, rw, ui.lh + 10, focused ? SEL_FILL : FIELD_FILL);
    if (out) *out = r;
    std::wstring shown = secret ? std::wstring(text.size(), L'*') : text;
    bool caret = focused && (now_ms() / 500) % 2 == 0;
    if (shown.empty() && !focused)
        ui.say(hint, x + 10, y + 6, DqStyle::DIM);
    else
        ui.fit(shown + (caret ? L"_" : L""), x + 10, y + 6, x + rw - 8, DqStyle::TEXT);
}

// a button: a window with its label, the pointer when it is the focus
struct Button {
    std::wstring label;
    RectF r;
};
float draw_button(Ui& ui, Button& b, float x, float y, bool focused) {
    float bw = ui.width(b.label) + 30;
    b.r = ui.window(x, y, bw, ui.lh + 10, focused ? SEL_FILL : DqStyle::FILL_SEE);
    if (focused) ui.pointer(x + 10, y + 6 + ui.font.cellH / 2.0f);
    ui.say(b.label, x + 16, y + 6, focused ? DqStyle::GOLD : DqStyle::TEXT);
    return bw;
}

// ------------------------------------------------------------- Give items
struct GiveItems : Screen {
    static constexpr int COUNTS[6] = {1, 5, 10, 25, 50, 99};
    std::vector<int> all;
    std::vector<std::wstring> names;
    std::vector<int> shown;
    std::wstring search;
    int selected = 0, count = 0;
    RowList list;
    RectF countBox;

    GiveItems() {
        for (const std::string& line : split(party::items(), '\n')) {
            std::vector<std::string> f = split(line, '\t');
            if (f.size() < 2) continue;
            std::wstring n = strip_breaks(W(f[1]));
            if (n.empty()) continue;
            all.push_back(atoi(f[0].c_str()));
            names.push_back(DqStyle::title(n));
        }
        filter();
    }
    void filter() {
        std::wstring q = search;
        std::transform(q.begin(), q.end(), q.begin(), ::towlower);
        shown.clear();
        for (size_t i = 0; i < all.size(); i++) {
            std::wstring n = names[i];
            std::transform(n.begin(), n.end(), n.begin(), ::towlower);
            if (q.empty() || n.find(q) != std::wstring::npos) shown.push_back(static_cast<int>(i));
        }
        selected = 0;
        list.first = 0;
    }
    void draw(Ui& ui) override {
        float x, y, rw, rh;
        ui.page(L"Give items", L"Type: search   Up/Down: choose   Left/Right: how many   {A}: give   {B}: back", 9999, x, y,
                rw, rh);
        // the search field, the count at its right
        std::wstring cnt = L"How many  " + std::to_wstring(COUNTS[count]);
        float cw = ui.width(cnt) + 34;
        draw_field(ui, x + 2, y, rw - cw - 8, search, L"Search: type a name", true, false);
        countBox = ui.window(x + rw - cw, y, cw, ui.lh + 10, FIELD_FILL);
        ui.say(cnt, x + rw - cw + 10, y + 6, DqStyle::TEXT);
        ui.arrow(x + rw - 12, y + 6 + ui.font.cellH / 2.0f, true, DqStyle::DIM);
        y += ui.lh + 16;
        rh -= ui.lh + 16;
        if (shown.empty())
            ui.say(all.empty() ? L"The item names are still being read: play a moment, then come back."
                               : L"No item matches.",
                   x + 14, y + 2, DqStyle::DIM);
        list.draw(ui, x, y, rw, rh, static_cast<int>(shown.size()), selected, static_cast<float>(ui.lh + 2),
                  [&](int i, float top) {
                      bool on = i == selected;
                      if (on) ui.pointer(x + 11, top + 2 + ui.font.cellH / 2.0f);
                      ui.say(names[shown[i]], x + 14, top + 2, on ? DqStyle::GOLD : DqStyle::TEXT);
                  });
    }
    void give() {
        if (selected >= static_cast<int>(shown.size())) return;
        int i = shown[selected];
        party::give(all[i], COUNTS[count]);
        toast(U8(names[i] + (COUNTS[count] > 1 ? L" x" + std::to_wstring(COUNTS[count]) : L"") +
                 L": into the bag once you're free in the field"));
    }
    void nav(Nav n) override {
        int c = static_cast<int>(shown.size());
        switch (n) {
        case UP:
            if (c) selected = (selected + c - 1) % c;
            break;
        case DOWN:
            if (c) selected = (selected + 1) % c;
            break;
        case LEFT:
            count = (count + 5) % 6;
            break;
        case RIGHT:
            count = (count + 1) % 6;
            break;
        case ACCEPT:
            give();
            break;
        case BACK:
            closed = true;
            break;
        }
    }
    bool text() override { return true; }
    void typed(wchar_t c) override {
        if (c == 8) {
            if (!search.empty()) search.pop_back();
        } else if (c >= 32 && search.size() < 24) {
            search += c;
        } else {
            return;
        }
        filter();
    }
    void click(float x, float y) override {
        if (hit(countBox, x, y)) nav(RIGHT);
        int i = list.at(x, y);
        if (i < 0) return;
        selected = i;
        give();
    }
    void wheel(int d) override { nav(d > 0 ? UP : DOWN); }
};
constexpr int GiveItems::COUNTS[6];

// ------------------------------------------------------------------ Travel
struct Travel : Screen {
    std::vector<int> dests, shown;
    std::vector<std::wstring> names;
    std::vector<bool> visited;
    bool all = false;
    int selected = 0, asked = -1;  // asked: the unopened place to be confirmed
    RowList list;
    RectF modeBox;

    Travel() {
        for (const std::string& line : split(town::places(), '\n')) {
            std::vector<std::string> f = split(line, '\t');
            if (f.size() < 3 || f[0].empty()) continue;
            dests.push_back(atoi(f[0].c_str()));
            std::wstring n = strip_breaks(W(f[1]));
            names.push_back(n.empty() ? L"Place " + W(f[0]) : DqStyle::title(n));
            visited.push_back(f[2] == "1");
        }
        all = std::find(visited.begin(), visited.end(), true) == visited.end();
        filter();
    }
    void filter() {
        shown.clear();
        for (size_t i = 0; i < dests.size(); i++)
            if (all || visited[i]) shown.push_back(static_cast<int>(i));
        selected = list.first = 0;
    }
    void draw(Ui& ui) override {
        float x, y, rw, rh;
        ui.page(L"Travel", L"Up/Down: choose   Left/Right: opened or all   {A}: go   {B}: back", 9999, x, y, rw, rh);
        int lines = ui.wrap(L"Like the Zoom spell. Where the story holds you (a prison, an event), leaving can break "
                            L"the story: don't save afterwards if unsure.",
                            x + 8, y, rw - 16, DqStyle::DIM);
        y += lines * ui.lh + 4;
        rh -= lines * ui.lh + 4;
        std::wstring mode = all ? L"All places" : L"Places opened to Zoom";
        float mw = ui.width(L"Show  " + mode) + 40;
        modeBox = ui.window(x + 2, y, mw, ui.lh + 10, FIELD_FILL);
        float my = y + 6 + ui.font.cellH / 2.0f;
        ui.say(L"Show", x + 12, y + 6, DqStyle::DIM);
        ui.arrow(x + 12 + ui.width(L"Show  "), my, false, DqStyle::GOLD);
        ui.say(mode, x + 20 + ui.width(L"Show  "), y + 6, DqStyle::TEXT);
        ui.arrow(x + mw - 8, my, true, DqStyle::GOLD);
        y += ui.lh + 16;
        rh -= ui.lh + 16;
        if (shown.empty())
            ui.say(dests.empty() ? L"No places yet: play a moment in a town or on the world map, then come back."
                                 : L"No place is open to Zoom yet: Left/Right shows all.",
                   x + 14, y + 2, DqStyle::DIM);
        list.draw(ui, x, y, rw, rh, static_cast<int>(shown.size()), selected, static_cast<float>(ui.lh + 2),
                  [&](int i, float top) {
                      int n = shown[i];
                      bool on = i == selected;
                      if (on) ui.pointer(x + 11, top + 2 + ui.font.cellH / 2.0f);
                      ui.say(names[n], x + 14, top + 2, on ? DqStyle::GOLD : DqStyle::TEXT);
                      if (all && !visited[n]) ui.sayRight(L"not opened yet", x + rw - 8, top + 2, DqStyle::DIM);
                  });
    }
    void go() {
        if (selected >= static_cast<int>(shown.size())) return;
        int n = shown[selected];
        if (!visited[n] && asked != n) {  // the story has not opened it: asked first
            asked = n;
            toast(U8(names[n] + L" is not opened yet: the story may break. " + keys(L"{A}") + L" again: go anyway"));
            return;
        }
        town::travel(dests[n]);
        toast(U8(names[n] + L": off once you're free in the field"));
        closed = true;
    }
    void nav(Nav n) override {
        int c = static_cast<int>(shown.size());
        switch (n) {
        case UP:
            if (c) selected = (selected + c - 1) % c;
            asked = -1;
            break;
        case DOWN:
            if (c) selected = (selected + 1) % c;
            asked = -1;
            break;
        case LEFT:
        case RIGHT:
            all = !all;
            asked = -1;
            filter();
            break;
        case ACCEPT:
            go();
            break;
        case BACK:
            closed = true;
            break;
        }
    }
    void click(float x, float y) override {
        if (hit(modeBox, x, y)) nav(RIGHT);
        int i = list.at(x, y);
        if (i < 0) return;
        selected = i;
        go();
    }
    void wheel(int d) override { nav(d > 0 ? UP : DOWN); }
};

// ------------------------------------------------------------------ Rename
struct Rename : Screen {
    std::wstring now, name;
    Button save{L"Save"}, cancel{L"Cancel"};
    Rename() : now(W(play::hero_name())), name(now) {}
    static bool allowed(wchar_t c) {
        return (c >= L'A' && c <= L'Z') || (c >= L'a' && c <= L'z') || (c >= L'0' && c <= L'9') || c == L' ' ||
               c == L'-' || c == L'.' || c == L'\'';
    }
    void draw(Ui& ui) override {
        float x, y, rw, rh;
        ui.page(L"Rename the hero", L"Type the name   {A}: save   {B}: cancel", 3 * ui.lh + 42.0f, x, y, rw, rh);
        ui.say(now.empty() ? L"Load an adventure log first." : L"Now: " + now + L"   (8 characters at most)", x + 8, y,
               DqStyle::DIM);
        y += ui.lh + 6;
        draw_field(ui, x + 2, y, std::min(rw - 4, 200.0f), name, L"", !now.empty(), false);
        y += ui.lh + 18;
        float bw = draw_button(ui, save, x + 2, y, false);
        draw_button(ui, cancel, x + 2 + bw + 8, y, false);
    }
    void commit() {
        std::wstring n = name;
        while (!n.empty() && n.back() == L' ') n.pop_back();
        while (!n.empty() && n.front() == L' ') n.erase(n.begin());
        if (!n.empty() && !now.empty()) {
            play::rename(U8(n));
            toast(U8(L"The hero will be " + n));
        }
        closed = true;
    }
    void nav(Nav n) override {
        if (n == ACCEPT) commit();
        if (n == BACK) closed = true;
    }
    bool text() override { return true; }
    void typed(wchar_t c) override {
        if (now.empty()) return;
        if (c == 8) {
            if (!name.empty()) name.pop_back();
        } else if (allowed(c) && name.size() < 8) {
            name += c;
        }
    }
    void click(float x, float y) override {
        if (hit(save.r, x, y)) commit();
        if (hit(cancel.r, x, y)) closed = true;
    }
};

// -------------------------------------------------------- RetroAchievements
struct Achievements : Screen {
    std::wstring user, password;
    int focus = 0;  // 0 user name, 1 password, 2 the button
    Button login{L"Log in"}, logout{L"Log out"};
    RectF userBox, passBox;
    int state = 0;

    Achievements() : user(W(pcsettings::text("ra", "user", ""))) { focus = user.empty() ? 0 : 1; }

    std::vector<std::string> status() {
        std::vector<std::string> f = split(ra::status(), '\t');
        f.resize(5);
        return f;
    }
    void draw(Ui& ui) override {
        float x, y, rw, rh;
        std::vector<std::string> s = status();
        state = atoi(s[0].c_str());
        ui.page(L"RetroAchievements",
                state == 2 ? L"{A}: log out   {B}: back" : L"Type   Up/Down or Tab: next field   {A}: log in   {B}: back",
                6 * ui.lh + 38.0f, x, y, rw, rh);
        int lines = ui.wrap(L"Casual mode, with your retroachievements.org account. Your password is sent to "
                            L"RetroAchievements once; only the login token it gives back is kept.",
                            x + 8, y, rw - 16, DqStyle::DIM);
        y += lines * ui.lh + 8;
        std::wstring line = state == 2   ? L"Logged in as " + W(s[1]) + L"   " + W(s[3])
                            : state == 1 ? W(s[3])
                            : state == 3 ? L"Login failed: " + W(s[3])
                                         : L"Not logged in";
        ui.fit(line, x + 8, y, x + rw - 8, state == 3 ? DqStyle::RED : DqStyle::TEXT);
        y += ui.lh + 6;
        if (state == 2) {
            y += ui.wrap(W(s[4]), x + 8, y, rw - 16, DqStyle::GOLD) * ui.lh + 8;
            draw_button(ui, logout, x + 2, y, true);
        } else if (state != 1) {
            float fw = std::min(180.0f, (rw - 90) / 2);
            draw_field(ui, x + 2, y, fw, user, L"User name", focus == 0, false, &userBox);
            draw_field(ui, x + 2 + fw + 8, y, fw, password, L"Password", focus == 1, true, &passBox);
            draw_button(ui, login, x + 2 + 2 * (fw + 8), y, focus == 2);
        }
    }
    void do_login() {
        std::string u = U8(user), p = U8(password);
        while (!u.empty() && u.back() == ' ') u.pop_back();
        if (u.empty() || p.empty()) return;
        pcra::login(u, p);
        SecureZeroMemory(&password[0], password.size() * sizeof(wchar_t));
        password.clear();
        SecureZeroMemory(&p[0], p.size());
    }
    void nav(Nav n) override {
        switch (n) {
        case BACK:
            closed = true;
            break;
        case ACCEPT:
            if (state == 2)
                pcra::logout();
            else if (state != 1 && focus == 0)
                focus = 1;
            else if (state != 1)
                do_login();
            break;
        case UP:
            focus = (focus + 2) % 3;
            break;
        case DOWN:
            focus = (focus + 1) % 3;
            break;
        default:
            break;
        }
    }
    bool text() override { return state != 2; }
    void typed(wchar_t c) override {
        if (state == 2 || state == 1 || focus == 2) return;
        std::wstring& f = focus == 0 ? user : password;
        if (c == 8) {
            if (!f.empty()) f.pop_back();
        } else if (c >= 32 && f.size() < 64) {
            f += c;
        }
    }
    void key(int vk) override {
        if (vk == VK_TAB) focus = (focus + (GetKeyState(VK_SHIFT) < 0 ? 2 : 1)) % 3;
    }
    void click(float x, float y) override {
        if (state == 2 && hit(logout.r, x, y)) pcra::logout();
        if (state == 2 || state == 1) return;
        if (hit(userBox, x, y)) focus = 0;
        if (hit(passBox, x, y)) focus = 1;
        if (hit(login.r, x, y)) do_login();
    }
};

// -------------------------------------------------------------------- Book
// BookView.java: the monster book in the game's look
struct Book : Screen {
    struct Row {
        std::wstring name, defeated, exp, gold, drop, resist;
        int entry;
    };
    std::vector<Row> rows;
    std::vector<std::pair<float, float>> spans;  // each row's top and bottom (list coordinates)
    int selected = 0, total = 0, defeated = 0, dropsFound = 0;
    float k = 3, scrollY = 0, maxScroll = 0, listH = 0, listTop = 0;
    RectF win, back, fightBox;
    GameFont& font = GameFont::shared();
    static constexpr int LABEL_W = 46;

    Book() {
        for (const std::string& line : split(party::bestiary(), '\n')) {
            std::vector<std::string> f = split(line, '\t');
            if (f.size() < 8) continue;
            total++;
            if (f[2] != "0") defeated++;
            if (f[3] != "0") dropsFound++;
            if (f[7] != "1") continue;
            std::wstring drop = f[6] == "?" ? L"???" : f[6].empty() ? L"None" : DqStyle::title(W(f[6]));
            rows.push_back({DqStyle::title(W(f[1])), W(f[2]), W(f[4]), W(f[5]), drop, f.size() > 8 ? W(f[8]) : L"",
                            atoi(f[0].c_str())});
        }
    }
    bool canFight() { return selected < static_cast<int>(rows.size()) && rows[selected].defeated != L"0"; }
    void fightSelected() {
        if (!canFight()) return;
        party::fight_again(rows[selected].entry);
        toast("The battle starts when you're free in the field");
        close_all();
    }
    void move(int d) {
        if (rows.empty()) return;
        selected = std::max(0, std::min(static_cast<int>(rows.size()) - 1, selected + d));
        if (selected < static_cast<int>(spans.size())) {
            const auto& s = spans[selected];
            if (s.first < scrollY) scrollY = s.first;
            if (s.second > scrollY + listH) scrollY = s.second - listH;
            scrollY = std::max(0.0f, std::min(maxScroll, scrollY));
        }
    }
    void fit(Canvas& c, const std::wstring& t, float x, float y, float xr) {
        if (x + font.width(t, k) <= xr) {
            font.draw(c, t, x, y, k);
            return;
        }
        int end = static_cast<int>(t.size());
        while (end > 1 && x + font.width(t, 0, end, k) + font.width(L"...", k) > xr) end--;
        font.draw(c, t.substr(0, end) + L"...", x, y, k);
    }
    // the resistances ("name:level,...") as lines of {label, families}: immune, strong, some
    std::vector<std::pair<std::wstring, std::wstring>> resistLines(const std::wstring& spec, float x, float xr) {
        static const wchar_t* LEVEL[4] = {L"", L"Some", L"Strong", L"Immune"};
        std::vector<std::pair<std::wstring, std::wstring>> out;
        if (spec.empty()) return out;
        std::vector<std::wstring> items;
        size_t p = 0;
        for (;;) {
            size_t q = spec.find(L',', p);
            items.push_back(spec.substr(p, q == std::wstring::npos ? std::wstring::npos : q - p));
            if (q == std::wstring::npos) break;
            p = q + 1;
        }
        float maxW = xr - x - LABEL_W * k;
        for (int level = 3; level >= 1; level--) {
            std::wstring line, label = LEVEL[level];
            for (const std::wstring& it : items) {
                size_t colon = it.rfind(L':');
                if (colon == std::wstring::npos || it.substr(colon + 1) != std::to_wstring(level)) continue;
                std::wstring name = it.substr(0, colon), next = line.empty() ? name : line + L", " + name;
                if (!line.empty() && font.width(next + L",", k) > maxW) {
                    out.push_back({label, line + L","});
                    label.clear();
                    line = name;
                } else {
                    line = next;
                }
            }
            if (!line.empty()) out.push_back({label, line});
        }
        return out;
    }
    void draw(Ui& ui) override {
        Canvas& c = *ui.c;
        float w = ui.w, h = ui.h;
        k = std::max(1.0f, std::floor(std::min(w / 300.0f, h / 260.0f)));  // PanelView.scale
        int lh = font.cellH + 2, row = 2 * lh + 3, Wd = static_cast<int>(w / k), Hd = static_cast<int>(h / k), m = 4;
        float ox = (w - Wd * k) / 2, oy = (h - Hd * k) / 2;
        Paint black;
        black.setColor(Color::BLACK);
        c.drawRect(0, 0, w, h, black);
        win.set(ox + m * k, oy + m * k, ox + (Wd - m) * k, oy + (Hd - m - 32) * k);
        back.set(ox + (Wd - m - 80) * k, oy + (Hd - m - 30) * k, ox + (Wd - m) * k, oy + (Hd - m) * k);
        fightBox.set(back.left - 134 * k, back.top, back.left - 4 * k, back.bottom);
        DqStyle::window(c, win, k, DqStyle::FILL);
        float x = win.left + 14 * k, y = win.top + 6 * k;
        float cGold = win.right - 12 * k, cExp = cGold - 48 * k, cDef = cExp - 46 * k;
        font.setColor(DqStyle::TEXT);
        font.draw(c, L"Monster book", x, y, k);
        font.setColor(DqStyle::DIM);
        font.drawRight(c,
                       std::to_wstring(rows.size()) + L" met  " + std::to_wstring(defeated) + L" beaten  " +
                           std::to_wstring(dropsFound) + L" drops  of " + std::to_wstring(total),
                       win.right - 8 * k, y, k);
        y += lh * k;
        font.draw(c, L"Defeated", cDef - font.width(L"Defeated", k), y, k);
        font.drawRight(c, L"EXP", cExp, y, k);
        font.drawRight(c, L"Gold", cGold, y, k);
        int div = static_cast<int>(std::lround((y - win.top) / k)) + lh;
        DqStyle::divider(c, win, k, div);
        float top = win.top + (div + 5) * k, bottom = win.bottom - 5 * k;
        float xl = x + 12 * k, xr = win.right - 10 * k;
        std::vector<std::vector<std::pair<std::wstring, std::wstring>>> resist;
        float all = 0;
        for (const Row& r : rows) {
            resist.push_back(resistLines(r.resist, xl, xr));
            all += (row + resist.back().size() * lh) * k;
        }
        maxScroll = std::max(0.0f, all - (bottom - top));
        scrollY = std::min(scrollY, maxScroll);
        listH = bottom - top;
        listTop = top;
        spans.clear();
        float at = 0;
        for (const auto& lines : resist) {
            float rh = (row + lines.size() * lh) * k;
            spans.push_back({at, at + rh});
            at += rh;
        }
        c.save();
        c.clipRect(win.left, top, win.right, bottom);
        y = top - scrollY;
        if (rows.empty()) {
            font.setColor(DqStyle::TEXT);
            font.draw(c, total == 0 ? L"The book is still being read." : L"No monsters met yet.", x, y, k);
        }
        for (size_t i = 0; i < rows.size(); i++) {
            const Row& r = rows[i];
            const auto& lines = resist[i];
            float rowH = (row + lines.size() * lh) * k;
            if (y + rowH >= top && y <= bottom) {
                if (static_cast<int>(i) == selected) DqStyle::pointer(c, x - 2 * k, y + font.cellH * k / 2, k);
                font.setColor(static_cast<int>(i) == selected ? DqStyle::GOLD : DqStyle::TEXT);
                fit(c, r.name, x, y, cDef - 24 * k);
                font.drawRight(c, r.defeated, cDef, y, k);
                font.drawRight(c, r.exp, cExp, y, k);
                font.drawRight(c, r.gold, cGold, y, k);
                float y2 = y + lh * k;
                font.setColor(DqStyle::DIM);
                float dx = font.draw(c, L"Drop", x + 12 * k, y2, k) + 6 * k;
                font.setColor(r.drop == L"???" ? DqStyle::DIM : DqStyle::TEXT);
                fit(c, r.drop, dx, y2, win.right - 10 * k);
                for (const auto& l : lines) {
                    y2 += lh * k;
                    font.setColor(DqStyle::DIM);
                    font.draw(c, l.first, xl, y2, k);
                    font.setColor(DqStyle::TEXT);
                    font.draw(c, l.second, xl + LABEL_W * k, y2, k);
                }
            }
            y += rowH;
        }
        c.restore();
        if (maxScroll > 0) {
            float track = bottom - top, bar = std::max(8 * k, track * track / (track + maxScroll));
            float by = top + (track - bar) * scrollY / maxScroll;
            DqStyle::gauge(c, win.right - 6 * k, by, k, bar, 1);
        }
        // the hint, as on the other pages, beside its two buttons
        const RectF hintBox(win.left, back.top, fightBox.left - 4 * k, back.bottom);
        DqStyle::window(c, hintBox, k, DqStyle::FILL_SEE);
        font.setColor(DqStyle::DIM);
        fit(c, L"Up/Down: choose   Left/Right: skip five", hintBox.left + 10 * k, hintBox.centerY() - font.cellH * k / 2,
            hintBox.right - 6 * k);
        DqStyle::window(c, fightBox, k, DqStyle::FILL_SEE);
        font.setColor(canFight() ? DqStyle::TEXT : DqStyle::DIM);
        std::wstring fl = canFight() ? L"Fight again  " + keys(L"{A}") : L"Not defeated yet";
        font.draw(c, fl, fightBox.centerX() - font.width(fl, k) / 2, fightBox.centerY() - font.cellH * k / 2, k);
        DqStyle::window(c, back, k, DqStyle::FILL_SEE);
        font.setColor(DqStyle::TEXT);
        const std::wstring bk = keys(L"{B}");
        float bw = font.width(L"Back", k), hw = font.width(bk, k);
        font.draw(c, L"Back", back.centerX() - (bw + hw + 8 * k) / 2, back.centerY() - font.cellH * k / 2, k);
        font.setColor(DqStyle::DIM);
        font.draw(c, bk, back.centerX() + (bw - hw + 8 * k) / 2, back.centerY() - font.cellH * k / 2, k);
    }
    void nav(Nav n) override {
        switch (n) {
        case UP:
            move(-1);
            break;
        case DOWN:
            move(1);
            break;
        case LEFT:
            move(-5);
            break;
        case RIGHT:
            move(5);
            break;
        case ACCEPT:
            fightSelected();
            break;
        case BACK:
            closed = true;
            break;
        }
    }
    void click(float x, float y) override {
        if (hit(back, x, y)) {
            closed = true;
        } else if (hit(fightBox, x, y)) {
            fightSelected();
        } else if (y >= listTop && y < win.bottom) {
            float at = y - listTop + scrollY;
            for (size_t i = 0; i < spans.size(); i++)
                if (at >= spans[i].first && at < spans[i].second) selected = static_cast<int>(i);
        }
    }
    void wheel(int d) override { scrollY = std::max(0.0f, std::min(maxScroll, scrollY - d * 40.0f)); }
};

std::unique_ptr<Screen> make(ScreenId id) {
    switch (id) {
    case S_GIVE:
        return std::unique_ptr<Screen>(new GiveItems());
    case S_TRAVEL:
        return std::unique_ptr<Screen>(new Travel());
    case S_RENAME:
        return std::unique_ptr<Screen>(new Rename());
    case S_RA:
        return std::unique_ptr<Screen>(new Achievements());
    case S_KEYS:
        return std::unique_ptr<Screen>(new Bindings(false));
    case S_PAD:
        return std::unique_ptr<Screen>(new Bindings(true));
    case S_BOOK:
        return std::unique_ptr<Screen>(new Book());
    case S_UPDATE:
        return std::unique_ptr<Screen>(new Update(true));
    case S_DISPLAY:
        return std::unique_ptr<Screen>(new DisplayPage());
    case S_EXIT:
        return std::unique_ptr<Screen>(new ExitGame());
    }
    return nullptr;
}

// closed screens off the stack, new ones on
void settle() {
    for (;;) {
        if (g_stack.empty()) return;
        Screen& top = *g_stack.back();
        if (!top.opens.empty()) {
            std::unique_ptr<Screen> s = std::move(top.opens.back());
            top.opens.clear();
            if (s) g_stack.push_back(std::move(s));
            continue;
        }
        bool any = false;
        for (size_t i = 0; i < g_stack.size(); i++)
            if (g_stack[i]->closed) {
                g_stack.resize(i);  // (a screen closing closes those over it)
                any = true;
                break;
            }
        if (!any) return;
    }
}

void nav(Nav n) {
    if (g_stack.empty()) return;
    g_stack.back()->nav(n);
    settle();
}

// the controller's buttons (DS bits) with a held button repeating
u32 g_pad_prev;
u64 g_pad_next;
void pad_nav(u32 keys) {
    static const struct {
        u32 bit;
        Nav n;
    } map[] = {{1u << 6, UP}, {1u << 7, DOWN}, {1u << 5, LEFT}, {1u << 4, RIGHT}, {1u << 0, ACCEPT}, {1u << 1, BACK}};
    u32 fresh = keys & ~g_pad_prev;
    u64 t = now_ms();
    for (const auto& m : map) {
        if (fresh & m.bit) {
            nav(m.n);
            g_pad_next = t + 400;
        } else if ((keys & m.bit) && m.n <= RIGHT && t >= g_pad_next) {
            nav(m.n);
            g_pad_next = t + 70;
        }
    }
    g_pad_prev = keys;
}

}  // namespace

bool active() { return !g_stack.empty(); }

void open_settings() {
    if (g_stack.empty()) push(std::unique_ptr<Screen>(new Settings()));
}

void open_book() {
    if (g_stack.empty()) push(std::unique_ptr<Screen>(new Book()));
}

void toast(const std::string& text) {
    if (text.empty()) return;
    g_toasts.push_back({W(text), now_ms() + 2500});
    if (g_toasts.size() > 3) g_toasts.erase(g_toasts.begin());
}

namespace {
// the test channel's navigation (control.cpp): letters played one each few ticks
std::string g_nav;
int g_nav_tick;

void nav_tick() {
    if (g_nav.empty() || ++g_nav_tick % 6) return;
    char ch = g_nav[0];
    g_nav.erase(g_nav.begin());
    switch (ch) {
    case 'U': nav(UP); break;
    case 'D': nav(DOWN); break;
    case 'L': nav(LEFT); break;
    case 'R': nav(RIGHT); break;
    case 'A': nav(ACCEPT); break;
    case 'B': nav(BACK); break;
    }
}
}  // namespace

void debug_open(const std::string& n) {
    if (!g_stack.empty()) return;
    if (n == "book")
        open_book();
    else if (n == "settings")
        open_settings();
    else if (n == "give")
        push(make(S_GIVE));
    else if (n == "travel")
        push(make(S_TRAVEL));
    else if (n == "rename")
        push(make(S_RENAME));
    else if (n == "ra")
        push(make(S_RA));
    else if (n == "keys")
        push(make(S_KEYS));
    else if (n == "pad")
        push(make(S_PAD));
    else if (n == "display")
        push(make(S_DISPLAY));
    else if (n == "exit")
        push(make(S_EXIT));
    else if (n == "update")
        push(make(S_UPDATE));
}

void debug_nav(const std::string& letters) { g_nav += letters; }

static bool g_settings_was;  // the Settings binding held at the last look

// the cheats' outcomes and the save's troubles (MainActivity's cheatResults)
static void results() {
    static int n;
    if (++n % 30 == 0) toast(party::take_result());
}

void frame(bool settings_held) {
    if (settings_held && !g_settings_was) open_settings();
    g_settings_was = settings_held;
    static const u64 launched = now_ms();
    if (pcupdate::take_offer()) {  // the launch's check found a newer version
        if (g_stack.empty() && now_ms() - launched < 60000)
            push(std::unique_ptr<Screen>(new Update(false)));
        else  // (a slow connection: not over a game already going)
            toast("Version " + pcupdate::info().version + " is out: Settings > General > Check for updates");
    }
    results();
}

void set_redraw(bool (*redraw)()) { g_redraw = redraw; }

void run() {
    if (g_stack.empty()) return;
    g_pad_prev = pcinput::poll(true).pad_keys;  // (the button that opened it is not a press here)
    u64 next = now_ms();
    while (!g_stack.empty()) {
        bool open = g_redraw ? g_redraw() : pcvideo::pump();
        if (!open) pc_quit(0);
        pcinput::State s = pcinput::poll(true);
        g_settings_was = s.settings;  // (Escape closing a screen opened another way does not open it again)
        pad_nav(s.pad_keys);
        if (!g_stack.empty()) g_stack.back()->tick();
        settle();
        pccontrol::idle();
        nav_tick();
        pcarm7::save_retry();
        results();
        pcra::idle();
        next += 16;
        u64 t = now_ms();
        if (next > t)
            Sleep(static_cast<DWORD>(next - t));
        else
            next = t;
    }
    pcapply::settings();
}

void on_key(int vk, bool repeat) {
    pcinput::keyboard_used();
    if (g_stack.empty()) return;
    Screen& top = *g_stack.back();
    bool typing = top.text(), capturing = top.capturing();
    // held keys: only the arrows go on (and Delete and the like in a text)
    const bool arrow = vk == VK_UP || vk == VK_DOWN || vk == VK_LEFT || vk == VK_RIGHT;
    if (repeat && (capturing || (!arrow && !typing))) return;
    top.key(vk);
    settle();
    if (capturing || g_stack.empty() || &top != g_stack.back().get()) return;  // (a key waited for: the answer)
    if (repeat && !arrow) return;
    switch (vk) {
    case VK_UP:
        nav(UP);
        return;
    case VK_DOWN:
        nav(DOWN);
        return;
    case VK_LEFT:
        if (!typing) nav(LEFT);
        return;
    case VK_RIGHT:
        if (!typing) nav(RIGHT);
        return;
    case VK_RETURN:
        nav(ACCEPT);
        return;
    case VK_ESCAPE:
        nav(BACK);
        return;
    case VK_SPACE:
        if (!typing) nav(ACCEPT);
        return;
    case VK_BACK:
        if (!typing) nav(BACK);
        return;
    }
    if (typing) return;
    // the A and B bindings (X and Z unless changed)
    std::string name = (vk >= 'A' && vk <= 'Z') || (vk >= '0' && vk <= '9') ? std::string(1, static_cast<char>(vk)) : "";
    if (!name.empty() && name == pcinput::key_name(0)) nav(ACCEPT);
    if (!name.empty() && name == pcinput::key_name(1)) nav(BACK);
}

void on_char(wchar_t c) {
    if (g_stack.empty()) return;
    Screen& top = *g_stack.back();
    if (!top.text() || c == 13 || c == 27 || c == 9) return;
    top.typed(c);
    settle();
}

void on_mouse(float x, float y, int what, int wheel) {
    if (g_stack.empty()) return;
    if (what == 1) g_stack.back()->click(x, y);
    if (what == 3) g_stack.back()->wheel(wheel);
    settle();
}

bool visible() {
    u64 t = now_ms();
    while (!g_toasts.empty() && g_toasts.front().until <= t) g_toasts.erase(g_toasts.begin());
    return !g_stack.empty() || !g_toasts.empty();
}

void draw(int w, int h) {
    if (!g_canvas) g_canvas = new Canvas();
    g_canvas->resize(w, h);
    Ui ui;
    ui.setup(g_canvas, w, h);
    if (!g_stack.empty()) g_stack.back()->draw(ui);
    // the notes: small windows at the bottom, the newest lowest
    float y = ui.H - 44.0f;
    for (size_t i = g_toasts.size(); i-- > 0;) {
        const std::wstring& t = g_toasts[i].text;
        float bw = std::min(ui.width(t) + 28, ui.W - 16.0f), bh = ui.lh + 10.0f;
        ui.window((ui.W - bw) / 2, y - bh, bw, bh);
        ui.fit(t, (ui.W - bw) / 2 + 14, y - bh + 6, (ui.W + bw) / 2 - 8, DqStyle::TEXT);
        y -= bh + 4;
    }
}

const uint32_t* pixels() { return g_canvas && g_canvas->getWidth() ? g_canvas->pixels() : nullptr; }
int width() { return g_canvas ? g_canvas->getWidth() : 0; }
int height() { return g_canvas ? g_canvas->getHeight() : 0; }

}  // namespace pcscreens
