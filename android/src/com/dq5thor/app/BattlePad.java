package com.dq5thor.app;

import android.content.Context;
import android.graphics.Canvas;
import android.graphics.RectF;
import android.view.MotionEvent;
import android.view.View;

import java.nio.charset.StandardCharsets;
import java.util.ArrayList;

/**
 * The battle's open menu as big touch buttons on the bottom screen (like the
 * Pokemon DS games): the commands, then their choices, then the targets.
 * Read from the same description as the HD layer (HudView.nativeHud): the
 * window holding the game's cursor, its texts (or name plates) as a grid.
 * A tap moves the game's cursor there with the D-pad and presses A, so the
 * game's own menus decide. Visible only during a battle; the panel's other
 * buttons show otherwise (see onVisible).
 */
public class BattlePad extends View {
    interface Listener { void onBattle(boolean inBattle); }

    private static final int A = MainActivity.A, B = MainActivity.B, RIGHT = MainActivity.RIGHT, LEFT = MainActivity.LEFT,
            UP = MainActivity.UP, DOWN = MainActivity.DOWN;

    private static final class Item {
        String label;
        float x, y;     // DS position (256x384)
        int row, col;
        RectF box = new RectF();
    }

    private final ArrayList<Item> items = new ArrayList<>();
    private int current = -1;      // the item the game's cursor is on
    private boolean battle;
    private String title;          // the acting character
    private String lastActor;      // the last one seen (its name box shows beside later menus)
    // the party's names, from the status cards on the top screen: the actor's name box is
    // told from a list's left column (spells, items at x 26) by these
    private final java.util.HashSet<String> party = new java.util.HashSet<>();
    private boolean targets;       // the choice is between enemy groups (their name plates)
    private final RectF back = new RectF(), prev = new RectF(), next = new RectF();
    // the spell or item list's page and page count (2x3 a page: the game turns a
    // page with Left / Right past the grid's edge); pages 0: not paged
    private int page, pages;
    private Listener listener;
    private String shown = "";  // what the buttons show (redrawn when it changes)
    private long lastTap;

    // the description read 8 times a second while the view is on a window
    private final Runnable poll = new Runnable() { @Override public void run() {
        refresh();
        postDelayed(this, 120);
    } };

    public BattlePad(Context c) { super(c); }

    @Override protected void onAttachedToWindow() {
        super.onAttachedToWindow();
        post(poll);
    }

    @Override protected void onDetachedFromWindow() {
        removeCallbacks(poll);
        super.onDetachedFromWindow();
    }

    void setListener(Listener l) { listener = l; }

    private static void cluster(ArrayList<Float> list, float v, float tol) {
        for (float u : list) if (Math.abs(u - v) <= tol) return;
        list.add(v);
    }

    private static int index(ArrayList<Float> list, float v, float tol) {
        for (int k = 0; k < list.size(); k++) if (Math.abs(list.get(k) - v) <= tol) return k;
        return 0;
    }

