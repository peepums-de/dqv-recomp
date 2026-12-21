package com.dq5thor.app;

import android.app.Activity;
import android.graphics.Color;
import android.graphics.drawable.GradientDrawable;
import android.os.Bundle;
import android.text.Editable;
import android.text.TextWatcher;
import android.view.Gravity;
import android.view.KeyEvent;
import android.view.View;
import android.view.ViewGroup;
import android.widget.EditText;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.TextView;
import android.widget.Toast;

import java.util.ArrayList;

/**
 * Cheats: every item of the game (names read from the game itself, never
 * shipped), searchable, with a count. A (or a tap) puts the chosen item in
 * the bag once the hero is free in the field (MainActivity.nativeGiveItem);
 * left and right change the count, B goes back.
 */
public class GiveItemActivity extends Activity {
    private static final int SHOWN = 9;  // rows on screen at once
    private static final int[] COUNTS = { 1, 5, 10, 25, 50, 99 };

    private final ArrayList<int[]> all = new ArrayList<>();      // {number}
    private final ArrayList<String> names = new ArrayList<>();
    private final ArrayList<Integer> shown = new ArrayList<>();  // indices into all
    private TextView[] rows;
    private TextView countView, empty;
    private EditText search;
    private int selected, top, count;

    @Override
    protected void onCreate(Bundle state) {
        super.onCreate(state);
        for (String line : MainActivity.nativeItems().split("\n")) {
            String[] f = line.split("\t", -1);
            if (f.length < 2 || f[1].trim().isEmpty()) continue;
            try {
                all.add(new int[] { Integer.parseInt(f[0]) });
                names.add(DqStyle.title(f[1].replace(";", "").trim()));  // ";": the game's optional line break
            } catch (NumberFormatException e) {
                // not an item line
            }
        }
        LinearLayout list = new LinearLayout(this);
        list.setOrientation(LinearLayout.VERTICAL);
        list.setPadding(60, 20, 60, 12);
        TextView title = new TextView(this);
        title.setText("Give items");
        title.setTextColor(Color.WHITE);
        title.setTextSize(26);
        list.addView(title);
        LinearLayout bar = new LinearLayout(this);
        bar.setOrientation(LinearLayout.HORIZONTAL);
        bar.setPadding(0, 8, 0, 8);
        search = new EditText(this);
        search.setHint("Search (tap to type)");
        search.setTextColor(Color.WHITE);
        search.setHintTextColor(Color.rgb(120, 130, 170));
        search.setTextSize(20);
        search.setSingleLine(true);
        GradientDrawable box = new GradientDrawable();
        box.setColor(Color.rgb(24, 28, 52));
        box.setCornerRadius(16);
        box.setStroke(3, Color.rgb(60, 80, 150));
        search.setBackground(box);
        search.setPadding(28, 12, 28, 12);
        search.setFocusable(true);
        search.setFocusableInTouchMode(true);
        search.addTextChangedListener(new TextWatcher() {
            @Override public void beforeTextChanged(CharSequence s, int a, int b, int c) {}
            @Override public void onTextChanged(CharSequence s, int a, int b, int c) {}
            @Override public void afterTextChanged(Editable s) { filter(); }
        });
        bar.addView(search, new LinearLayout.LayoutParams(0, ViewGroup.LayoutParams.WRAP_CONTENT, 1));
        countView = new TextView(this);
        countView.setTextColor(Color.WHITE);
        countView.setTextSize(20);
        countView.setPadding(28, 10, 28, 10);
        countView.setOnClickListener(new View.OnClickListener() {
            @Override public void onClick(View v) { changeCount(1); }
        });
        bar.addView(countView);
        list.addView(bar);
        empty = new TextView(this);
        empty.setTextColor(Color.rgb(150, 160, 200));
        empty.setTextSize(18);
        empty.setText(all.isEmpty() ? "The item names are still being read: play a moment, then come back."
                : "No item matches.");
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
                        give();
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
        hint.setText("Up/Down: choose    Left/Right: count    A: give    B: back");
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

    private void filter() {
        String q = search.getText().toString().trim().toLowerCase();
        shown.clear();
        for (int i = 0; i < all.size(); i++)
            if (q.isEmpty() || names.get(i).toLowerCase().contains(q)) shown.add(i);
        selected = 0;
        top = 0;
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
            t.setVisibility(View.VISIBLE);
            t.setText(names.get(shown.get(k)));
            GradientDrawable bg = new GradientDrawable();
            bg.setColor(k == selected ? Color.rgb(60, 80, 150) : Color.rgb(24, 28, 52));
            bg.setCornerRadius(16);
            t.setBackground(bg);
        }
        countView.setText("Count  ◀ " + COUNTS[count] + " ▶");
    }

    private void changeCount(int step) {
        count = (count + step + COUNTS.length) % COUNTS.length;
        refresh();
    }

    private void give() {
        if (selected >= shown.size()) return;
        int i = shown.get(selected);
        MainActivity.nativeGiveItem(all.get(i)[0], COUNTS[count]);
        Toast.makeText(this, names.get(i) + (COUNTS[count] > 1 ? " x" + COUNTS[count] : "")
                + ": into the bag once you're free in the field", Toast.LENGTH_SHORT).show();
        refresh();
    }

    @Override
    public boolean dispatchKeyEvent(KeyEvent e) {
        int code = e.getKeyCode();
        boolean ours = code == KeyEvent.KEYCODE_DPAD_UP || code == KeyEvent.KEYCODE_DPAD_DOWN
                || code == KeyEvent.KEYCODE_DPAD_LEFT || code == KeyEvent.KEYCODE_DPAD_RIGHT
                || code == KeyEvent.KEYCODE_BUTTON_A || code == KeyEvent.KEYCODE_BUTTON_B;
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
                changeCount(-1);
                return true;
            case KeyEvent.KEYCODE_DPAD_RIGHT:
                changeCount(1);
                return true;
            case KeyEvent.KEYCODE_BUTTON_A:
                give();
                return true;
            default:
                finish();
                return true;
        }
    }
}
