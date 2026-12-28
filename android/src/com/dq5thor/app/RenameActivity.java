package com.dq5thor.app;

import android.graphics.RectF;
import android.os.Bundle;
import android.text.InputFilter;
import android.text.Spanned;
import android.widget.EditText;

/**
 * Cheats: a new name for the hero (8 characters at most: letters, digits,
 * spaces and a few marks the game's font has). Written into the hero's
 * character record when the game runs again (MainActivity.nativeRename);
 * the adventure log keeps it once the game saves. B or Cancel goes back.
 */
public class RenameActivity extends GamePage {
    private static final String ALLOWED = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 -.'";

    private EditText field;
    private String now;
    private RectF box = new RectF(), save = new RectF(), cancel = new RectF();

    @Override
    protected void onCreate(Bundle state) {
        super.onCreate(state);
        now = MainActivity.nativeHeroName();
        field = field(8, false, true, null, new Runnable() { @Override public void run() { save(); } });
        field.setFilters(new InputFilter[] { new InputFilter.LengthFilter(8), new InputFilter() {
            @Override public CharSequence filter(CharSequence src, int start, int end, Spanned dst, int ds, int de) {
                StringBuilder b = new StringBuilder();
                for (int i = start; i < end; i++) if (ALLOWED.indexOf(src.charAt(i)) >= 0) b.append(src.charAt(i));
                return b.length() == end - start ? null : b;
            }
        } });
        field.setText(now);
        field.setSelection(field.length());
        field.setEnabled(!now.isEmpty());
        field.requestFocus();
    }

    @Override
    void paint() {
        page("Rename the hero", now.isEmpty() ? "B: back" : "X: type the name   A: save   B: cancel", 3 * lh + 42);
        say(now.isEmpty() ? "Load an adventure log first." : "Now: " + now + "   (8 characters at most)", x + 8, y,
                DqStyle.DIM);
        y += lh + 6;
        box = drawField(x + 2, y, Math.min(rw - 4, 200), field.getText().toString(), "", !now.isEmpty(), false);
        y += lh + 18;
        save = drawButton("Save", x + 2, y, false);
        cancel = drawButton("Cancel", x + 2 + buttonWidth("Save") + 8, y, false);
    }

    private void save() {
        String name = field.getText().toString().trim();
        if (!name.isEmpty() && !MainActivity.nativeHeroName().isEmpty()) {
            MainActivity.nativeRename(name);
            Note.show(this, "The hero will be " + name);
        }
        finish();
    }

    @Override
    void nav(int what) {
        if (what == TYPE && !now.isEmpty()) type(field);
        if (what == ACCEPT) save();
        if (what == BACK) finish();
    }

    @Override
    void tap(float px, float py) {
        if (box.contains(px, py) && !now.isEmpty()) type(field);
        if (save.contains(px, py)) save();
        if (cancel.contains(px, py)) finish();
    }
}