    /** Reads the description and rebuilds the buttons. */
    private void refresh() {
        // outside battles only the start of one matters: HudView sees it first (each frame)
        if (!battle && !HudView.battleNow) return;
        String desc;
        try { desc = new String(HudView.nativeHud(), StandardCharsets.UTF_8); } catch (Throwable e) { return; }
        boolean inBattle = false;
        ArrayList<float[]> panels = new ArrayList<>(), cursors = new ArrayList<>();
        ArrayList<String[]> texts = new ArrayList<>(), labels = new ArrayList<>();
        page = pages = 0;
        for (String row : desc.split("\n")) {
            String[] f = row.split("\t", -1);
            if (f[0].equals("mode")) inBattle = f.length > 1 && f[1].equals("battle");
            else if (f[0].equals("page") && f.length >= 3) { page = (int) HudView.num(f[1]); pages = (int) HudView.num(f[2]); }
            else if (f[0].equals("panel") && f.length >= 5)
                panels.add(new float[]{HudView.num(f[1]), HudView.num(f[2]), HudView.num(f[3]), HudView.num(f[4])});
            else if (f[0].equals("text") && f.length >= 5) texts.add(f);
            else if (f[0].equals("label") && f.length >= 4) labels.add(f);
            else if (f[0].equals("cursor") && f.length >= 3) cursors.add(new float[]{HudView.num(f[1]), HudView.num(f[2])});
        }
        // touching windows on one screen are one menu (the game draws the four battle
        // commands as four windows)
        for (boolean merged = true; merged; ) {
            merged = false;
            for (int i = 0; i < panels.size() && !merged; i++)
                for (int j = i + 1; j < panels.size() && !merged; j++) {
                    float[] a = panels.get(i), b = panels.get(j);
                    if ((a[1] < 192) != (b[1] < 192)) continue;
                    if (a[0] <= b[0] + b[2] && b[0] <= a[0] + a[2] && a[1] <= b[1] + b[3] && b[1] <= a[1] + a[3]) {
                        float x0 = Math.min(a[0], b[0]), y0 = Math.min(a[1], b[1]);
                        float x1 = Math.max(a[0] + a[2], b[0] + b[2]), y1 = Math.max(a[1] + a[3], b[1] + b[3]);
                        panels.set(i, new float[]{x0, y0, x1 - x0, y1 - y0});
                        panels.remove(j);
                        merged = true;
                    }
                }
        }
        party.clear();
        for (String[] f : texts) {  // the cards' first line (y 128), names only
            float y = HudView.num(f[2]);
            if (y >= 120 && y < 140 && !f[4].contains("\n")) {
                String s = HudView.plain(f[4]).trim();
                if (s.replaceAll("[^A-Za-z]", "").length() >= 2) party.add(s);
            }
        }
        if (inBattle != battle) {
            battle = inBattle;
            if (listener != null) listener.onBattle(battle);
        }
        items.clear();
        current = -1;
        title = null;
        // several cursors can show (targeting: the targets' and the chosen command's tab):
        // the one on the longest list wins
        if (battle) {
            ArrayList<Item> best = new ArrayList<>();
            int bestCurrent = -1;
            String bestTitle = null;
            boolean bestTargets = false;
            for (float[] c0 : cursors) {
                float[] cur = c0, panel = null;
                for (float dy : new float[]{0, -192}) {  // the cursor may be given on the other screen
                    for (float[] p : panels)
                        if (c0[0] + 6 >= p[0] && c0[0] + 6 < p[0] + p[2] && c0[1] + dy >= p[1] && c0[1] + dy < p[1] + p[3]) {
                            panel = p;
                            cur = new float[]{c0[0], c0[1] + dy};
                            break;
                        }
                    if (panel != null) break;
                }
                if (panel == null) continue;
                items.clear();
                current = -1;
                title = null;
                targets = false;
                build(panel, cur, texts, labels);
                if (current >= 0 && items.size() > best.size()) {
                    best = new ArrayList<>(items);
                    bestCurrent = current;
                    bestTitle = title;
                    bestTargets = targets;
                }
            }
            items.clear();
            items.addAll(best);
            current = bestCurrent;
            title = bestTitle;
            targets = bestTargets;
        }
        StringBuilder now = new StringBuilder();
        now.append(current).append('|').append(title).append('|').append(targets).append('|').append(page).append('/')
                .append(pages);
        for (Item it : items) now.append('|').append(it.label).append(',').append(it.row).append(',').append(it.col);
        if (!now.toString().equals(shown)) {
            shown = now.toString();
            invalidate();
        }
    }

