package com.dq5thor.app;

import android.graphics.RectF;
import android.os.Bundle;

import java.util.ArrayList;

/**
 * Cheats > Travel: the Zoom spell's destinations (names from the game's own
 * text, MainActivity.nativeTravelList), the places the game has opened to
 * Zoom first. A (or a tap) goes there as Zoom does, once the hero is free in
 * the field, a place not opened yet only after asking again; left and right
 * switch between the places opened and all of them; B goes back.
 */
public class TravelActivity extends GamePage {
    private final ArrayList<Integer> dests = new ArrayList<>();
    private final ArrayList<String> names = new ArrayList<>();
    private final ArrayList<Boolean> visited = new ArrayList<>();
    private final ArrayList<Integer> shown = new ArrayList<>();  // indices
    private final ArrayList<String> rowNames = new ArrayList<>(), rowNotes = new ArrayList<>();
    private RectF mode = new RectF();
    private boolean all;
    private int asked = -1;  // the unopened place to be confirmed

    @Override
    protected void onCreate(Bundle state) {
        super.onCreate(state);
        for (String line : MainActivity.nativeTravelList().split("\n")) {
            String[] f = line.split("\t", -1);
            if (f.length < 3) continue;
            try {
                dests.add(Integer.parseInt(f[0]));
                String n = f[1].replace(";", "").trim();
                names.add(n.isEmpty() ? "Place " + f[0] : DqStyle.title(n));
                visited.add(f[2].equals("1"));
            } catch (NumberFormatException e) {
                // not a place line
            }
        }
        all = !visited.contains(Boolean.TRUE);
        filter();
    }

    private void filter() {
        shown.clear();
        rowNames.clear();
        rowNotes.clear();
        for (int i = 0; i < dests.size(); i++) {
            if (!all && !visited.get(i)) continue;
            shown.add(i);
            rowNames.add(names.get(i));
            rowNotes.add(visited.get(i) ? null : "not opened yet");
        }
        selected = first = 0;
        asked = -1;
    }

    @Override
    void paint() {
        page("Travel", "Up/Down: choose   Left/Right: opened or all   A: go   B: back", 9999);
        int lines = wrap("Like the Zoom spell. Where the story holds you (a prison, an event), leaving can break "
                + "the story: don't save afterwards if unsure.", x + 8, y, rw - 16, DqStyle.DIM);
        y += lines * lh + 4;
        rh -= lines * lh + 4;
        String m = all ? "All places" : "Places opened to Zoom";
        float show = width("Show  "), mw = (float) Math.ceil(show + width(m)) + 40, my = y + 6 + font.cellH / 2f;
        mode = window(x + 2, y, mw, lh + 10, FIELD_FILL);
        say("Show", x + 12, y + 6, DqStyle.DIM);
        arrow(x + 12 + show, my, false, DqStyle.GOLD);
        say(m, x + 20 + show, y + 6, DqStyle.TEXT);
        arrow(x + mw - 8, my, true, DqStyle.GOLD);
        y += lh + 16;
        rh -= lh + 16;
        if (shown.isEmpty())
            say(dests.isEmpty() ? "No places yet: play a moment in a town or on the world map, then come back."
                    : "No place is open to Zoom yet: Left/Right shows all.", x + 14, y + 2, DqStyle.DIM);
        drawRows(rowNames, rowNotes);
    }

    private void go() {
        if (selected >= shown.size()) return;
        int n = shown.get(selected);
        if (!visited.get(n) && asked != n) {  // the story has not opened it: asked first
            asked = n;
            Note.show(this, names.get(n) + " is not opened yet: the story may break. A again: go anyway", true);
            return;
        }
        MainActivity.nativeTravel(dests.get(n));
        Note.show(this, names.get(n) + ": off once you're free in the field");
        finish();
    }

    @Override
    void nav(int what) {
        switch (what) {
            case UP: moveRow(-1, shown.size()); asked = -1; break;
            case DOWN: moveRow(1, shown.size()); asked = -1; break;
            case LEFT:
            case RIGHT: all = !all; filter(); break;
            case ACCEPT: go(); break;
            case BACK: finish(); break;
        }
    }

    @Override
    void tap(float px, float py) {
        if (mode.contains(px, py)) nav(RIGHT);
        int i = rowAt(px, py);
        if (i < 0) return;
        selected = i;
        go();
    }
}
