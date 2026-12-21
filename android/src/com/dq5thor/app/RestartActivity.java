package com.dq5thor.app;

import android.app.Activity;
import android.content.Intent;
import android.os.Bundle;
import android.os.Handler;
import android.os.Looper;

/**
 * Starts the game again in a fresh process: the DS's power cycle. The game
 * asks for one where a DS has nothing else to do (after saving, "No" to
 * going on: "Please turn the power off"). Runs in a process of its own
 * (":restart"), so it outlives the game's, which ends right after starting it.
 * Settings > General also comes here to open the setup (SetupActivity) with
 * the game closed: a save imported while the game runs would be written over.
 */
public class RestartActivity extends Activity {
    /** The setup's page to open instead of the game (SetupActivity.EXTRA_PAGE), or none. */
    static final String EXTRA_SETUP_PAGE = "setupPage";

    @Override protected void onCreate(Bundle state) {
        super.onCreate(state);
        final String setupPage = getIntent().getStringExtra(EXTRA_SETUP_PAGE);
        new Handler(Looper.getMainLooper()).postDelayed(new Runnable() {
            @Override public void run() {
                Intent i = setupPage != null
                        ? new Intent(RestartActivity.this, SetupActivity.class).putExtra(SetupActivity.EXTRA_PAGE, setupPage)
                        : new Intent(RestartActivity.this, MainActivity.class);
                i.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK | Intent.FLAG_ACTIVITY_CLEAR_TASK);
                startActivity(i);
                finish();
                overridePendingTransition(0, 0);
                android.os.Process.killProcess(android.os.Process.myPid());
            }
        }, 600);
    }

    /** From the game's process: start this, then end the game's process. */
    static void restart(Activity game) {
        restart(game, null);
    }

    /** The same, opening the setup at setupPage (SetupActivity.PAGE_*) when not null. */
    static void restart(Activity game, String setupPage) {
        Intent i = new Intent(game, RestartActivity.class);
        if (setupPage != null) i.putExtra(EXTRA_SETUP_PAGE, setupPage);
        game.startActivity(i);
        game.overridePendingTransition(0, 0);
        game.finishAffinity();
        android.os.Process.killProcess(android.os.Process.myPid());
    }
}
