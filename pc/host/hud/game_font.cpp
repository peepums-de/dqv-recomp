// PC host: GameFont.java in C++ (see game_font.h).
#include "game_font.h"

#include <cmath>
#include <vector>

#include "hud_native.h"

namespace pchud {
namespace {
int jround(float v) { return static_cast<int>(std::floor(v + 0.5f)); }  // Java's Math.round
}  // namespace

GameFont& GameFont::shared() {
    static GameFont s_font;
    return s_font;
}

GameFont::GameFont() {
    paint.setFilterBitmap(false);
    coin.setFilterBitmap(false);
    coin.setColorFilter(ColorFilter::lighting(0xf8d048, 0));
    fallback.setTypeface(Paint::SERIF);
}

const GameFont::Glyph* GameFont::get(int c) {
    auto it = cache.find(c);
    if (it != cache.end()) return it->second.get();
    std::vector<uint32_t> a;
    if (c == ' ' || c == 0x3000) {  // the game draws no glyph for spaces, only moves on (drawBgChar)
        if (!native_glyph('A', a)) return nullptr;
        std::unique_ptr<Glyph> g(new Glyph);
        g->charW = c == ' ' ? 4 : 10;
        return (cache[c] = std::move(g)).get();
    }
    if (!native_glyph(c, a) || a.size() < 5) return nullptr;
    std::unique_ptr<Glyph> g(new Glyph);
    int w = static_cast<int>(a[0]), h = static_cast<int>(a[1]);
    if (w <= 0 || h <= 0 || a.size() < 5 + static_cast<size_t>(w) * h) return nullptr;
    cellH = h;
    g->bmp = Bitmap::createBitmap(a.data(), 5, w, w, h);
    g->left = static_cast<int32_t>(a[2]);
    g->charW = static_cast<int32_t>(a[4]);
    return (cache[c] = std::move(g)).get();
}

float GameFont::width(const std::wstring& t, int from, int to, float k) {
    if (!ready()) {
        fallback.setTextSize(cellH * k * 0.8f);
        return fallback.measureText(t, from, to);
    }
    float x = 0;
    for (int i = from; i < to; i++) {
        const Glyph* g = get(t[i]);
        if (g) x += g->charW * k;
    }
    return x;
}

void GameFont::setColor(uint32_t color) {
    if (color == tint) return;
    tint = color;
    paint.setColorFilter(color == Color::WHITE ? ColorFilter::none() : ColorFilter::lighting(color & 0xffffff, 0));
    paint.setAlpha(Color::alpha(color));
}

float GameFont::draw(Canvas& c, const std::wstring& t, int from, int to, float x, float y, float k) {
    if (!ready()) {
        fallback.setTextSize(cellH * k * 0.8f);
        fallback.setColor(tint);
        c.drawText(t, from, to, x, y + cellH * k * 0.8f, fallback);
        return x + fallback.measureText(t, from, to);
    }
    for (int i = from; i < to; i++) {
        const Glyph* g = get(t[i]);
        if (!g) continue;
        if (!g->bmp) {
            x += g->charW * k;
            continue;
        }
        float gx = static_cast<float>(jround(x + g->left * k));
        r.set(gx, static_cast<float>(jround(y)), gx + g->bmp->getWidth() * k, jround(y) + g->bmp->getHeight() * k);
        c.drawBitmap(*g->bmp, nullptr, r, t[i] == 0x246A ? &coin : &paint);
        x += g->charW * k;
    }
    return x;
}

}  // namespace pchud
