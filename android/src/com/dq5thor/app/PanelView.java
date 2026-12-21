package com.dq5thor.app;

import android.content.Context;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.RectF;
import android.view.MotionEvent;
import android.view.View;

import java.util.ArrayList;

/**
 * The bottom screen's panel in the game's own look: its windows and font at
 * a whole number of view pixels per DS pixel. Across the top the party's
 * status windows as the game shows them (name, HP, MP, level) and the gold;
 * below, the chosen member's details (tap a status window to choose) beside
 * the minimap's window; at the bottom the command buttons. In a battle the
 * details give way to the enemies and the right side to the battle's menu
 * (BattlePad, placed by the host).
 */
final class PanelView extends View {
    interface Host {
        boolean started();
        void hold(int key, boolean down);
        boolean fast();
        void toggleFast();
        boolean topMap();
        void toggleTopMap();
        void openBook();
        void openSettings();
        /** Where the minimap's surface and the battle buttons go, in view pixels. */
        void place(RectF map, RectF battle);
    }

    static final int X = MainActivity.X, A = MainActivity.A, B = MainActivity.B;  // the DS keys the buttons hold

    private static final class Button {
        final String label, hint;
        final int key;          // held while touched, or 0
        final Runnable click;   // or run on release
        final RectF r = new RectF();
        boolean down, shown;
        long downAt;
        Button(String label, String hint, int key, Runnable click) {
            this.label = label; this.hint = hint; this.key = key; this.click = click;
        }
    }

    private final Host host;
    private final GameFont font = GameFont.shared;
    private final Button menu, talk, back, ff, topMap, book, settings;
    private final ArrayList<Button> buttons = new ArrayList<>();
    private final android.util.SparseArray<Button> touches = new android.util.SparseArray<>();

    private float k = 3;              // view pixels a DS pixel
    private int lh = 14;              // a text line, DS pixels
    private final RectF[] cards = {new RectF(), new RectF(), new RectF(), new RectF()};
    private final RectF gold = new RectF(), details = new RectF(), mapWin = new RectF(), padArea = new RectF(),
            map = new RectF();
    private boolean battle;
    private int chosen;

    // what the game reports, refreshed a few times a second
    private final String[] names = new String[4];
    private int[] party = new int[0];
    private final String[] equipment = new String[4];
    private int[] info = new int[0];
    // the extras (MainActivity.nativeExtras): per member status bits (1 poison, 2 strong
    // poison, 4 cursed) and the next actions learned; the walking effects; an item preview
    private final int[] status = new int[4], nextLevel = new int[4];
    private final String[] nextNames = new String[4];
    private final ArrayList<String[]> effects = new ArrayList<>();
    private String previewItem;
    private String place = "";  // the town or castle (above the minimap)
    private final boolean[] previewCan = new boolean[4];
    private final String[] previewStats = new String[4];
    private final String[] enemyNames = new String[12];
    private int[] enemies = {0};
    private String shown = "";

    PanelView(Context c, Host host) {
        super(c);
        this.host = host;
        menu = add(new Button("Menu", "X", X, null));
        talk = add(new Button("Talk", "A", A, null));
        back = add(new Button("Back", "B", B, null));
        ff = add(new Button("Fast", null, 0, new Runnable() { @Override public void run() { PanelView.this.host.toggleFast(); } }));
        topMap = add(new Button("Top map", null, 0, new Runnable() { @Override public void run() { PanelView.this.host.toggleTopMap(); } }));
        book = add(new Button("Monsters", null, 0, new Runnable() { @Override public void run() { PanelView.this.host.openBook(); } }));
        settings = add(new Button("Settings", null, 0, new Runnable() { @Override public void run() { PanelView.this.host.openSettings(); } }));
        post(new Runnable() { @Override public void run() {
            refresh();
            postDelayed(this, 300);
        } });
    }

    private Button add(Button b) { buttons.add(b); return b; }

    void setBattle(boolean on) {
        if (battle == on) return;
        battle = on;
        layout(getWidth(), getHeight());
        invalidate();
    }

    @Override protected void onSizeChanged(int w, int h, int ow, int oh) { layout(w, h); }