    private void build(float[] p, float[] cur, ArrayList<String[]> texts, ArrayList<String[]> labels) {
        for (String[] f : texts) {
            float x = HudView.num(f[1]), y = HudView.num(f[2]);
            if (x + 2 < p[0] || x + 2 >= p[0] + p[2] || y + 4 < p[1] || y + 4 >= p[1] + p[3]) continue;
            // words only: not the icons and numbers (HP, MP, the equipped mark) nor a
            // description (more than one line)
            if (f[4].contains("\n") || f[4].replaceAll("[^A-Za-z]", "").length() < 2) continue;
            String s = HudView.plain(f[4]).trim();
            if (s.isEmpty() || s.matches(".*[.!?]")) continue;  // a one-line description (a sentence)
            if (p[1] >= 192 && x < 40 && s.matches("[A-Za-z]{1,8}") && (party.isEmpty() || party.contains(s))) {
                title = lastActor = s;  // the actor
                continue;
            }
            if (s.equals(lastActor)) { title = s; continue; }  // its name box beside a later menu
            Item it = new Item();
            it.label = s;
            it.x = x;
            it.y = y;
            items.add(it);
        }
        // one area can hold several windows (the item list, the status, the command's
        // tab): only the block of lines around the cursor, gaps under 48 px (lists: 25,
        // the command rows more; the next window: 80 or more)
        if (!items.isEmpty()) {
            ArrayList<Float> ys = new ArrayList<>();
            for (Item it : items) ys.add(it.y);
            java.util.Collections.sort(ys);
            float lo = ys.get(0), hi = ys.get(0);
            float bestLo = Float.NaN, bestHi = Float.NaN;
            for (int k = 0; k <= ys.size(); k++) {
                if (k < ys.size() && ys.get(k) - hi <= 48) { hi = Math.max(hi, ys.get(k)); continue; }
                if (cur[1] >= lo - 6 && cur[1] <= hi + 18) { bestLo = lo; bestHi = hi; break; }
                if (k < ys.size()) lo = hi = ys.get(k);
            }
            if (!Float.isNaN(bestLo)) {
                ArrayList<Item> keep = new ArrayList<>();
                for (Item it : items) if (it.y >= bestLo && it.y <= bestHi) keep.add(it);
                items.clear();
                items.addAll(keep);
            }
        }
        boolean names = false;  // targets: the name plates in this window
        for (String[] f : labels) {
            float x = HudView.num(f[1]), y = HudView.num(f[2]);
            if (x >= p[0] && x < p[0] + p[2] && y + 4 >= p[1] && y + 4 < p[1] + p[3]) names = true;
        }
        if (names) {
            targets = true;
            items.clear();
            for (String[] f : labels) {
                float x = HudView.num(f[1]), y = HudView.num(f[2]);
                if (x < p[0] || x >= p[0] + p[2] || y + 4 < p[1] || y + 4 >= p[1] + p[3]) continue;
                Item it = new Item();
                it.label = HudView.plain(f[3]).trim();
                it.x = x;
                it.y = y + 8;  // the cursor points 8 px below a plate's top
                items.add(it);
            }
        }
        ArrayList<Float> rows = new ArrayList<>(), cols = new ArrayList<>();
        for (Item it : items) {  // name plates (enemy groups) are one row, left to right
            cluster(rows, names ? 0 : it.y, 10);  // two-line names start a few px higher
            cluster(cols, it.x, 5);
        }
        java.util.Collections.sort(rows);
        java.util.Collections.sort(cols);
        for (Item it : items) {
            it.row = index(rows, names ? 0 : it.y, 10);
            it.col = index(cols, it.x, 5);
        }
        // the item under the cursor: on its line, nearest to its right (plates: nearest line)
        float best = 1e9f;
        for (int k = 0; k < items.size(); k++) {
            Item it = items.get(k);
            float d = names ? Math.abs(cur[1] - it.y) * 1000 + Math.abs(cur[0] - it.x)  // the plate's own height
                    : (cur[1] >= it.y - 2 && cur[1] <= it.y + 14 && it.x >= cur[0] - 4) ? it.x - cur[0] : 1e9f;
            if (d < best) { best = d; current = k; }
        }
        if (names && best >= 11000) current = -1;
    }

    private final GameFont font = GameFont.shared;
    private float k = 3;  // view pixels a DS pixel, as the panel's

    @Override protected void onDraw(Canvas c) {
        float w = getWidth(), h = getHeight();
        if (!battle) return;
        View root = getRootView();
        k = PanelView.scale(root.getWidth(), root.getHeight());
        float pad = 2 * k;
        int rows = 0, cols = 0;
        for (Item it : items) { rows = Math.max(rows, it.row + 1); cols = Math.max(cols, it.col + 1); }
        float top = pad;
        // a heading line always (the party's menu has no actor): the buttons stay in place
        // from one menu to the next
        font.setColor(DqStyle.DIM);
        boolean party = false;  // the party's menu (Fight, Party, Tactics, Flee)
        for (Item it : items) party |= it.label.equals("Fight");
        font.draw(c, targets ? "Target" : title != null ? title + "'s turn" : party ? "Commands" : rows > 0 ? "Choose" : "",
                pad + 4 * k, top + 2 * k, k);
        boolean paged = paged();
        if (paged) font.drawRight(c, "Page " + (page + 1) + "/" + pages, w - pad - 4 * k, top + 2 * k, k);
        top += (font.cellH + 6) * k;
        float backH = 30 * k;
        back.set(pad, h - pad - backH, w - pad, h - pad);
        prev.setEmpty();
        next.setEmpty();
        if (paged) {  // Prev, Back, Next
            float bw = (w - pad * 4) / 3;
            prev.set(pad, back.top, pad + bw, back.bottom);
            back.set(prev.right + pad, back.top, prev.right + pad + bw, back.bottom);
            next.set(back.right + pad, back.top, w - pad, back.bottom);
        }
        // a list, one a row, when the names do not fit a grid button (items, spells) or
        // for the enemy groups; in the game's reading order (the cursor keys still go
        // by the game's rows and columns)
        boolean list = targets;
        if (rows > 0 && !list) {
            float gw = (w - pad * (cols + 1)) / cols;
            for (Item it : items) list |= font.width(it.label, k) > gw - 24 * k;
        }
        if (list && rows > 0) {
            int n = items.size();
            float gh = Math.min(h * 0.16f, (back.top - top - pad * n) / n);
            for (int k = 0; k < n; k++) {
                Item it = items.get(k);
                int order = 0;
                for (Item o : items) if (o.row < it.row || (o.row == it.row && o.col < it.col)) order++;
                float y = top + order * (gh + pad);
                it.box.set(pad, y, w - pad, y + gh);
                drawButton(c, it.box, it.label, k == current);
            }
        } else if (rows > 0) {
            float gw = (w - pad * (cols + 1)) / cols, gh = Math.min(h * 0.22f, (back.top - top - pad * rows) / rows);
            for (int k = 0; k < items.size(); k++) {
                Item it = items.get(k);
                float x = pad + it.col * (gw + pad), y = top + it.row * (gh + pad);
                it.box.set(x, y, x + gw, y + gh);
                drawButton(c, it.box, it.label, k == current);
            }
        } else {
            font.setColor(DqStyle.DIM);
            font.drawCentred(c, "...", w / 2, h * 0.4f, k);
        }
        drawButton(c, back, "Back", false);
        if (paged) {
            drawButton(c, prev, "Prev", false);
            drawButton(c, next, "Next", false);
        }
    }

