package com.dq5thor.app;

import android.content.Context;
import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.LinearGradient;
import android.graphics.Paint;
import android.graphics.Path;
import android.graphics.Rect;
import android.graphics.RectF;
import android.graphics.Shader;
import android.graphics.Typeface;
import android.view.View;

import java.nio.charset.StandardCharsets;

/**
 * The HD window layer over the top screen's wide view, in the style of the
 * HD-2D remakes: the game's windows drawn anew from what the runtime reads
 * in game memory (nativeHud, a line per window, fields split by tabs).
 * Positions are fractions of the 16:9 view.
 */
public class HudView extends View {
    static native byte[] nativeHud();
    /** nativeHud's description with the sprite sheet of the same frame (ARGB, ATLAS x ATLAS). */
    static native byte[] nativeHudSprites(int[] atlas);
    static native void nativeHudWindows(int[] px, int[] pictures);  // the windows' contents, the pictures in them
    /** A glyph of the game's font: cell w h, left, glyph width, char width, then ARGB pixels; null: no font yet. */
    static native int[] nativeGlyph(int code);

    private final GameFont gameFont = GameFont.shared;

    // the game's sprites (cursor arrow, menu icons), drawn with their DS pixels
    private static final int ATLAS = 256;
    private final int[] atlasPx = new int[ATLAS * ATLAS];
    private final Bitmap atlas = Bitmap.createBitmap(ATLAS, ATLAS, Bitmap.Config.ARGB_8888);
    private final Paint pixels = new Paint();  // no filtering: sharp pixels
    // the windows' contents as the game renders them (texts, numbers, gauges), 256x384
    private final int[] winPx = new int[256 * 384];
    private final Bitmap winBmp = Bitmap.createBitmap(256, 384, Bitmap.Config.ARGB_8888);
    // ... and the pictures in the windows (BG3: the field menu's icons), drawn under them
    private final int[] picPx = new int[256 * 384];
    private final Bitmap picBmp = Bitmap.createBitmap(256, 384, Bitmap.Config.ARGB_8888);
    // a group of touching windows (by its place): its cursor's room (groupTouching)
    private final java.util.HashMap<Long, Float> cursorRooms = new java.util.HashMap<>();
    private final Rect src = new Rect();

    private final Paint text = new Paint(Paint.ANTI_ALIAS_FLAG);
    private final Paint fill = new Paint(Paint.ANTI_ALIAS_FLAG);
    private final Paint line = new Paint(Paint.ANTI_ALIAS_FLAG);
    private final RectF box = new RectF();
    private final Path arrow = new Path();

    private long frame;
    private boolean battle;  // the description's mode
    static volatile boolean battleNow;  // (MainActivity: L/R change the battle speed meanwhile)
    private static final String[] BATTLE_SPEEDS = { "Normal", "Fast", "Very fast", "Ultra-fast" };
    static volatile boolean twoScreens;  // ... as last drawn (MainActivity's touches)
    private boolean screens;  // the casino's games, the slime races (layoutScreens)
    private boolean book;    // ... the Big Book of Beasts (drawBook)
    private boolean start;   // ... the start menus (adventure logs): windows keep their DS shape

    public HudView(Context c) {
        super(c);
        setWillNotDraw(false);
        text.setTypeface(Typeface.create(Typeface.SERIF, Typeface.NORMAL));
        text.setColor(Color.rgb(242, 240, 236));
        text.setShadowLayer(3f, 1.5f, 2f, Color.argb(200, 0, 0, 0));
        line.setStyle(Paint.Style.STROKE);
    }

    /** A BG menu window and what the game drew in it (DS pixels, 256x384). */
    private static final class Panel {
        float x, y, w, h;
        // DS pixels added on the right for its icons (the DS draws them over its
        // right edge), and moved right in its group for its neighbours' (groupTouching)
        float grow, shift;
        // DS pixels of room on the left for the cursor (the DS draws it over its
        // buttons' left edges), and its icons moved right off its text
        float padL, iconDx;
        // a battle's list: its blank rows left out (compact): the rows kept (DS y0, y1 and how
        // far they move up), the DS pixels saved, and how far the window itself moves up in its
        // group (what the windows above it saved)
        final java.util.ArrayList<float[]> rows = new java.util.ArrayList<>();
        float cut, up;
        float shownH() { return h - cut; }
        ItemList list;  // the game's item list in it (or null)
        java.util.ArrayList<Panel> members;  // a group of touching windows: them (laid out as one)
        final java.util.ArrayList<String[]> texts = new java.util.ArrayList<>();
        final java.util.ArrayList<float[]> cursors = new java.util.ArrayList<>();
        final java.util.ArrayList<String[]> labels = new java.util.ArrayList<>();
        final java.util.ArrayList<float[]> sprites = new java.util.ArrayList<>();  // x y w h ax ay
        boolean empty() { return texts.isEmpty() && labels.isEmpty(); }
        boolean contains(float px, float py) { return px >= x && px < x + w && py >= y && py < y + h; }
        String all() {
            StringBuilder b = new StringBuilder();
            for (String[] t : texts) b.append(t[4]).append(' ');
            return b.toString();
        }
    }

    /** A menu's items (menu::MenuItem: rectangles 256x384, the selected one), from the native side. */
    private static final class ItemList {
        int active;
        float[][] rects;
    }

    @Override protected void onDraw(Canvas c) {
        frame++;
        String desc = new String(nativeHudSprites(atlasPx), StandardCharsets.UTF_8);
        if (desc.contains("\nsprite\t")) atlas.setPixels(atlasPx, 0, ATLAS, 0, 0, ATLAS, ATLAS);
        if (desc.contains("\npanel\t")) {
            nativeHudWindows(winPx, picPx);
            winBmp.setPixels(winPx, 0, 256, 0, 0, 256, 384);
            picBmp.setPixels(picPx, 0, 256, 0, 0, 256, 384);
        }
        battle = false;
        book = false;
        screens = false;
        start = false;
        message = false;
        talkChara = -1;
        messageTop = Float.MAX_VALUE;
        allSprites.clear();
        itemLists.clear();
        plateRows.clear();
        plateInfo.clear();
        allCursors.clear();
        turnRows.clear();
        partyRows.clear();
        java.util.ArrayList<Panel> panels = new java.util.ArrayList<>();
        java.util.ArrayList<String[]> rows = new java.util.ArrayList<>();
        for (String row : desc.split("\n")) {
            if (row.isEmpty()) continue;
            String[] f = row.split("\t", -1);
            rows.add(f);
            if (f[0].equals("talk") && f.length >= 2) talkChara = (int) num(f[1]);
            if (f[0].equals("panel") && f.length >= 5) {
                Panel p = new Panel();
                p.x = num(f[1]); p.y = num(f[2]); p.w = num(f[3]); p.h = num(f[4]);
                if (p.y < 192 && p.y + p.h > 192) {
                    // over both DS screens (the shops' windows touch): a panel each, placed apart
                    Panel q = new Panel();
                    q.x = p.x; q.y = 192; q.w = p.w; q.h = p.y + p.h - 192;
                    p.h = 192 - p.y;
                    panels.add(q);
                }
                panels.add(p);
            }
            if (f[0].equals("items") && f.length >= 6) {
                ItemList l = new ItemList();
                l.active = (int) num(f[1]);
                int n = (f.length - 2) / 4;
                l.rects = new float[n][];
                for (int i = 0; i < n; i++)
                    l.rects[i] = new float[]{num(f[2 + 4 * i]), num(f[3 + 4 * i]), num(f[4 + 4 * i]), num(f[5 + 4 * i])};
                itemLists.add(l);
            }
        }
        for (String[] f : rows)
            if (f[0].equals("restart") && getContext() instanceof android.app.Activity && !restarting) {
                restarting = true;  // the game asks for a power cycle
                RestartActivity.restart((android.app.Activity) getContext());
                return;
            }
        debugLines.clear();
        twoScreens = desc.startsWith("mode\tscreens\n");
        for (String[] f : rows)
            if (f[0].equals("debug") && f.length >= 2) debugLines.add(f[1]);
        for (String[] f : rows)
            if (f[0].equals("dark")) {  // the game's screen black (a fade): nothing over it
                drawDebug(c);
                drawAchievements(c);
                postInvalidateOnAnimation();
                return;
            }
        boolean largeMap = false;
        for (String[] f : rows) largeMap |= f[0].equals("largemap");
        readParty(desc.startsWith("mode\tbattle\n"), desc.startsWith("mode\tfield\n") && !largeMap && !panels.isEmpty());
        for (String[] f : rows) {
            if (f[0].equals("mode")) {
                battle = battleNow = f.length > 1 && f[1].equals("battle");
                start = f.length > 1 && f[1].equals("start");
                book = f.length > 1 && f[1].equals("book");
                screens = f.length > 1 && f[1].equals("screens");
            } else if (f[0].equals("turn") && f.length >= 5) {
                turnRows.add(f);
            } else if (f[0].equals("pm") && f.length >= 4) {
                partyRows.add(f);
            } else if (f[0].equals("message")) {
                message = true;
                drawMessage(c, f);
            } else if (f[0].equals("yesno") && f.length >= 2) {
                // (drawn after the windows: on the start menus the game's own may be in a DS window)
            } else if (f[0].equals("label") && f.length >= 4) {
                // battle: the enemies' name plates (sprites over the battlefield, at the label's
                // row of the lower screen), shown over the enemies (plates())
                if (battle) {
                    plateRows.add(num(f[2]) + 192);
                    if (f.length >= 11 && !f[4].isEmpty()) plateInfo.add(f);  // the monster's book line
                }
                else for (Panel p : panels) if (p.contains(num(f[1]) + 4, num(f[2]) + 4)) { p.labels.add(f); break; }
            } else if (f[0].equals("text") && f.length >= 5) {
                for (Panel p : panels) if (p.contains(num(f[1]) + 2, num(f[2]) + 4)) { p.texts.add(f); break; }
            } else if (f[0].equals("sprite") && f.length >= 8) {
                float[] sp = {num(f[1]), num(f[2]), num(f[3]), num(f[4]), num(f[5]), num(f[6]), num(f[7]),
                        f.length >= 9 ? num(f[8]) : 0};
                allSprites.add(sp);
                // a menu icon (drawn with the 3D engine), or a sprite: the cursor arrow,
                // up to 32 square (wider ones are text and window shadows)
                if (sp[6] == 1 || (sp[2] == sp[3] && sp[2] <= 32))
                    for (Panel p : panels) if (p.contains(sp[0] + sp[2] / 2, sp[1] + sp[3] / 2)) { p.sprites.add(sp); break; }
            } else if (f[0].equals("cursor") && f.length >= 3) {
                float cx = num(f[1]), cy = num(f[2]);
                allCursors.add(new float[]{cx, cy});
                // the arrow display's screen is not always the one it points at (battle
                // targets: given on the bottom screen, the names are on the top one)
                boolean placed = false;
                for (Panel p : panels) if (p.contains(cx + 6, cy)) { p.cursors.add(new float[]{cx, cy}); placed = true; break; }
                if (!placed && cy >= 192)
                    for (Panel p : panels) if (p.contains(cx + 6, cy - 192)) { p.cursors.add(new float[]{cx, cy - 192}); break; }
            }
        }
        if (book) {
            if (!panels.isEmpty()) drawBook(c);  // (none: nothing written on the page, winBmp an older frame's)
            drawDebug(c);
            drawAchievements(c);
            postInvalidateOnAnimation();
            return;
        }
        boolean yesNo = false;
        int yesNoCursor = 0;
        for (String[] f : rows) if (f[0].equals("yesno")) { yesNo = true; yesNoCursor = f.length > 1 ? (int) num(f[1]) : 0; }
        // windows holding one of the game's item lists: drawn natively (the start menus so far)
        for (Panel p : panels)
            for (ItemList l : itemLists) {
                boolean in = l.rects.length > 0;
                for (float[] q : l.rects) in &= p.contains(q[0] + q[2] / 2, q[1] + q[3] / 2);
                if (in) { p.list = l; break; }
            }
        // every window is drawn natively: the start menus' with an item list as HD lists
        // (nativeMenu), the rest as the game lays them out (pictureMenu)
        for (Panel p : panels) joinRuns(p.texts);
        cardMark = null;
        cardCursor = null;
        if (battle) {
            boolean commands = false;  // the command window (its windows 72 wide on the lower screen)
            for (Panel p : panels) commands |= p.y >= 320 && p.w == 72 && !p.texts.isEmpty();
            for (Panel p : panels) {
                // the member choosing: the name strip left of the commands (DS x 0)
                if (commands && p.y >= 344 && p.x < 32)
                    for (String[] f : p.texts)
                        if (plain(f[4]).trim().matches("[A-Za-z]{1,8}")) cardMark = plain(f[4]).trim();
                for (float[] cur : p.cursors) {
                    float[] sp = cursorSprite(p, cur);
                    if (sp != null && cardCursor == null) {
                        cardCursor = sp;
                        cardCursorDx = sp[0] + sp[2] / 2 - cur[0];
                    }
                }
            }
            for (Panel p : panels) {
                // an ally targeted: the game's cursor in the status window, on a member's name
                if (!isStatus(p) || p.cursors.isEmpty()) continue;
                float[] cur = p.cursors.get(0);
                float best = 1e9f;
                for (String[] f : p.texts) {
                    String t = plain(f[4]).trim();
                    if (!t.matches("[A-Za-z]{1,8}")) continue;
                    float d = Math.abs(num(f[1]) - cur[0]) + Math.abs(num(f[2]) + 4 - cur[1]) * 4;
                    if (d < best) { best = d; cardMark = t; }
                }
            }
        }
        marked = cardMark;
        boolean lists = false;
        java.util.ArrayList<Panel> shown = new java.util.ArrayList<>();
        java.util.ArrayList<RectF> rects = new java.util.ArrayList<>();
        for (Panel p : panels) {
            // a frame with nothing in it now (the DS shows it empty); drawn natively, what the
            // game rendered into it counts (texts not recorded: the battle's Flee and Tactics)
            if (p.empty() && !hasContent(p)) continue;
            // battle: the DS's name and HP gauge strip at the bottom left (with the chosen
            // command's tab while targeting); the party card shows HP instead
            // (at the left edge: the command windows beside it are as low)
            // (during the actions each member has one, side by side: 64 wide, the
            // command windows beside them 72)
            if (battle && p.y >= 344 && p.h <= 32 && p.w <= 64) continue;
            // battle: the box above the battlefield (the command and its target): the
            // name plates and the target arrow over the enemies instead
            if (battle && p.y + p.h <= 96) continue;
            if (!screens && isStatus(p)) continue;  // the party's windows show it instead
            if (!screens && !start && !battle && isGold(p) && (stripBottom > 0 || partyBelow)) continue;  // (and the gold)
            shown.add(p);
            if (battle && p.y >= 192 && p.h > 96) {
                lists = true;
                compact(p);
            }
            if (!start && !screens) {
                p.iconDx = iconRoom(p);
                p.grow = iconOverhang(p);
            }
            rects.add(start && p.list != null ? nativeMenu(null, p, null) : dsMenuRect(p));
        }
        if (!lists) listAt = null;
        // touching windows (the field menu's buttons, the item menu's): laid out as one
        if (!start && !screens) groupTouching(shown, rects);
        if (screens) layoutScreens(shown, rects);
        else if (!battle && !start) layoutDs(shown, rects);
        else separate(shown, rects);
        if (message && !battle && !screens) keepAboveMessage(shown, rects);
        // the groups' windows, each where it is in its group
        for (int k = shown.size() - 1; k >= 0; k--) {
            Panel g = shown.get(k);
            if (g.members == null) continue;
            RectF gr = rects.remove(k);
            shown.remove(k);
            float s = dsPixel();
            for (Panel m : g.members) {
                float l = gr.left + (m.x + m.shift - g.x) * s, t = gr.top + (m.y - m.up - g.y) * s;
                shown.add(k, m);
                rects.add(k, new RectF(l, t, l + (m.padL + m.w + m.grow) * s, t + m.shownH() * s));
            }
        }
        float[][] skip = yesNo ? yesNoPictures() : null;  // the game's yes/no pictures (ours is drawn instead)
        for (int k = 0; k < shown.size(); k++) {
            if (start && shown.get(k).list != null) nativeMenu(c, shown.get(k), rects.get(k));
            else pictureMenu(c, shown.get(k), rects.get(k), skip);
        }
        drawPlates(c, plates());
        // the yes/no: ours (on the start menus, with a window shown)
        if (yesNo && (!start || !shown.isEmpty())) drawYesNo(c, yesNoCursor == 1);
        if (battle && showBattleParty) drawBattleParty(c);
        if (battle) drawTurns(c);
        if (battle) drawBattleSpeed(c, rects);
        // Superseded 2026-12-28 by the party's windows (drawParty, or the bottom screen's): the party
        // shown in one look, in one place. The cards' code is below, out of the build.
        // if (status) drawPartyCards(c, rects);
        drawParty(c);
        if (battle && !plateInfo.isEmpty()) drawPlateInfo(c);
        drawDebug(c);
        drawAchievements(c);
        postInvalidateOnAnimation();
    }