    /** Everything in DS pixels on a W x H grid, then k view pixels each. */
    private void layout(int w, int h) {
        if (w == 0 || h == 0) return;
        k = scale(w, h);
        lh = font.cellH + 2;
        int W = (int) (w / k), H = (int) (h / k), m = 4, goldW = 60;
        float ox = (w - W * k) / 2, oy = (h - H * k) / 2;
        int cardW = (W - 2 * m - goldW - 4 * 2) / 4, cardH = 15 + 4 * lh;
        for (int i = 0; i < 4; i++) set(cards[i], ox, oy, m + i * (cardW + 2), m, cardW, cardH);
        int gx = W - m - goldW;
        set(gold, ox, oy, gx, m, goldW, 12 + 2 * lh);
        int top = m + cardH + 4, btnH = 30, rows = battle ? 1 : 2;
        int bottom = H - m - rows * btnH - (rows - 1) * 2 - 4;
        int leftW = (W - 2 * m - 4) / 2;
        set(details, ox, oy, m, top, leftW, bottom - top);
        set(mapWin, ox, oy, m + leftW + 4, top, W - 2 * m - leftW - 4, bottom - top);
        // (its top line: the place's name)
        map.set(mapWin.left + (DqStyle.FRAME + 1) * k, mapWin.top + (DqStyle.FRAME + 1 + lh + 2) * k,
                mapWin.right - (DqStyle.FRAME + 1) * k, mapWin.bottom - (DqStyle.FRAME + 1) * k);
        set(padArea, ox, oy, m + leftW + 4, top, W - 2 * m - leftW - 4, H - m - top);
        for (Button b : buttons) b.shown = false;
        if (battle) {  // under the enemies: fast-forward and the book
            Button[] row = {ff, book};
            int bw = (leftW - 2 * (row.length - 1)) / row.length;
            for (int i = 0; i < row.length; i++) {
                set(row[i].r, ox, oy, m + i * (bw + 2), H - m - btnH, bw, btnH);
                row[i].shown = true;
            }
        } else {
            Button[][] grid = {{menu, talk, back, ff}, {topMap, book, settings}};
            for (int r = 0; r < grid.length; r++) {
                int n = grid[r].length, bw = (W - 2 * m - 2 * (n - 1)) / n;
                for (int i = 0; i < n; i++) {
                    set(grid[r][i].r, ox, oy, m + i * (bw + 2), H - m - (grid.length - r) * btnH - (grid.length - 1 - r) * 2,
                            bw, btnH);
                    grid[r][i].shown = true;
                }
            }
        }
        host.place(battle ? new RectF() : new RectF(map), battle ? new RectF(padArea) : new RectF());
    }

    /** View pixels a DS pixel: the DS's own text size on the Thor's bottom screen (4). */
    static float scale(float w, float h) {
        return Math.max(1, (float) Math.floor(Math.min(w / 300f, h / 260f)));
    }

    private void set(RectF r, float ox, float oy, int x, int y, int w, int h) {
        r.set(ox + x * k, oy + y * k, ox + (x + w) * k, oy + (y + h) * k);
    }

    private void refresh() {
        if (!host.started() || !isShown()) return;  // (hidden: Screens: Top only)
        party = MainActivity.nativeParty(names);
        int n = party.length > 0 ? party[0] : 0;
        // (";" in an item's name: the game's optional line break, not shown)
        for (int i = 0; i < 4; i++) equipment[i] = i < n ? MainActivity.nativeEquipment(i).replace(";", "") : null;
        info = MainActivity.nativeInfo();
        String extras = MainActivity.nativeExtras();
        readExtras(extras);
        enemies = MainActivity.nativeBattle(enemyNames);
        StringBuilder s = new StringBuilder(java.util.Arrays.toString(party)).append(java.util.Arrays.toString(info))
                .append(java.util.Arrays.toString(enemies)).append(host.fast()).append(host.topMap()).append(font.ready())
                .append(extras);
        for (int i = 0; i < 4; i++) s.append(names[i]).append(equipment[i]);
        for (int i = 0; i < enemies[0] && i < 12; i++) s.append(enemyNames[i]);
        if (font.cellH + 2 != lh) layout(getWidth(), getHeight());
        if (!s.toString().equals(shown)) {
            shown = s.toString();
            invalidate();
        }
    }

