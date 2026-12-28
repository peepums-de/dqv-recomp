package com.dq5thor.app;

import android.graphics.RectF;
import android.os.Bundle;
import android.os.Handler;
import android.widget.EditText;

/**
 * Settings > RetroAchievements: log in with a retroachievements.org account
 * (casual mode). The password goes to RetroAchievements once; only the login
 * token it gives back is kept (Achievements.remember). The state and the
 * game's progress shown as they come. B goes back.
 */
public class RetroAchievementsActivity extends GamePage {
    private EditText user, password;
    private RectF userBox = new RectF(), passBox = new RectF(), button = new RectF();
    private int focus;  // 0 user name, 1 password, 2 the button
    private int state;
    private final Handler handler = new Handler();
    private final Runnable poll = new Runnable() {
        @Override public void run() {
            redraw();
            handler.postDelayed(this, 500);
        }
    };

    @Override
    protected void onCreate(Bundle saved) {
        super.onCreate(saved);
        user = field(64, false, false, null, new Runnable() { @Override public void run() {
            focus = 1;
            type(password);
        } });
        password = field(128, true, true, null, new Runnable() { @Override public void run() { login(); } });
        user.setText(Achievements.savedUser(this));
        focus = user.length() == 0 ? 0 : 1;
    }

    @Override
    void paint() {
        String[] s = Achievements.status();
        state = Integer.parseInt(s[0]);
        if (state == 2 && !s[2].isEmpty()) Achievements.remember(this, s[1], s[2]);  // (a new login's token kept)
        page("RetroAchievements", state == 2 ? "A: log out   B: back" : state == 1 ? "B: back"
                : "Up/Down: choose   A: " + (focus == 2 ? "log in" : "type") + "   B: back", 6 * lh + 38);
        int lines = wrap("Casual mode, with your retroachievements.org account. Your password is sent to "
                + "RetroAchievements once; only the login token it gives back is kept.", x + 8, y, rw - 16, DqStyle.DIM);
        y += lines * lh + 8;
        String line = state == 2 ? "Logged in as " + s[1] + "   " + s[3] : state == 1 ? s[3]
                : state == 3 ? "Login failed: " + s[3] : "Not logged in";
        fit(line, x + 8, y, x + rw - 8, state == 3 ? DqStyle.RED : DqStyle.TEXT);
        y += lh + 6;
        userBox = passBox = button = new RectF();
        if (state == 2) {
            y += wrap(s[4], x + 8, y, rw - 16, DqStyle.GOLD) * lh + 8;
            button = drawButton("Log out", x + 2, y, true);
        } else if (state != 1) {
            float fw = (float) Math.floor(Math.min(180, (rw - 90) / 2));
            userBox = drawField(x + 2, y, fw, user.getText().toString(), "User name", focus == 0, false);
            passBox = drawField(x + 2 + fw + 8, y, fw, password.getText().toString(), "Password", focus == 1, true);
            button = drawButton("Log in", x + 2 + 2 * (fw + 8), y, focus == 2);
        }
    }

    private void login() {
        String u = user.getText().toString().trim(), p = password.getText().toString();
        if (u.isEmpty() || p.isEmpty()) return;
        MainActivity.nativeRaLogin(u, p);
        password.setText("");
        hideKeyboard();
    }

    /** The keyboard types into the field that is lit. */
    private void follow() {
        if (focus == 2) hideKeyboard();
        else (focus == 0 ? user : password).requestFocus();
    }

    @Override
    void nav(int what) {
        switch (what) {
            case UP: focus = (focus + 2) % 3; follow(); break;
            case DOWN: focus = (focus + 1) % 3; follow(); break;
            case ACCEPT:
                if (state == 2) Achievements.forget(this);
                else if (state != 1 && focus == 2) login();
                else if (state != 1) type(focus == 0 ? user : password);
                break;
            case BACK: finish(); break;
        }
    }

    @Override
    void tap(float px, float py) {
        if (userBox.contains(px, py)) {
            focus = 0;
            type(user);
        } else if (passBox.contains(px, py)) {
            focus = 1;
            type(password);
        } else if (button.contains(px, py)) {
            if (state == 2) Achievements.forget(this);
            else login();
        }
    }

    @Override
    protected void onResume() {
        super.onResume();
        handler.post(poll);
    }

    @Override
    protected void onPause() {
        handler.removeCallbacks(poll);
        super.onPause();
    }
}
