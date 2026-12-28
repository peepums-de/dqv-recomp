package com.dq5thor.app;

import android.content.Context;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.RectF;
import android.view.MotionEvent;
import android.view.View;

import java.util.ArrayList;

/**
 * The monster book in the game's look: one window, a title line, then every
 * monster met with times defeated, EXP, gold and the drop ("???" until one
 * has dropped or more than 10 were defeated, unless Settings shows them).
 * Drag or the D-pad (move()) moves the list; the Back button closes it.
 * A monster defeated before can be fought again (the Fight button or A):
 * the battle starts once the hero is free in the field.
 */
final class BookView extends View {
    interface Fight { void run(int entry); }
    private final GameFont font = GameFont.shared;
    private final ArrayList<String[]> rows = new ArrayList<>();  // name defeated exp gold drop resistances entry
    private final Runnable close;
    private final Fight fight;
    private int selected;
    private final ArrayList<float[]> rowSpans = new ArrayList<>();  // each row's top and bottom (list coordinates)
    private final RectF fightBox = new RectF();
    private boolean fightDown;
    private float listH, listTop;  // the list's visible height and top (view pixels)
    private int total, defeated, dropsFound;  // the book's completion
    private float k = 3, scrollY, maxScroll, lastY, downY;
    private boolean dragging;
    private final RectF win = new RectF(), back = new RectF();
    private boolean backDown;

    BookView(Context c, String text, Runnable close, Fight fight) {
        super(c);
        this.close = close;
        this.fight = fight;
        for (String line : (text == null ? "" : text).split("\n")) {
            String[] f = line.split("\t", -1);
            if (f.length < 8) continue;
            total++;
            if (!f[2].equals("0")) defeated++;
            if (!f[3].equals("0")) dropsFound++;
            if (!f[7].equals("1")) continue;
            String drop = f[6].equals("?") ? "???" : f[6].isEmpty() ? "None" : DqStyle.title(f[6]);
            rows.add(new String[] {DqStyle.title(f[1]), f[2], f[4], f[5], drop, f.length > 8 ? f[8] : "", f[0]});
        }
    }

    /** Scrolls by dy view pixels (a drag). */
    void scroll(float dy) {
        scrollY = Math.max(0, Math.min(maxScroll, scrollY + dy));
        invalidate();
    }

    /** The D-pad: the selection moves by d rows, the list follows it. */
    void move(int d) {
        if (rows.isEmpty()) return;
        selected = Math.max(0, Math.min(rows.size() - 1, selected + d));
        if (selected < rowSpans.size()) {
            float[] s = rowSpans.get(selected);
            if (s[0] < scrollY) scrollY = s[0];
            if (s[1] > scrollY + listH) scrollY = s[1] - listH;
            scrollY = Math.max(0, Math.min(maxScroll, scrollY));
        }
        invalidate();
    }

    /** Whether the selected monster can be fought again (defeated before). */
    private boolean canFight() {
        return selected < rows.size() && !rows.get(selected)[1].equals("0");
    }

    /** A: fight the selected monster again. */
    void fightSelected() {
        if (!canFight()) return;
        fight.run(Integer.parseInt(rows.get(selected)[6]));
    }