    private void readExtras(String t) {
        for (int i = 0; i < 4; i++) {
            status[i] = 0;
            nextLevel[i] = 0;
            nextNames[i] = null;
            previewCan[i] = false;
            previewStats[i] = null;
        }
        effects.clear();
        previewItem = null;
        place = "";
        if (t == null) return;
        for (String line : t.split("\n")) {
            String[] f = line.split("\t", -1);
            try {
                if (f[0].equals("M") && f.length >= 5) {
                    int i = Integer.parseInt(f[1]);
                    if (i < 0 || i >= 4) continue;
                    status[i] = Integer.parseInt(f[2]);
                    nextLevel[i] = Integer.parseInt(f[3]);
                    nextNames[i] = f[4].replace(";", "");
                } else if (f[0].equals("E") && f.length >= 3) {
                    effects.add(new String[] {f[1].replace(";", ""), f[2]});
                } else if (f[0].equals("P") && f.length >= 2) {
                    place = f[1].replace(";", "");
                } else if (f[0].equals("S") && f.length >= 2) {
                    previewItem = f[1].replace(";", "");
                } else if (f[0].equals("C") && f.length >= 4) {
                    int i = Integer.parseInt(f[1]);
                    if (i < 0 || i >= 4) continue;
                    previewCan[i] = f[2].equals("1");
                    previewStats[i] = f[3];
                }
            } catch (NumberFormatException e) {
                // a line cut short: left out
            }
        }
    }

    @Override protected void onDraw(Canvas c) {
        c.drawColor(Color.BLACK);
        int n = party.length > 0 ? party[0] : 0;
        if (chosen >= n) chosen = 0;
        for (int i = 0; i < n && i < 4; i++) drawCard(c, i);
        if (info.length >= 2) drawGold(c);
        if (battle) drawEnemies(c);
        else {
            if (n > 0 && previewItem != null) drawPreview(c);
            else if (n > 0) drawDetails(c);
            DqStyle.window(c, mapWin, k, Color.TRANSPARENT);
            if (!place.isEmpty()) {
                font.setColor(DqStyle.TEXT);
                font.drawCentred(c, place, mapWin.centerX(), mapWin.top + (DqStyle.FRAME + 2) * k, k);
            }
        }
        for (Button b : buttons) if (b.shown) drawButton(c, b);
    }

    /** Text colour of a member by HP, as the game turns its status windows. */
    private static int hpColor(int hp, int hpMax) {
        return hp == 0 ? DqStyle.RED : hp * 4 <= hpMax ? DqStyle.ORANGE : DqStyle.TEXT;
    }

    private void drawCard(Canvas c, int i) {
        RectF r = cards[i];
        int lv = party[1 + 6 * i], hp = party[2 + 6 * i], hpMax = party[3 + 6 * i], mp = party[4 + 6 * i];
        DqStyle.window(c, r, k, DqStyle.FILL);
        float x = r.left + 6 * k, xr = r.right - 6 * k, y = r.top + 5 * k;
        String tag = statusTag(status[i]);
        float nameR = xr;
        if (tag != null) {
            font.setColor(statusColor(status[i]));
            font.drawRight(c, tag, xr, y, k);
            nameR = xr - font.width(tag, k) - 3 * k;
        }
        font.setColor(i == chosen && !battle ? DqStyle.GOLD : hpColor(hp, hpMax));
        fit(c, names[i] == null ? "" : names[i], x, y, nameR);
        DqStyle.divider(c, r, k, 7 + lh);
        y = r.top + (12 + lh) * k;
        font.setColor(hpColor(hp, hpMax));
        String[] what = {"HP", "MP", "Lv."};
        int[] val = {hp, mp, lv};
        for (int j = 0; j < 3; j++, y += lh * k) {
            font.draw(c, what[j], x, y, k);
            font.drawRight(c, String.valueOf(val[j]), xr, y, k);
        }
    }

