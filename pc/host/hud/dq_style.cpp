// PC host: DqStyle.java in C++ (see dq_style.h).
#include "dq_style.h"

#include <algorithm>
#include <cmath>
#include <cwctype>

namespace pchud {
namespace DqStyle {
namespace {
Paint p;  // no anti-aliasing: sharp pixels

int jround(float v) { return static_cast<int>(std::floor(v + 0.5f)); }  // Java's Math.round

void px(Canvas& c, const RectF& r, float k, int x0, int y0, int x1, int y1, uint32_t color) {
    p.setColor(color);
    c.drawRect(r.left + x0 * k, r.top + y0 * k, r.left + x1 * k, r.top + y1 * k, p);
}

// the pointer, 8x7: '#' its dark edge, '+' gold
const char* const POINTER[] = {
    "##      ",
    "#+##    ",
    "#++###  ",
    "#+++++##",
    "#++###  ",
    "#+##    ",
    "##      ",
};
}  // namespace

void window(Canvas& c, const RectF& r, float k, uint32_t fill) {
    int w = jround(r.width() / k), h = jround(r.height() / k);
    if (w < 8 || h < 8) return;
    c.save();
    c.clipRect(r.left + 3 * k, r.top + 3 * k, r.left + (w - 3) * k, r.top + (h - 3) * k, Canvas::OP_DIFFERENCE);
    // each layer a rounded block; the next one in covers all but its rim
    px(c, r, k, 0, 2, w, h - 2, GREY);
    px(c, r, k, 2, 0, w - 2, h, GREY);
    px(c, r, k, 1, 1, w - 1, h - 1, GREY);
    px(c, r, k, 1, 2, w - 1, h - 2, WHITE);
    px(c, r, k, 2, 1, w - 2, h - 1, WHITE);
    px(c, r, k, 2, 3, w - 2, h - 3, DARK);
    px(c, r, k, 3, 2, w - 3, h - 2, DARK);
    c.restore();
    px(c, r, k, 3, 3, w - 3, h - 3, fill);
}

void divider(Canvas& c, const RectF& r, float k, int y) {
    int w = jround(r.width() / k);
    px(c, r, k, 3, y, w - 3, y + 1, GREY);
    px(c, r, k, 2, y + 1, w - 2, y + 2, WHITE);
    px(c, r, k, 3, y + 2, w - 3, y + 3, DARK);
}

void pointer(Canvas& c, float x, float cy, float k) {
    float left = x - 8 * k, top = cy - 3.5f * k;
    for (int y = 0; y < 7; y++)
        for (int i = 0; i < 8; i++) {
            char ch = POINTER[y][i];
            if (ch == ' ') continue;
            p.setColor(ch == '#' ? 0xff806010 : GOLD);
            c.drawRect(left + i * k, top + y * k, left + (i + 1) * k, top + (y + 1) * k, p);
        }
}

void gauge(Canvas& c, float x, float y, float w, float h, float frac) {
    frac = std::max(0.0f, std::min(1.0f, frac));
    p.setColor(0xff302830);
    c.drawRect(x, y, x + w, y + h, p);
    p.setColor(frac > 0.5f ? 0xff58c858 : frac > 0.25f ? 0xfff0c040 : 0xffe84838);
    c.drawRect(x, y, x + w * frac, y + h, p);
}

std::wstring title(const std::wstring& s) {
    if (s.empty()) return L"?";
    return std::wstring(1, static_cast<wchar_t>(std::towupper(s[0]))) + s.substr(1);
}

}  // namespace DqStyle
}  // namespace pchud
