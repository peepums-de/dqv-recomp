package com.dq5thor.app;

import android.graphics.RectF;
import android.os.Bundle;
import android.widget.EditText;

import java.util.ArrayList;

/**
 * Cheats: every item of the game (names read from the game itself, never
 * shipped), searchable, with a count. A (or a tap) puts the chosen item in
 * the bag once the hero is free in the field (MainActivity.nativeGiveItem);
 * left and right change the count, X (or a tap on the field) types a search,
 * B goes back.
 */
public class GiveItemActivity extends GamePage {
    private static final int[] COUNTS = { 1, 5, 10, 25, 50, 99 };

    private final ArrayList<Integer> all = new ArrayList<>();    // the items' numbers
    private final ArrayList<String> names = new ArrayList<>();
    private final ArrayList<Integer> shown = new ArrayList<>();  // indices into all
    private final ArrayList<String> rowNames = new ArrayList<>();
    private RectF searchBox = new RectF(), countBox = new RectF();
    private EditText search;
    private int count;

    @Override
    protected void onCreate(Bundle state) {
        super.onCreate(state);
        for (String line : MainActivity.nativeItems().split("\n")) {
            String[] f = line.split("\t", -1);
            if (f.length < 2 || f[1].trim().isEmpty()) continue;
            try {
                all.add(Integer.parseInt(f[0]));
                names.add(DqStyle.title(f[1].replace(";", "").trim()));  // ";": the game's optional line break
            } catch (NumberFormatException e) {
                // not an item line
            }
        }
        search = field(24, false, true, new Runnable() { @Override public void run() { filter(); } },
                new Runnable() { @Override public void run() { hideKeyboard(); } });
        filter();
    }

    private void filter() {
        String q = search.getText().toString().trim().toLowerCase();
        shown.clear();
        rowNames.clear();
        for (int i = 0; i < all.size(); i++)
            if (q.isEmpty() || names.get(i).toLowerCase().contains(q)) {
                shown.add(i);
                rowNames.add(names.get(i));
            }
        selected = first = 0;
    }

    @Override
    void paint() {
        page("Give items", "Up/Down: choose   Left/Right: how many   X: search   A: give   B: back", 9999);
        String cnt = "How many  " + COUNTS[count];
        float cw = (float) Math.ceil(width(cnt)) + 34;
        searchBox = drawField(x + 2, y, rw - cw - 8, search.getText().toString(), "Search: X or a tap to type", true, false);
        countBox = window(x + rw - cw, y, cw, lh + 10, FIELD_FILL);
        say(cnt, x + rw - cw + 10, y + 6, DqStyle.TEXT);
        arrow(x + rw - 12, y + 6 + font.cellH / 2f, true, DqStyle.DIM);
        y += lh + 16;
        rh -= lh + 16;
        if (shown.isEmpty())
            say(all.isEmpty() ? "The item names are still being read: play a moment, then come back." : "No item matches.",
                    x + 14, y + 2, DqStyle.DIM);
        drawRows(rowNames, null);
    }

    private void give() {
        if (selected >= shown.size()) return;
        int i = shown.get(selected);
        MainActivity.nativeGiveItem(all.get(i), COUNTS[count]);
        Note.show(this, names.get(i) + (COUNTS[count] > 1 ? " x" + COUNTS[count] : "")
                + ": into the bag once you're free in the field");
    }

    @Override
    void nav(int what) {
        switch (what) {
            case UP: moveRow(-1, shown.size()); break;
            case DOWN: moveRow(1, shown.size()); break;
            case LEFT: count = (count + COUNTS.length - 1) % COUNTS.length; break;
            case RIGHT: count = (count + 1) % COUNTS.length; break;
            case TYPE: type(search); break;
            case ACCEPT: give(); break;
            case BACK: finish(); break;
        }
    }

    @Override
    void tap(float px, float py) {
        if (searchBox.contains(px, py)) type(search);
        if (countBox.contains(px, py)) nav(RIGHT);
        int i = rowAt(px, py);
        if (i < 0) return;
        selected = i;
        give();
    }
}