    @Override protected void onDraw(Canvas c) {
        float w = getWidth(), h = getHeight();
        k = PanelView.scale(w, h);
        int lh = font.cellH + 2, row = 2 * lh + 3, W = (int) (w / k), H = (int) (h / k), m = 4;
        float ox = (w - W * k) / 2, oy = (h - H * k) / 2;
        c.drawColor(Color.BLACK);
        win.set(ox + m * k, oy + m * k, ox + (W - m) * k, oy + (H - m - 32) * k);
        back.set(ox + (W - m - 80) * k, oy + (H - m - 30) * k, ox + (W - m) * k, oy + (H - m) * k);
        fightBox.set(back.left - 124 * k, back.top, back.left - 4 * k, back.bottom);
        DqStyle.window(c, win, k, DqStyle.FILL);
        float x = win.left + 14 * k, y = win.top + 6 * k;
        // columns (right edges), then the drop on a second line
        float cGold = win.right - 12 * k, cExp = cGold - 48 * k, cDef = cExp - 46 * k;
        font.setColor(DqStyle.TEXT);
        font.draw(c, "Monster book", x, y, k);
        font.setColor(DqStyle.DIM);
        // completion: met, defeated, drops found, of all the book's monsters
        font.drawRight(c, rows.size() + " met  " + defeated + " beaten  " + dropsFound + " drops  of " + total,
                win.right - 8 * k, y, k);
        y += lh * k;
        font.draw(c, "Defeated", cDef - font.width("Defeated", k), y, k);
        font.drawRight(c, "EXP", cExp, y, k);
        font.drawRight(c, "Gold", cGold, y, k);
        int div = Math.round((y - win.top) / k) + lh;
        DqStyle.divider(c, win, k, div);
        float listTop = win.top + (div + 5) * k, listBottom = win.bottom - 5 * k;
        float xl = x + 12 * k, xr = win.right - 10 * k;
        ArrayList<ArrayList<String[]>> resist = new ArrayList<>();
        float listH = 0;
        for (String[] r : rows) {
            ArrayList<String[]> lines = resistLines(r[5], xl, xr);
            resist.add(lines);
            listH += (row + lines.size() * lh) * k;
        }
        maxScroll = Math.max(0, listH - (listBottom - listTop));
        scrollY = Math.min(scrollY, maxScroll);
        this.listH = listBottom - listTop;
        this.listTop = listTop;
        rowSpans.clear();
        float at = 0;
        for (ArrayList<String[]> lines : resist) {
            float rh = (row + lines.size() * lh) * k;
            rowSpans.add(new float[] {at, at + rh});
            at += rh;
        }
        c.save();
        c.clipRect(win.left, listTop, win.right, listBottom);
        y = listTop - scrollY;
        if (rows.isEmpty()) {
            font.setColor(DqStyle.TEXT);
            font.draw(c, total == 0 ? "The book is still being read." : "No monsters met yet.", x, y, k);
        }
        for (int i = 0; i < rows.size(); i++) {
            String[] r = rows.get(i);
            ArrayList<String[]> lines = resist.get(i);
            float rowH = (row + lines.size() * lh) * k;
            if (y + rowH >= listTop && y <= listBottom) {
                if (i == selected) DqStyle.pointer(c, x - 2 * k, y + font.cellH * k / 2, k);
                font.setColor(i == selected ? DqStyle.GOLD : DqStyle.TEXT);
                fit(c, r[0], x, y, cDef - 24 * k);
                font.drawRight(c, r[1], cDef, y, k);
                font.drawRight(c, r[2], cExp, y, k);
                font.drawRight(c, r[3], cGold, y, k);
                float y2 = y + lh * k;
                font.setColor(DqStyle.DIM);
                float dx = font.draw(c, "Drop", x + 12 * k, y2, k) + 6 * k;
                font.setColor(r[4].equals("???") ? DqStyle.DIM : DqStyle.TEXT);
                fit(c, r[4], dx, y2, win.right - 10 * k);
                for (String[] l : lines) {  // the resistances: label, then the families
                    y2 += lh * k;
                    font.setColor(DqStyle.DIM);
                    font.draw(c, l[0], xl, y2, k);
                    font.setColor(DqStyle.TEXT);
                    font.draw(c, l[1], xl + LABEL_W * k, y2, k);
                }
            }
            y += rowH;
        }
        c.restore();
        if (maxScroll > 0) {  // where in the list: a thin bar on the right
            float track = listBottom - listTop, bar = Math.max(8 * k, track * track / (track + maxScroll));
            float by = listTop + (track - bar) * scrollY / maxScroll;
            DqStyle.gauge(c, win.right - 6 * k, by, k, bar, 1);
        }
        // the keys, as on the other pages, where the buttons leave room (the bottom screen has none)
        final String hint = "Up/Down: choose   Left/Right: skip five";
        RectF hintBox = new RectF(win.left, back.top, fightBox.left - 4 * k, back.bottom);
        if (hintBox.width() >= font.width(hint, k) + 16 * k) {
            DqStyle.window(c, hintBox, k, DqStyle.FILL_SEE);
            font.setColor(DqStyle.DIM);
            font.draw(c, hint, hintBox.left + 10 * k, hintBox.centerY() - font.cellH * k / 2, k);
        }
        DqStyle.window(c, fightBox, k, fightDown ? 0xff283048 : DqStyle.FILL_SEE);
        font.setColor(canFight() ? DqStyle.TEXT : DqStyle.DIM);
        String fl = canFight() ? "Fight again  A" : "Not defeated yet";
        font.draw(c, fl, fightBox.centerX() - font.width(fl, k) / 2, fightBox.centerY() - font.cellH * k / 2, k);
        DqStyle.window(c, back, k, backDown ? 0xff283048 : DqStyle.FILL_SEE);
        font.setColor(DqStyle.TEXT);
        float bw = font.width("Back", k), hw = font.width("B", k);
        font.draw(c, "Back", back.centerX() - (bw + hw + 8 * k) / 2, back.centerY() - font.cellH * k / 2, k);
        font.setColor(DqStyle.DIM);
        font.draw(c, "B", back.centerX() + (bw - hw + 8 * k) / 2, back.centerY() - font.cellH * k / 2, k);
    }