    /** The cursor is in a paged list (spells, items), not on targets. */
    private boolean paged() {
        return battle && pages > 1 && !targets && current >= 0 && items.size() <= 6;
    }

    private final RectF snap = new RectF();

    /** A command window; the one the game's cursor is on gets the gold pointer. */
    private void drawButton(Canvas c, RectF r, String label, boolean on) {
        snap.set(Math.round(r.left), Math.round(r.top), 0, 0);
        snap.right = snap.left + Math.round(r.width() / k) * k;
        snap.bottom = snap.top + Math.round(r.height() / k) * k;
        DqStyle.window(c, snap, k, on ? 0xff283048 : DqStyle.FILL_SEE);
        float tw = font.width(label, k), tx = snap.centerX() - tw / 2, ty = snap.centerY() - font.cellH * k / 2;
        float maxW = snap.width() - 24 * k;
        String shown = label;
        if (tw > maxW) {  // cut long names short
            int end = label.length();
            while (end > 1 && font.width(label, 0, end, k) + font.width("...", k) > maxW) end--;
            shown = label.substring(0, end) + "...";
            tx = snap.centerX() - font.width(shown, k) / 2;
        }
        font.setColor(on ? DqStyle.GOLD : DqStyle.TEXT);
        font.draw(c, shown, tx, ty, k);
        if (on) DqStyle.pointer(c, tx - 2 * k, snap.centerY(), k);
    }

    @Override public boolean onTouchEvent(MotionEvent e) {
        if (!battle || e.getActionMasked() != MotionEvent.ACTION_UP) return battle;
        long now = android.os.SystemClock.uptimeMillis();
        if (now - lastTap < 250) return true;  // one tap at a time
        lastTap = now;
        float x = e.getX(), y = e.getY();
        if (back.contains(x, y)) {
            MainActivity.nativePressKeys(new int[]{B});
            return true;
        }
        Item from = current >= 0 && current < items.size() ? items.get(current) : null;
        if (paged() && from != null && (prev.contains(x, y) || next.contains(x, y))) {
            // to the row's edge, then one more: the game turns the page
            int cols = 0;
            for (Item it : items) if (it.row == from.row) cols = Math.max(cols, it.col + 1);
            boolean fwd = next.contains(x, y);
            int n = fwd ? cols - from.col : from.col + 1;
            int[] keys = new int[n];
            java.util.Arrays.fill(keys, fwd ? RIGHT : LEFT);
            MainActivity.nativePressKeys(keys);
            return true;
        }
        for (Item it : items) {
            if (!it.box.contains(x, y)) continue;
            ArrayList<Integer> keys = new ArrayList<>();
            if (from != null) {
                for (int k = 0; k < Math.abs(it.row - from.row); k++) keys.add(it.row > from.row ? DOWN : UP);
                for (int k = 0; k < Math.abs(it.col - from.col); k++) keys.add(it.col > from.col ? RIGHT : LEFT);
            }
            keys.add(A);
            int[] k = new int[keys.size()];
            for (int i = 0; i < k.length; i++) k[i] = keys.get(i);
            MainActivity.nativePressKeys(k);
            return true;
        }
        return true;
    }
}