    // RetroAchievements' pop-ups (Achievements, achievements.cpp): one at a time, in turn
    private final java.util.ArrayDeque<String[]> raQueue = new java.util.ArrayDeque<>();
    private String[] raShown;
    private long raSince;
    private final Paint badgePaint = new Paint(Paint.FILTER_BITMAP_FLAG);

    /**
     * An unlock (or the game's progress at the start, a mastery, a connection
     * notice) at the top middle: badge, a small gold heading, the title and
     * its description; it slides down, stays a few seconds, slides back.
     */
    private void drawAchievements(Canvas c) {
        byte[] ev = MainActivity.nativeRaEvents();
        if (ev != null)
            for (String l : new String(ev, StandardCharsets.UTF_8).split("\n"))
                if (!l.isEmpty()) raQueue.add(l.split("\t", -1));  // kind, title, text, badge URL, points
        long now = android.os.SystemClock.uptimeMillis();
        if (raShown != null && now - raSince > raLife(raShown[0])) raShown = null;
        if (raShown == null && !raQueue.isEmpty()) {
            raShown = raQueue.poll();
            raSince = now;
            Achievements.badge(raShown.length > 3 ? raShown[3] : null);  // (starts loading it)
        }
        if (raShown == null || raShown.length < 5) return;
        String[] f = raShown;
        long life = raLife(f[0]), t = now - raSince;
        float in = Math.min(1f, Math.min(t, life - t) / 300f);  // the slide, in and out
        float w = getWidth(), h = getHeight();
        // in the game's letters: the heading, the title, the description on up to two lines
        float k = Math.max(1, dsPixel() - 1), lh = (gameFont.cellH + 1) * k;
        float bw = w * 0.42f, pad = 6 * k, bh = 4 * lh + 2 * pad;
        RectF r = new RectF((w - bw) / 2, 0, (w + bw) / 2, bh);
        r.offset(0, -bh + in * (bh + h * 0.02f));
        drawPanel(c, r);
        float x = r.left + pad;
        Bitmap b = Achievements.badge(f[3]);
        if (b != null) {
            float s = bh - 2 * pad;
            c.drawBitmap(b, null, new RectF(x, r.top + pad, x + s, r.top + pad + s), badgePaint);
            x += s + pad * 1.2f;
        }
        String head;
        switch (f[0]) {
            case "unlock": head = "Achievement unlocked" + (f[4].isEmpty() ? "" : "   " + f[4] + " points"); break;
            case "mastered": head = "Mastered"; break;
            case "progress": head = "Progress"; break;
            default: head = "RetroAchievements"; break;
        }
        float right = r.right - pad * 1.4f, y = r.top + pad;
        gameFont.setColor(DqStyle.GOLD);
        gameFont.drawFit(c, head, x, y, right, k);
        y += lh;
        gameFont.setColor(Color.rgb(242, 240, 236));
        gameFont.drawFit(c, f[1], x, y, right, k);
        y += lh;
        gameFont.setColor(Color.rgb(200, 196, 186));
        String rest = f[2];
        int end = rest.length();
        while (end > 0 && x + gameFont.width(rest, 0, end, k) > right) end--;
        if (end < rest.length()) {
            int sp = rest.lastIndexOf(' ', end);
            if (sp > 0) end = sp;
            gameFont.draw(c, rest.substring(0, end), x, y, k);
            y += lh;
            rest = rest.substring(end).trim();
        }
        gameFont.drawFit(c, rest, x, y, right, k);
    }

    /** How long a pop-up stays (ms). */
    private static long raLife(String kind) {
        return kind.equals("progress") ? 2500 : kind.equals("mastered") ? 7000 : 5000;
    }

    // the game info (Settings > Gameplay > Game info): its lines in a box, top left
    private final java.util.ArrayList<String> debugLines = new java.util.ArrayList<>();
    private final Paint debugText = new Paint(Paint.ANTI_ALIAS_FLAG);

    private void drawDebug(Canvas c) {
        if (debugLines.isEmpty()) return;
        float size = getHeight() / 40f;
        debugText.setTypeface(Typeface.MONOSPACE);
        debugText.setTextSize(size);
        debugText.setColor(Color.rgb(200, 255, 200));
        float w = 0;
        for (String s : debugLines) w = Math.max(w, debugText.measureText(s));
        float pad = size * 0.4f, lh = size * 1.25f;
        fill.setShader(null);
        fill.setStyle(Paint.Style.FILL);
        fill.setColor(Color.argb(170, 0, 0, 0));
        box.set(pad, pad, pad * 3 + w, pad * 3 + lh * debugLines.size());
        c.drawRoundRect(box, pad, pad, fill);
        for (int i = 0; i < debugLines.size(); i++) c.drawText(debugLines.get(i), pad * 2, pad * 2 + lh * (i + 0.8f), debugText);
    }

    private boolean restarting;
    private final java.util.ArrayList<ItemList> itemLists = new java.util.ArrayList<>();  // the game's open item lists
    private final java.util.ArrayList<Float> plateRows = new java.util.ArrayList<>();  // battle name plates' DS rows
    private final java.util.ArrayList<String[]> plateInfo = new java.util.ArrayList<>();  // their monsters' book lines
    private final java.util.ArrayList<float[]> allCursors = new java.util.ArrayList<>();  // the game's cursor arrows (DS)

    /**
     * Battle: along the top edge, right of the party's windows (where the turn order
     * is once the round starts), the enemy group's monster book line: times defeated,
     * EXP, gold and the drop ("???" until known). With several groups the one the
     * target arrow is on.
     */
    private void drawPlateInfo(Canvas c) {
        float w = getWidth(), h = getHeight(), k = Math.max(1, dsPixel() - 1);
        String[] target = null;
        float best = 24;
        for (String[] f : plateInfo)
            for (float[] cur : allCursors)
                for (float dy : new float[]{0, -192}) {  // the arrow may be given on the other screen
                    float d = Math.abs(cur[0] + 8 - num(f[1])) + Math.abs(cur[1] + dy - num(f[2]) - 8);
                    if (d < best) { best = d; target = f; }
                }
        for (String[] f : plateInfo) {
            if (plateInfo.size() > 1 && f != target) continue;
            // f: label x y text | name kills drops exp gold drop met
            String drop = f[9].equals("?") ? "???" : f[9].isEmpty() ? "none" : f[9];
            String s = DqStyle.title(plain(f[4]).trim()) + "   Defeated " + f[5] + "   " + f[7] + " EXP   " + f[8] + COIN
                    + "   Drop: " + drop;
            float tw = gameFont.width(s, k), pad = 4 * k, bh = gameFont.cellH * k + 2 * pad;
            float x = Math.max(w * 0.025f, stripRight + h * 0.012f) + 2 * pad, y = 6 * dsPixel();
            box.set(x - 2 * pad, y, x + tw + 2 * pad, y + bh);
            drawPanel(c, box);
            gameFont.setColor(Color.rgb(242, 240, 236));
            gameFont.draw(c, s, x, y + pad, k);
        }
    }

    /**
     * Battle: the enemies' name plates with the target arrow, as the DS draws
     * them over the enemies (sprites on the battlefield's screen, the lower
     * one), where the enemies are in the HD battle view: the game's battle
     * camera is 16:9 already (wide.cpp), so DS x 0-256 spans the view's width.
     * Each a menu entry (source rect, then the view rect as fractions).
     */
    private java.util.ArrayList<float[]> plates() {
        java.util.ArrayList<float[]> out = new java.util.ArrayList<>();
        java.util.ArrayList<Float> done = new java.util.ArrayList<>();
        float w = getWidth(), h = getHeight(), k = dsPixel();
        float vw = w, vh = w * 9 / 16;
        if (vh > h) { vh = h; vw = h * 16 / 9; }
        float ox = (w - vw) / 2, oy = (h - vh) / 2;
        for (float row : plateRows) {
            boolean seen = false;
            for (float d : done) seen |= Math.abs(d - row) < 4;
            if (seen) continue;
            done.add(row);
            float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f;
            for (float[] sp : allSprites) {
                if (sp[6] == 1 || sp[3] > 16 || sp[1] < row - 6 || sp[1] > row + 14) continue;
                x0 = Math.min(x0, sp[0]); y0 = Math.min(y0, sp[1]);
                x1 = Math.max(x1, sp[0] + sp[2]); y1 = Math.max(y1, sp[1] + sp[3]);
            }
            if (x0 > x1) continue;
            x0 = Math.max(x0, 0); x1 = Math.min(x1, 256); y1 = Math.min(y1, 384);
            float cx = ox + (x0 + x1) / 2 / 256 * vw, cy = oy + ((y0 + y1) / 2 - 192) / 192 * vh;
            float dw = (x1 - x0) * k, dh = (y1 - y0) * k;
            float l = Math.max(w * 0.01f, Math.min(cx - dw / 2, w * 0.99f - dw));
            out.add(new float[]{x0, y0, x1 - x0, y1 - y0, l / w, (cy - dh / 2) / h, dw / w, dh / h});
        }
        return out;
    }

    /**
     * The name plates (plates(): DS source, view place) drawn from their sprites
     * at whole view pixels a DS pixel, the game's order (the first sprite on
     * top), the see-through ones (the plates' backs) half see-through.
     */
    private void drawPlates(Canvas c, java.util.ArrayList<float[]> pl) {
        float w = getWidth(), h = getHeight(), k = dsPixel();
        for (float[] q : pl) {
            float l = q[4] * w, t = q[5] * h;
            for (int prio = 3; prio >= 0; prio--)  // back to front: priority, then the later sprites
                for (int i = allSprites.size() - 1; i >= 0; i--) {
                    float[] sp = allSprites.get(i);
                    if (sp[7] != prio || sp[6] == 1 || sp[3] > 16 || sp[0] + sp[2] <= q[0] || sp[0] >= q[0] + q[2]
                            || sp[1] + sp[3] <= q[1] || sp[1] >= q[1] + q[3]) continue;
                    pixels.setAlpha(sp[6] == 2 ? 128 : 255);
                    drawSprite(c, sp, l + (sp[0] + sp[2] - q[0]) * k, t + (sp[1] + sp[3] / 2f - q[1]) * k, k);
                }
            pixels.setAlpha(255);
        }
    }

    // Parked 2026-11-05 (docs/REVIEW.md HUD-2): for windows copied from the DS's picture;
    // every window is drawn natively since 740862c3, so this changed nothing.
    // Out of the build, kept for reference.
    // /**
    //  * Sprites drawn across a window's edge (the battle portrait reaches above the
    //  * command window): mostly inside, the window takes them in; mostly outside,
    //  * it stops short of them (else a sliver of them shows with it).
    //  */
    // private static void fitToSprites(java.util.ArrayList<Panel> panels) {
    //     // the sprites in touching groups (a portrait is several)
    //     java.util.ArrayList<float[]> groups = new java.util.ArrayList<>();
    //     for (float[] sp : allSprites) {
    //         if (sp[6] == 1) continue;  // menu icons (3D)
    //         float[] g = {sp[0], sp[1], sp[0] + sp[2], sp[1] + sp[3]};
    //         for (int i = groups.size() - 1; i >= 0; i--) {
    //             float[] o = groups.get(i);
    //             if (g[0] <= o[2] && o[0] <= g[2] && g[1] <= o[3] && o[1] <= g[3]) {
    //                 g[0] = Math.min(g[0], o[0]); g[1] = Math.min(g[1], o[1]);
    //                 g[2] = Math.max(g[2], o[2]); g[3] = Math.max(g[3], o[3]);
    //                 groups.remove(i);
    //             }
    //         }
    //         groups.add(g);
    //     }
    //     for (Panel p : panels) {
    //         if (p.nat) continue;  // drawn natively: its sprites drawn with it
    //         for (float[] g : groups) {
    //             float ix = Math.min(g[2], p.x + p.w) - Math.max(g[0], p.x);
    //             float iy = Math.min(g[3], p.y + p.h) - Math.max(g[1], p.y);
    //             if (ix <= 0 || iy <= 0) continue;
    //             if (g[1] >= p.y && g[3] <= p.y + p.h && g[0] >= p.x && g[2] <= p.x + p.w) continue;  // inside
    //             if ((g[1] < 192) != (p.y < 192)) continue;  // another screen
    //             if (ix * iy * 2 >= (g[2] - g[0]) * (g[3] - g[1])) {
    //                 float x0 = Math.min(p.x, g[0]), y0 = Math.min(p.y, g[1]);
    //                 p.w = Math.max(p.x + p.w, g[2]) - x0; p.h = Math.max(p.y + p.h, g[3]) - y0;
    //                 p.x = x0; p.y = y0;
    //             } else if (g[1] > p.y) {
    //                 p.h = g[1] - p.y;  // below its top: the window ends above them
    //             } else if (g[3] < p.y + p.h) {
    //                 p.h = p.y + p.h - g[3]; p.y = g[3];
    //             }
    //         }
    //     }
    // }

    /**
     * Texts the game drew a character at a time (the adventure logs: "1", ":",
     * "AA"; the play time digit by digit) joined into one: on the same line,
     * each starting where the one before ends (about 6 DS pixels a character),
     * after a piece of at most 3 characters (texts that just touch stay apart).
     */
    private static void joinRuns(java.util.ArrayList<String[]> texts) {
        java.util.Collections.sort(texts, new java.util.Comparator<String[]>() {  // no lambdas: the APK's dexer
            @Override public int compare(String[] a, String[] b) {
                float ya = num(a[2]), yb = num(b[2]);
                return ya != yb ? Float.compare(ya, yb) : Float.compare(num(a[1]), num(b[1]));
            }
        });
        java.util.ArrayList<String[]> out = new java.util.ArrayList<>();
        String[] run = null;
        float end = 0;
        int last = 0;  // the characters of the piece before: only pieces of 1-3 join
        for (String[] f : texts) {
            float x = num(f[1]);
            if (run != null && last <= 3 && num(run[2]) == num(f[2]) && run[3].equals(f[3]) && x >= end - 12 && x <= end + 3) {
                run = new String[]{run[0], run[1], run[2], run[3], run[4] + f[4]};
                out.set(out.size() - 1, run);
            } else {
                run = f;
                out.add(f);
            }
            last = plain(f[4]).length();
            end = x + 6 * last;
        }
        texts.clear();
        texts.addAll(out);
    }

    /**
     * Where a window goes in the 16:9 view (fractions of the view), like the
     * remakes: the command menu top left and large, gold under it, a
     * character's status bottom left; anything else stays where the DS had it.
     */
    private RectF layout(Panel p) {
        float w = getWidth(), h = getHeight();
        String t = plain(p.all());
        if (battle) {
            // the remakes' battle screen: commands left, party right, names on top
            if (p.y >= 192) return new RectF(w * 0.04f, h * 0.60f, w * 0.40f, h * 0.88f);
            if (p.y < 96) return new RectF(w * 0.30f, h * 0.04f, w * 0.70f, h * 0.22f);
        }
        if (t.contains("Talk") && t.contains("Magic")) return new RectF(w * 0.05f, h * 0.05f, w * 0.36f, h * 0.30f);
        if (isGold(p)) return new RectF(w * 0.78f, h * 0.64f, w * 0.96f, h * 0.73f);
        // others: where the DS had them, in the 256x384 space as tall as the view
        return ds(p.x, p.y, p.w, p.h);
    }

