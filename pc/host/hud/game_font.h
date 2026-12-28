// PC host: GameFont.java (the Thor app) in C++, kept close to it so fixes
// can be mirrored. The game's font, glyph by glyph from memory (never
// shipped), each a bitmap drawn with sharp pixels. Before the game has loaded
// its font, text falls back to a serif typeface of the same height. Shared by
// the message box and the windows.
#pragma once
#include <memory>
#include <string>
#include <unordered_map>

#include "canvas.h"

namespace pchud {

class GameFont {
public:
    static GameFont& shared();

    struct Glyph {
        std::unique_ptr<Bitmap> bmp;
        int left = 0, charW = 0;
    };
    std::unordered_map<int, std::unique_ptr<Glyph>> cache;
    Paint paint;
    int cellH = 16;

    /** True once the game's font can be read. */
    bool ready() { return get('A') != nullptr; }

    const Glyph* get(int c);

    float width(const std::wstring& t, int from, int to, float k);
    float width(const std::wstring& t, float k) { return width(t, 0, static_cast<int>(t.size()), k); }

    /** The glyphs' colour (white in the game's palette is multiplied by it). */
    void setColor(uint32_t color);

    /** Draws t[from, to) with its cells' tops at y, k view pixels a font pixel. */
    float draw(Canvas& c, const std::wstring& t, int from, int to, float x, float y, float k);
    float draw(Canvas& c, const std::wstring& t, float x, float y, float k) {
        return draw(c, t, 0, static_cast<int>(t.size()), x, y, k);
    }
    /** Draws t with its right edge at x. */
    void drawRight(Canvas& c, const std::wstring& t, float x, float y, float k) { draw(c, t, x - width(t, k), y, k); }
    /** Draws t from x at scale k, cut short with "..." where it would pass xr. */
    void drawFit(Canvas& c, const std::wstring& t, float x, float y, float xr, float k) {
        if (x + width(t, k) <= xr) {
            draw(c, t, x, y, k);
            return;
        }
        int end = static_cast<int>(t.size());
        while (end > 1 && x + width(t, 0, end, k) + width(L"...", k) > xr) end--;
        draw(c, t.substr(0, end) + L"...", x, y, k);
    }
    /** Draws t centred on cx. */
    void drawCentred(Canvas& c, const std::wstring& t, float cx, float y, float k) {
        draw(c, t, cx - width(t, k) / 2, y, k);
    }

private:
    GameFont();
    Paint fallback{Paint::ANTI_ALIAS_FLAG};
    RectF r;
    Paint coin;  // the gold coin character: gold, as the game colours it
    uint32_t tint = Color::WHITE;
};

}  // namespace pchud