    /** A member's status as a short tag (a curse first), or null. */
    private static String statusTag(int bits) {
        if ((bits & 4) != 0) return "CRS";
        if ((bits & 3) != 0) return "PSN";
        return null;
    }

    private static int statusColor(int bits) {
        if ((bits & 4) != 0) return 0xffc080f8;   // cursed: purple
        if ((bits & 2) != 0) return 0xff60c8a0;   // badly poisoned: deep green
        return 0xff88e070;                        // poisoned: green
    }

    private void drawGold(Canvas c) {
        RectF gold = this.gold;
        if (!effects.isEmpty()) {  // a walking effect: the window grows to the cards' height
            gold = new RectF(this.gold);
            gold.bottom = cards[0].bottom;
        }
        DqStyle.window(c, gold, k, DqStyle.FILL);
        float x = gold.left + 6 * k, xr = gold.right - 6 * k, y = gold.top + 6 * k;
        font.setColor(DqStyle.TEXT);
        float gw = font.width("G", k);
        font.drawRight(c, String.valueOf(info[0]), xr - gw - 2 * k, y, k);
        font.setColor(DqStyle.GOLD);
        font.draw(c, "G", xr - gw, y, k);
        y += lh * k;
        int t = info[1];
        font.setColor(DqStyle.DIM);
        font.drawRight(c, t / 3600 + ":" + String.format("%02d", t / 60 % 60), xr, y, k);
        // the walking effect (holy water and its kin) and the steps it has left
        if (!effects.isEmpty()) {
            String[] e = effects.get(0);
            y += lh * k;
            font.setColor(DqStyle.GOLD);
            fit(c, DqStyle.title(e[0]), x, y, xr);
            y += lh * k;
            font.setColor(DqStyle.TEXT);
            int steps;
            try { steps = Integer.parseInt(e[1]); } catch (NumberFormatException ex) { steps = -1; }
            font.drawRight(c, steps < 0 ? "On" : steps + " steps", xr, y, k);
        }
    }

    /** The chosen member: level, HP and MP out of their maximum, EXP to the next level, equipment. */
    private void drawDetails(Canvas c) {
        RectF r = details;
        int i = chosen;
        int lv = party[1 + 6 * i], hp = party[2 + 6 * i], hpMax = party[3 + 6 * i], mp = party[4 + 6 * i],
                mpMax = party[5 + 6 * i], next = party[6 + 6 * i];
        DqStyle.window(c, r, k, DqStyle.FILL);
        float x = r.left + 7 * k, xr = r.right - 7 * k, y = r.top + 6 * k;
        font.setColor(DqStyle.TEXT);
        font.draw(c, names[i] == null ? "" : names[i], x, y, k);
        font.drawRight(c, "Lv. " + lv, xr, y, k);
        DqStyle.divider(c, r, k, 8 + lh);
        y = r.top + (13 + lh) * k;
        font.setColor(hpColor(hp, hpMax));
        font.draw(c, "HP " + hp + "/" + hpMax, x, y, k);
        font.setColor(DqStyle.TEXT);
        font.drawRight(c, "MP " + mp + "/" + mpMax, xr, y, k);
        y += lh * k;
        if (lv < 99) {
            font.setColor(DqStyle.DIM);
            font.draw(c, "Next", x, y, k);
            font.setColor(DqStyle.TEXT);
            String exp = next + " EXP";
            float nx = x + font.width("Next ", k);
            font.draw(c, exp, nx, y, k);
            if (nextLevel[i] > 0 && nextNames[i] != null && !nextNames[i].isEmpty()) {
                // the next actions learned and the level, at the right
                String at = " " + nextLevel[i];
                float atW = font.width(at, k), left = nx + font.width(exp, k) + 6 * k;
                font.setColor(DqStyle.DIM);
                font.drawRight(c, at, xr, y, k);
                font.setColor(DqStyle.GOLD);
                String name = DqStyle.title(nextNames[i]);
                float room = xr - atW - left;
                if (font.width(name, k) <= room) font.drawRight(c, name, xr - atW, y, k);
                else fit(c, name, left, y, xr - atW);
            }
            y += lh * k;
        }
        int div = Math.round((y - r.top) / k) + 1;
        DqStyle.divider(c, r, k, div);
        y = r.top + (div + 5) * k;
        String eq = equipment[i];
        if (eq != null && !eq.isEmpty()) for (String line : eq.split("\n")) {
            String[] f = line.split("\t", -1);
            if (f.length < 3 || f[1].isEmpty()) continue;
            if (y + font.cellH * k > r.bottom - 4 * k) break;
            boolean cursed = f[2].equals("1");
            // the game's equipped mark, then the item (weapon, armour, shield, helmet, accessory in turn)
            font.setColor(DqStyle.GOLD);
            font.draw(c, "E", x, y, k);
            font.setColor(cursed ? DqStyle.RED : DqStyle.TEXT);
            fit(c, DqStyle.title(f[1]), x + 10 * k, y, xr);
            y += lh * k;
        }
        // below the equipment, where it fits: the status
        if (y + font.cellH * k <= r.bottom - 4 * k && status[i] != 0) {
            String what = (status[i] & 4) != 0 ? ((status[i] & 3) != 0 ? "Cursed, poisoned" : "Cursed")
                    : (status[i] & 2) != 0 ? "Badly poisoned" : "Poisoned";
            font.setColor(statusColor(status[i]));
            font.draw(c, what, x, y, k);
            y += lh * k;
        }
    }

