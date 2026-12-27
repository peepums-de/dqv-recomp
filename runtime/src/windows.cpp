// The game's open windows, read every frame from its own structures
// (docs/GAME_WINDOWS.md), whatever the screens show: the message box (sprites,
// g_MenuDisplays) with its lines, and the BG menus (the menu BG maps,
// cleared when a menu closes; touching cells make one window).
// Coordinates: DS pixels, both screens stacked (256x384).
#include "rt.h"
#include "dqv_eur.h"
#include "gx3d.h"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <string>

namespace windows {

namespace {
// ... or in DTCM, where the game's stack (and texts built on it) lives
#ifdef DQ5_NATIVE
// (the PC: the game's stacks and its string literals are the process's own
// memory, outside the DS's ranges; only game arguments are checked with it)
bool readable(u32 a, u32 size) { return a >= 0x10000 && a <= 0xFFFFFFFFu - size; }
#else
bool readable(u32 a, u32 size) { return mem::in_main(a, size) || (a >= mem::DTCM && a <= mem::DTCM + mem::DTCM_SIZE - size); }
#endif

std::string g_last;  // the list last logged

// Where a name may break onto a second line in a narrow menu ("handwoven ;cape"; '$' also
// adds a hyphen): BgText.cpp draws nothing for them in a text that does not wrap
bool is_break_mark(unsigned char c) { return c == ';' || c == '$'; }

// `s` into `out` (of `size` bytes) without them
void copy_unmarked(char* out, const char* s, size_t size) {
    size_t n = 0;
    for (; *s && n + 1 < size; s++)
        if (!is_break_mark(static_cast<unsigned char>(*s))) out[n++] = *s;
    out[n] = 0;
}

void add_message(List& out) {
    using namespace dqv;
    const u32 mw = MenuDisplays_message;
    if (mem::at<u32>(mw + 4) != 1) return;
    Window w{};
    w.kind = MESSAGE;
    const u32 f = MenuDisplays_frame1;
    w.x = mem::at<s32>(f + 0x10);
    w.y = mem::at<s32>(f + 0x14);
    w.w = mem::at<s32>(f + 0x18);
    w.h = mem::at<s32>(f + 0x1c);
    // MenuWindowFrame: +0x30 key cursor on, +0x48 blink counter
    w.key_wait = mem::at<u32>(f + 0x30) != 0;
    w.key_arrow = w.key_wait && !((mem::at<u32>(f + 0x48) >> 4) & 1);
    for (u32 k = 0; k < 4; k++) {
        u32 t = mem::at<u32>(mw + MSG_LINES + 4 * k);
        if (!mem::in_main(t, TEXT_DISPLAY_SIZE)) continue;
        Line& l = w.lines[w.nlines++];
        l.x = mem::at<s32>(t + 0x10);
        l.y = mem::at<s32>(t + 0x14);
        l.obj = t;
        const char* s = reinterpret_cast<const char*>(&mem::at<u8>(t + TEXT_STRING));
        strncpy(l.text, s, sizeof(l.text) - 1);
        l.text[sizeof(l.text) - 1] = 0;
    }
    out.push(w);
}

// The BG menus: areas of filled cells in the back and window maps (32x48)
void add_menus(List& out) {
    const u32 g = dqv::g_MenuBgDraw;
    u32 back = mem::at<u32>(g + 0xc), win = mem::at<u32>(g + 0x10);
    if (!mem::in_main(back, 20) || !mem::in_main(win, 20)) return;
    u32 back_cells = mem::at<u32>(back), win_cells = mem::at<u32>(win);
    if (!mem::in_main(back_cells, 32 * 48 * 2) || !mem::in_main(win_cells, 32 * 48 * 2)) return;
    bool filled[48][32], seen[48][32] = {};
    for (int y = 0; y < 48; y++)
        for (int x = 0; x < 32; x++) {
            u32 o = (y * 32 + x) * 2;
            filled[y][x] = (mem::at<u16>(back_cells + o) & 0x3ff) || (mem::at<u16>(win_cells + o) & 0x3ff);
        }
    for (int y = 0; y < 48; y++)
        for (int x = 0; x < 32; x++) {
            if (!filled[y][x] || seen[y][x]) continue;
            int x0 = x, x1 = x, y0 = y, y1 = y;
            static int stack[48 * 32];
            int n = 0;
            stack[n++] = y * 32 + x;
            seen[y][x] = true;
            while (n) {
                int c = stack[--n], cx = c % 32, cy = c / 32;
                x0 = std::min(x0, cx), x1 = std::max(x1, cx), y0 = std::min(y0, cy), y1 = std::max(y1, cy);
                const int d[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
                for (auto& e : d) {
                    int nx = cx + e[0], ny = cy + e[1];
                    if (nx < 0 || nx >= 32 || ny < 0 || ny >= 48 || !filled[ny][nx] || seen[ny][nx]) continue;
                    seen[ny][nx] = true;
                    stack[n++] = ny * 32 + nx;
                }
            }
            // touching windows: each one from its back's corners (top left: the area's first
            // cell, a corner tile unflipped; its right and bottom ends the same tile flipped)
            u16 tl = 0;
            for (int cy = y0; cy <= y1 && !tl; cy++)
                for (int cx = x0; cx <= x1 && !tl; cx++)
                    if (filled[cy][cx]) tl = mem::at<u16>(back_cells + (cy * 32 + cx) * 2) & 0xfff;
            auto back_at = [&](int cx, int cy) { return mem::at<u16>(back_cells + (cy * 32 + cx) * 2) & 0xfff; };
            int found = 0;
            if (tl && !(tl & 0xc00))
                for (int cy = y0; cy <= y1; cy++)
                    for (int cx = x0; cx <= x1; cx++) {
                        if (back_at(cx, cy) != tl) continue;
                        int xe = cx + 1, ye = cy + 1;
                        while (xe <= x1 && back_at(xe, cy) != (tl | 0x400)) xe++;
                        while (ye <= y1 && back_at(cx, ye) != (tl | 0x800)) ye++;
                        if (xe > x1 || ye > y1) continue;
                        Window w{};
                        w.kind = MENU;
                        w.x = cx * 8, w.y = cy * 8, w.w = (xe - cx + 1) * 8, w.h = (ye - cy + 1) * 8;
                        out.push(w);
                        found++;
                    }
            if (found) continue;
            Window w{};
            w.kind = MENU;
            w.x = x0 * 8, w.y = y0 * 8, w.w = (x1 - x0 + 1) * 8, w.h = (y1 - y0 + 1) * 8;
            out.push(w);
        }
}
}  // namespace

u32 rgba(u16 c, u32 a = 255) {  // DS colour -> RGBA bytes, premultiplied by a
    u32 r = (c & 31) * 255 / 31 * a / 255, g = ((c >> 5) & 31) * 255 / 31 * a / 255,
        b = ((c >> 10) & 31) * 255 / 31 * a / 255;
    return r | g << 8 | b << 16 | a << 24;
}

void List::push(const Window& w) {
    if (count < MAX) items[count++] = w;
}

void scan(List& out) {
    out.count = 0;
    add_message(out);
    add_menus(out);
    // debug (gxlog): the list logged when it changes
    if (!gx3d::debug_log) return;
    std::string s;
    char buf[160];
    for (int k = 0; k < out.count; k++) {
        const Window& w = out.items[k];
        snprintf(buf, sizeof(buf), "%s%s %d,%d %dx%d", k ? " | " : "", w.kind == MESSAGE ? "message" : "menu", w.x,
                 w.y, w.w, w.h);
        s += buf;
        for (int i = 0; i < w.nlines; i++) {
            snprintf(buf, sizeof(buf), " [%d,%d %s]", w.lines[i].x, w.lines[i].y, w.lines[i].text);
            s += buf;
        }
    }
    if (s != g_last) {
        rt_log("windows: %s", s.empty() ? "none" : s.c_str());
        g_last = s;
    }
}

// A message box as the game draws it: frame (outside in: light grey, white,
// dark grey; palette 15 colours 2, 1, 3), black at 10/16 inside, and the
// lines' glyphs (colour 1 of palette 15), cut at the inner edge.
void render(const List& list, u32* canvas) {
    memset(canvas, 0, CANVAS_W * CANVAS_H * 4);
    auto pal = [](int i) { return mem::at<u16>(dqv::BgPalettes_main + (240 + i) * 2); };
    auto put = [&](int x, int y, u32 c) {
        if (x >= 0 && x < CANVAS_W && y >= 0 && y < CANVAS_H) canvas[y * CANVAS_W + x] = c;
    };
    for (int k = 0; k < list.count; k++) {
        const Window& w = list.items[k];
        if (w.kind != MESSAGE || w.w <= 6 || w.h <= 6) continue;
        const u32 ring[3] = {rgba(pal(2)), rgba(pal(1)), rgba(pal(3))}, fill = rgba(0, 160);
        for (int y = 0; y < w.h; y++)
            for (int x = 0; x < w.w; x++) {
                int d = std::min(std::min(x, w.w - 1 - x), std::min(y, w.h - 1 - y));
                bool corner = (x == 0 || x == w.w - 1) && (y == 0 || y == w.h - 1);
                if (!corner) put(w.x + x, w.y + y, d < 3 ? ring[d] : fill);
            }
        const u32 text = rgba(pal(1));
        if (w.key_arrow) {  // a down arrow at the bottom centre
            for (int r = 0; r < 4; r++)
                for (int c = r; c < 7 - r; c++) put(w.x + w.w / 2 - 3 + c, w.y + w.h - 10 + r, text);
        }
        for (int i = 0; i < w.nlines; i++) {
            const Line& l = w.lines[i];
            u32 glyphs = l.obj + dqv::TEXT_GLYPHS;
            for (int y = 0; y < 16; y++) {
                int dy = l.y + y;
                if (dy < w.y + 3 || dy >= w.y + w.h - 3) continue;
                for (int x = 0; x < 256; x++) {
                    int dx = l.x + x;
                    if (dx < w.x + 3 || dx >= w.x + w.w - 3) continue;
                    u8 b = mem::at<u8>(glyphs + ((y >> 3) * 32 + (x >> 3)) * 32 + (y & 7) * 4 + (x & 7) / 2);
                    int v = (x & 1) ? b >> 4 : b & 15;
                    if (v == 1) put(dx, dy, text);
                    else if (v) put(dx, dy, rgba(pal(v)));
                }
            }
        }
    }
}

// The page of the message window's text holding `line`: pages end at key
// waits (U+32AA, e3 8a 8a); escape codes (ESC and a character) left out,
// line breaks become spaces. Without a match: `line` alone.
// The page of the message window's text the game is printing: pages end at
// key waits (U+32AA, e3 8a 8a); escape codes (ESC and a character) left
// out, line breaks become spaces. printed: its characters printed so far
// (the game's text position, MessageWindow +0x98c). centred: the game
// centres its lines (between %3 and %4, MessageWindow::stateNextLine).
// The speaker's name on the message box's own tab (a few windows only: Exotic Annette's;
// the others write "Name: " in the text), or null
const char* message_name() {
    const u32 mw = dqv::MenuDisplays_message;
    if (mem::at<u32>(mw + 4) != 1 || !mem::at<u32>(mw + dqv::MSG_NAME_PLATE)) return nullptr;
    const char* s = reinterpret_cast<const char*>(&mem::at<u8>(mw + dqv::MSG_NAME));
    return s[0] ? s : nullptr;
}

void message_page(std::string& out, int& printed, bool& centred) {
    out.clear();
    printed = 0;
    centred = false;
    const u32 mw = dqv::MenuDisplays_message;
    const char* t = reinterpret_cast<const char*>(&mem::at<u8>(mw + dqv::MSG_TEXT));
    int pos = mem::at<s32>(mw + dqv::MSG_POS);
    std::string page, prev;  // prev: the page before (shown while the next has nothing printed)
    int chars = 0, upto = 0, prev_chars = 0;  // characters in the page, those before pos
    bool centre = false, page_centred = false, prev_centred = false;  // after a %3; the page has such text
    for (int i = 0; i < 0x800; i++) {
        unsigned char c = static_cast<unsigned char>(t[i]);
        bool wait = c == 0xe3 && static_cast<unsigned char>(t[i + 1]) == 0x8a &&
                    static_cast<unsigned char>(t[i + 2]) == 0x8a;
        if (!c || wait) {
            if (pos <= i || !c) break;  // the page being printed (or waiting for its key)
            prev = page, prev_chars = chars, prev_centred = page_centred;
            page.clear();
            page_centred = false;
            chars = upto = 0;
            i += 2;
            continue;
        }
        if (c == 0x1b) { i++; continue; }
        // the marks the game never shows here (issue 5): %3 and %4 (centred from, up to), and
        // where a name may break in a narrow menu, ';' and '$' (BgText.cpp: no width without wrap)
        if (c == '%' && (t[i + 1] == '3' || t[i + 1] == '4')) {
            centre = t[i + 1] == '3';
            i++;
            continue;
        }
        if (is_break_mark(c)) continue;
        // the game's other control characters (MessageWindow::isControlCode, DQV's
        // 0x3221/0x3222 marks): not shown
        if (c == 0xe3) {
            unsigned char c1 = static_cast<unsigned char>(t[i + 1]), c2 = static_cast<unsigned char>(t[i + 2]);
            if ((c1 == 0x8a && c2 >= 0x8a && c2 <= 0x90) || (c1 == 0x88 && (c2 == 0xa1 || c2 == 0xa2))) {
                i += 2;
                continue;
            }
        }
        // the game's line breaks ('\r' too: the game font draws it as a mark) are
        // kept as LINE_BREAK, spaces around them dropped
        if (c == '\n' || c == '\r') c = LINE_BREAK;
        bool blank = c == ' ' || c == LINE_BREAK;
        if (blank && (page.empty() || page.back() == LINE_BREAK)) continue;
        if (blank && page.back() == ' ') {
            if (c == LINE_BREAK) page.back() = LINE_BREAK;
            continue;
        }
        page += static_cast<char>(c);
        page_centred |= centre;
        if ((c & 0xC0) != 0x80) {
            chars++;
            if (i < pos) upto = chars;
        }
    }
    if (upto == 0 && !prev.empty()) {
        page = prev, upto = chars = prev_chars, page_centred = prev_centred;
    } else {
        // the game copies a line whole (the text position jumps to its end) and
        // reveals it step by step: leave out what its lines still hide (the
        // line being revealed is not always the last one held)
        int hidden = 0;
        for (u32 k = 0; k < 4; k++) {
            u32 l = mem::at<u32>(mw + dqv::MSG_LINES + 4 * k);
            if (!mem::in_main(l, dqv::TEXT_DISPLAY_SIZE)) continue;
            int h = mem::at<s32>(l + dqv::TEXT_COUNT) - mem::at<s32>(l + dqv::TEXT_VISIBLE);
            if (h > 0) hidden += h;
        }
        if (hidden > 0) upto = std::max(0, upto - hidden);
    }
    while (!page.empty() && (page.back() == ' ' || page.back() == LINE_BREAK)) page.pop_back();
    out = page;
    printed = std::min(upto, chars);
    centred = page_centred;
}

// ---- texts of the BG menus

u32 bgtext_original;

namespace {
Text g_texts[256];
int g_ntexts;

// The window map cell under (x, y) is filled (the text is still shown)
bool shown(int x, int y) {
    u32 win = mem::at<u32>(dqv::g_MenuBgDraw + 0x10);
    if (!mem::in_main(win, 20)) return false;
    u32 cells = mem::at<u32>(win);
    int cx = x / 8, cy = y / 8;
    if (!mem::in_main(cells, 32 * 48 * 2) || cx < 0 || cx >= 32 || cy < 0 || cy >= 48) return false;
    return mem::at<u16>(cells + (cy * 32 + cx) * 2) & 0x3ff;
}
}  // namespace

// drawBgTextWrapped(chars, x, y, colour, text, wrap): records texts drawn
// into the menu window characters, then runs the game's function.
u64 bgtext(HookFrame* f) {
    u32 chars = f->r[0];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(f)) + sizeof(HookFrame);  // the caller's stack
    u32 text = mem::at<u32>(sp);
    if (chars && chars == mem::at<u32>(dqv::g_MenuBgDraw + 0x14) && readable(text, 1)) {
        int x = static_cast<s32>(f->r[1]), y = static_cast<s32>(f->r[2]);
        int k = 0;
        while (k < g_ntexts && !(g_texts[k].x == x && g_texts[k].y == y)) k++;
        if (k == g_ntexts && g_ntexts < 256) g_ntexts++;
        if (k < 256) {
            Text& t = g_texts[k];
            t.x = x, t.y = y, t.colour = static_cast<int>(f->r[3]);
            const char* s = reinterpret_cast<const char*>(&mem::at<u8>(text));
            int n = 0;
            for (; n < 95 && s[n]; n++) t.text[n] = s[n];
            t.text[n] = 0;
        }
    }
    return os::resume(bgtext_original, false);
}

u32 bgclear_original;

u64 bgclear(HookFrame* f) {
    if (f->r[0] && f->r[0] == mem::at<u32>(dqv::g_MenuBgDraw + 0x14)) {
        u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(f)) + sizeof(HookFrame);
        int x0 = static_cast<s32>(f->r[1]) * 8, y0 = static_cast<s32>(f->r[2]) * 8;
        int x1 = x0 + static_cast<s32>(f->r[3]) * 8, y1 = y0 + mem::at<s32>(sp) * 8;
        int n = 0;
        for (int k = 0; k < g_ntexts; k++) {
            const Text& t = g_texts[k];
            bool inside = t.x + 2 >= x0 && t.x + 2 < x1 && t.y + 4 >= y0 && t.y + 4 < y1;
            if (!inside) g_texts[n++] = t;
        }
        g_ntexts = n;
    }
    return os::resume(bgclear_original, false);
}