    // Parked 2026-11-05 (docs/REVIEW.md HUD-1): part of the old HD text-panel menus,
    // replaced by the menus in the DS's shape (dsMenuRect, nativeMenu, pictureMenu) in
    // 30686e4b; DS_MENUS was true from then on. Out of the build, kept for reference.
    // /**
    //  * The game's windows can touch (a menu and the tab of the command it came
    //  * from): split a window where a gap between its text rows is clearly
    //  * bigger than its usual row spacing, each part with its texts, labels and cursors.
    //  */
    // private static java.util.ArrayList<Panel> splitAtGaps(java.util.ArrayList<Panel> in) {
    //     java.util.ArrayList<Panel> out = new java.util.ArrayList<>();
    //     for (Panel p : in) {
    //         java.util.ArrayList<Float> ys = new java.util.ArrayList<>();
    //         for (String[] f : p.texts) addCluster(ys, num(f[2]), 6);
    //         java.util.Collections.sort(ys);
    //         // a gap clearly bigger than the window's usual row spacing (median)
    //         java.util.ArrayList<Float> gaps = new java.util.ArrayList<>();
    //         for (int k = 1; k < ys.size(); k++) gaps.add(ys.get(k) - ys.get(k - 1));
    //         java.util.ArrayList<Float> sorted = new java.util.ArrayList<>(gaps);
    //         java.util.Collections.sort(sorted);
    //         float median = sorted.isEmpty() ? 0 : sorted.get(sorted.size() / 2);
    //         float limit = Math.max(30, median * 1.4f);
    //         java.util.ArrayList<Float> cuts = new java.util.ArrayList<>();
    //         for (int k = 1; k < ys.size(); k++) if (gaps.get(k - 1) > limit) cuts.add(ys.get(k) - 4);
    //         if (cuts.isEmpty()) { out.add(p); continue; }
    //         float top = p.y;
    //         cuts.add(p.y + p.h);
    //         for (float cut : cuts) {
    //             Panel q = new Panel();
    //             q.x = p.x; q.w = p.w; q.y = top; q.h = cut - top;
    //             for (String[] f : p.texts) if (num(f[2]) >= top - 4 && num(f[2]) < cut) q.texts.add(f);
    //             for (String[] f : p.labels) if (num(f[2]) >= top - 4 && num(f[2]) < cut) q.labels.add(f);
    //             for (float[] cu : p.cursors) if (cu[1] >= top && cu[1] < cut + 4) q.cursors.add(cu);
    //             for (float[] sp : p.sprites) if (sp[1] + sp[3] / 2 >= top && sp[1] + sp[3] / 2 < cut + 4) q.sprites.add(sp);
    //             out.add(q);
    //             top = cut;
    //         }
    //     }
    //     return out;
    // }

    /**
     * HD rows are taller than the DS's, so a window can grow into the one
     * below it (the settings and the Misc. tab under them): in DS order, a
     * window overlapping one above it moves below it, and a stack that then
     * runs off the bottom moves up as a whole. Gold stays right, moved above
     * any window it overlaps.
     */
    private void separate(java.util.ArrayList<Panel> ps, java.util.ArrayList<RectF> rs) {
        float h = getHeight(), gap = h * 0.012f, bottom = h * 0.97f;
        int n = ps.size();
        boolean[] placed = cascade(ps, rs);
        Integer[] order = new Integer[n];
        for (int k = 0; k < n; k++) order[k] = k;
        final java.util.ArrayList<Panel> fp = ps;
        java.util.Arrays.sort(order, new java.util.Comparator<Integer>() {  // no lambdas: the APK's dexer
            @Override public int compare(Integer a, Integer b) { return Float.compare(fp.get(a).y, fp.get(b).y); }
        });
        int[] group = new int[n];
        for (int k = 0; k < n; k++) group[k] = k;
        for (int i = 0; i < n; i++) {
            int a = order[i];
            if (isGold(ps.get(a)) || placed[a]) continue;
            for (int j = 0; j < i; j++) {
                int b = order[j];
                if (isGold(ps.get(b))) continue;
                RectF ra = rs.get(a), rb = rs.get(b);
                if (RectF.intersects(ra, rb)) {
                    ra.offset(0, rb.bottom + gap - ra.top);
                    group[a] = group[b];
                }
            }
        }
        for (int g = 0; g < n; g++) {
            if (placed[g]) continue;
            float over = 0;
            for (int k = 0; k < n; k++) if (group[k] == g) over = Math.max(over, rs.get(k).bottom - bottom);
            if (over > 0) for (int k = 0; k < n; k++) if (group[k] == g) rs.get(k).offset(0, -over);
        }
        for (int k = 0; k < n; k++) {
            if (!isGold(ps.get(k))) continue;
            RectF r = rs.get(k);
            for (int j = 0; j < n; j++)
                if (j != k && RectF.intersects(r, rs.get(j))) r.offset(0, rs.get(j).top - gap - r.bottom);
        }
    }

    /**
     * The field menu's windows (the DS's lower screen) at the top left, like
     * the command menu: the command menu, then the chosen command's tab
     * (Misc.: one line at the bottom of the DS screen), then the rest in DS
     * order, one under another; a window that would reach the party cards
     * starts a new column right of the ones before. Returns which it placed.
     */
    private boolean[] cascade(java.util.ArrayList<Panel> ps, java.util.ArrayList<RectF> rs) {
        int n = ps.size();
        boolean[] placed = new boolean[n];
        if (battle) return placed;
        float w = getWidth(), h = getHeight(), gap = h * 0.012f, limit = h * (stripBottom > 0 ? 0.80f : 0.78f);
        java.util.ArrayList<Integer> col = new java.util.ArrayList<>();
        for (int k = 0; k < n; k++) {
            Panel p = ps.get(k);
            // (the start menus keep their place with a message too: the delete question)
            if (p.y >= 192 && !isGold(p) && (!message || start)) col.add(k);
        }
        final java.util.ArrayList<Panel> fp = ps;
        java.util.Collections.sort(col, new java.util.Comparator<Integer>() {  // no lambdas: the APK's dexer
            @Override public int compare(Integer a, Integer b) {
                int ra = rank(fp.get(a)), rb = rank(fp.get(b));
                return ra != rb ? ra - rb : Float.compare(fp.get(a).y, fp.get(b).y);
            }
        });
        final float top = start ? h * 0.05f : menuTop();
        float x = start ? w * 0.05f : menuLeft(), y = top, right = x;
        for (int k : col) {
            RectF r = rs.get(k);
            if (y > top && y + r.height() > limit) {  // a new column
                x = right + gap;
                y = top;
            }
            r.offsetTo(x, y);
            y = r.bottom + gap;
            right = Math.max(right, r.right);
            placed[k] = true;
        }
        return placed;
    }

    /** The cascade's order: the command menu, a command's tab, the rest. */
    private static int rank(Panel p) {
        String t = plain(p.all());
        if (t.contains("Talk") && t.contains("Magic")) return 0;
        java.util.ArrayList<Float> ys = new java.util.ArrayList<>();
        for (String[] f : p.texts) addCluster(ys, num(f[2]), 6);
        return p.y >= 340 && ys.size() == 1 ? 1 : 2;
    }

    // Parked 2026-11-05 (docs/REVIEW.md HUD-1): part of the old HD text-panel menus,
    // replaced by the menus in the DS's shape (dsMenuRect, nativeMenu, pictureMenu) in
    // 30686e4b; DS_MENUS was true from then on. Out of the build, kept for reference.
    // /** A text that is one of the panel's name plates (without its count). */
    // private static boolean isLabelName(Panel p, String t) {
    //     if (t.isEmpty()) return false;
    //     for (String[] f : p.labels) if (plain(f[3]).trim().startsWith(t)) return true;
    //     return false;
    // }

    /** The gold window (a number and G). */
    private static boolean isGold(Panel p) {
        return p.texts.size() <= 2 && plain(p.all()).trim().endsWith("G");
    }

    /**
     * The party's status window (HP, MP, level; one column a member, so
     * 64-256 pixels wide): shown as party cards instead.
     */
    private static boolean isStatus(Panel p) {
        String t = plain(p.all());
        return t.contains("HP") && t.contains("MP") && p.h <= 96;
    }

    // Parked 2026-11-05 (docs/REVIEW.md HUD-1): part of the old HD text-panel menus,
    // replaced by the menus in the DS's shape (dsMenuRect, nativeMenu, pictureMenu) in
    // 30686e4b; DS_MENUS was true from then on. Out of the build, kept for reference.
    // /**
    //  * A BG menu window laid out compactly: the game's texts grouped into rows
    //  * and columns (by their DS positions), each column as wide as its widest
    //  * text, rows one HD line apart; the window sized to fit, at its layout
    //  * rectangle's top left. The cursor's chevron sits left of its item.
    //  * With no canvas it only measures (the window's rectangle); with `at`
    //  * it draws there.
    //  */
    // private RectF drawMenuPanel(Canvas c, Panel p, RectF at) {
    //     float h = getHeight(), size = h * 0.040f, line = size * 1.32f, gap = size * 0.9f;
    //     float padX = h * 0.025f, padY = h * 0.018f, chev = size * 0.75f;
    //     text.setTextSize(size);
    //     // battle commands: the acting character's name becomes the window's title
    //     String title = null;
    //     java.util.ArrayList<String[]> items = new java.util.ArrayList<>();
    //     for (String[] f : p.texts) {
    //         // the acting character's name: left of the commands (DS x 8; the commands start at 72)
    //         if (battle && p.y >= 192 && num(f[1]) < 40 && p.texts.size() > 2
    //                 && plain(f[4]).trim().matches("[A-Za-z]{1,8}")) title = plain(f[4]).trim();
    //         else if (!p.labels.isEmpty() && isLabelName(p, plain(f[4]).trim())) continue;  // the chosen target's name again
    //         else if (plain(f[4]).trim().equals("▼")) continue;  // the DS's arrow from the action to the targets
    //         else items.add(f);
    //     }
    //     // name plates (battle targets) are one row, at the top plate's line (the DS staggers them)
    //     float labelY = 1e9f;
    //     for (String[] f : p.labels) labelY = Math.min(labelY, num(f[2]));
    //     // rows and columns: distinct DS y (within 6 px) and x (within 10 px)
    //     java.util.ArrayList<Float> rowsY = new java.util.ArrayList<>(), colsX = new java.util.ArrayList<>();
    //     for (String[] f : items) {
    //         addCluster(rowsY, num(f[2]), 6);
    //         addCluster(colsX, num(f[1]), 5);
    //     }
    //     if (!p.labels.isEmpty()) addCluster(rowsY, labelY, 6);
    //     java.util.Collections.sort(rowsY);
    //     java.util.Collections.sort(colsX);
    //     float[] colW = new float[colsX.size()];
    //     for (String[] f : items) {
    //         int k = cluster(colsX, num(f[1]), 5);
    //         colW[k] = Math.max(colW[k], text.measureText(plain(f[4])));
    //     }
    //     // name plates (battle targets): one row per DS line, plates on the same line side by side
    //     java.util.HashMap<String[], Float> labelX = new java.util.HashMap<>();  // offset from the row's left
    //     float[] rowLabelW = new float[Math.max(1, rowsY.size())];
    //     java.util.ArrayList<String[]> byX = new java.util.ArrayList<>(p.labels);
    //     java.util.Collections.sort(byX, new java.util.Comparator<String[]>() {  // no lambdas: the APK's dexer
    //         @Override public int compare(String[] a, String[] b) { return Float.compare(num(a[1]), num(b[1])); }
    //     });
    //     for (String[] f : byX) {
    //         int rk = Math.max(0, cluster(rowsY, labelY, 6));
    //         if (rowLabelW[rk] > 0) rowLabelW[rk] += gap;
    //         labelX.put(f, rowLabelW[rk]);
    //         rowLabelW[rk] += text.measureText(plain(f[3]));
    //     }
    //     float labelW = 0;
    //     for (float v : rowLabelW) labelW = Math.max(labelW, v);
    //     // the game's sprites: the cursor arrow (at a cursor), icons (left of an item on their row)
    //     float px = line / 16f;  // HD pixels a DS pixel (DS rows: 16 apart)
    //     java.util.HashSet<float[]> arrows = new java.util.HashSet<>();
    //     for (float[] cur : p.cursors) {
    //         float[] a = cursorSprite(p, cur);
    //         if (a != null) { arrows.add(a); chev = Math.max(chev, a[2] * px * 0.9f + size * 0.25f); }
    //     }
    //     // icons: each with the nearest item on its row (the DS puts some right of
    //     // the name), drawn left of it, as tall as the row at most
    //     java.util.HashMap<String[], float[]> icon = new java.util.HashMap<>();
    //     float[] colIcon = new float[colsX.size()];
    //     for (float[] sp : p.sprites) {
    //         if (arrows.contains(sp) || partOfPicture(p, sp)) continue;
    //         float cx = sp[0] + sp[2] / 2, cy = sp[1] + sp[3] / 2;
    //         String[] best = null;
    //         float bestD = 1e9f;
    //         for (String[] f : items) {
    //             float d = Math.abs(num(f[1]) - cx);
    //             if (Math.abs(num(f[2]) + 6 - cy) <= Math.max(10, sp[3] / 2) && d < bestD) { best = f; bestD = d; }
    //         }
    //         if (best == null || icon.containsKey(best)) continue;
    //         icon.put(best, sp);
    //         int k = cluster(colsX, num(best[1]), 5);
    //         colIcon[k] = Math.max(colIcon[k], sp[2] * iconScale(sp, px, line) + size * 0.25f);
    //     }
    //     float[] colL = new float[colsX.size()];
    //     float contentW = 0;
    //     for (int k = 0; k < colW.length; k++) {
    //         colL[k] = contentW + chev + colIcon[k];
    //         contentW = colL[k] + colW[k] + (k + 1 < colW.length ? gap : 0);
    //     }
    //     // each item's left edge and the room left of it for its icon
    //     java.util.HashMap<String[], Float> itemL = new java.util.HashMap<>(), itemIcon = new java.util.HashMap<>();
    //     for (String[] f : items) {
    //         int ck = cluster(colsX, num(f[1]), 5);
    //         itemL.put(f, colL[ck]);
    //         itemIcon.put(f, colIcon[ck]);
    //     }
    //     if (start && !items.isEmpty()) {
    //         // the start menus: as the DS placed them (scaled), each text pushed right
    //         // only as far as the one before it on its line needs
    //         float minX = 1e9f;
    //         for (String[] f : items) minX = Math.min(minX, num(f[1]));
    //         java.util.ArrayList<String[]> byPos = new java.util.ArrayList<>(items);
    //         java.util.Collections.sort(byPos, new java.util.Comparator<String[]>() {  // no lambdas: the APK's dexer
    //             @Override public int compare(String[] a, String[] b) {
    //                 float ya = num(a[2]), yb = num(b[2]);
    //                 return ya != yb ? Float.compare(ya, yb) : Float.compare(num(a[1]), num(b[1]));
    //             }
    //         });
    //         contentW = 0;
    //         float end = 0, rowY = -1;
    //         for (String[] f : byPos) {
    //             if (num(f[2]) != rowY) { rowY = num(f[2]); end = 0; }
    //             float iw = icon.containsKey(f) ? icon.get(f)[2] * iconScale(icon.get(f), px, line) + size * 0.25f : 0;
    //             float x = Math.max(chev + (num(f[1]) - minX) * px, end + (end > 0 ? size * 0.3f : 0) + iw);
    //             itemL.put(f, x);
    //             itemIcon.put(f, iw);
    //             end = x + text.measureText(plain(f[4]));
    //             contentW = Math.max(contentW, end);
    //         }
    //     }
    //     contentW = Math.max(contentW, labelW);
    //     RectF r = layout(p);
    //     float titleH = title != null ? size * 0.85f : 0;
    //     r.right = r.left + padX * 2 + Math.max(contentW, title != null ? size * 4 : 0);
    //     r.bottom = r.top + padY * 2 + titleH + Math.max(1, rowsY.size()) * line;
    //     if (!p.labels.isEmpty() && items.isEmpty()) r.offset(getWidth() / 2 - r.centerX(), 0);  // names: centred
    //     // gold: far right, just above the message box (its right edge with the cards' row)
    //     if (!battle && isGold(p)) r.offset(getWidth() * 0.96f - r.right, h * 0.73f - r.bottom);
    //     if (r.right > getWidth() * 0.97f) r.offset(getWidth() * 0.97f - r.right, 0);
    //     if (r.bottom > h * 0.97f) r.offset(0, h * 0.97f - r.bottom);
    //     if (c == null) return r;
    //     if (at != null) r.set(at);
    //     drawPanel(c, r);
    //     if (title != null) {
    //         text.setTextSize(size * 0.7f);
    //         text.setColor(Color.rgb(200, 196, 186));
    //         c.drawText(title, r.left + padX, r.top + padY + size * 0.6f, text);
    //         text.setTextSize(size);
    //     }
    //     float top = r.top + padY + titleH;
    //     for (String[] f : items) {
    //         int rk = cluster(rowsY, num(f[2]), 6), ck = cluster(colsX, num(f[1]), 5);
    //         int rgb = (int) num(f[3]);
    //         text.setColor(Color.rgb((rgb >> 16) & 255, (rgb >> 8) & 255, rgb & 255));
    //         String s2 = plain(f[4]);
    //         float x = r.left + padX + itemL.get(f);
    //         if (!start && s2.trim().matches("[0-9,]+G?")) x += colW[ck] - text.measureText(s2);  // numbers: right aligned
    //         c.drawText(s2, x, top + rk * line + size * 0.95f, text);
    //         float[] sp = icon.get(f);
    //         if (sp != null)
    //             drawSprite(c, sp, r.left + padX + itemL.get(f) - size * 0.25f, top + rk * line + size * 0.6f, iconScale(sp, px, line));
    //     }
    //     text.setColor(Color.rgb(242, 240, 236));
    //     for (String[] f : p.labels) {  // name plates (battle enemies): each row centred
    //         String s2 = plain(f[3]);
    //         int rk = Math.max(0, cluster(rowsY, labelY, 6));
    //         c.drawText(s2, r.centerX() - rowLabelW[rk] / 2 + labelX.get(f), top + rk * line + size * 0.95f, text);
    //     }
    //     for (float[] cur : p.cursors) {
    //         String[] best = null;  // the item on the cursor's line, nearest to its right
    //         for (String[] f : items) {
    //             float fy = num(f[2]), fx = num(f[1]);
    //             if (cur[1] >= fy - 2 && cur[1] <= fy + 14 && fx >= cur[0] - 4
    //                     && (best == null || fx < num(best[1]))) best = f;
    //         }
    //         if (best == null) {
    //             // a name plate (battle target): the arrow sits 8 px below its line's top
    //             String[] lab = null;
    //             for (String[] f : p.labels)
    //                 if (Math.abs(cur[1] - (num(f[2]) + 8)) <= 8 && (lab == null
    //                         || Math.abs(num(f[1]) - cur[0]) < Math.abs(num(lab[1]) - cur[0]))) lab = f;
    //             if (lab == null) continue;
    //             int rk = Math.max(0, cluster(rowsY, labelY, 6));
    //             drawChevron(c, r.centerX() - rowLabelW[rk] / 2 + labelX.get(lab) - size * 0.3f,
    //                     top + rk * line + size * 0.6f, size * 0.34f);
    //             continue;
    //         }
    //         int rk = cluster(rowsY, num(best[2]), 6);
    //         float[] a = cursorSprite(p, cur);
    //         float ax = r.left + padX + itemL.get(best) - itemIcon.get(best) - size * 0.15f, ay = top + rk * line + size * 0.6f;
    //         if (a != null) drawSprite(c, a, ax, ay, px * 0.9f);
    //         else drawChevron(c, ax, ay, size * 0.34f);
    //     }
    //     return r;
    // }

