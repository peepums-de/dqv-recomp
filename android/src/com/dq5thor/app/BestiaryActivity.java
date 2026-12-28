package com.dq5thor.app;

import android.app.Activity;
import android.os.Bundle;
import android.view.KeyEvent;

/**
 * The monster book on its own page, for a single display (with two it shows
 * over the bottom panel, MainActivity.openBestiary, and the game keeps
 * running). The rows come from the game's records (MainActivity.nativeBestiary,
 * read before this opens); D-pad up and down scroll, B goes back to the game.
 */
public class BestiaryActivity extends Activity {
    static final String EXTRA_ROWS = "rows";

    private BookView book;

    @Override
    protected void onCreate(Bundle state) {
        super.onCreate(state);
        book = new BookView(this, getIntent().getStringExtra(EXTRA_ROWS), new Runnable() {
            @Override public void run() { finish(); }
        }, new BookView.Fight() {
            @Override public void run(int entry) {
                MainActivity.nativeFightAgain(entry);
                finish();
            }
        });
        setContentView(book);
    }

    @Override
    protected void onResume() {
        super.onResume();
        MainActivity.hideSystemBars(getWindow());
    }

    @Override
    public boolean onKeyDown(int code, KeyEvent e) {
        switch (code) {
            case KeyEvent.KEYCODE_DPAD_UP:
                book.move(-1);
                return true;
            case KeyEvent.KEYCODE_DPAD_DOWN:
                book.move(1);
                return true;
            case KeyEvent.KEYCODE_DPAD_LEFT:
                book.move(-5);
                return true;
            case KeyEvent.KEYCODE_DPAD_RIGHT:
                book.move(5);
                return true;
            case KeyEvent.KEYCODE_BUTTON_A:
                book.fightSelected();
                return true;
            case KeyEvent.KEYCODE_BUTTON_B:
            case KeyEvent.KEYCODE_BACK:
                finish();
                return true;
            default:
                return super.onKeyDown(code, e);
        }
    }
}