int texts(const Text** out) {
    int n = 0;
    for (int k = 0; k < g_ntexts; k++)
        if (g_texts[k].text[0] && shown(g_texts[k].x + 2, g_texts[k].y + 4)) g_texts[n++] = g_texts[k];
    g_ntexts = n;
    *out = g_texts;
    return n;
}

int cursors(int* xy, int max) {
    const u32 a = dqv::MenuDisplays_arrow;
    if (mem::at<u32>(a + 4) != 1) return 0;  // enable
    int count = mem::at<s32>(a + 0x130), n = 0, dy = mem::at<s32>(a + 8) == 2 ? 192 : 0;
    // as MenuArrowDisplay::draw puts them in OAM: kinds 1-7 only (others
    // draw nothing), at (x - 8, y - 8) with a 9-bit x and an 8-bit y, so a
    // negative y wraps (the settings menu sets y - 256 for its rows)
    for (int k = 0; k < count && k < 16 && n < max; k++) {
        s32 kind = mem::at<s32>(a + 0xb0 + 4 * k);
        if (kind < 1 || kind > 7) continue;
        s32 x = (mem::at<s32>(a + 0x30 + 4 * k) - 8) & 0x1ff, y = (mem::at<s32>(a + 0x70 + 4 * k) - 8) & 0xff;
        if (x >= 256) x -= 512;
        if (y >= 192 || x <= -16) continue;  // off screen
        xy[2 * n] = x + 8;
        xy[2 * n + 1] = y + 8 + dy;
        n++;
    }
    return n;
}

