package com.dq5thor.app;

import android.app.Activity;
import android.graphics.Color;
import android.graphics.drawable.GradientDrawable;
import android.os.Bundle;
import android.os.Handler;
import android.text.InputType;
import android.view.KeyEvent;
import android.view.View;
import android.view.inputmethod.EditorInfo;
import android.widget.EditText;
import android.widget.LinearLayout;
import android.widget.TextView;

/**
 * Settings > RetroAchievements: log in with a retroachievements.org account
 * (casual mode). The password goes to RetroAchievements once; only the login
 * token it gives back is kept (Achievements.remember). The state and the
 * game's progress shown as they come. B goes back.
 */
public class RetroAchievementsActivity extends Activity {
    private EditText user, password;
    private TextView state, game;
    private LinearLayout loginRow, logoutRow;
    private final Handler handler = new Handler();
    private final Runnable poll = new Runnable() {
        @Override public void run() {
            refresh();
            handler.postDelayed(this, 500);
        }
    };

    @Override
    protected void onCreate(Bundle saved) {
        super.onCreate(saved);
        LinearLayout list = new LinearLayout(this);
        list.setOrientation(LinearLayout.VERTICAL);
        list.setPadding(60, 24, 60, 16);
        list.setBackgroundColor(Color.rgb(12, 14, 28));
        TextView title = new TextView(this);
        title.setText("RetroAchievements");
        title.setTextColor(Color.WHITE);
        title.setTextSize(26);
        title.setPadding(0, 0, 0, 8);
        list.addView(title);
        TextView info = new TextView(this);
        info.setText("Casual mode, with your retroachievements.org account. Your password is sent to "
                + "RetroAchievements once; this app keeps only the login token it gets back.");
        info.setTextColor(Color.rgb(150, 160, 200));
        info.setTextSize(16);
        list.addView(info);
        state = label(20, Color.WHITE);
        list.addView(state);
        game = label(18, Color.rgb(230, 200, 120));
        list.addView(game);

        loginRow = new LinearLayout(this);
        loginRow.setOrientation(LinearLayout.HORIZONTAL);
        user = field("User name", false);
        user.setText(Achievements.savedUser(this));
        password = field("Password", true);
        password.setOnEditorActionListener(new TextView.OnEditorActionListener() {
            @Override public boolean onEditorAction(TextView v, int action, KeyEvent e) {
                login();
                return true;
            }
        });
        LinearLayout.LayoutParams fp = new LinearLayout.LayoutParams(0, LinearLayout.LayoutParams.WRAP_CONTENT, 1);
        fp.rightMargin = 20;
        loginRow.addView(user, fp);
        loginRow.addView(password, new LinearLayout.LayoutParams(fp));
        loginRow.addView(button("Log in", new View.OnClickListener() {
            @Override public void onClick(View v) { login(); }
        }));
        logoutRow = new LinearLayout(this);
        logoutRow.setOrientation(LinearLayout.HORIZONTAL);
        logoutRow.addView(button("Log out", new View.OnClickListener() {
            @Override public void onClick(View v) {
                Achievements.forget(RetroAchievementsActivity.this);
                refresh();
            }
        }));
        LinearLayout.LayoutParams rp = new LinearLayout.LayoutParams(LinearLayout.LayoutParams.MATCH_PARENT,
                LinearLayout.LayoutParams.WRAP_CONTENT);
        rp.topMargin = 20;
        list.addView(loginRow, rp);
        list.addView(logoutRow, new LinearLayout.LayoutParams(rp));
        setContentView(list);
        refresh();
    }

    private TextView label(int size, int color) {
        TextView t = new TextView(this);
        t.setTextColor(color);
        t.setTextSize(size);
        t.setPadding(0, 14, 0, 0);
        return t;
    }

    private EditText field(String hint, boolean secret) {
        EditText f = new EditText(this);
        f.setHint(hint);
        f.setHintTextColor(Color.rgb(110, 120, 160));
        f.setTextColor(Color.WHITE);
        f.setTextSize(20);
        f.setSingleLine(true);
        f.setInputType(secret ? InputType.TYPE_CLASS_TEXT | InputType.TYPE_TEXT_VARIATION_PASSWORD
                : InputType.TYPE_CLASS_TEXT | InputType.TYPE_TEXT_FLAG_NO_SUGGESTIONS);
        f.setImeOptions((secret ? EditorInfo.IME_ACTION_DONE : EditorInfo.IME_ACTION_NEXT)
                | EditorInfo.IME_FLAG_NO_EXTRACT_UI);
        GradientDrawable box = new GradientDrawable();
        box.setColor(Color.rgb(24, 28, 52));
        box.setCornerRadius(16);
        box.setStroke(3, Color.rgb(60, 80, 150));
        f.setBackground(box);
        f.setPadding(28, 12, 28, 12);
        return f;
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
        return t;
    }

    private void login() {
        String u = user.getText().toString().trim(), p = password.getText().toString();
        if (u.isEmpty() || p.isEmpty()) return;
        MainActivity.nativeRaLogin(u, p);
        password.setText("");
        refresh();
    }

    /** The state from achievements.cpp; a new login's token kept. */
    private void refresh() {
        String[] s = Achievements.status();
        int st = Integer.parseInt(s[0]);
        if (st == 2) {
            state.setText("Logged in as " + s[1] + "    " + s[3]);
            if (!s[2].isEmpty()) Achievements.remember(this, s[1], s[2]);
        } else if (st == 1) {
            state.setText(s[3]);
        } else if (st == 3) {
            state.setText("Login failed: " + s[3]);
        } else {
            state.setText("Not logged in");
        }
        game.setText(st == 2 ? s[4] : "");
        loginRow.setVisibility(st == 2 || st == 1 ? View.GONE : View.VISIBLE);
        logoutRow.setVisibility(st == 2 ? View.VISIBLE : View.GONE);
    }

    @Override
    protected void onResume() {
        super.onResume();
        MainActivity.hideSystemBars(getWindow());
        handler.post(poll);
    }

    @Override
    protected void onPause() {
        handler.removeCallbacks(poll);
        super.onPause();
    }

    @Override
    public boolean dispatchKeyEvent(KeyEvent e) {
        if (e.getKeyCode() == KeyEvent.KEYCODE_BUTTON_B) {
            if (e.getAction() == KeyEvent.ACTION_DOWN) finish();
            return true;
        }
        return super.dispatchKeyEvent(e);
    }
}