    /**
     * The item the shop or the equipment menu shows: for each member, whether
     * they can equip it and their stats with it (green: up, red: down).
     */
    private void drawPreview(Canvas c) {
        RectF r = details;
        DqStyle.window(c, r, k, DqStyle.FILL);
        float x = r.left + 7 * k, xr = r.right - 7 * k, y = r.top + 6 * k;
        font.setColor(DqStyle.GOLD);
        fit(c, DqStyle.title(previewItem), x, y, xr);
        DqStyle.divider(c, r, k, 8 + lh);
        y = r.top + (13 + lh) * k;
        int n = party.length > 0 ? party[0] : 0;
        for (int i = 0; i < n && i < 4; i++) {
            if (y + font.cellH * k > r.bottom - 4 * k) break;
            font.setColor(DqStyle.TEXT);
            float nameR = x + 44 * k;
            fit(c, names[i] == null ? "" : names[i], x, y, nameR);
            float sx = nameR + 4 * k;
            if (!previewCan[i]) {
                font.setColor(DqStyle.DIM);
                font.draw(c, "Cannot equip", sx, y, k);
            } else if (previewStats[i] == null || previewStats[i].isEmpty()) {
                font.setColor(DqStyle.DIM);
                font.draw(c, "No change", sx, y, k);
            } else {
                for (String st : previewStats[i].split(",")) {
                    String[] f = st.split(":");
                    if (f.length < 3) continue;
                    int now, then;
                    try { now = Integer.parseInt(f[1]); then = Integer.parseInt(f[2]); }
                    catch (NumberFormatException e) { continue; }
                    String t = f[0] + " " + then + " " + (then > now ? "+" : "") + (then - now);
                    float tw = font.width(t, k);
                    if (sx + tw > xr) {  // on to the next line, under the stats
                        y += lh * k;
                        sx = nameR + 4 * k;
                        if (y + font.cellH * k > r.bottom - 4 * k) break;
                    }
                    font.setColor(then > now ? 0xff88e070 : DqStyle.RED);
                    font.draw(c, t, sx, y, k);
                    sx += tw + 5 * k;
                }
            }
            y += lh * k;
        }
    }

    private void fit(Canvas c, String t, float x, float y, float xr) { font.drawFit(c, t, x, y, xr, k); }

