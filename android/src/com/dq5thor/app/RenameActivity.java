package com.dq5thor.app;

import android.app.Activity;
import android.graphics.Color;
import android.graphics.drawable.GradientDrawable;
import android.os.Bundle;
import android.text.InputFilter;
import android.text.Spanned;
import android.view.KeyEvent;
import android.view.View;
import android.view.inputmethod.EditorInfo;
import android.widget.EditText;
import android.widget.LinearLayout;
import android.widget.TextView;
import android.widget.Toast;

/**
 * Cheats: a new name for the hero (8 characters at most: letters, digits,
 * spaces and a few marks the game's font has). Written into the hero's
 * character record when the game runs again (MainActivity.nativeRename);
 * the adventure log keeps it once the game saves. B or Cancel goes back.
 */
public class RenameActivity extends Activity {
    private static final String ALLOWED = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 -.'";

    private EditText field;

    @Override
    protected void onCreate(Bundle state) {
        super.onCreate(state);
        LinearLayout list = new LinearLayout(this);
        list.setOrientation(LinearLayout.VERTICAL);
        list.setPadding(60, 24, 60, 16);
        list.setBackgroundColor(Color.rgb(12, 14, 28));
        TextView title = new TextView(this);
        title.setText("Rename the hero");
        title.setTextColor(Color.WHITE);
        title.setTextSize(26);
        title.setPadding(0, 0, 0, 12);
        list.addView(title);
        String now = MainActivity.nativeHeroName();
        TextView info = new TextView(this);
        info.setText(now.isEmpty() ? "Load an adventure log first." : "Now: " + now + "    (8 characters at most)");
        info.setTextColor(Color.rgb(150, 160, 200));
        info.setTextSize(18);
        list.addView(info);
        field = new EditText(this);
        field.setText(now);
        field.setSelection(now.length());
        field.setTextColor(Color.WHITE);
        field.setTextSize(24);
        field.setSingleLine(true);
        field.setImeOptions(EditorInfo.IME_ACTION_DONE | EditorInfo.IME_FLAG_NO_EXTRACT_UI);
        field.setFilters(new InputFilter[] { new InputFilter.LengthFilter(8), new InputFilter() {
            @Override public CharSequence filter(CharSequence src, int start, int end, Spanned dst, int ds, int de) {
                StringBuilder b = new StringBuilder();
                for (int i = start; i < end; i++) if (ALLOWED.indexOf(src.charAt(i)) >= 0) b.append(src.charAt(i));
                return b.length() == end - start ? null : b;
            }
        } });
        GradientDrawable box = new GradientDrawable();
        box.setColor(Color.rgb(24, 28, 52));
        box.setCornerRadius(16);
        box.setStroke(3, Color.rgb(60, 80, 150));
        field.setBackground(box);
        field.setPadding(28, 12, 28, 12);
        field.setEnabled(!now.isEmpty());
        field.setOnEditorActionListener(new TextView.OnEditorActionListener() {
            @Override public boolean onEditorAction(TextView v, int action, KeyEvent e) {
                save();
                return true;
            }
        });
        LinearLayout.LayoutParams lp = new LinearLayout.LayoutParams(LinearLayout.LayoutParams.MATCH_PARENT,
                LinearLayout.LayoutParams.WRAP_CONTENT);
        lp.topMargin = 16;
        list.addView(field, lp);
        LinearLayout buttons = new LinearLayout(this);
        buttons.setOrientation(LinearLayout.HORIZONTAL);
        buttons.addView(button("Save", new View.OnClickListener() {
            @Override public void onClick(View v) { save(); }
        }));
        buttons.addView(button("Cancel", new View.OnClickListener() {
            @Override public void onClick(View v) { finish(); }
        }));
        LinearLayout.LayoutParams bp = new LinearLayout.LayoutParams(LinearLayout.LayoutParams.WRAP_CONTENT,
                LinearLayout.LayoutParams.WRAP_CONTENT);
        bp.topMargin = 20;
        list.addView(buttons, bp);
        setContentView(list);
        field.requestFocus();
    }

    private TextView button(String label, View.OnClickListener click) {
        TextView t = new TextView(this);
        t.setText(label);
        t.setTextColor(Color.WHITE);
        t.setTextSize(20);
        t.setPadding(40, 14, 40, 14);
        GradientDrawable bg = new GradientDrawable();
        bg.setColor(Color.rgb(60, 80, 150));
        bg.setCornerRadius(16);
        t.setBackground(bg);
        t.setOnClickListener(click);
        LinearLayout.LayoutParams lp = new LinearLayout.LayoutParams(LinearLayout.LayoutParams.WRAP_CONTENT,
                LinearLayout.LayoutParams.WRAP_CONTENT);
        lp.rightMargin = 20;
        t.setLayoutParams(lp);
        return t;
    }

    private void save() {
        String name = field.getText().toString().trim();
        if (name.isEmpty() || MainActivity.nativeHeroName().isEmpty()) {
            finish();
            return;
        }
        MainActivity.nativeRename(name);
        Toast.makeText(this, "The hero will be " + name, Toast.LENGTH_SHORT).show();
        finish();
    }

    @Override
    public boolean dispatchKeyEvent(KeyEvent e) {
        if (e.getKeyCode() == KeyEvent.KEYCODE_BUTTON_B) {
            if (e.getAction() == KeyEvent.ACTION_DOWN) finish();
            return true;
        }
        return super.dispatchKeyEvent(e);
    }

    @Override
    protected void onResume() {
        super.onResume();
        MainActivity.hideSystemBars(getWindow());
    }
}