int labels(Label* out, int max) {
    using namespace dqv;
    const u32 mw = MenuDisplays_message;
    bool msg = mem::at<u32>(mw + 4) == 1;
    int n = 0;
    for (u32 k = 0; k < 4 && n < max; k++) {
        u32 t = MenuDisplays_texts + k * TEXT_DISPLAY_SIZE;
        if (mem::at<u32>(t + 4) != 1) continue;  // enable
        bool in_message = false;
        for (u32 j = 0; j < 4 && msg; j++) in_message |= mem::at<u32>(mw + MSG_LINES + 4 * j) == t;
        const char* s = reinterpret_cast<const char*>(&mem::at<u8>(t + TEXT_STRING));
        if (in_message || !s[0]) continue;
        Label& l = out[n++];
        l.x = mem::at<s32>(t + 0x10), l.y = mem::at<s32>(t + 0x14);
        copy_unmarked(l.text, s, sizeof(l.text));
    }
    return n;
}

}  // namespace windows

namespace windows {

int sprites(Sprite* out, int max, u32* atlas, const List* near) {
    static const u8 kSize[3][4][2] = {
        {{8, 8}, {16, 16}, {32, 32}, {64, 64}},   // square
        {{16, 8}, {32, 8}, {32, 16}, {64, 32}},   // wide
        {{8, 16}, {8, 32}, {16, 32}, {32, 64}},   // tall
    };
    memset(atlas, 0, ATLAS * ATLAS * 4);
    int n = 0, shelf_x = 0, shelf_y = 0, shelf_h = 0;
    // the message box's name tab (16 high, on the box): a menu open behind it reaches under
    // it on the DS, and its frame and letters were taken for the menu's
    const bool tab = message_name() != nullptr;
    const s32 tab_x = mem::at<s32>(dqv::MenuDisplays_frame1 + 0x10), tab_y = mem::at<s32>(dqv::MenuDisplays_frame1 + 0x14) - 16,
              tab_w = mem::at<s32>(dqv::MenuDisplays_frame1 + 0x44);
    for (int e = 0; e < 2; e++) {
        hw::ObjState s;
        hw::obj_state(e, s);
        if (!(s.dispcnt & 0x1000)) continue;  // sprites off
        int dy = (e == 0) == hw::engine_a_top() ? 0 : 192;
        // the title (the engines take turns on the screens): the main engine's sprites
        // are the menus' (the modded ROM opens them over it), on the lower screen
        if (e == 0 && wide::intro()) dy = 192;
        bool map1d = (s.dispcnt & 0x10) != 0, ext = (s.dispcnt & 0x80000000u) != 0;
        u32 boundary = 32u << ((s.dispcnt >> 20) & 3);
        for (int i = 0; i < 128 && n < max; i++) {
            const u16* o = s.oam + 4 * i;
            u16 a0 = o[0], a1 = o[1], a2 = o[2];
            bool affine = (a0 & 0x100) != 0;
            if (!affine && (a0 & 0x200)) continue;  // hidden
            int mode = (a0 >> 10) & 3, shape = (a0 >> 14) & 3;
            if (mode >= 2 || shape == 3) continue;  // window and bitmap sprites
            int w = kSize[shape][a1 >> 14][0], h = kSize[shape][a1 >> 14][1];
            int bw = w, bh = h;
            if (affine && (a0 & 0x200)) bw *= 2, bh *= 2;  // double size
            int y = a0 & 0xff, x = a1 & 0x1ff;
            if (y + bh > 256) y -= 256;
            if (x >= 256) x -= 512;
            if (x >= 256 || x + bw <= 0 || y >= 192 || y + bh <= 0 || bw > 64 || bh > 64) continue;
            if (tab && y + dy >= tab_y && x >= tab_x && x < tab_x + tab_w) continue;
            if (near) {  // only those by a window (its cursor, icons, shadow)
                bool by = false;
                for (int k = 0; k < near->count && !by; k++) {
                    const Window& wn = near->items[k];
                    by = x < wn.x + wn.w + 16 && x + bw > wn.x - 16 && y + dy < wn.y + wn.h + 16 && y + dy + bh > wn.y - 16;
                }
                if (!by) continue;
            }
            if (shelf_x + bw > ATLAS) shelf_x = 0, shelf_y += shelf_h, shelf_h = 0;
            if (shelf_y + bh > ATLAS) return n;
            bool c256 = (a0 & 0x2000) != 0;
            u32 tile = a2 & 0x3ff, base = map1d ? tile * boundary : tile * 32;
            int palno = a2 >> 12;
            s32 pa = 0x100, pb = 0, pc = 0, pd = 0x100;
            if (affine) {
                const u16* m = s.oam + 16 * ((a1 >> 9) & 31) + 3;
                pa = static_cast<s16>(m[0]), pb = static_cast<s16>(m[4]), pc = static_cast<s16>(m[8]), pd = static_cast<s16>(m[12]);
            }
            for (int py = 0; py < bh; py++) {
                for (int px = 0; px < bw; px++) {
                    int tx, ty;
                    if (affine) {
                        int rx = px - bw / 2, ry = py - bh / 2;
                        tx = ((pa * rx + pb * ry) >> 8) + w / 2, ty = ((pc * rx + pd * ry) >> 8) + h / 2;
                        if (tx < 0 || tx >= w || ty < 0 || ty >= h) continue;
                    } else {
                        tx = (a1 & 0x1000) ? w - 1 - px : px, ty = (a1 & 0x2000) ? h - 1 - py : py;
                    }
                    u32 tsize = c256 ? 64 : 32;
                    u32 t = map1d ? static_cast<u32>((ty >> 3) * (w >> 3) + (tx >> 3)) * tsize
                                  : static_cast<u32>(ty >> 3) * 1024 + static_cast<u32>(tx >> 3) * tsize;
                    u32 addr = base + t;
                    u16 c;
                    if (c256) {
                        u8 idx = s.vram[(addr + (ty & 7) * 8 + (tx & 7)) & s.vram_mask];
                        if (!idx) continue;
                        c = ext ? s.extpal[palno * 256 + idx] : s.pal[idx];
                    } else {
                        u8 b = s.vram[(addr + (ty & 7) * 4 + (tx & 7) / 2) & s.vram_mask];
                        u8 idx = (tx & 1) ? b >> 4 : b & 15;
                        if (!idx) continue;
                        c = s.pal[palno * 16 + idx];
                    }
                    atlas[(shelf_y + py) * ATLAS + shelf_x + px] = argb555(c);
                }
            }
            out[n++] = {x, y + dy, bw, bh, shelf_x, shelf_y, mode == 1 ? 2 : 0, (a2 >> 10) & 3};
            shelf_x += bw;
            shelf_h = std::max(shelf_h, bh);
        }
    }
    // the menus' icons: drawn with the 3D engine, on the bottom screen while a
    // menu is open (the field on top is then a captured picture)
    // (the casino's games and the slime races: that screen's 3D is the scene itself, whose
    // slimes, flat quads too, were drawn small over the betting list)
    if (!hw::engine_a_top() && !wide::two_screens()) {
        static std::vector<gx3d::Icon> icons;
        static std::vector<std::array<int, 4>> rects;  // the windows on the 3D's (lower) screen, widened
        rects.clear();
        for (int k = 0; near && k < near->count; k++) {
            const Window& wn = near->items[k];
            // (menus hold the icons; a message box none, and on the world map it
            // sits over the map's tiles, which are such quads too)
            if (wn.kind == MENU) rects.push_back({wn.x - 16, wn.y - 192 - 16, wn.w + 32, wn.h + 32});
        }
        gx3d::icons(icons, near ? &rects : nullptr);
        for (const gx3d::Icon& ic : icons) {
            if (n >= max) break;
            if (shelf_x + ic.w > ATLAS) shelf_x = 0, shelf_y += shelf_h, shelf_h = 0;
            if (shelf_y + ic.h > ATLAS) break;
            for (int py = 0; py < ic.h; py++)
                memcpy(&atlas[(shelf_y + py) * ATLAS + shelf_x], &ic.argb[static_cast<size_t>(py) * ic.w], ic.w * 4);
            out[n++] = {ic.x, ic.y + 192, ic.w, ic.h, shelf_x, shelf_y, 1, 0};
            shelf_x += ic.w;
            shelf_h = std::max(shelf_h, ic.h);
        }
    }
    return n;
}

// ---- the open menus' item lists ----
namespace {
// MenuManager's current sub-manager (src/main/menu/MenuManager.cpp: s_currentMenu,
// a MenuSubManager: m_menu[8] the open menus)
constexpr u32 MenuManager_current = 0x0211B32C;
// gMaterielMenu_LOAD (the start menus; include/ov016/MaterielMenu_LOAD, in
// ov019's .bss): its item lists at +0x1C (the modes), +0x80 (the adventure
// logs), +0xE4. Known by the object's address, not its vtable: the vtable is
// in ov036, which the modded ROM's title Settings row makes larger
constexpr u32 LOAD_MENU = 0x02186500;

// A menu::MenuItem at `it` with a sensible item table: its items (as setMenuItem
// gave them: count max + 1, positions plus the base)
bool read_items(u32 it, ItemList& out) {
    u32 data = mem::at<u32>(it + 0x30);
    s32 min = mem::at<s32>(it + 0x10), max = mem::at<s32>(it + 0x14), active = mem::at<s32>(it + 0x38);
    s32 gw = mem::at<s32>(it + 0x08), gh = mem::at<s32>(it + 0x0C);
    if (!mem::in_main(data, 10) || min != 0 || max < 0 || max >= 16 || active < 0 || active > max) return false;
    if (gw < 1 || gh < 1 || gw > 16 || gh > 16) return false;
    s32 bx = mem::at<s32>(it + 0x44), by = mem::at<s32>(it + 0x48);
    out.active = active;
    out.count = max + 1;
    for (int k = 0; k < out.count; k++) {
        u32 e = data + 10 * k;
        if (!mem::in_main(e, 10)) return false;
        s32 x = mem::at<s16>(e + 2) + bx, y = mem::at<s16>(e + 4) + by, w = mem::at<s16>(e + 6), h = mem::at<s16>(e + 8);
        if (w <= 0 || h <= 0 || w > 256 || h > 192 || x < -64 || x > 256 || y < -64 || y > 192) return false;
        out.rect[k][0] = x, out.rect[k][1] = y + 192, out.rect[k][2] = w, out.rect[k][3] = h;
    }
    return true;
}
}  // namespace

// Every open menu's item lists: MaterielMenu_LOAD's by its state (the others it
// keeps are not shown), any other's found by scanning the object (its first
// 0x800 bytes) for a menu::MenuItem with a sensible item table; each table once
int item_lists(ItemList* out, int max) {
    u32 sub = mem::at<u32>(MenuManager_current);
    if (!mem::in_main(sub, 0x44)) return 0;
    int n = 0;
    u32 seen[32];
    int nseen = 0;
    for (int k = 0; k < 8 && n < max; k++) {
        u32 m = mem::at<u32>(sub + 4 * k);
        if (!mem::in_main(m, 0x1C)) continue;
        if (m == LOAD_MENU) {  // the start menus: the list its state shows
            s32 status = mem::at<s32>(m + 0x154);
            u32 it = status == 0 ? m + 0x1C : status == 4 ? m + 0x80 : 0;
            if (it && read_items(it, out[n])) out[n].menu = m, n++;
            continue;
        }
        for (u32 off = 4; off < 0x800 && n < max; off += 4) {
            u32 it = m + off;
            if (!mem::in_main(it, 0x64)) break;
            u32 data = mem::at<u32>(it + 0x30);
            bool dup = false;
            for (int i = 0; i < nseen; i++) dup |= seen[i] == data;
            if (dup || !read_items(it, out[n])) continue;
            if (nseen < 32) seen[nseen++] = data;
            out[n].menu = m;
            n++;
        }
    }
    return n;
}

namespace {

// A pixel of BG3 (the menus' pictures: icons, the item menu's party figures) at
// screen (x, y): ARGB, 0 none. BG modes 0 (text), 1-2 (affine), 3-5 (extended
// affine with 16-bit map entries; not its bitmaps)
u32 bg3_pixel(const hw::BgState& b, int x, int y) {
    u16 cnt = b.bgcnt[3];
    int mode = b.dispcnt & 7;
    if (!(b.dispcnt & 0x800) || mode == 6 || mode == 7 || (mode >= 3 && (cnt & 0x80))) return 0;
    u32 map0 = ((cnt >> 8) & 31) * 0x800 + ((b.dispcnt >> 27) & 7) * 0x10000;
    u32 chr0 = ((cnt >> 2) & 15) * 0x4000 + ((b.dispcnt >> 24) & 7) * 0x10000;
    if (mode == 0) {  // text: 32x32 entry blocks, scrolled
        int w = cnt & 0x4000 ? 512 : 256, h = cnt & 0x8000 ? 512 : 256;
        int tx = (x + b.xpos[3]) & (w - 1), ty = (y + b.ypos[3]) & (h - 1);
        u32 block = (tx >> 8) + (ty >> 8) * (w >> 8);
        u16 e = *reinterpret_cast<const u16*>(
            b.vram + ((map0 + block * 0x800 + (((ty & 255) >> 3) * 32 + ((tx & 255) >> 3)) * 2) & b.vram_mask));
        int px = tx & 7, py = ty & 7;
        if (e & 0x400) px = 7 - px;
        if (e & 0x800) py = 7 - py;
        u8 idx;
        if (cnt & 0x80) {
            idx = b.vram[(chr0 + (e & 0x3ff) * 64 + py * 8 + px) & b.vram_mask];
            if (!idx) return 0;
            return argb555((b.dispcnt & 0x40000000u) ? reinterpret_cast<const u16*>(b.extpal)[(3 * 16 + (e >> 12)) * 256 + idx]
                                                  : b.pal[idx]);
        }
        u8 v = b.vram[(chr0 + (e & 0x3ff) * 32 + py * 4 + px / 2) & b.vram_mask];
        idx = px & 1 ? v >> 4 : v & 15;
        return idx ? argb555(b.pal[(e >> 12) * 16 + idx]) : 0;
    }
    int size = 128 << (cnt >> 14);
    // the affine map (BG3: index 1), 8 fraction bits
    s32 tx = (b.xref[1] + b.pa[1] * x + b.pb[1] * y) >> 8, ty = (b.yref[1] + b.pc[1] * x + b.pd[1] * y) >> 8;
    if (cnt & 0x2000) tx &= size - 1, ty &= size - 1;
    else if (tx < 0 || ty < 0 || tx >= size || ty >= size) return 0;
    u32 map = map0, chr = chr0;
    u8 idx;
    u16 pal = 0;
    if (mode >= 3) {  // 16-bit entries: tile, flips, palette (extended palettes)
        u16 e = *reinterpret_cast<const u16*>(b.vram + ((map + ((ty >> 3) * (size >> 3) + (tx >> 3)) * 2) & b.vram_mask));
        int px = tx & 7, py = ty & 7;
        if (e & 0x400) px = 7 - px;
        if (e & 0x800) py = 7 - py;
        idx = b.vram[(chr + (e & 0x3ff) * 64 + py * 8 + px) & b.vram_mask];
        pal = e >> 12;
    } else {  // 8-bit entries
        u8 t = b.vram[(map + (ty >> 3) * (size >> 3) + (tx >> 3)) & b.vram_mask];
        idx = b.vram[(chr + t * 64 + (ty & 7) * 8 + (tx & 7)) & b.vram_mask];
    }
    if (!idx) return 0;
    return argb555((b.dispcnt & 0x40000000u) && mode >= 3 ? reinterpret_cast<const u16*>(b.extpal)[(3 * 16 + pal) * 256 + idx]
                                                         : b.pal[idx]);
}
}  // namespace

// The window map's cells holding the character buffer's tiles (index 0x80 on,
// each screen's 24 rows from its own 0x300 tiles: a tile a cell), 4 bpp in
// the cell's BG palette
bool window_picture(u32* out, u32* pictures) {
    // The casino draws its windows over again without clearing them ("Won" on "Bet") and
    // sends them to the screen only later, drawn clean: there, as the DS, keep what was sent last
    {
        static s32 s_count;
        static bool s_two;
        s32 count = mem::at<s32>(dqv::g_MenuBg_transferCount);
        bool two = wide::two_screens(), keep = two && s_two && count == 0 && s_count == 0;
        s_count = count, s_two = two;
        if (keep) return true;
    }
    const u32 g = dqv::g_MenuBgDraw;
    u32 win = mem::at<u32>(g + 0x10), chr = mem::at<u32>(g + 0x14);
    if (!mem::in_main(win, 20) || !mem::in_main(chr, 20)) return false;
    u32 cells = mem::at<u32>(win), data = mem::at<u32>(chr);
    if (!mem::in_main(cells, 32 * 48 * 2) || !mem::in_main(data, 0x600 * 32)) return false;
    memset(out, 0, 256 * 384 * 4);
    memset(pictures, 0, 256 * 384 * 4);
    // the windows' pictures on BG3 (drawn under the texts): in the windows (their back drawn)
    u32 back = mem::at<u32>(g + 0xc);
    u32 back_cells = mem::in_main(back, 20) ? mem::at<u32>(back) : 0;
    if (mem::in_main(back_cells, 32 * 48 * 2))
        for (int scr = 0; scr < 2; scr++) {
            hw::BgState b;
            hw::bg_state((scr == 0) == hw::engine_a_top() ? 0 : 1, b);
            if (!(b.dispcnt & 0x800) || (b.bgcnt[3] & 3) == 3) continue;  // off, or behind everything (a backdrop)
            for (int cy = scr * 24; cy < scr * 24 + 24; cy++)
                for (int cx = 0; cx < 32; cx++) {
                    if (!(mem::at<u16>(back_cells + (cy * 32 + cx) * 2) & 0x3ff)) continue;
                    for (int py = 0; py < 8; py++)
                        for (int px = 0; px < 8; px++)
                            pictures[(cy * 8 + py) * 256 + cx * 8 + px] = bg3_pixel(b, cx * 8 + px, (cy - scr * 24) * 8 + py);
                }
        }
    for (int cy = 0; cy < 48; cy++)
        for (int cx = 0; cx < 32; cx++) {
            u16 v = mem::at<u16>(cells + (cy * 32 + cx) * 2);
            int t = v & 0x3ff;
            if (t < 0x80) continue;
            int idx = t - 0x80 + (cy >= 24 ? 0x300 : 0);
            if (idx >= 0x600) continue;
            bool hf = v & 0x400, vf = v & 0x800;
            u32 pal = dqv::BgPalettes_main + (v >> 12) * 32;
            for (int py = 0; py < 8; py++)
                for (int px = 0; px < 8; px++) {
                    int sx = hf ? 7 - px : px, sy = vf ? 7 - py : py;
                    u8 b = mem::at<u8>(data + idx * 32 + sy * 4 + sx / 2);
                    int c = sx & 1 ? b >> 4 : b & 15;
                    if (!c) continue;
                    u16 col = mem::at<u16>(pal + c * 2);
                    out[(cy * 8 + py) * 256 + cx * 8 + px] = argb555(col);
                }
        }
    // A character's name tab with its gauge, the MP by it: tiles that hold a piece of the DS's
    // own frame with the content (issue 7: white lines inside the HD frame). Left out where a
    // window's edge has exactly the frame's four pixels, from the outside in: none, light
    // grey, white, dark grey at the left and top; black, dark grey, white, light grey at the
    // right and bottom.
    static List menus;
    menus.count = 0;
    add_menus(menus);
    auto index_at = [&](int x, int y) {
        if (x < 0 || x >= 256 || y < 0 || y >= 384) return 0;
        u16 v = mem::at<u16>(cells + ((y >> 3) * 32 + (x >> 3)) * 2);
        int idx = (v & 0x3ff) - 0x80 + (y >= 192 ? 0x300 : 0);
        if ((v & 0x3ff) < 0x80 || idx >= 0x600) return 0;
        int sx = v & 0x400 ? 7 - (x & 7) : x & 7, sy = v & 0x800 ? 7 - (y & 7) : y & 7;
        u8 b = mem::at<u8>(data + idx * 32 + sy * 4 + sx / 2);
        return sx & 1 ? b >> 4 : b & 15;
    };
    auto edge = [&](int x, int y, int dx, int dy, const int (&frame)[4]) {
        for (int d = 0; d < 4; d++)
            if (index_at(x + d * dx, y + d * dy) != frame[d]) return;
        for (int d = 0; d < 4; d++) out[(y + d * dy) * 256 + x + d * dx] = 0;
    };
    static const int kLit[4] = {0, 2, 1, 3}, kShaded[4] = {4, 3, 1, 2};
    for (int k = 0; k < menus.count; k++) {
        const Window& w = menus.items[k];
        for (int y = w.y; y < w.y + w.h; y++) edge(w.x, y, 1, 0, kLit), edge(w.x + w.w - 1, y, -1, 0, kShaded);
        for (int x = w.x; x < w.x + w.w; x++) edge(x, w.y, 0, 1, kLit), edge(x, w.y + w.h - 1, 0, -1, kShaded);
    }
    return true;
}
// gBattleMenu_MAGIC and gBattleMenu_ITEM (ov018, src/ov018/btl/BattleMenu_MAGIC.cpp,
// BattleMenu_ITEM.cpp) and their CursorMoveGridLoop navigator_ (w, h, count,
// pageNo: shorts from +4); the game turns a page with Left / Right past the
// grid's edge (CursorMoveGridLoop::inputLeft / inputRight)
bool battle_page(int* page, int* pages) {
    static const u32 kMenus[2][2] = {{0x0217905c, 0x148}, {0x02178594, 0x150}};
    u32 sub = mem::at<u32>(MenuManager_current);
    if (!mem::in_main(sub, 0x44)) return false;
    for (int k = 0; k < 8; k++) {
        u32 m = mem::at<u32>(sub + 4 * k);
        for (const auto& c : kMenus) {
            if (m != c[0]) continue;
            u32 nav = m + c[1];
            int w = mem::at<s16>(nav + 4), h = mem::at<s16>(nav + 6), n = mem::at<s16>(nav + 8);
            if (w != 2 || h != 3 || n <= 0) continue;
            *pages = (n - 1) / (w * h) + 1;
            *page = mem::at<s16>(nav + 0xA);
            return true;
        }
    }
    return false;
}

int load_status() {
    u32 sub = mem::at<u32>(MenuManager_current);
    if (!mem::in_main(sub, 0x44)) return -1;
    for (int k = 0; k < 8; k++) {
        u32 m = mem::at<u32>(sub + 4 * k);
        if (m == LOAD_MENU) return mem::at<s32>(m + 0x154);
    }
    return -1;
}
}  // namespace windows
