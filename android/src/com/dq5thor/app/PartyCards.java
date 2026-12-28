package com.dq5thor.app;

import android.graphics.Canvas;
import android.graphics.Paint;
import android.graphics.RectF;

/**
 * The party's windows, the same on the bottom screen (PanelView) and, with one
 * display, over the game (HudView): name, HP and MP out of their maximum,
 * level, a poison or curse tag; the gold with the play time and a walking
 * effect's steps. As the PC's (pc/host/panel.cpp). k view pixels a DS pixel.
 */
final class PartyCards {
    private static final Paint back = new Paint();

    private PartyCards() {}

    private static GameFont font() { return GameFont.shared; }

    /** Text colour of a member by HP, as the game turns its status windows. */
    static int hpColor(int hp, int hpMax) {
        return hp == 0 ? DqStyle.RED : hp * 4 <= hpMax ? DqStyle.ORANGE : DqStyle.TEXT;
    }

    /** A member's status bits (1 poison, 2 strong poison, 4 cursed) as a short tag (a curse first), or null. */
    static String statusTag(int bits) {
        if ((bits & 4) != 0) return "CRS";
        if ((bits & 3) != 0) return "PSN";
        return null;
    }

    static int statusColor(int bits) {
        if ((bits & 4) != 0) return 0xffc080f8;   // cursed: purple
        if ((bits & 2) != 0) return 0xff60c8a0;   // badly poisoned: deep green
        return 0xff88e070;                        // poisoned: green
    }

    /**
     * Member i of `party` (MainActivity.nativeParty) in r. gold: the name in gold (the one chosen);
     * low: a battle's shorter window, without the level, the tag on a tab over its lower edge.
     */
    static void card(Canvas c, RectF r, float k, String name, int[] party, int i, int status, boolean gold, boolean low,
                     int fill) {
        GameFont font = font();
        int lh = font.cellH + 2;
        int lv = party[1 + 6 * i], hp = party[2 + 6 * i], hpMax = party[3 + 6 * i], mp = party[4 + 6 * i],
                mpMax = party[5 + 6 * i];
        DqStyle.window(c, r, k, fill);
        float x = r.left + 6 * k, xr = r.right - 6 * k, y = r.top + 5 * k;
        String tag = statusTag(status);
        font.setColor(gold ? DqStyle.GOLD : hpColor(hp, hpMax));
        font.drawFit(c, name, x, y, xr, k);
        DqStyle.divider(c, r, k, 7 + lh);
        y = r.top + (12 + lh) * k;
        font.setColor(hpColor(hp, hpMax));
        font.draw(c, "HP", x, y, k);
        font.drawRight(c, hp + "/" + hpMax, xr, y, k);
        y += lh * k;
        font.draw(c, "MP", x, y, k);
        font.drawRight(c, mp + "/" + mpMax, xr, y, k);
        y += lh * k;
        if (!low) {  // the level, and the status on its line (the name keeps its room)
            font.draw(c, "Lv. " + lv, x, y, k);
            if (tag != null) {
                font.setColor(statusColor(status));
                font.drawRight(c, tag, xr, y, k);
            }
        } else if (tag != null) {
            float tw = font.width(tag, k), th = font.cellH * k;
            RectF t = new RectF(r.right - 14 * k - tw, r.bottom - 5 * k, r.right - 4 * k, r.bottom - 5 * k + th + 4 * k);
            back.setColor(0xff101418);
            c.drawRect(t, back);
            font.setColor(statusColor(status));
            font.draw(c, tag, t.left + 5 * k, t.top + 2 * k, k);
        }
        if (gold && low) DqStyle.pointer(c, x, r.top + 5 * k + font.cellH * k / 2, k);
    }

    /** The gold and the play time; effect: a walking effect (holy water and its kin) and its steps left, or null. */
    static void gold(Canvas c, RectF r, float k, int gold, int seconds, String effect, String steps, int fill) {
        GameFont font = font();
        int lh = font.cellH + 2;
        DqStyle.window(c, r, k, fill);
        float x = r.left + 6 * k, xr = r.right - 6 * k, y;
        // (in the middle of a taller window)
        y = r.top + Math.max(3, (float) Math.floor((r.height() / k - (effect == null ? 2 : 4) * lh) / 2)) * k;
        final String coin = "\u246A";  // the game's coin
        float gw = font.width(coin, k);
        font.setColor(DqStyle.TEXT);
        font.drawRight(c, String.valueOf(gold), xr - gw - 2 * k, y, k);
        font.setColor(DqStyle.GOLD);
        font.draw(c, coin, xr - gw, y, k);
        y += lh * k;
        font.setColor(DqStyle.DIM);
        font.drawRight(c, seconds / 3600 + ":" + String.format("%02d", seconds / 60 % 60), xr, y, k);
        if (effect == null) return;
        y += lh * k;
        font.setColor(DqStyle.GOLD);
        font.drawFit(c, DqStyle.title(effect), x, y, xr, k);
        y += lh * k;
        font.setColor(DqStyle.TEXT);
        int left;
        try { left = Integer.parseInt(steps); } catch (NumberFormatException e) { left = -1; }
        font.drawRight(c, left < 0 ? "On" : left + " steps", xr, y, k);
    }
}