    /** The enemies: name (with the game's letters for repeats) and an HP gauge each. */
    private void drawEnemies(Canvas c) {
        RectF r = new RectF(details.left, details.top, details.right, settings.r.top - 2 * k);
        DqStyle.window(c, r, k, DqStyle.FILL);
        int n = enemies[0];
        float x = r.left + 7 * k, xr = r.right - 7 * k, y = r.top + 6 * k;
        java.util.HashMap<String, Integer> kinds = new java.util.HashMap<>(), seen = new java.util.HashMap<>();
        for (int i = 0; i < n && i < 12; i++) {
            String kd = enemyNames[i] == null ? "" : enemyNames[i];
            kinds.put(kd, kinds.containsKey(kd) ? kinds.get(kd) + 1 : 1);
        }
        for (int i = 0; i < n && i < 12; i++) {
            if (y + (lh + 5) * k > r.bottom - 4 * k) break;
            int hp = enemies[1 + 2 * i], hpMax = enemies[2 + 2 * i];
            String kd = enemyNames[i] == null ? "" : enemyNames[i], name = DqStyle.title(kd);
            if (kinds.get(kd) > 1) {
                int s = seen.containsKey(kd) ? seen.get(kd) : 0;
                seen.put(kd, s + 1);
                name += " " + (char) ('A' + s);
            }
            font.setColor(hp == 0 ? DqStyle.DIM : DqStyle.TEXT);
            fit(c, name, x, y, xr - 40 * k);
            font.drawRight(c, String.valueOf(hp), xr, y, k);
            y += (font.cellH + 1) * k;
            DqStyle.gauge(c, x, y, xr - x, 2 * k, hpMax > 0 ? (float) hp / hpMax : 0);
            y += 5 * k;
        }
    }

    private void drawButton(Canvas c, Button b) {
        boolean on = b.down || (b == ff && host.fast()) || (b == topMap && host.topMap());
        DqStyle.window(c, b.r, k, b.down ? 0xff283048 : DqStyle.FILL_SEE);
        float cy = b.r.centerY(), ty = cy - font.cellH * k / 2;
        float tw = font.width(b.label, k), tx = b.r.centerX() - tw / 2;
        if (b.hint != null) tx -= 6 * k;
        font.setColor(on ? DqStyle.GOLD : DqStyle.TEXT);
        font.draw(c, b.label, tx, ty, k);
        if (on) DqStyle.pointer(c, tx - 2 * k, cy, k);
        if (b.hint != null) {
            font.setColor(DqStyle.DIM);
            font.drawRight(c, b.hint, b.r.right - 7 * k, ty, k);
        }
    }

    @Override public boolean onTouchEvent(MotionEvent e) {
        int a = e.getActionMasked(), idx = e.getActionIndex(), id = e.getPointerId(idx);
        float x = e.getX(idx), y = e.getY(idx);
        switch (a) {
            case MotionEvent.ACTION_DOWN:
            case MotionEvent.ACTION_POINTER_DOWN: {
                for (Button b : buttons) {
                    if (!b.shown || !b.r.contains(x, y)) continue;
                    touches.put(id, b);
                    b.down = true;
                    b.downAt = android.os.SystemClock.uptimeMillis();
                    if (b.key != 0) host.hold(b.key, true);
                    invalidate();
                    return true;
                }
                for (int i = 0; i < 4; i++) {
                    if (!cards[i].contains(x, y) || i >= (party.length > 0 ? party[0] : 0)) continue;
                    chosen = i;
                    invalidate();
                    return true;
                }
                return a == MotionEvent.ACTION_DOWN;
            }
            case MotionEvent.ACTION_UP:
            case MotionEvent.ACTION_POINTER_UP:
            case MotionEvent.ACTION_CANCEL: {
                if (a == MotionEvent.ACTION_CANCEL) {
                    for (int i = 0; i < touches.size(); i++) release(touches.valueAt(i), false);
                    touches.clear();
                    return true;
                }
                Button b = touches.get(id);
                touches.remove(id);
                if (b != null) release(b, b.r.contains(x, y));
                return true;
            }
            default:
                return true;
        }
    }

    private void release(final Button b, boolean inside) {
        b.down = false;
        if (b.key != 0) {
            // held at least a few game frames, or a quick tap can fall between two
            long left = b.downAt + 60 - android.os.SystemClock.uptimeMillis();
            Runnable up = new Runnable() { @Override public void run() { if (!b.down) host.hold(b.key, false); } };
            if (left > 0) postDelayed(up, left);
            else up.run();
        } else if (inside && b.click != null) b.click.run();
        invalidate();
    }
}