    /**
     * A window holding one of the game's item lists, drawn natively in the HD
     * style: the game's texts by DS line (6 px), each line with the item whose
     * band it is in (from its rectangle's top to the next one's: a log's
     * name, level and time, then its place), lines above the first item a
     * centred header; on a line the texts in the DS's order and spacing,
     * pushed apart where the game font needs more room. The selected item
     * shows the game's own cursor sprite (animated as the game animates it)
     * at its first line. Without a canvas it only measures (its rectangle at
     * the layout's top left); with `at` it draws there.
     */
    private RectF nativeMenu(Canvas c, Panel p, RectF at) {
        float h = getHeight(), k = Math.max(1, (float) Math.floor(h / 360f));
        float lineH = gameFont.cellH * k * 1.18f, padX = h * 0.028f, padY = h * 0.022f, cursorW = 12 * k;
        float kx = k * 1.25f, gap = k * 6;
        ItemList l = p.list;
        // the texts by line
        java.util.ArrayList<String[]> ts = new java.util.ArrayList<>(p.texts);
        java.util.Collections.sort(ts, new java.util.Comparator<String[]>() {  // no lambdas: the APK's dexer
            @Override public int compare(String[] a, String[] b) {
                float ya = num(a[2]), yb = num(b[2]);
                return Math.abs(ya - yb) > 6 ? Float.compare(ya, yb) : Float.compare(num(a[1]), num(b[1]));
            }
        });
        java.util.ArrayList<java.util.ArrayList<String[]>> lines = new java.util.ArrayList<>();
        java.util.ArrayList<Integer> lineItem = new java.util.ArrayList<>();
        float minX = 1e9f;
        for (String[] f : ts) minX = Math.min(minX, num(f[1]));
        if (l != null) for (float[] q : l.rects) minX = Math.min(minX, q[0]);
        float lastY = -1e9f;
        for (String[] f : ts) {
            float y = num(f[2]);
            if (lines.isEmpty() || Math.abs(y - lastY) > 6) {
                lines.add(new java.util.ArrayList<String[]>());
                int item = -1;
                for (int i = 0; l != null && i < l.rects.length; i++) {
                    float top = l.rects[i][1] - 6;
                    float bottom = i + 1 < l.rects.length ? l.rects[i + 1][1] - 6 : top + 6 + Math.max(l.rects[i][3] * 2.2f, 20);
                    if (y >= top && y < bottom) item = i;
                }
                lineItem.add(item);
                lastY = y;
            }
            lines.get(lines.size() - 1).add(f);
        }
        // each line's texts placed: DS spacing, pushed right past the one before
        java.util.ArrayList<float[]> xs = new java.util.ArrayList<>();
        float contentW = 0;
        for (java.util.ArrayList<String[]> line : lines) {
            float[] x = new float[line.size()];
            float end = 0;
            for (int i = 0; i < line.size(); i++) {
                String s = menuText(line.get(i)[4]);
                x[i] = Math.max((num(line.get(i)[1]) - minX) * kx, i > 0 ? end + gap : 0);
                end = x[i] + gameFont.width(s, k);
            }
            contentW = Math.max(contentW, end);
            xs.add(x);
        }
        RectF r = new RectF(0, 0, padX * 2 + cursorW + contentW, padY * 2 + Math.max(1, lines.size()) * lineH);
        RectF place = layout(p);
        r.offsetTo(isGold(p) ? place.right - r.width() : place.left, place.top);  // the gold: at the right
        if (c == null) return r;
        if (at != null) r.set(at.left, at.top, at.left + r.width(), at.top + r.height());
        drawPanel(c, r);
        float left = r.left + padX + cursorW, y = r.top + padY;
        java.util.IdentityHashMap<String[], float[]> at2 = new java.util.IdentityHashMap<>();  // texts' HD places
        for (int i = 0; i < lines.size(); i++) {
            java.util.ArrayList<String[]> line = lines.get(i);
            float ly = y + i * lineH;
            float shift = 0;
            if (l != null && lineItem.get(i) < 0 && i == 0) {  // a title line: centred
                float[] x = xs.get(i);
                float w = x[x.length - 1] + gameFont.width(menuText(line.get(line.size() - 1)[4]), k);
                shift = (r.width() - padX * 2 - cursorW - w) / 2;
            }
            for (int j = 0; j < line.size(); j++) {
                String[] f = line.get(j);
                int rgb = (int) num(f[3]);
                gameFont.setColor(0xff000000 | rgb);
                gameFont.draw(c, menuText(f[4]), left + shift + xs.get(i)[j], ly + (lineH - gameFont.cellH * k) / 2, k);
                at2.put(f, new float[]{left + shift + xs.get(i)[j], ly + lineH / 2});
            }
        }
        gameFont.setColor(Color.WHITE);
        // the game's cursor: its sprite where the DS has it, kept as far from the text
        // it points at (the selected item's first, else the next on its line) as there
        for (float[] cur : p.cursors) {
            float[] a = cursorSprite(p, cur);
            if (a == null) continue;
            String[] to = null;
            if (l != null && l.active >= 0 && l.active < l.rects.length) {
                float[] q = l.rects[l.active];
                for (String[] f : ts)
                    if (num(f[1]) + 2 >= q[0] && num(f[1]) < q[0] + q[2] && num(f[2]) + 4 >= q[1] && num(f[2]) < q[1] + q[3]
                            && (to == null || num(f[2]) < num(to[2]) - 6
                                || (Math.abs(num(f[2]) - num(to[2])) <= 6 && num(f[1]) < num(to[1])))) to = f;
            }
            if (to == null)
                for (String[] f : ts)
                    if (num(f[1]) >= a[0] && Math.abs(num(f[2]) + 6 - cur[1]) <= 8 && (to == null || num(f[1]) < num(to[1]))) to = f;
            float[] t = to == null ? null : at2.get(to);
            if (t == null) break;
            float dx = (a[0] + a[2] - num(to[1])) * k, dy = (a[1] + a[3] / 2 - (num(to[2]) + 6)) * k;
            drawSprite(c, a, t[0] + dx, t[1] + dy, k);  // x: its right edge
            break;
        }
        return r;
    }

    // a battle's lists, compacted: the rows seen in use since the list opened (256x384 rows)
    private final boolean[] listRows = new boolean[384];
    private int listAge;  // frames it is open
    private float[] listAt;
    private long messageSeen = -1000;  // the frame a battle's message last had text

    /**
     * A battle's list (spells, items): the rows with nothing on them left out, but
     * for a few between two lines, so the window stays low, under the monsters. The
     * rows seen in use since it opened count (the cursor and the help line come and
     * go: the window would change size with them).
     */
    private void compact(Panel p) {
        float[] at = {p.x, p.y, p.w, p.h};
        if (!java.util.Arrays.equals(at, listAt)) {
            listAt = at;
            listAge = 0;
        }
        // (its first frames may still hold what was there before)
        if (++listAge < 8) java.util.Arrays.fill(listRows, false);
        int x0 = Math.max(0, (int) p.x), x1 = Math.min(256, (int) (p.x + p.w));
        int y0 = Math.max(0, (int) p.y), y1 = Math.min(384, (int) (p.y + p.h));
        for (int y = y0; y < y1; y++)
            for (int x = x0; x < x1 && !listRows[y]; x++)
                if (winPx[y * 256 + x] != 0 || picPx[y * 256 + x] != 0) listRows[y] = true;
        for (float[] s : allSprites)
            if (s[6] != 2 && p.contains(s[0] + s[2] / 2, s[1] + s[3] / 2))
                for (int y = Math.max(y0, (int) s[1]); y < Math.min(y1, (int) (s[1] + s[3])); y++) listRows[y] = true;
        // the rows in use, and up to GAP blank ones before each run of them
        final int GAP = 5;
        p.rows.clear();
        float up = 0;
        int from = y0;
        for (int y = y0; y < y1;) {
            if (listRows[y]) {
                y++;
                continue;
            }
            int e = y;
            while (e < y1 && !listRows[e]) e++;
            int blank = e - y, keep = Math.min(blank, GAP);
            if (blank > keep) {
                p.rows.add(new float[]{from, y + keep, up});
                up += blank - keep;
                from = e;
            }
            y = e;
        }
        if (from < y1) p.rows.add(new float[]{from, y1, up});
        p.cut = up;
    }

    /** The game rendered something into the window (its character buffer or BG3), or a sprite is in it. */
    private boolean hasContent(Panel p) {
        int x0 = Math.max(0, (int) p.x), y0 = Math.max(0, (int) p.y);
        int x1 = Math.min(256, (int) (p.x + p.w)), y1 = Math.min(384, (int) (p.y + p.h));
        for (int y = y0; y < y1; y++)
            for (int x = x0; x < x1; x++) if (winPx[y * 256 + x] != 0 || picPx[y * 256 + x] != 0) return true;
        for (float[] sp : allSprites)
            if (sp[6] != 2 && p.contains(sp[0] + sp[2] / 2, sp[1] + sp[3] / 2)) return true;
        return false;
    }

