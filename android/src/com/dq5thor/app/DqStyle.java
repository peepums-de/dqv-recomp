package com.dq5thor.app;

import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.Paint;
import android.graphics.RectF;

/**
 * The game's window look, drawn in its own pixels: from the outside in, a
 * light grey line, a white line and a dark grey line, with stepped corners,
 * around a black (or see-through dark) fill; the gold pointer the game puts
 * by the chosen command. Sizes are in DS pixels, k view pixels each.
 */
final class DqStyle {
    static final int GREY = 0xffbab2b2, WHITE = 0xfffbfbfb, DARK = 0xff414141;
    static final int FILL = Color.BLACK, FILL_SEE = 0xd8101418;  // the command buttons let the scene show
    static final int TEXT = 0xfff8f8f8, DIM = 0xff9a9aa0, GOLD = 0xfff8d048, RED = 0xfff86048, ORANGE = 0xfff8a830;
    static final int FRAME = 3;  // the frame's width in DS pixels

    private static final Paint p = new Paint();  // no anti-aliasing: sharp pixels

    private DqStyle() {}

    private static void px(Canvas c, RectF r, float k, int x0, int y0, int x1, int y1, int color) {
        p.setColor(color);
        c.drawRect(r.left + x0 * k, r.top + y0 * k, r.left + x1 * k, r.top + y1 * k, p);
    }

    /** A window over r (its size a whole number of DS pixels at k). */
    static void window(Canvas c, RectF r, float k, int fill) {
        int w = Math.round(r.width() / k), h = Math.round(r.height() / k);
        if (w < 8 || h < 8) return;
        c.save();
        c.clipRect(r.left + 3 * k, r.top + 3 * k, r.left + (w - 3) * k, r.top + (h - 3) * k,
                android.graphics.Region.Op.DIFFERENCE);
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

    /** A dividing line across the window at DS row y (from the window's top), joined to the frame. */
    static void divider(Canvas c, RectF r, float k, int y) {
        int w = Math.round(r.width() / k);
        px(c, r, k, 3, y, w - 3, y + 1, GREY);
        px(c, r, k, 2, y + 1, w - 2, y + 2, WHITE);
        px(c, r, k, 3, y + 2, w - 3, y + 3, DARK);
    }

    // the pointer, 8x7: '#' its dark edge, '+' gold
    private static final String[] POINTER = {
        "##      ",
        "#+##    ",
        "#++###  ",
        "#+++++##",
        "#++###  ",
        "#+##    ",
        "##      ",
    };

    /** The gold pointer with its tip at (x, cy). */
    static void pointer(Canvas c, float x, float cy, float k) {
        float left = x - 8 * k, top = cy - 3.5f * k;
        for (int y = 0; y < POINTER.length; y++)
            for (int i = 0; i < 8; i++) {
                char ch = POINTER[y].charAt(i);
                if (ch == ' ') continue;
                p.setColor(ch == '#' ? 0xff806010 : GOLD);
                c.drawRect(left + i * k, top + y * k, left + (i + 1) * k, top + (y + 1) * k, p);
            }
    }

    /** An HP gauge: dark trough, green/yellow/red by what is left. */
    static void gauge(Canvas c, float x, float y, float w, float h, float frac) {
        frac = Math.max(0, Math.min(1, frac));
        p.setColor(0xff302830);
        c.drawRect(x, y, x + w, y + h, p);
        p.setColor(frac > 0.5f ? 0xff58c858 : frac > 0.25f ? 0xfff0c040 : 0xffe84838);
        c.drawRect(x, y, x + w * frac, y + h, p);
    }

    /** The game's in-sentence names ("slime") as titles. */
    static String title(String s) {
        if (s == null || s.isEmpty()) return "?";
        return Character.toUpperCase(s.charAt(0)) + s.substring(1);
    }
}
