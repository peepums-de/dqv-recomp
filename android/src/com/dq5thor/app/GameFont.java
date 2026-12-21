package com.dq5thor.app;

import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.LightingColorFilter;
import android.graphics.Paint;
import android.graphics.RectF;
import android.graphics.Typeface;

/**
 * The game's font, glyph by glyph from memory (never shipped), each a bitmap
 * drawn with sharp pixels. Before the game has loaded its font, text falls
 * back to a serif typeface of the same height. Shared by the top screen's
 * message box and the bottom screen's windows (all on the UI thread).
 */
final class GameFont {
    static final GameFont shared = new GameFont();

    static final class Glyph { Bitmap bmp; int left, charW; }
    final java.util.HashMap<Integer, Glyph> cache = new java.util.HashMap<>();
    final Paint paint = new Paint();
    private final Paint fallback = new Paint(Paint.ANTI_ALIAS_FLAG);
    private final RectF r = new RectF();
    private final Paint coin = new Paint();  // the gold coin character: gold, as the game colours it
    private int tint = Color.WHITE;
    int cellH = 16;

    private GameFont() {
        paint.setFilterBitmap(false);
        coin.setFilterBitmap(false);
        coin.setColorFilter(new LightingColorFilter(0xf8d048, 0));
        fallback.setTypeface(Typeface.create(Typeface.SERIF, Typeface.NORMAL));
    }

    /** True once the game's font can be read. */
    boolean ready() { return get('A') != null; }

    Glyph get(int c) {
        Glyph g = cache.get(c);
        if (g != null) return g;
        if (c == ' ' || c == 0x3000) {  // the game draws no glyph for spaces, only moves on (drawBgChar)
            if (HudView.nativeGlyph('A') == null) return null;
            g = new Glyph();
            g.charW = c == ' ' ? 4 : 10;
            cache.put(c, g);
            return g;
        }
        int[] a = HudView.nativeGlyph(c);
        if (a == null || a.length < 5) return null;
        int w = a[0], h = a[1];
        if (w <= 0 || h <= 0 || a.length < 5 + w * h) return null;  // (as game_font.cpp)
        g = new Glyph();
        cellH = h;
        g.bmp = Bitmap.createBitmap(a, 5, w, w, h, Bitmap.Config.ARGB_8888);
        g.left = a[2];
        g.charW = a[4];
        cache.put(c, g);
        return g;
    }

    float width(CharSequence t, int from, int to, float k) {
        if (!ready()) {
            fallback.setTextSize(cellH * k * 0.8f);
            return fallback.measureText(t, from, to);
        }
        float x = 0;
        for (int i = from; i < to; i++) { Glyph g = get(t.charAt(i)); if (g != null) x += g.charW * k; }
        return x;
    }

    float width(CharSequence t, float k) { return width(t, 0, t.length(), k); }

    /** The glyphs' colour (white in the game's palette is multiplied by it). */
    void setColor(int color) {
        if (color == tint) return;
        tint = color;
        paint.setColorFilter(color == Color.WHITE ? null
                : new LightingColorFilter(color & 0xffffff, 0));
        paint.setAlpha(Color.alpha(color));
    }

    /** Draws t[from, to) with its cells' tops at y, k view pixels a font pixel. */
    float draw(Canvas c, CharSequence t, int from, int to, float x, float y, float k) {
        if (!ready()) {
            fallback.setTextSize(cellH * k * 0.8f);
            fallback.setColor(tint);
            c.drawText(t, from, to, x, y + cellH * k * 0.8f, fallback);
            return x + fallback.measureText(t, from, to);
        }
        for (int i = from; i < to; i++) {
            Glyph g = get(t.charAt(i));
            if (g == null) continue;
            if (g.bmp == null) { x += g.charW * k; continue; }
            float gx = Math.round(x + g.left * k);
            r.set(gx, Math.round(y), gx + g.bmp.getWidth() * k, Math.round(y) + g.bmp.getHeight() * k);
            c.drawBitmap(g.bmp, null, r, t.charAt(i) == 0x246A ? coin : paint);
            x += g.charW * k;
        }
        return x;
    }

    float draw(Canvas c, CharSequence t, float x, float y, float k) { return draw(c, t, 0, t.length(), x, y, k); }

    /** Draws t with its right edge at x. */
    void drawRight(Canvas c, CharSequence t, float x, float y, float k) { draw(c, t, x - width(t, k), y, k); }

    /** Draws t centred on cx. */
    void drawCentred(Canvas c, CharSequence t, float cx, float y, float k) { draw(c, t, cx - width(t, k) / 2, y, k); }

    /** Draws t from x at scale k, cut short with "..." where it would pass xr. */
    void drawFit(Canvas c, String t, float x, float y, float xr, float k) {
        if (x + width(t, k) <= xr) { draw(c, t, x, y, k); return; }
        int end = t.length();
        while (end > 1 && x + width(t, 0, end, k) + width("...", k) > xr) end--;
        draw(c, t.substring(0, end) + "...", x, y, k);
    }
}