    /**
     * Windows drawn natively that touch on the DS (the field menu's six
     * buttons, the item menu's windows) become one group panel, laid out as
     * one window (their union, all their texts); their own places are kept
     * in it (expanded again after the layout). Not across the two screens.
     */
    private void groupTouching(java.util.ArrayList<Panel> ps, java.util.ArrayList<RectF> rs) {
        int n = ps.size();
        int[] group = new int[n];
        for (int i = 0; i < n; i++) group[i] = i;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++) {
                Panel a = ps.get(i), b = ps.get(j);
                if ((a.y < 192) != (b.y < 192)) continue;
                if (a.x <= b.x + b.w && b.x <= a.x + a.w && a.y <= b.y + b.h && b.y <= a.y + a.h) {
                    int ga = group[i], gb = group[j];
                    for (int k = 0; k < n; k++) if (group[k] == gb) group[k] = ga;
                }
            }
        java.util.ArrayList<Panel> out = new java.util.ArrayList<>();
        java.util.ArrayList<RectF> outR = new java.util.ArrayList<>();
        for (int i = 0; i < n; i++) {
            if (group[i] != i) {
                boolean first = true;
                for (int k = 0; k < i; k++) first &= group[k] != group[i];
                if (!first) continue;
            }
            java.util.ArrayList<Panel> m = new java.util.ArrayList<>();
            for (int k = 0; k < n; k++) if (group[k] == group[i]) m.add(ps.get(k));
            if (m.size() == 1) { out.add(ps.get(i)); outR.add(rs.get(i)); continue; }
            Panel g = new Panel();
            java.util.Collections.sort(m, new java.util.Comparator<Panel>() {
                @Override public int compare(Panel a, Panel b) { return Float.compare(a.x, b.x); }
            });
            // a column's icons moved right together (off its longest text), so they
            // stay a column; then each window wide enough for them
            for (Panel a : m)
                for (Panel b : m)
                    if (Math.abs(a.x - b.x) < 1 && isButton(a)) a.iconDx = Math.max(a.iconDx, b.iconDx);
            for (Panel a : m) a.grow = iconOverhang(a);
            // the cursor's room on the left, the same in every window of the group
            // (it moves between them): as far as the DS draws it past a window's
            // left edge, the most seen for this group (its arrow bobs)
            float gx0 = 1e9f, gy0 = 1e9f;
            for (Panel a : m) { gx0 = Math.min(gx0, a.x); gy0 = Math.min(gy0, a.y); }
            long key = (long) gx0 * 1000 + (long) gy0;
            Float seen = cursorRooms.get(key);
            float room = seen == null ? 0 : seen;
            for (Panel a : m)
                for (float[] cur : a.cursors) {
                    float[] sp = cursorSprite(a, cur);
                    if (sp != null) room = Math.max(room, Math.min(24f, a.x + 3 - sp[0]));
                }
            cursorRooms.put(key, room);
            for (Panel a : m) a.padL = room;
            // those right of a widened one move over by as much (a column of
            // buttons stays a column)
            for (int a = 0; a < m.size(); a++)
                for (int b = 0; b < a; b++)
                    if (m.get(b).x + m.get(b).w <= m.get(a).x + 1)
                        m.get(a).shift = Math.max(m.get(a).shift, m.get(b).shift + m.get(b).padL + m.get(b).grow);
            // those under a compacted list move up with it
            for (Panel a : m)
                for (Panel b : m)
                    if (b.y + b.h <= a.y + 1) a.up = Math.max(a.up, b.cut);
            float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f;
            for (Panel p : m) {
                x0 = Math.min(x0, p.x); y0 = Math.min(y0, p.y);
                x1 = Math.max(x1, p.x + p.shift + p.padL + p.w + p.grow); y1 = Math.max(y1, p.y - p.up + p.shownH());
                g.texts.addAll(p.texts);
                g.labels.addAll(p.labels);
            }
            g.x = x0; g.y = y0; g.w = x1 - x0; g.h = y1 - y0;
            g.members = m;
            out.add(g);
            outR.add(dsMenuRect(g));
        }
        ps.clear(); ps.addAll(out);
        rs.clear(); rs.addAll(outR);
    }

    /**
     * A window drawn natively as the game lays it out, at a whole number of view
     * pixels a DS pixel: the HD panel, the game's rendering of its contents
     * (its window character buffer: texts, numbers, gauges) and the sprites in
     * it (the cursor as the game animates it, pictures, icons) where the game
     * puts them; not the yes/no's pictures (`skip`, drawn in their own box).
     */
    private void pictureMenu(Canvas c, Panel p, RectF r, float[][] skip) {
        float k = dsPixel();
        drawPanel(c, r);
        // (the contents right of the cursor's room)
        float l = r.left + p.padL * k, t = r.top;
        // the pictures (icons) under the texts, those in the right half moved off them
        int mid = (int) (p.x + p.w / 2);
        // (all of it at once, or a compacted list's rows)
        for (int i = 0; i < Math.max(1, p.rows.size()); i++) {
            float[] q = p.rows.isEmpty() ? new float[]{p.y, p.y + p.h, 0} : p.rows.get(i);
            int y0 = (int) q[0], y1 = (int) q[1];
            float t0 = r.top + (q[0] - q[2] - p.y) * k, t1 = t0 + (q[1] - q[0]) * k;
            src.set((int) p.x, y0, mid, y1);
            box.set(l, t0, l + (mid - p.x) * k, t1);
            c.drawBitmap(picBmp, src, box, pixels);
            src.set(mid, y0, (int) (p.x + p.w), y1);
            box.set(l + (mid - p.x + p.iconDx) * k, t0, l + (p.w + p.iconDx) * k, t1);
            c.drawBitmap(picBmp, src, box, pixels);
            src.set((int) p.x, y0, (int) (p.x + p.w), y1);
            box.set(l, t0, l + p.w * k, t1);
            c.drawBitmap(winBmp, src, box, pixels);
        }
        for (int prio = 3; prio >= 0; prio--)  // back to front: priority, then the later sprites
            for (int i = allSprites.size() - 1; i >= 0; i--) {
                float[] sp = allSprites.get(i);
                if (sp[7] != prio || sp[6] == 2 || !p.contains(sp[0] + sp[2] / 2, sp[1] + sp[3] / 2)) continue;  // (not shades)
                boolean skipped = false;
                if (skip != null) for (float[] q : skip) skipped |= q == sp;
                float dx = p.iconDx > 0 && !isCursor(p, sp) ? p.iconDx : 0;  // (an icon: off the text)
                float up = 0;  // (a compacted list: with the row it is on)
                for (float[] q : p.rows) if (sp[1] + sp[3] / 2 >= q[0]) up = q[2];
                if (!skipped) drawSprite(c, sp, l + (sp[0] + sp[2] + dx - p.x) * k, t + (sp[1] + sp[3] / 2f - up - p.y) * k, k);
            }
    }

    /**
     * The casino's games and the slime races: the view shows both DS screens' pictures side by
     * side, the upper at the left (gx3d::render_two: each half the view wide, from a twentieth
     * of its height down). Each window over its own screen's picture, where the DS has it; the
     * windows are a little smaller than the pictures (whole view pixels a DS pixel), so those
     * touching stay together, and each such group is centred where it was.
     */
    private void layoutScreens(java.util.ArrayList<Panel> ps, java.util.ArrayList<RectF> rs) {
        float w = getWidth(), h = getHeight(), k = dsPixel(), vw = w, vh = w * 9 / 16;
        if (vh > h) { vh = h; vw = h * 16 / 9; }
        float scale = vw / 512, ox = (w - vw) / 2, oy = (h - vh) / 2 + vh / 20;
        int[] group = new int[ps.size()];
        for (int i = 0; i < group.length; i++) group[i] = i;
        for (int i = 0; i < group.length; i++)
            for (int j = 0; j < i; j++) {
                Panel a = ps.get(i), b = ps.get(j);
                if ((a.y < 192) != (b.y < 192)) continue;
                if (a.x > b.x + b.w + 1 || b.x > a.x + a.w + 1 || a.y > b.y + b.h + 1 || b.y > a.y + a.h + 1) continue;
                int from = group[i], to = group[j];
                for (int g = 0; g < group.length; g++) if (group[g] == from) group[g] = to;
            }
        for (int i = 0; i < group.length; i++) {
            float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f;
            for (int j = 0; j < group.length; j++) {
                if (group[j] != group[i]) continue;
                Panel p = ps.get(j);
                x0 = Math.min(x0, p.x); y0 = Math.min(y0, p.y);
                x1 = Math.max(x1, p.x + p.w); y1 = Math.max(y1, p.y + p.h);
            }
            Panel p = ps.get(i);
            boolean lower = p.y >= 192;
            float cx = (x0 + x1) / 2, cy = (y0 + y1) / 2;
            float l = (float) Math.floor(ox + (lower ? vw / 2 : 0) + cx * scale - (cx - x0) * k) + (p.x - x0) * k;
            float t = (float) Math.floor(oy + (cy - (lower ? 192 : 0)) * scale - (cy - y0) * k) + (p.y - y0) * k;
            rs.get(i).set(l, t, l + p.w * k, t + p.h * k);
        }
    }

    /**
     * The Big Book of Beasts: the game writes in black ink straight onto its page (the lower
     * screen), with no windows, so none is drawn (issue 11). The whole screen's texts and the
     * cursor at their places on the page, at a whole number of view pixels a DS pixel (the
     * view is seldom a whole number of DS screens high: then a little smaller, about the middle).
     */
    private void drawBook(Canvas c) {
        float w = getWidth(), h = getHeight(), k = Math.max(1, (float) Math.floor(h / 192f));
        if (k * 192 < h * 0.7f) k = h / 192f;  // (a very small view: 1.9 would fall to 1)
        float l = (float) Math.floor((w - 256 * k) / 2), t = (float) Math.floor((h - 192 * k) / 2);
        src.set(0, 192, 256, 384);
        box.set(l, t, l + 256 * k, t + 192 * k);
        c.drawBitmap(winBmp, src, box, pixels);
        for (int i = allSprites.size() - 1; i >= 0; i--) {
            float[] sp = allSprites.get(i);
            if (sp[6] != 0 || sp[1] < 192) continue;  // (not shades, nor what the 3D draws itself)
            drawSprite(c, sp, l + (sp[0] + sp[2]) * k, t + (sp[1] - 192 + sp[3] / 2f) * k, k);
        }
    }

    /** A menu text in the message font's characters (plain()), a space after a label's colon ("1: AA"). */
    private static String menuText(String t) {
        // the game's icon characters (the gold coin, HP, MP, Lv., arrows) stay: its font has them
        StringBuilder b = new StringBuilder(t.length());
        int from = 0;
        for (int i = 0; i <= t.length(); i++) {
            char ch = i < t.length() ? t.charAt(i) : 0;
            if (i == t.length() || (ch >= 0x2460 && ch <= 0x24FF && ch != 0x24A8)) {
                b.append(plain(t.substring(from, i)));
                if (i < t.length()) b.append(ch);
                from = i + 1;
            }
        }
        return b.toString().replaceAll(":(?=[A-Za-z])", ": ");
    }

    private static void addCluster(java.util.ArrayList<Float> list, float v, float tol) {
        for (float u : list) if (Math.abs(u - v) <= tol) return;
        list.add(v);
    }

    // Parked 2026-11-05 (docs/REVIEW.md HUD-1): part of the old HD text-panel menus,
    // replaced by the menus in the DS's shape (dsMenuRect, nativeMenu, pictureMenu) in
    // 30686e4b; DS_MENUS was true from then on. Out of the build, kept for reference.
    // private static int cluster(java.util.ArrayList<Float> list, float v, float tol) {
    //     for (int k = 0; k < list.size(); k++) if (Math.abs(list.get(k) - v) <= tol) return k;
    //     return 0;
    // }

    // battle: the round's turn order (turns.cpp): key, p|m, letter, acting
    private final java.util.ArrayList<String[]> turnRows = new java.util.ArrayList<>();
    /** w, h, then ARGB pixels of a turn order portrait (the game's own sprites); null: none. */
    static native int[] nativePortrait(String key);
    private final java.util.HashMap<String, Bitmap> portraits = new java.util.HashMap<>();
    private final java.util.HashMap<String, Long> portraitMiss = new java.util.HashMap<>();  // frame last asked
    private final java.util.HashMap<String, Float> turnX = new java.util.HashMap<>();  // boxes' x as they slide
    private float turnAlpha;  // the bar fading in
    private final Paint portraitSharp = new Paint();
    private final Paint portraitSmooth = new Paint(Paint.FILTER_BITMAP_FLAG);

    private Bitmap portrait(String key) {
        Bitmap b = portraits.get(key);
        if (b != null) return b;
        Long miss = portraitMiss.get(key);
        if (miss != null && frame - miss < 30) return null;  // (made on the game thread: asked again later)
        int[] d = nativePortrait(key);
        if (d == null || d.length < 2 || d[0] <= 0 || d[1] <= 0 || d.length < 2 + d[0] * d[1]) {
            portraitMiss.put(key, frame);
            return null;
        }
        if (portraits.size() > 64) portraits.clear();  // (monsters' keys are per battle)
        b = Bitmap.createBitmap(d[0], d[1], Bitmap.Config.ARGB_8888);
        b.setPixels(d, 2, d[0], 0, 0, d[0], d[1]);
        portraits.put(key, b);
        return b;
    }

    // The party on the battlefield, seen from behind as in the HD-2D remakes (turns.cpp's
    // "pm" rows: the back view's walk frames, the member's HP, whether it is acting)
    static volatile boolean showBattleParty = true;  // Settings > Gameplay
    private final java.util.ArrayList<String[]> partyRows = new java.util.ArrayList<>();
    private final java.util.HashMap<String, Float> partyLift = new java.util.HashMap<>();  // acting: steps forward
    private final RectF spriteDst = new RectF();
    private final android.graphics.Rect spriteSrc = new android.graphics.Rect();
    private final Paint fallen = new Paint();
    private final Paint hurt = new Paint();  // a hit's flash: the sprite tinted red
    private final java.util.HashMap<String, Long> strikeStart = new java.util.HashMap<>(), hitStart = new java.util.HashMap<>();
    private static final int STRIKE_FRAMES = 16;
    {
        hurt.setColorFilter(new android.graphics.LightingColorFilter(0xffff6060, 0x00400000));
        android.graphics.ColorMatrix gray = new android.graphics.ColorMatrix();
        gray.setSaturation(0);
        fallen.setColorFilter(new android.graphics.ColorMatrixColorFilter(gray));
        fallen.setAlpha(150);
    }

    /**
     * The walking party in a row along the bottom of the battlefield, between the
     * command window (left) and the party cards (right): each member's back view
     * marching in place; the one acting steps forward; a fallen one lies grey.
     */
    private static final int[] WALK_FRAMES = {1, 0, 1, 2};  // the back view's walk cycle

    private void drawBattleParty(Canvas c) {
        int n = partyRows.size();
        if (n == 0) return;
        float w = getWidth(), h = getHeight();
        // a 32-pixel frame, on screen: as big as the monsters (the party stands nearer the
        // camera), a whole number of screen pixels a game pixel
        float size = Math.max(32, Math.round(h * 0.26f / 32) * 32f);
        float slot = size * 0.8f, cx = w * 0.55f, ground = h * 0.99f;
        for (int kk = 0; kk < n; kk++) {
            int k = n - 1 - kk;  // (the furthest first: on the line the last member stands highest)
            String[] f = partyRows.get(k);
            // side by side at the bottom right, each member turned up and to the left
            // (turns.cpp, party_back: the "s" picture of the same row)
            Bitmap strip = portrait("s" + f[1].substring(1));
            if (strip == null) strip = portrait(f[1]);
            if (strip == null) continue;
            int fh = strip.getHeight(), frames = Math.max(1, strip.getWidth() / fh);
            boolean down = f[2].equals("0"), acting = f[3].equals("1");
            int task = f.length > 4 ? (int) num(f[4]) : -1;
            boolean hit = f.length > 6 && f[6].equals("1");
            Float lift = partyLift.get(f[1]);
            // the member choosing a command (the name beside the command window; the
            // cards' order is the rows'): half a step forward, the game's cursor over it
            boolean choosing = cardMark != null && k < 4 && partyNames[k] != null && cardMark.equals(partyNames[k].trim());
            float goal = acting ? h * 0.05f : choosing ? h * 0.03f : 0;
            lift = lift == null ? goal : lift + (goal - lift) * 0.25f;
            partyLift.put(f[1], lift);
            // the strike: while its action's execute step runs (the game's swing, spell
            // or item effect), a lunge toward the enemies and back
            float lunge = 0, grow = 1;
            if (acting && task == 2) {
                Long t0 = strikeStart.get(f[1]);
                if (t0 == null) strikeStart.put(f[1], t0 = frame);
                float t = (frame - t0) / (float) STRIKE_FRAMES;
                if (t < 1) {
                    float s = (float) Math.sin(Math.PI * t);
                    lunge = h * 0.07f * s;
                    grow = 1 + 0.12f * s;
                }
            } else {
                strikeStart.remove(f[1]);
            }
            // taking a hit: a shake and a red flash
            float shake = 0;
            boolean flash = false;
            if (hit) {
                Long t0 = hitStart.get(f[1]);
                if (t0 == null) hitStart.put(f[1], t0 = frame);
                long t = frame - t0;
                if (t < 18) {
                    shake = (float) Math.sin(t * 1.9) * h * 0.012f * (1 - t / 18f);
                    flash = (t / 3) % 2 == 0;
                }
            } else {
                hitStart.remove(f[1]);
            }
            // march in place: stand, step, stand, other step (three frames: 1 0 1 2)
            int fi = 0;
            if (!down && frames >= 3) fi = WALK_FRAMES[(int) ((frame / 9) % 4)];
            else if (!down && frames == 2) fi = (int) ((frame / 12) % 2);
            spriteSrc.set(fi * fh, 0, fi * fh + fh, fh);
            // (was: in the middle, their backs: cx + (k - (n - 1) / 2f) * slot + shake)
            // along a line from the bottom's middle up to the right edge (the owner's
            // sketch, 2026-11-12): the first member lowest and nearest the middle, the
            // group about the line's middle; three or four stand closer
            float step = size * (n <= 2 ? 0.80f : n == 3 ? 0.72f : 0.66f), along = k - (n - 1) / 2f;
            float x = w * 0.5f + h * 0.44f + along * step - (lift + lunge) * 0.5f + shake;
            float floor = h * 0.815f - along * step * 0.47f;
            float bottom = floor - lift - lunge;
            // a shadow on the ground
            fill.setColor(0x55000000);
            c.drawOval(x - size * 0.3f, floor - size * 0.07f, x + size * 0.3f, floor + size * 0.01f, fill);
            if (down) {  // lying on its side
                c.save();
                c.rotate(-90, x, floor - size * 0.25f);
                spriteDst.set(x - size / 2, floor - size * 0.75f, x + size / 2, floor + size * 0.25f);
                c.drawBitmap(strip, spriteSrc, spriteDst, fallen);
                c.restore();
            } else {
                float s = size * grow * (1f - 0.06f * k);  // (further up the line is further away: a little smaller)
                spriteDst.set(x - s / 2, bottom - s, x + s / 2, bottom);
                c.drawBitmap(strip, spriteSrc, spriteDst, flash ? hurt : portraitSharp);
                if (choosing) {
                    // the cursor turned to point down, its tip just over the head
                    float px = x, py = bottom - s * 0.98f;
                    c.save();
                    c.rotate(90, px, py);
                    if (cardCursor != null) {
                        drawSprite(c, cardCursor, px, py, size * 0.34f / cardCursor[3]);
                    } else {
                        float a = size * 0.09f, bob = (frame / 10) % 2 == 0 ? 0 : a * 0.5f;
                        drawChevron(c, px - bob, py, a);
                    }
                    c.restore();
                }
            }
        }
    }

    /**
     * "Battle speed [L] Fast [R]" at the bottom left of a battle (L and R change it);
     * not while a menu's window reaches there (the items' and the spells').
     */
    private void drawBattleSpeed(Canvas c, java.util.ArrayList<RectF> menus) {
        float h = getHeight(), k = Math.max(1, dsPixel() - 1);
        int s = Math.max(1, Math.min(4, MainActivity.battleSpeed));
        float cell = gameFont.cellH * k, pad = 5 * k, gap = 7 * k, keyW = 13 * k;
        String title = "Battle speed", value = BATTLE_SPEEDS[s - 1];
        float valueW = 0;
        for (String v : BATTLE_SPEEDS) valueW = Math.max(valueW, gameFont.width(v, k));
        float total = gameFont.width(title, k) + gap + keyW + gap + valueW + gap + keyW;
        float x = 6 * dsPixel(), y = h * 0.985f - cell - pad * 2;
        box.set(x, y, x + total + pad * 4, y + cell + pad * 2);
        for (RectF m : menus) if (RectF.intersects(m, box)) return;
        drawPanel(c, box);
        x += pad * 2;
        y += pad;
        gameFont.setColor(Color.rgb(242, 240, 236));
        gameFont.draw(c, title, x, y, k);
        x += gameFont.width(title, k) + gap;
        x = drawKeyCap(c, "L", x, y, keyW, cell, k, s > 1) + gap;
        gameFont.setColor(s > 1 ? DqStyle.GOLD : Color.rgb(242, 240, 236));
        gameFont.drawCentred(c, value, x + valueW / 2, y, k);
        x += valueW + gap;
        drawKeyCap(c, "R", x, y, keyW, cell, k, s < 4);
    }

    /** A small button cap with its letter; dim when pressing it does nothing. Returns its right edge. */
    private float drawKeyCap(Canvas c, String key, float x, float y, float w, float h, float k, boolean on) {
        RectF r = new RectF(x, y, x + w, y + h);
        int col = on ? Color.rgb(242, 240, 236) : Color.argb(110, 242, 240, 236);
        line.setStyle(Paint.Style.STROKE);
        line.setStrokeWidth(k);
        line.setColor(col);
        c.drawRoundRect(r, 3 * k, 3 * k, line);
        gameFont.setColor(col);
        gameFont.drawCentred(c, key, r.centerX(), y, k);
        return r.right;
    }

    /**
     * The round's turn order along the top edge, right of the party's windows: a
     * framed box per actor still to act, in order, with its face (party
     * members blue, monsters red with their letter); the one acting first,
     * larger, in gold. Boxes slide left as actors finish or fall.
     */
    private void drawTurns(Canvas c) {
        float w = getWidth(), h = getHeight();
        if (turnRows.isEmpty()) {  // (the next round fades in, its boxes where they belong)
            turnAlpha = 0;
            turnX.clear();
            return;
        }
        turnAlpha = Math.min(1f, turnAlpha + 0.15f);
        int n = turnRows.size();
        // right of the party's windows, along the top edge
        float left = Math.max(w * 0.025f, stripRight + h * 0.012f), right = w * 0.985f;
        float box = h * 0.085f, gap = box * 0.14f, big = 1.2f;
        float need = n * (box + gap) + box * (big - 1);
        if (need > right - left) {
            float k = (right - left) / need;
            box *= k;
            gap *= k;
        }
        float top = h * 0.025f;
        java.util.HashMap<String, Integer> seen = new java.util.HashMap<>();
        java.util.HashSet<String> ids = new java.util.HashSet<>();
        float x = left;
        RectF actingBox = null;  // (drawn last: over its neighbours while they slide)
        Bitmap actingFace = null;
        String actingLetter = null;
        boolean actingMonster = false;
        for (String[] f : turnRows) {
            String key = f[1];
            boolean monster = f[2].equals("m"), acting = f[4].equals("1");
            String letter = f[3];
            String id = key + letter;
            int dup = seen.containsKey(id) ? seen.get(id) + 1 : 0;
            seen.put(id, dup);
            id += "#" + dup;
            ids.add(id);
            float s = acting ? box * big : box;
            Float at = turnX.get(id);
            float bx = at == null ? x : at + (x - at) * 0.25f;
            if (Math.abs(bx - x) < 0.5f) bx = x;
            turnX.put(id, bx);
            RectF r = new RectF(bx, top, bx + s, top + s);
            if (acting) {
                actingBox = r;
                actingFace = portrait(key);
                actingLetter = letter;
                actingMonster = monster;
            } else {
                drawTurnBox(c, r, portrait(key), monster, false, letter);
            }
            x += s + gap;
        }
        if (actingBox != null) drawTurnBox(c, actingBox, actingFace, actingMonster, true, actingLetter);
        turnX.keySet().retainAll(ids);
    }

    private void drawTurnBox(Canvas c, RectF r, Bitmap face, boolean monster, boolean acting, String letter) {
        float h = getHeight(), s = r.width();
        int a = Math.round(255 * turnAlpha);
        float rad = s * 0.12f;
        // the box: dark glass, a little lighter at the top
        int top = monster ? Color.argb(a * 225 / 255, 46, 18, 20) : Color.argb(a * 225 / 255, 16, 26, 48);
        int bottom = monster ? Color.argb(a * 225 / 255, 20, 8, 10) : Color.argb(a * 225 / 255, 8, 12, 24);
        fill.setShader(new LinearGradient(0, r.top, 0, r.bottom, top, bottom, Shader.TileMode.CLAMP));
        fill.setStyle(Paint.Style.FILL);
        c.drawRoundRect(r, rad, rad, fill);
        fill.setShader(null);
        // the face, crisp at a whole multiple of its pixels when it is small
        if (face != null) {
            float inner = s * 0.86f;
            float k = inner / Math.max(face.getWidth(), face.getHeight());
            Paint p = k >= 2 ? portraitSharp : portraitSmooth;
            if (k >= 2) k = (float) Math.floor(k);
            float fw = face.getWidth() * k, fh = face.getHeight() * k;
            p.setAlpha(a);
            c.save();
            c.clipRect(r.left + s * 0.05f, r.top + s * 0.05f, r.right - s * 0.05f, r.bottom - s * 0.05f);
            c.drawBitmap(face, null, new RectF(r.centerX() - fw / 2, r.centerY() - fh / 2, r.centerX() + fw / 2,
                    r.centerY() + fh / 2), p);
            c.restore();
        }
        // the frame: black outline, then the side's colour (gold for the one acting)
        line.setColor(Color.argb(a * 230 / 255, 6, 6, 8));
        line.setStrokeWidth(h * 0.006f);
        c.drawRoundRect(r, rad, rad, line);
        int col = acting ? Color.argb(a, 240, 200, 90)
                : monster ? Color.argb(a, 214, 92, 84) : Color.argb(a, 118, 164, 232);
        line.setColor(col);
        line.setStrokeWidth(h * (acting ? 0.0045f : 0.003f));
        c.drawRoundRect(r, rad, rad, line);
        if (acting) {  // a soft glow around it
            line.setColor(Color.argb(a * 70 / 255, 240, 200, 90));
            line.setStrokeWidth(h * 0.012f);
            c.drawRoundRect(r, rad, rad, line);
        }
        // a monster's letter in its group (A, B...), bottom right
        if (letter != null && !letter.isEmpty()) {
            float bs = s * 0.34f;
            RectF b = new RectF(r.right - bs - s * 0.04f, r.bottom - bs - s * 0.04f, r.right - s * 0.04f, r.bottom - s * 0.04f);
            fill.setColor(Color.argb(a * 220 / 255, 120, 30, 30));
            c.drawRoundRect(b, bs * 0.25f, bs * 0.25f, fill);
            line.setColor(Color.argb(a, 240, 220, 210));
            line.setStrokeWidth(h * 0.0018f);
            c.drawRoundRect(b, bs * 0.25f, bs * 0.25f, line);
            float tk = Math.max(1, (float) Math.floor(bs / gameFont.cellH));
            gameFont.setColor(Color.argb(a, 250, 246, 240));
            gameFont.drawCentred(c, letter, b.centerX(), b.centerY() - gameFont.cellH * tk / 2, tk);
        }
    }

    private final String[] partyNames = new String[4];
    private boolean message;  // a message box is shown this frame

    // The party's windows (PartyCards, the bottom screen's look): the one display of the party
    // (2026-12-28). With the bottom screen it is there and the game's menus keep the top left;
    // with one display it is drawn here, over the menus and battles, which start below it.
    static volatile boolean partyBelow;   // (MainActivity: the bottom screen's panel is up)
    static volatile String marked;        // the member choosing a command or targeted (PanelView's cards)
    private static final char COIN = 0x246A;  // the game's coin character
    private static final int STRIP_M = 6, CARD_W = 72;
    private int[] party = {0}, partyInfo = {};
    private final int[] partyStatus = new int[4];
    private String effect, effectSteps;
    private int partyAge;
    private float stripBottom, stripRight;  // where they end (0: not shown)

    private float menuTop() { return stripBottom > 0 ? stripBottom + getHeight() * 0.010f : getHeight() * 0.05f; }
    private float menuLeft() { return stripBottom > 0 ? 6 * dsPixel() : getWidth() * 0.05f; }
    private static int lh() { return GameFont.shared.cellH + 2; }
    private static int cardH(boolean fight) { return 15 + (fight ? 3 : 4) * lh(); }
    private int members() { return party.length > 0 ? Math.min(4, party[0]) : 0; }

    /** The party as the game has it, a few times a second (a battle's at once), and where its windows end. */
    private void readParty(boolean fight, boolean menus) {
        boolean wanted = !partyBelow && (fight || menus);
        if ((fight || wanted) && (partyAge++ % (fight ? 4 : 15) == 0 || party.length < 1 + 6 * members())) {
            party = MainActivity.nativeParty(partyNames);
            if (party.length < 1 + 6 * members()) party = new int[]{0};
            partyInfo = MainActivity.nativeInfo();
            java.util.Arrays.fill(partyStatus, 0);
            effect = null;
            String extras = wanted ? MainActivity.nativeExtras() : null;
            if (extras != null) for (String l : extras.split("\n")) {
                String[] f = l.split("\t", -1);
                if (f[0].equals("M") && f.length >= 3) {
                    int i = (int) num(f[1]);
                    if (i >= 0 && i < 4) partyStatus[i] = (int) num(f[2]);
                } else if (f[0].equals("E") && f.length >= 3 && effect == null) {
                    effect = f[1].replace(";", "");
                    effectSteps = f[2];
                }
            }
        }
        if (!fight && !wanted) partyAge = 0;  // (read at once the next time)
        int n = members(), across = fight ? 2 : 4;
        stripBottom = stripRight = 0;
        if (!wanted || n == 0 || partyInfo == null || partyInfo.length < 2) return;
        float k = dsPixel();
        stripBottom = (STRIP_M + (n > across ? cardH(fight) + 10 : 0) + cardH(fight)) * k;
        stripRight = (STRIP_M + Math.min(n, across) * (CARD_W + 2)) * k;
    }

    /**
     * The party's windows at the top left, for one display (the PC's panel.cpp): in a battle two
     * by two (the monsters stand across the middle), without the level and the gold.
     */
    private void drawParty(Canvas c) {
        if (stripBottom <= 0) return;
        float k = dsPixel(), x = STRIP_M * k, y = STRIP_M * k;
        int n = members(), across = battle ? 2 : 4, ch = cardH(battle);
        for (int i = 0; i < n; i++) {
            float cx = x + i % across * (CARD_W + 2) * k, cy = y + i / across * (ch + 10) * k;
            String name = partyNames[i] == null ? "" : partyNames[i].trim();
            PartyCards.card(c, new RectF(cx, cy, cx + CARD_W * k, cy + ch * k), k, name, party, i, partyStatus[i],
                    battle && name.equals(cardMark), battle, DqStyle.FILL_SEE);
        }
        if (battle) return;
        float gx = x + n * (CARD_W + 2) * k;
        PartyCards.gold(c, new RectF(gx, y, gx + 60 * k, y + (effect == null ? 12 + 2 * lh() : ch) * k), k, partyInfo[0],
                partyInfo[1], effect, effectSteps, DqStyle.FILL_SEE);
    }

    // Superseded 2026-12-28 by the party's windows above. Out of the build, kept for reference.
    // /**
    //  * The party as cards like the remakes: name, level in small type, a green
    //  * HP bar and a blue MP bar with their numbers. Field menu: bottom left;
    //  * battle: right.
    //  */
    // private void drawPartyCards(Canvas c, java.util.ArrayList<RectF> menus) {
    //     int[] d = MainActivity.nativeParty(partyNames);
    //     int n = d.length > 0 ? Math.min(d[0], 4) : 0;
    //     if (d.length < 1 + 6 * n) n = 0;
    //     float w = getWidth(), h = getHeight();
    //     float cw = w * 0.23f, ch = h * 0.15f, gapY = h * 0.012f;
    //     if (battle) {
    //         // 60% of the field size, a stack in the top right corner
    //         cw *= 0.6f;
    //         ch *= 0.6f;
    //         gapY *= 0.6f;
    //     }
    //     float left = battle ? w * 0.985f - cw : w * 0.04f;
    //     float bottom = battle ? h * 0.025f + n * (ch + gapY) : h * 0.95f;
    //     if (!battle) {
    //         // the field: smaller, a stack at the right ending above the gold window
    //         // (or where it would be), clear of the message box
    //         cw = w * 0.17f;
    //         ch = h * 0.105f;
    //         left = w * 0.96f - cw;
    //         bottom = Math.min(goldTop, messageTop) - gapY;
    //         // a wide window (the item list) reaches in under them: the stack starts below it,
    //         // if it fits there
    //         float tall = n * (ch + gapY) - gapY, top = bottom - tall;
    //         for (RectF m : menus)
    //             if (m.right > left && m.top < top + tall && m.bottom > top) top = m.bottom + gapY;
    //         boolean fits = top + tall <= Math.min(messageTop - gapY, h * 0.95f);
    //         for (RectF m : menus) fits &= m.right <= left || m.top >= top + tall || m.bottom <= top;
    //         if (fits) bottom = top + tall;
    //     }
    //     for (int i = 0; i < n; i++) {
    //         // (6 a member: level, HP, max HP, MP, max MP, EXP to the next level)
    //         int lv = d[1 + 6 * i], hp = d[2 + 6 * i], hpMax = d[3 + 6 * i], mp = d[4 + 6 * i], mpMax = d[5 + 6 * i];
    //         float top = bottom - (n - i) * (ch + gapY) + gapY;
    //         RectF r = new RectF(left, top, left + cw, top + ch);
    //         drawPanel(c, r);
    //         float pad = ch * 0.10f, size = ch * 0.27f;
    //         String name = partyNames[i] != null ? partyNames[i].trim() : "";
    //         text.setTextSize(size);
    //         text.setColor(Color.rgb(242, 240, 236));
    //         c.drawText(name, r.left + pad * 1.4f, r.top + pad + size * 0.85f, text);
    //         float nameW = text.measureText(name);
    //         text.setTextSize(size * 0.62f);
    //         text.setColor(Color.rgb(200, 196, 186));
    //         c.drawText("Lv. " + lv, r.left + pad * 1.4f + nameW + size * 0.4f, r.top + pad + size * 0.85f, text);
    //         drawBar(c, r, pad, r.top + ch * 0.64f, "HP", hp, hpMax, Color.rgb(96, 210, 96), Color.rgb(40, 120, 40));
    //         drawBar(c, r, pad, r.top + ch * 0.90f, "MP", mp, mpMax, Color.rgb(90, 180, 240), Color.rgb(30, 90, 150));
    //         if (battle && cardMark != null && cardMark.equals(name)) drawCardCursor(c, r);
    //     }
    //     text.setColor(Color.rgb(242, 240, 236));
    // }
    // battle: the member whose card gets the cursor (the one choosing a command, or the
    // ally the game's cursor is on), and the game's cursor sprite with its offset (DS px)
    private String cardMark;
    private float[] cardCursor;
    private float cardCursorDx;

    // Superseded 2026-12-28 with the cards. Out of the build, kept for reference.
    // /**
    //  * The game's cursor (its sprite as the game animates it: frame and bob) left of a
    //  * card, pointing at it; the remakes' chevron, bobbing, when there is no sprite.
    //  */
    // private void drawCardCursor(Canvas c, RectF r) {
    //     float y = r.centerY();
    //     if (cardCursor != null) {
    //         float scale = r.height() * 0.45f / cardCursor[3];
    //         drawSprite(c, cardCursor, r.left - r.height() * 0.05f + cardCursorDx * scale, y, scale);
    //     } else {
    //         float a = r.height() * 0.13f, bob = (frame / 10) % 2 == 0 ? 0 : a * 0.5f;
    //         drawChevron(c, r.left - a * 0.4f - bob, y, a);
    //     }
    // }
    //
    // /** A labelled bar with its value above its right end, at baseline y in card r. */
    // private void drawBar(Canvas c, RectF r, float pad, float y, String label, int v, int max, int col, int dark) {
    //     float size = r.height() * 0.19f;
    //     text.setTextSize(size);
    //     text.setColor(col);
    //     float lx = r.left + pad * 1.4f;
    //     c.drawText(label, lx, y, text);
    //     String val = String.valueOf(v);
    //     text.setColor(Color.rgb(242, 240, 236));
    //     c.drawText(val, r.right - pad * 1.4f - text.measureText(val), y - size * 0.5f, text);
    //     float bx = lx + size * 1.9f, bw = r.right - pad * 1.4f - bx, bh = size * 0.40f, by = y - bh;
    //     fill.setShader(null);
    //     fill.setColor(Color.argb(200, 10, 10, 10));
    //     c.drawRect(bx, by, bx + bw, by + bh, fill);
    //     float frac = max > 0 ? Math.max(0f, Math.min(1f, v / (float) max)) : 0f;
    //     fill.setShader(new LinearGradient(0, by, 0, by + bh, col, dark, Shader.TileMode.CLAMP));
    //     c.drawRect(bx, by, bx + bw * frac, by + bh, fill);
    //     fill.setShader(null);
    // }

    static float num(String v) {  // (BattlePad's too)
        try { return Float.parseFloat(v); } catch (RuntimeException e) { return 0; }
    }

    // The game's 256x384 window space (both DS screens) as tall as the view, centred
    private float dsScale() { return getHeight() / 384f; }
    private float dsLeft() { return (getWidth() - 256 * dsScale()) / 2; }
    /**
     * DS menus in the field: the DS's lower screen's windows in a column at the
     * top left (the command menu first: cascade()), the upper screen's as one
     * group keeping the DS's arrangement, right of that column; gold stays
     * bottom right (dsMenuRect).
     */
    private void layoutDs(java.util.ArrayList<Panel> ps, java.util.ArrayList<RectF> rs) {
        float w = getWidth(), h = getHeight(), gap = h * 0.012f, k = dsPixel();
        boolean[] placed = cascade(ps, rs);
        float right = 0;
        for (int i = 0; i < ps.size(); i++) if (placed[i]) right = Math.max(right, rs.get(i).right);
        float minX = 1e9f, minY = 1e9f, maxX = -1e9f;
        for (int i = 0; i < ps.size(); i++) {
            Panel p = ps.get(i);
            if (placed[i] || isGold(p)) continue;
            minX = Math.min(minX, p.x); minY = Math.min(minY, p.y); maxX = Math.max(maxX, p.x + p.w);
        }
        if (minX > 1e8f) return;
        float ox = right > 0 ? right + gap * 2 : menuLeft(), oy = menuTop();
        if (ox + (maxX - minX) * k > w * 0.97f) ox = Math.max(w * 0.03f, w * 0.97f - (maxX - minX) * k);
        for (int i = 0; i < ps.size(); i++) {
            Panel p = ps.get(i);
            if (placed[i] || isGold(p)) continue;
            rs.get(i).set(ox + (p.x - minX) * k, oy + (p.y - minY) * k, ox + (p.x - minX + p.w) * k, oy + (p.y - minY + p.h) * k);
        }
    }

    /**
     * The message box (drawn over the DS's windows) covers the bottom of the
     * view: a window that would reach under it or its speaker's tab moves up
     * to end above them, a column of windows moving with it.
     */
    private void keepAboveMessage(java.util.ArrayList<Panel> ps, java.util.ArrayList<RectF> rs) {
        float gap = getHeight() * 0.012f, limit = messageTop - gap;
        for (int k = 0; k < ps.size(); k++) {
            RectF r = rs.get(k);
            if (r.bottom <= limit) continue;
            float dy = r.bottom - limit;
            r.offset(0, -Math.max(0, Math.min(dy, r.top - (stripBottom > 0 ? menuTop() : getHeight() * 0.03f))));
        }
    }

    /** View pixels a DS pixel for the DS menus: a whole number, so the pixels stay sharp. */
    private float dsPixel() { return Math.max(1, (float) Math.floor(getHeight() / 360f)); }

    /**
     * A menu at its place (layout(): the command menu top left, ...) at a
     * whole number of view pixels a DS pixel, so the DS's pixels stay sharp.
     */
    /**
     * How far (DS pixels) a window's icons reach past its right edge, with room
     * for the frame: the DS draws the field menu's (Talk's bubble, Magic's wand)
     * over its buttons' edges; here the window is that much wider.
     */
    private float iconOverhang(Panel p) {
        float over = 0;
        for (float[] sp : p.sprites) over = Math.max(over, sp[0] + sp[2] + p.iconDx + 4 - (p.x + p.w));
        if (p.iconDx > 0)  // (the pictures moved right: as far as their right end went)
            for (int x = (int) (p.x + p.w) - 1; x >= (int) (p.x + p.w / 2); x--)
                if (pictureColumn(p, x)) {
                    over = Math.max(over, x + 1 + p.iconDx + 3 - (p.x + p.w));
                    break;
                }
        return over;
    }

    /** Whether column x (DS pixels) of a window holds a picture's pixel (BG3: an icon). */
    private boolean pictureColumn(Panel p, int x) {
        if (x < 0 || x >= 256) return false;
        int y0 = Math.max(0, (int) p.y), y1 = Math.min(384, (int) (p.y + p.h));
        for (int y = y0; y < y1; y++) if (picPx[y * 256 + x] != 0) return true;
        return false;
    }

    /** Where (DS pixels) the game's text in a window ends on the right: its last drawn column. */
    private float textRight(Panel p) {
        int x0 = Math.max(0, (int) p.x), x1 = Math.min(256, (int) (p.x + p.w));
        int y0 = Math.max(0, (int) p.y), y1 = Math.min(384, (int) (p.y + p.h));
        for (int x = x1 - 1; x >= x0; x--)
            for (int y = y0; y < y1; y++)
                if (winPx[y * 256 + x] != 0) return x + 1;
        return p.x;
    }

    /**
     * How far (DS pixels) a window's icons must move right to keep clear of its
     * text ("Attributes" runs into its heart on the DS), with a gap of 3.
     */
    private float iconRoom(Panel p) {
        if (!isButton(p)) return 0;
        // the icons: in the right half, pictures (BG3) or sprites other than the cursor
        float left = 1e9f;
        for (int x = (int) (p.x + p.w / 2); x < (int) (p.x + p.w); x++)
            if (pictureColumn(p, x)) {
                left = x;
                break;
            }
        for (float[] sp : p.sprites)
            if (sp[0] + sp[2] / 2 > p.x + p.w / 2 && !isCursor(p, sp)) left = Math.min(left, sp[0]);
        if (left > 1e8f) return 0;
        return Math.max(0, textRight(p) + 3 - left);
    }

    /**
     * A command button: one line, a label and its icon ("Attributes" and the heart). Only
     * there may the icon move off the label. A taller window's pictures (the party's figures,
     * a portrait, the items' icons) stay where the game puts them, in one piece (issues 6, 9).
     */
    private static boolean isButton(Panel p) { return p.h <= 32; }

    // Parked 2026-12-26: isButton does it. This knew a row of figures by its texts being
    // numbers alone; a dead, poisoned or cursed member's mark is a text too (issue 9).
    // private static boolean isFigureRow(Panel p) {
    //     for (String[] f : p.texts)
    //         if (f[4].length() != 1 || f[4].charAt(0) < 0xFF10 || f[4].charAt(0) > 0xFF19) return false;
    //     return !p.texts.isEmpty();
    // }

    /** Whether a sprite in a window is its cursor (the arrow the game points with), not an icon. */
    private static boolean isCursor(Panel p, float[] sp) {
        for (float[] cur : p.cursors) if (cursorSprite(p, cur) == sp) return true;
        return false;
    }

    private RectF dsMenuRect(Panel p) {
        float h = getHeight(), k = dsPixel(), w0 = getWidth();
        RectF r = layout(p);
        r.right = r.left + (p.padL + p.w + p.grow) * k;
        r.bottom = r.top + p.shownH() * k;
        if (battle && p.y >= 192 && p.shownH() > 70) {
            // a list with its command's tab: as low as it goes, under the monsters
            r.offsetTo(w0 * 0.012f, h * 0.985f - r.height());
            return r;
        }
        if (!battle && isGold(p)) r.offset(getWidth() * 0.96f - r.right, h * 0.73f - r.bottom);
        if (r.right > getWidth() * 0.97f) r.offset(getWidth() * 0.97f - r.right, 0);
        if (r.bottom > h * 0.97f) r.offset(0, h * 0.97f - r.bottom);
        return r;
    }

    private RectF ds(float x, float y, float w, float h) {
        float s = dsScale(), l = dsLeft();
        return new RectF(l + x * s, y * s, l + (x + w) * s, (y + h) * s);
    }

    /**
     * The game's text in plain letters: its symbol characters for labels
     * (circled numbers: G, HP, MP, Lv.; parenthesised m: the colon) and
     * full-width digits and letters, without zero-width marks.
     */
    static String plain(String t) {
        StringBuilder b = new StringBuilder(t.length());
        for (int i = 0; i < t.length(); i++) {
            char ch = t.charAt(i);
            if (ch >= 0xFF01 && ch <= 0xFF5E) b.append((char) (ch - 0xFF01 + '!'));
            else if (ch == 0x2460 + 10) b.append("G");
            else if (ch == 0x2460 + 11) b.append("HP");
            else if (ch == 0x2460 + 12) b.append("MP");
            else if (ch == 0x2460 + 13) b.append("Lv.");
            else if (ch == 0x24A8) b.append(":");
            else if (ch == 0x2460 + 15) b.append("E ");   // equipped
            else if (ch == 0x24AC) b.append("▲");   // up arrow (sort/switch)
            else if (ch == 0x24BE) b.append("▼");   // down arrow (battle: action -> target)
            else if (ch == 0x24A9) b.append("×");   // group count (Burr baby ×2)
            else if (ch == ';') {                         // the game's optional line break
                if (b.length() > 0 && b.charAt(b.length() - 1) != ' ') b.append(' ');
            } else if (ch == '$') continue;               // (the same with a hyphen)
            else if (ch == 0xFEFF || ch == 0x200B) continue;
            else if (ch == 0x3000) b.append(' ');
            else b.append(ch);
        }
        return b.toString();
    }

    // Parked 2026-11-05 (docs/REVIEW.md HUD-3): nothing calls it (the text drawn where
    // the DS drew it, before the HD menus). Out of the build, kept for reference.
    // /** A menu text where the game drew it (x, y: top left of its 12-pixel line). */
    // private void drawDsText(Canvas c, float x, float y, int rgb, String t) {
    //     t = plain(t);
    //     float s = dsScale();
    //     text.setTextSize(11.5f * s);
    //     text.setColor(Color.rgb((rgb >> 16) & 255, (rgb >> 8) & 255, rgb & 255));
    //     c.drawText(t, dsLeft() + x * s, (y + 10.5f) * s, text);
    //     text.setColor(Color.rgb(242, 240, 236));
    // }

    // Parked 2026-11-05 (docs/REVIEW.md HUD-1): part of the old HD text-panel menus,
    // replaced by the menus in the DS's shape (dsMenuRect, nativeMenu, pictureMenu) in
    // 30686e4b; DS_MENUS was true from then on. Out of the build, kept for reference.
    // /** HD pixels a DS pixel for an icon: as for the rest, but no taller than a row. */
    // private static float iconScale(float[] sp, float px, float line) {
    //     return Math.min(px, line * 0.95f / sp[3]);
    // }

    // every sprite of the frame being laid out (the panels keep only the square ones)
    private static final java.util.ArrayList<float[]> allSprites = new java.util.ArrayList<>();
    // the size of the last cursor arrow seen (DS pixels)
    private static float arrowW, arrowH;

    /**
     * The sprite centred on a cursor's point (the arrow the DS shows there), or null.
     * When the cursor moves the game sets the new place a frame or two before it
     * moves the arrow: then the arrow still in the cursor's column or row is taken, so the
     * window keeps its layout (else it narrowed and its texts shifted for a moment).
     */
    private static float[] cursorSprite(Panel p, float[] cur) {
        for (float[] sp : p.sprites)
            if (sp[6] == 0 && Math.abs(sp[0] + sp[2] / 2 - cur[0]) <= 4 && Math.abs(sp[1] + sp[3] / 2 - cur[1]) <= 4) {
                arrowW = sp[2];
                arrowH = sp[3];
                return sp;
            }
        for (float[] sp : p.sprites)
            if (sp[6] == 0 && sp[2] == arrowW && sp[3] == arrowH && !partOfPicture(p, sp)
                    && (Math.abs(sp[0] + sp[2] / 2 - cur[0]) <= 4 || Math.abs(sp[1] + sp[3] / 2 - cur[1]) <= 4)) return sp;
        return null;
    }

    /**
     * A sprite that touches another of a different size edge to edge: a piece of
     * a bigger picture (the battle window's portrait), not a menu icon or the cursor.
     */
    private static boolean partOfPicture(Panel p, float[] sp) {
        if (sp[6] != 0) return false;  // menu icons drawn with the 3D engine
        for (float[] o : allSprites) {
            // pieces of one picture differ in size; a column of icons is all one size
            if (o == sp || o[6] != 0 || (o[2] == sp[2] && o[3] == sp[3])) continue;
            boolean xTouch = o[0] == sp[0] + sp[2] || sp[0] == o[0] + o[2];
            boolean yTouch = o[1] == sp[1] + sp[3] || sp[1] == o[1] + o[3];
            boolean xOver = o[0] < sp[0] + sp[2] && sp[0] < o[0] + o[2];
            boolean yOver = o[1] < sp[1] + sp[3] && sp[1] < o[1] + o[3];
            if ((xTouch && yOver) || (yTouch && xOver)) return true;
        }
        return false;
    }

    /** A sprite from the sheet, its right edge at x, centred on y, scale HD pixels a DS pixel. */
    private void drawSprite(Canvas c, float[] sp, float x, float y, float scale) {
        src.set((int) sp[4], (int) sp[5], (int) (sp[4] + sp[2]), (int) (sp[5] + sp[3]));
        float w = sp[2] * scale, h = sp[3] * scale;
        box.set(Math.round(x - w), Math.round(y - h / 2), Math.round(x - w) + w, Math.round(y - h / 2) + h);
        c.drawBitmap(atlas, src, box, pixels);
    }

    /** The remakes' cursor: a double chevron pointing right, its tip at (x, y). */
    private void drawChevron(Canvas c, float x, float y, float a) {
        fill.setShader(null);
        for (int k = 0; k < 2; k++) {
            float ox = x - (1 - k) * a * 0.95f;
            arrow.reset();
            arrow.moveTo(ox - a * 1.0f, y - a);
            arrow.lineTo(ox, y);
            arrow.lineTo(ox - a * 1.0f, y + a);
            arrow.lineTo(ox - a * 0.55f, y);
            arrow.close();
            fill.setColor(k == 0 ? Color.rgb(196, 150, 50) : Color.rgb(250, 230, 150));
            c.drawPath(arrow, fill);
        }
    }

    /** A dark see-through panel with a light border, the remakes' window. */
    // (one background for every window, dark enough on bright ground; 2026-12-28)
    private static final int PANEL_FILL = 0xdc0e1116;

    private void drawPanel(Canvas c, RectF r) {
        float h = getHeight();
        fill.setShader(null);
        fill.setColor(PANEL_FILL);
        float rad = h * 0.006f;
        c.drawRoundRect(r, rad, rad, fill);
        line.setColor(Color.argb(230, 10, 10, 10));
        line.setStrokeWidth(h * 0.006f);
        c.drawRoundRect(r, rad, rad, line);
        line.setColor(Color.rgb(214, 214, 210));
        line.setStrokeWidth(h * 0.0028f);
        c.drawRoundRect(r, rad, rad, line);
    }

    /**
     * The game's yes/no as it draws it: its two words are pictures (a 32x16
     * sprite and an 8x16 one right of it each, 24 px apart), the cursor
     * drawn into the selected one. Their sprites (yes first), or null.
     */
    private static float[][] yesNoPictures() {
        java.util.ArrayList<float[]> rows = new java.util.ArrayList<>();
        for (float[] sp : allSprites) {
            if (sp[6] != 0 || sp[2] != 32 || sp[3] != 16) continue;
            for (float[] tail : allSprites)
                if (tail[6] == 0 && tail[2] == 8 && tail[3] == 16 && tail[0] == sp[0] + 32 && tail[1] == sp[1]) {
                    rows.add(sp);
                    rows.add(tail);
                    break;
                }
        }
        for (int i = 0; i + 3 < rows.size(); i += 2)
            for (int j = i + 2; j + 1 < rows.size(); j += 2)
                if (rows.get(i)[0] == rows.get(j)[0] && Math.abs(rows.get(j)[1] - rows.get(i)[1] - 24) <= 2) {
                    // the game's cursor: a 16x16 sprite at the selected word's left
                    float[] arrow = null;
                    for (float[] sp : allSprites)
                        if (sp[6] == 0 && sp[2] == 16 && sp[3] == 16 && sp[0] < rows.get(i)[0] && sp[0] > rows.get(i)[0] - 24
                                && sp[1] > rows.get(i)[1] - 8 && sp[1] < rows.get(j)[1] + 8) arrow = sp;
                    return arrow == null ? new float[][]{rows.get(i), rows.get(i + 1), rows.get(j), rows.get(j + 1)}
                            : new float[][]{rows.get(i), rows.get(i + 1), rows.get(j), rows.get(j + 1), arrow};
                }
        return null;
    }

    /** The yes/no choice (the DS draws its words as pictures): above the message box's right end. */
    private void drawYesNo(Canvas c, boolean no) {
        float[][] pics = yesNoPictures();
        if (pics != null) {  // the game's own pictures and cursor, whole DS pixels, in the HD box
            float h = getHeight(), w = getWidth(), k = Math.max(1, (float) Math.floor(h / 360f));
            float padX = h * 0.018f, padY = h * 0.014f;
            float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f;
            for (float[] sp : pics) {
                x0 = Math.min(x0, sp[0]); y0 = Math.min(y0, sp[1]);
                x1 = Math.max(x1, sp[0] + sp[2]); y1 = Math.max(y1, sp[1] + sp[3]);
            }
            box.set(0, 0, padX * 2 + (x1 - x0) * k, padY * 2 + (y1 - y0) * k);
            box.offsetTo(w * 0.865f - box.width(), Math.min(h * 0.735f, messageTop - h * 0.010f) - box.height());
            drawPanel(c, box);
            float bl = box.left, bt = box.top;
            for (float[] sp : pics)  // drawSprite: x is the sprite's right edge, y its middle
                drawSprite(c, sp, bl + padX + (sp[0] + sp[2] - x0) * k, bt + padY + (sp[1] - y0 + sp[3] / 2f) * k, k);
            return;
        }
        float w = getWidth(), h = getHeight(), size = h * 0.040f, line = size * 1.32f;
        float padX = h * 0.025f, padY = h * 0.018f, chev = size * 0.75f;
        text.setTextSize(size);
        float tw = Math.max(text.measureText("Yes"), text.measureText("No"));
        box.set(0, 0, padX * 2 + chev + tw, padY * 2 + line * 2);
        box.offsetTo(w * 0.865f - box.width(), Math.min(h * 0.735f, messageTop - h * 0.010f) - box.height());
        drawPanel(c, box);
        // (no cursor here: only the game's own pixel cursor is shown, and its pictures
        // were not found; the choice bright, the other dimmed)
        float x = box.left + padX + chev, top = box.top + padY;
        text.setColor(no ? Color.rgb(140, 140, 150) : Color.rgb(242, 240, 236));
        c.drawText("Yes", x, top + size * 0.95f, text);
        text.setColor(no ? Color.rgb(242, 240, 236) : Color.rgb(140, 140, 150));
        c.drawText("No", x, top + line + size * 0.95f, text);
        text.setColor(Color.rgb(242, 240, 236));
    }

    private float messageTop = Float.MAX_VALUE;  // the message box's top (its speaker tab's) this frame
    private int talkChara = -1;  // the sprite (data/CHR/hNNN) of the town character talked to; -1: none
    private java.util.HashMap<Integer, String> speakerLabels;
    private long speakerLabelsTime;
    private long speakerCheckedAt, speakerFileTime;  // speakerLabel's files, looked at once a second
    private boolean speakerDebug;

    /**
     * A label for an unnamed speaker by its sprite: the built-in ones, then
     * files/speakers.txt ("index=Label" lines, re-read when it changes);
     * else "Villager". With files/speakers_debug.txt the sprite's number is
     * added (to find the ones to name).
     */
    private String speakerLabel(int chara) {
        // the files looked at once a second at most (the label is drawn each frame)
        long now = android.os.SystemClock.uptimeMillis();
        java.io.File dir = getContext().getExternalFilesDir(null);
        java.io.File f = new java.io.File(dir, "speakers.txt");
        if (now - speakerCheckedAt >= 1000 || speakerLabels == null) {
            speakerCheckedAt = now;
            speakerFileTime = f.exists() ? f.lastModified() : 0;
            speakerDebug = new java.io.File(dir, "speakers_debug.txt").exists();
        }
        long t = speakerFileTime;
        if (speakerLabels == null || t != speakerLabelsTime) {
            speakerLabels = new java.util.HashMap<>();
            for (String[] kv : BUILTIN_SPEAKERS) speakerLabels.put(Integer.parseInt(kv[0]), kv[1]);
            if (t != 0) {
                try (java.io.BufferedReader r = new java.io.BufferedReader(new java.io.FileReader(f))) {
                    for (String l; (l = r.readLine()) != null; ) {
                        int eq = l.indexOf('=');
                        if (eq <= 0 || l.trim().startsWith("#")) continue;
                        try { speakerLabels.put(Integer.parseInt(l.substring(0, eq).trim()), l.substring(eq + 1).trim()); }
                        catch (NumberFormatException e) { /* not a line of the table */ }
                    }
                } catch (java.io.IOException e) { /* the built-in ones */ }
            }
            speakerLabelsTime = t;
        }
        String label = speakerLabels.containsKey(chara) ? speakerLabels.get(chara) : "Villager";
        if (speakerDebug) label += " #" + chara;
        return label;
    }

    /** The unnamed speakers named by their sprite (data/CHR/hNNN), found by talking to them. */
    private static final String[][] BUILTIN_SPEAKERS = {
        {"25", "Guard"},
        {"28", "Priest"},
        {"29", "Nun"},
    };

    /**
     * The speaker of a page ("Bianca: ..."; the game writes the unnamed ones
     * "*: ..."): its name, or null. The name has no sentence marks.
     */
    private static String speaker(String page) {
        int i = page.indexOf(": ");
        if (i <= 0 || i > 24) return null;
        String name = page.substring(0, i);
        for (int k = 0; k < name.length(); k++) {
            char ch = name.charAt(k);
            // sentence marks, digits, the game's quote and icon characters (the delete
            // question: "Delete '2: AA Lv.2 ...?"): not a name
            if (".!?,\"'()".indexOf(ch) >= 0 || Character.isDigit(ch) || (ch >= 0x2460 && ch <= 0x24FF)) return null;
        }
        // a sentence before a colon ("AA learns a new spell: Heal!"): not a name
        if (name.split(" ").length > 3) return null;
        return name;
    }

    private static final char LINE_BREAK = 1;  // the game's line breaks in the page text

    /** Settings > Gameplay > Message text: 0 normal, 1 large, 2 largest (a bigger whole
     *  scale of the game's font; the box grows upwards to fit the page). */
    static volatile int messageTextSize;

    private final java.util.ArrayList<Integer> lineStarts = new java.util.ArrayList<>();
    private final java.util.ArrayList<Integer> lineEnds = new java.util.ArrayList<>();

    /** message, waiting for a key, characters printed, page: wide and low, flowed anew. */
    private void drawMessage(Canvas c, String[] f) {
        float w = getWidth(), h = getHeight();
        String all = f.length > 3 ? f[3] : "";
        boolean centred = f.length > 4 && f[4].equals("1");  // ("Then morning came...")
        // battles keep the game's lines (one per event, the level up's attributes
        // on two, as on the DS); dialogue reflows to the wide box
        if (!battle) all = all.replace(LINE_BREAK, ' ');
        int printed;
        try { printed = Integer.parseInt(f[2]); } catch (RuntimeException e) { printed = all.length(); }
        // the game's full-width digits and spaces (the save question's time): as the rest of the
        // text, and no gap left by its padding
        StringBuilder clean = new StringBuilder(all.length());
        int typed = printed;
        for (int i = 0; i < all.length(); i++) {
            char ch = all.charAt(i);
            if (ch >= 0xFF01 && ch <= 0xFF5E) ch = (char) (ch - 0xFF01 + '!');
            else if (ch == 0x3000) ch = ' ';
            if (!battle && !centred && ch == ' ' && i + 1 < all.length() && clean.length() > 0
                    && clean.charAt(clean.length() - 1) == ' ') {
                if (i < printed) typed--;
                continue;
            }
            clean.append(ch);
        }
        all = clean.toString();
        printed = typed;
        // the speaker: on a tab over the box like the HD-2D remakes (the unnamed "*": none)
        String name = speaker(all);
        if (name != null) {
            int cut = name.length() + 2;
            all = all.substring(cut);
            printed = Math.max(0, printed - cut);
            // the unnamed: by the sprite of the town character talked to (speakers.txt), else "Villager"
            if (name.equals("*")) name = talkChara >= 0 ? speakerLabel(talkChara) : null;
        }
        int target = Math.min(all.length(), printed);

        // battles: at the top under the turn order (the party stands along the bottom),
        // and the party's windows
        if (battle) {
            // (between two messages the game's box is empty for a moment: kept that long, not longer)
            if (!all.trim().isEmpty()) messageSeen = frame;
            else if (frame - messageSeen > 10) return;
            // right of the party's windows, under the turn order
            box.set(Math.max(w * 0.135f, stripRight + h * 0.012f), h * 0.13f, w * 0.865f, h * 0.31f);
        }
        else box.set(w * 0.135f, h * 0.745f, w * 0.865f, h * 0.955f);
        float k = Math.max(1, (float) Math.floor(h / 360f)) + messageTextSize, line = gameFont.cellH * k * 1.25f;
        float left = box.left + w * 0.035f, maxW = box.width() - w * 0.07f;
        // the whole page's lines (the typed part keeps its words where they end up)
        lineStarts.clear();
        lineEnds.clear();
        for (int start = 0; start < all.length();) {
            // as many words as fit, up to the line's end
            int stop = all.indexOf(LINE_BREAK, start);
            if (stop < 0) stop = all.length();
            int end = start;
            while (end < stop && gameFont.width(all, start, end + 1, k) <= maxW) end++;
            if (end < stop) {
                int sp = all.lastIndexOf(' ', end);
                if (sp > start) end = sp;
            }
            if (end == start) end = Math.min(all.length(), start + 1);
            lineStarts.add(start);
            lineEnds.add(end);
            start = end;
            if (start < all.length() && all.charAt(start) == LINE_BREAK) start++;
            while (start < all.length() && all.charAt(start) == ' ') start++;
        }
        // larger text: the box grows to hold the page (at least the normal box), upwards, in a
        // battle (where it is at the top) downwards
        int n = Math.max(lineEnds.size(), 1);
        float need = h * 0.045f + (n - 1) * line + gameFont.cellH * k + h * 0.02f;
        if (need > box.height()) {
            if (battle) box.bottom = Math.min(h * 0.75f, box.top + need);
            else box.top = Math.max(stripBottom > 0 ? menuTop() : h * 0.30f, box.bottom - need);
        }
        drawPanel(c, box);
        messageTop = box.top;
        gameFont.setColor(Color.WHITE);
        if (name != null) {
            float tw = gameFont.width(name, 0, name.length(), k), pad = h * 0.018f;
            // above the box, at its left (as the HD-2D remakes)
            float tabH = gameFont.cellH * k + pad * 2;
            RectF tab = new RectF(box.left + w * 0.02f, box.top - h * 0.008f - tabH,
                                  box.left + w * 0.02f + tw + pad * 2.5f, box.top - h * 0.008f);
            drawPanel(c, tab);
            messageTop = tab.top;
            gameFont.draw(c, name, 0, name.length(), tab.left + pad * 1.25f, tab.centerY() - gameFont.cellH * k / 2, k);
        }
        float y = box.top + h * 0.045f;
        for (int i = 0; i < lineEnds.size() && y + gameFont.cellH * k < box.bottom - h * 0.01f; i++) {
            int start = lineStarts.get(i), end = Math.min(lineEnds.get(i), target);
            if (start >= target) break;
            float x = centred ? box.centerX() - gameFont.width(all, start, lineEnds.get(i), k) / 2 : left;
            gameFont.draw(c, all, start, end, x, y, k);
            y += line;
        }
        boolean arrowOn = f.length > 1 && f[1].equals("1") && target >= all.length();
        if (arrowOn && (android.os.SystemClock.uptimeMillis() / 400) % 2 == 0) {
            float ax = box.centerX(), ay = box.bottom - h * 0.03f, s = h * 0.012f;
            arrow.reset();
            arrow.moveTo(ax - s, ay - s * 0.6f);
            arrow.lineTo(ax + s, ay - s * 0.6f);
            arrow.lineTo(ax, ay + s * 0.8f);
            arrow.close();
            fill.setShader(null);
            fill.setColor(Color.rgb(242, 240, 236));
            c.drawPath(arrow, fill);
        }
        // Parked 2026-11-05 (docs/REVIEW.md HUD-3): the message in the HD typeface when the
        // game's font is not in memory yet; GameFont falls back to a serif typeface itself
        // (GameFont.java), so the text above always runs. Out of the build, kept for reference.
        // String visible = all.substring(0, target);
        // float size = h * 0.040f;
        // text.setTextSize(size);
        // float y = box.top + h * 0.065f;
        // int start = 0;
        // while (start < visible.length() && y < box.bottom - size * 0.3f) {
        //     int stop = visible.indexOf(LINE_BREAK, start);
        //     if (stop < 0) stop = visible.length();
        //     int n = text.breakText(visible, start, stop, true, maxW, null);
        //     int end = start + n;
        //     if (end < stop) {  // break at a space
        //         int sp = visible.lastIndexOf(' ', end);
        //         if (sp > start) end = sp;
        //     }
        //     c.drawText(visible, start, end, left, y, text);
        //     start = end;
        //     if (start < visible.length() && visible.charAt(start) == LINE_BREAK) start++;
        //     while (start < visible.length() && visible.charAt(start) == ' ') start++;
        //     y += size * 1.5f;
        // }
        // boolean arrowOn = f.length > 1 && f[1].equals("1") && target >= all.length();
        // if (arrowOn && (android.os.SystemClock.uptimeMillis() / 400) % 2 == 0) {
        //     float ax = box.centerX(), ay = box.bottom - h * 0.03f, s = h * 0.012f;
        //     arrow.reset();
        //     arrow.moveTo(ax - s, ay - s * 0.6f);
        //     arrow.lineTo(ax + s, ay - s * 0.6f);
        //     arrow.lineTo(ax, ay + s * 0.8f);
        //     arrow.close();
        //     fill.setShader(null);
        //     fill.setColor(Color.rgb(242, 240, 236));
        //     c.drawPath(arrow, fill);
        // }
    }
}