    private static final int LABEL_W = 46;  // DS pixels for "Immune" and the like
    private static final String[] LEVEL = {"", "Some", "Strong", "Immune"};

    /**
     * The monster's resistances ("name:level,..." from the game's data) as
     * lines of {label, families}: immune first, then strong, then some,
     * wrapped to the width (a wrapped line has no label).
     */
    private ArrayList<String[]> resistLines(String spec, float x, float xr) {
        ArrayList<String[]> out = new ArrayList<>();
        if (spec == null || spec.isEmpty()) return out;
        String[] items = spec.split(",");
        float maxW = xr - x - LABEL_W * k;
        for (int level = 3; level >= 1; level--) {
            StringBuilder line = new StringBuilder();
            String label = LEVEL[level];
            for (String it : items) {
                int colon = it.lastIndexOf(':');
                if (colon < 0 || !it.substring(colon + 1).equals(String.valueOf(level))) continue;
                String name = it.substring(0, colon);
                String next = line.length() == 0 ? name : line + ", " + name;
                if (line.length() > 0 && font.width(next + ",", k) > maxW) {
                    out.add(new String[] {label, line + ","});
                    label = "";
                    line.setLength(0);
                    line.append(name);
                } else {
                    line.setLength(0);
                    line.append(next);
                }
            }
            if (line.length() > 0) out.add(new String[] {label, line.toString()});
        }
        return out;
    }

    private void fit(Canvas c, String t, float x, float y, float xr) { font.drawFit(c, t, x, y, xr, k); }

    @Override public boolean onTouchEvent(MotionEvent e) {
        float y = e.getY();
        switch (e.getActionMasked()) {
            case MotionEvent.ACTION_DOWN:
                backDown = back.contains(e.getX(), y);
                fightDown = fightBox.contains(e.getX(), y);
                lastY = downY = y;
                dragging = false;
                invalidate();
                return true;
            case MotionEvent.ACTION_MOVE:
                if (Math.abs(y - downY) > 12 * k) dragging = true;
                if (dragging && !backDown && !fightDown) scroll(lastY - y);
                lastY = y;
                return true;
            case MotionEvent.ACTION_UP:
                if (backDown && back.contains(e.getX(), y)) close.run();
                else if (fightDown && fightBox.contains(e.getX(), y)) fightSelected();
                else if (!dragging && y >= listTop && y < win.bottom) {  // a tap on a row selects it
                    float at = y - listTop + scrollY;
                    for (int i = 0; i < rowSpans.size(); i++)
                        if (at >= rowSpans.get(i)[0] && at < rowSpans.get(i)[1]) selected = i;
                }
                backDown = fightDown = false;
                invalidate();
                return true;
            case MotionEvent.ACTION_CANCEL:
                backDown = fightDown = false;
                invalidate();
                return true;
            default:
                return true;
        }
    }
}
