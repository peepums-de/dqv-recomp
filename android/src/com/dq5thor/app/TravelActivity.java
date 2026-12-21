package com.dq5thor.app;

import android.app.Activity;
import android.graphics.Color;
import android.graphics.drawable.GradientDrawable;
import android.os.Bundle;
import android.view.Gravity;
import android.view.KeyEvent;
import android.view.View;
import android.view.ViewGroup;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.TextView;
import android.widget.Toast;

import java.util.ArrayList;

/**
 * Cheats > Travel: the Zoom spell's destinations (names from the game's own
 * text, MainActivity.nativeTravelList), the places the game has opened to
 * Zoom first. A (or a tap) goes there as Zoom does, once the hero is free in
 * the field; left and right switch between the places opened and all of
 * them; B goes back.
 */
public class TravelActivity extends Activity {
    private static final int SHOWN = 8;

    private final ArrayList<Integer> dests = new ArrayList<>();
    private final ArrayList<String> names = new ArrayList<>();
    private final ArrayList<Boolean> visited = new ArrayList<>();
    private final ArrayList<Integer> shown = new ArrayList<>();  // indices
    private TextView[] rows;
    private TextView mode, empty;
    private boolean all;
    private int selected, top;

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
        LinearLayout list = new LinearLayout(this);
        list.setOrientation(LinearLayout.VERTICAL);
        list.setPadding(60, 20, 60, 12);
        TextView title = new TextView(this);
        title.setText("Travel");
        title.setTextColor(Color.WHITE);
        title.setTextSize(26);
        list.addView(title);
        TextView note = new TextView(this);
        note.setText("Like the Zoom spell. Where the story holds you (a prison, an event), leaving can break the"
                + " story: don't save afterwards if unsure.");
        note.setTextColor(Color.rgb(150, 160, 200));
        note.setTextSize(15);
        note.setPadding(0, 4, 0, 8);
        list.addView(note);
        mode = new TextView(this);
        mode.setTextColor(Color.WHITE);
        mode.setTextSize(20);
        mode.setPadding(28, 8, 28, 8);
        mode.setFocusable(false);  // (no focus outline: the D-pad is handled here)
        mode.setOnClickListener(new View.OnClickListener() {
            @Override public void onClick(View v) { switchMode(); }
        });
        list.addView(mode);
        empty = new TextView(this);
        empty.setTextColor(Color.rgb(150, 160, 200));
        empty.setTextSize(18);
        list.addView(empty);
        rows = new TextView[SHOWN];
        for (int i = 0; i < SHOWN; i++) {
            final int index = i;
            TextView t = new TextView(this);
            t.setTextColor(Color.WHITE);
            t.setTextSize(20);
            t.setPadding(28, 8, 28, 8);
            t.setGravity(Gravity.CENTER_VERTICAL);
            t.setOnClickListener(new View.OnClickListener() {
                @Override public void onClick(View v) {
                    if (top + index < shown.size()) {
                        selected = top + index;
                        go();
                    }
                }
            });
            LinearLayout.LayoutParams lp = new LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT,
                    ViewGroup.LayoutParams.WRAP_CONTENT);
            lp.bottomMargin = 4;
            list.addView(t, lp);
            rows[i] = t;
        }
        TextView hint = new TextView(this);
        hint.setText("Up/Down: choose    Left/Right: opened or all    A: go    B: back");
        hint.setTextColor(Color.rgb(150, 160, 200));
        hint.setTextSize(16);
        hint.setPadding(0, 8, 0, 0);
        list.addView(hint);
        ScrollView scroll = new ScrollView(this);
        scroll.setBackgroundColor(Color.rgb(12, 14, 28));
        scroll.addView(list);
        setContentView(scroll);
        filter();
    }

    @Override
    protected void onResume() {
        super.onResume();
        MainActivity.hideSystemBars(getWindow());
    }

    private void switchMode() {
        all = !all;
        filter();
    }

    private void filter() {
        shown.clear();
        for (int i = 0; i < dests.size(); i++)
            if (all || visited.get(i)) shown.add(i);
        selected = 0;
        top = 0;
        mode.setText("Show  ◀ " + (all ? "All places" : "Places opened to Zoom") + " ▶");
        empty.setText(dests.isEmpty() ? "No places yet: play a moment in a town or on the world map, then come back."
                : "No place is open to Zoom yet: Left/Right shows all.");
        refresh();
    }

    private void refresh() {
        if (selected < top) top = selected;
        if (selected >= top + SHOWN) top = selected - SHOWN + 1;
        empty.setVisibility(shown.isEmpty() ? View.VISIBLE : View.GONE);
        for (int i = 0; i < SHOWN; i++) {
            TextView t = rows[i];
            int k = top + i;
            if (k >= shown.size()) {
                t.setVisibility(View.INVISIBLE);
                continue;
            }
            int n = shown.get(k);
            t.setVisibility(View.VISIBLE);
            t.setText(names.get(n) + (all && !visited.get(n) ? "      (not opened yet)" : ""));
            GradientDrawable bg = new GradientDrawable();
            bg.setColor(k == selected ? Color.rgb(60, 80, 150) : Color.rgb(24, 28, 52));
            bg.setCornerRadius(16);
            t.setBackground(bg);
        }
    }

    private void go() {
        if (selected >= shown.size()) return;
        int n = shown.get(selected);
        MainActivity.nativeTravel(dests.get(n));
        Toast.makeText(this, names.get(n) + ": off once you're free in the field", Toast.LENGTH_SHORT).show();
        finish();
    }

    @Override
    public boolean dispatchKeyEvent(KeyEvent e) {
        int code = e.getKeyCode();
        boolean ours = code == KeyEvent.KEYCODE_DPAD_UP || code == KeyEvent.KEYCODE_DPAD_DOWN
                || code == KeyEvent.KEYCODE_DPAD_LEFT || code == KeyEvent.KEYCODE_DPAD_RIGHT
                || code == KeyEvent.KEYCODE_BUTTON_A || code == KeyEvent.KEYCODE_BUTTON_B
                || code == KeyEvent.KEYCODE_BACK;
        if (!ours) return super.dispatchKeyEvent(e);
        if (e.getAction() != KeyEvent.ACTION_DOWN) return true;
        switch (code) {
            case KeyEvent.KEYCODE_DPAD_UP:
                if (selected > 0) selected--;
                refresh();
                return true;
            case KeyEvent.KEYCODE_DPAD_DOWN:
                if (selected < shown.size() - 1) selected++;
                refresh();
                return true;
            case KeyEvent.KEYCODE_DPAD_LEFT:
            case KeyEvent.KEYCODE_DPAD_RIGHT:
                switchMode();
                return true;
            case KeyEvent.KEYCODE_BUTTON_A:
                go();
                return true;
            default:
                finish();
                return true;
        }
    }
}
