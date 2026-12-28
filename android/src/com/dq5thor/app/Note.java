package com.dq5thor.app;

import android.content.Context;
import android.graphics.Canvas;
import android.graphics.RectF;
import android.view.Gravity;
import android.view.View;
import android.view.WindowManager;
import android.widget.Toast;

import java.util.ArrayList;

/** A short note at the bottom, in the game's look: its window and its font (the PC's notes, screens.cpp). */
final class Note {
    private Note() {}

    static void show(Context c, String text) { show(c, text, false); }

    static void show(Context c, String text, boolean longer) {
        android.graphics.Point size = new android.graphics.Point();
        ((WindowManager) c.getSystemService(Context.WINDOW_SERVICE)).getDefaultDisplay().getRealSize(size);
        float k = Math.max(1, (float) Math.floor(Math.min(size.x / 400f, size.y / 300f)));
        Toast t = new Toast(c.getApplicationContext());
        t.setView(new Window(c.getApplicationContext(), text, k, size.x - 16 * k));
        t.setGravity(Gravity.BOTTOM | Gravity.CENTER_HORIZONTAL, 0, Math.round(44 * k));
        t.setDuration(longer ? Toast.LENGTH_LONG : Toast.LENGTH_SHORT);
        t.show();
    }

    private static final class Window extends View {
        private final GameFont font = GameFont.shared;
        private final ArrayList<String> lines = new ArrayList<>();
        private final float k;
        private final int lh, w, h;

        Window(Context c, String text, float k, float maxW) {
            super(c);
            this.k = k;
            lh = font.cellH + 4;
            float inner = maxW - 28 * k, wide = 0;
            String line = "";
            for (String word : text.split(" ")) {
                String next = line.isEmpty() ? word : line + " " + word;
                if (!line.isEmpty() && font.width(next, k) > inner) {
                    lines.add(line);
                    line = word;
                } else {
                    line = next;
                }
            }
            lines.add(line);
            for (String l : lines) wide = Math.max(wide, font.width(l, k));
            w = (int) (Math.ceil(wide / k) + 28);  // (whole DS pixels: the window's frame)
            h = lines.size() * lh + 10;
        }

        @Override protected void onMeasure(int ws, int hs) { setMeasuredDimension((int) (w * k), (int) (h * k)); }

        @Override protected void onDraw(Canvas c) {
            DqStyle.window(c, new RectF(0, 0, w * k, h * k), k, DqStyle.FILL);
            font.setColor(DqStyle.TEXT);
            for (int i = 0; i < lines.size(); i++) font.draw(c, lines.get(i), 14 * k, (6 + i * lh) * k, k);
        }
    }
}
