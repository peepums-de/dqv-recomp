package com.dq5thor.app;

import android.app.Activity;
import android.content.Context;
import android.graphics.Canvas;
import android.graphics.Paint;
import android.graphics.RectF;
import android.os.Bundle;
import android.text.Editable;
import android.text.InputType;
import android.text.TextWatcher;
import android.view.KeyEvent;
import android.view.MotionEvent;
import android.view.View;
import android.view.ViewGroup;
import android.view.inputmethod.EditorInfo;
import android.view.inputmethod.InputMethodManager;
import android.widget.EditText;
import android.widget.FrameLayout;
import android.widget.TextView;

import java.util.ArrayList;

/**
 * A page of the Settings in the game's look (as SettingsActivity's and the
 * PC's, pc/host/screens.cpp): the paused game behind dimmed, the title in a
 * small window top left, the page's window under it, the keys in a window
 * along the bottom. Sizes in DS pixels, k view pixels each. Text is typed
 * with Android's keyboard into a field that does not show (type()); the
 * page draws it in the game's font.
 */
abstract class GamePage extends Activity {
    static final int UP = 0, DOWN = 1, LEFT = 2, RIGHT = 3, ACCEPT = 4, BACK = 5, TYPE = 6;
    static final int FIELD_FILL = 0xff101830, SEL_FILL = 0xff202848;

    /** Draws the page (page() first, then the rest inside x, y, rw, rh). */
    abstract void paint();
    abstract void nav(int what);
    /** A tap at view pixels. */
    abstract void tap(float x, float y);

    private View view;
    private FrameLayout root;
    private Canvas canvas;
    final GameFont font = GameFont.shared;
    private final Paint p = new Paint();
    private float k = 3, ox, oy;
    int W, H, lh;
    float x, y, rw, rh;  // the page's window's inside

    @Override
    protected void onCreate(Bundle state) {
        super.onCreate(state);
        view = new View(this) {
            @Override protected void onDraw(Canvas c) {
                canvas = c;
                float w = getWidth(), h = getHeight();
                k = Math.max(1, (float) Math.floor(Math.min(w / 400f, h / 300f)));
                W = (int) (w / k);
                H = (int) (h / k);
                ox = (w - W * k) / 2;
                oy = (h - H * k) / 2;
                lh = font.cellH + 4;
                c.drawColor(0xaa000000);
                paint();
            }
            @Override public boolean onTouchEvent(MotionEvent e) {
                if (e.getActionMasked() == MotionEvent.ACTION_UP) {
                    tap(e.getX(), e.getY());
                    invalidate();
                }
                return true;
            }
        };
        root = new FrameLayout(this);
        root.addView(view, new FrameLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT,
                ViewGroup.LayoutParams.MATCH_PARENT));
        setContentView(root);
        // the page has the focus, not a text field: Android would take the first D-pad press to give it one
        view.setFocusable(true);
        view.setFocusableInTouchMode(true);
        view.requestFocus();
    }

    @Override
    protected void onResume() {
        super.onResume();
        MainActivity.hideSystemBars(getWindow());
        redraw();
    }

    void redraw() { view.invalidate(); }

    @Override
    public boolean dispatchKeyEvent(KeyEvent e) {
        int what;
        switch (e.getKeyCode()) {
            case KeyEvent.KEYCODE_DPAD_UP: what = UP; break;
            case KeyEvent.KEYCODE_DPAD_DOWN: what = DOWN; break;
            case KeyEvent.KEYCODE_DPAD_LEFT: what = LEFT; break;
            case KeyEvent.KEYCODE_DPAD_RIGHT: what = RIGHT; break;
            case KeyEvent.KEYCODE_BUTTON_A:
            case KeyEvent.KEYCODE_DPAD_CENTER: what = ACCEPT; break;
            case KeyEvent.KEYCODE_BUTTON_X: what = TYPE; break;
            case KeyEvent.KEYCODE_BUTTON_B:
            case KeyEvent.KEYCODE_BACK: what = BACK; break;
            default: return super.dispatchKeyEvent(e);
        }
        // (held: only the moves repeat)
        if (e.getAction() == KeyEvent.ACTION_DOWN && (what < ACCEPT || e.getRepeatCount() == 0)) {
            nav(what);
            redraw();
        }
        return true;
    }

    // ---- typing

    /** A field for the keyboard, not shown; `typed` runs at each change, `done` at the keyboard's action key. */
    EditText field(int max, boolean secret, boolean last, final Runnable typed, final Runnable done) {
        final EditText f = new EditText(this);
        f.setSingleLine(true);
        f.setInputType(secret ? InputType.TYPE_CLASS_TEXT | InputType.TYPE_TEXT_VARIATION_PASSWORD
                : InputType.TYPE_CLASS_TEXT | InputType.TYPE_TEXT_FLAG_NO_SUGGESTIONS);
        f.setImeOptions((last ? EditorInfo.IME_ACTION_DONE : EditorInfo.IME_ACTION_NEXT) | EditorInfo.IME_FLAG_NO_EXTRACT_UI);
        f.setFilters(new android.text.InputFilter[] { new android.text.InputFilter.LengthFilter(max) });
        f.setAlpha(0);
        f.setBackground(null);
        f.setPadding(0, 0, 0, 0);
        f.addTextChangedListener(new TextWatcher() {
            @Override public void beforeTextChanged(CharSequence s, int a, int b, int c) {}
            @Override public void onTextChanged(CharSequence s, int a, int b, int c) {}
            @Override public void afterTextChanged(Editable s) {
                if (typed != null) typed.run();
                redraw();
            }
        });
        f.setOnEditorActionListener(new TextView.OnEditorActionListener() {
            @Override public boolean onEditorAction(TextView v, int action, KeyEvent e) {
                if (e != null && e.getAction() != KeyEvent.ACTION_DOWN) return true;
                if (done != null) done.run();
                redraw();
                return true;
            }
        });
        root.addView(f, 0, new FrameLayout.LayoutParams(1, 1));  // (under the page's view)
        return f;
    }

    /** The keyboard for this field. */
    void type(EditText f) {
        f.requestFocus();
        f.setSelection(f.length());
        InputMethodManager im = (InputMethodManager) getSystemService(Context.INPUT_METHOD_SERVICE);
        im.showSoftInput(f, 0);
    }

    void hideKeyboard() {
        InputMethodManager im = (InputMethodManager) getSystemService(Context.INPUT_METHOD_SERVICE);
        im.hideSoftInputFromWindow(root.getWindowToken(), 0);
    }

    // ---- drawing

    float X(float v) { return ox + v * k; }
    float Y(float v) { return oy + v * k; }
    RectF R(float rx, float ry, float w, float h) { return new RectF(X(rx), Y(ry), X(rx + w), Y(ry + h)); }

    RectF window(float rx, float ry, float w, float h, int fill) {
        RectF r = R(rx, ry, w, h);
        DqStyle.window(canvas, r, k, fill);
        return r;
    }

    float width(String s) { return font.width(s, k) / k; }

    void say(String s, float tx, float ty, int color) {
        font.setColor(color);
        font.draw(canvas, s, X(tx), Y(ty), k);
    }

    void sayRight(String s, float xr, float ty, int color) { say(s, xr - width(s), ty, color); }

    void fit(String s, float tx, float ty, float xr, int color) {
        font.setColor(color);
        font.drawFit(canvas, s, X(tx), Y(ty), X(xr), k);
    }

    /** Lines of s (by words) within maxW from (tx, ty); returns the lines used. */
    int wrap(String s, float tx, float ty, float maxW, int color) {
        int lines = 0;
        String line = "";
        for (String word : s.split(" ")) {
            String next = line.isEmpty() ? word : line + " " + word;
            if (!line.isEmpty() && width(next) > maxW) {
                say(line, tx, ty + lines++ * lh, color);
                line = word;
            } else {
                line = next;
            }
        }
        if (!line.isEmpty()) say(line, tx, ty + lines++ * lh, color);
        return lines;
    }

    void pointer(float tx, float cy) { DqStyle.pointer(canvas, X(tx), Y(cy), k); }

    /** A small arrow head (a value's change marks), pointing left or right. */
    void arrow(float tx, float cy, boolean right, int color) {
        p.setColor(color);
        for (int i = 0; i < 4; i++) {
            float col = right ? tx + i : tx + 3 - i;
            canvas.drawRect(X(col), Y(cy - 3 + i), X(col + 1), Y(cy + 4 - i), p);
        }
    }

    /** The page's windows, its main one as tall as `content` needs (at most the room there is). */
    void page(String title, String hint, float content) {
        final float m = 8, th = lh + 10, ww = Math.min(W - 2 * m, 460f);
        window(m, m, Math.max(96f, width(title) + 28), th, DqStyle.FILL);
        say(title, m + 14, m + 6, DqStyle.TEXT);
        window(m, H - m - th, W - 2 * m, th, DqStyle.FILL);
        fit(hint, m + 14, H - m - th + 6, W - m - 10, DqStyle.DIM);
        float top = m + th + 4, bottom = Math.min(H - m - th - 4, top + content + 12);
        window(m, top, ww, bottom - top, DqStyle.FILL);
        x = m + 6;
        y = top + 6;
        rw = ww - 12;
        rh = bottom - top - 12;
    }

    /** A one-line text field's window with its text; returns where it is. */
    RectF drawField(float fx, float fy, float fw, String text, String hint, boolean focused, boolean secret) {
        RectF r = window(fx, fy, fw, lh + 10, focused ? SEL_FILL : FIELD_FILL);
        if (secret) text = text.replaceAll(".", "*");
        if (text.isEmpty()) fit(hint, fx + 10, fy + 6, fx + fw - 8, DqStyle.DIM);
        else fit(text + (focused ? "_" : ""), fx + 10, fy + 6, fx + fw - 8, DqStyle.TEXT);
        return r;
    }

    /** A button: a window with its label, the pointer when it is the focus; returns where it is. */
    RectF drawButton(String label, float bx, float by, boolean focused) {
        RectF r = window(bx, by, buttonWidth(label), lh + 10, focused ? SEL_FILL : DqStyle.FILL_SEE);
        if (focused) pointer(bx + 10, by + 6 + font.cellH / 2f);
        say(label, bx + 16, by + 6, focused ? DqStyle.GOLD : DqStyle.TEXT);
        return r;
    }

    float buttonWidth(String label) { return (float) Math.ceil(width(label)) + 30; }

    // ---- a list of rows, the chosen one kept in view

    int selected, first;
    private final ArrayList<RectF> rows = new ArrayList<>();

    /** The names from (x, y) down, `right` a dim word at a row's right end (or null). */
    void drawRows(ArrayList<String> names, ArrayList<String> right) {
        int n = names.size();
        float rowH = lh + 2;
        int fitN = Math.max(1, (int) (rh / rowH));
        if (selected < first) first = selected;
        if (selected >= first + fitN) first = selected - fitN + 1;
        first = Math.max(0, Math.min(first, Math.max(0, n - fitN)));
        rows.clear();
        for (int i = first; i < n && i < first + fitN; i++) {
            float top = y + (i - first) * rowH;
            boolean on = i == selected;
            rows.add(R(x, top, rw, rowH));
            if (on) pointer(x + 11, top + 2 + font.cellH / 2f);
            say(names.get(i), x + 14, top + 2, on ? DqStyle.GOLD : DqStyle.TEXT);
            if (right != null && right.get(i) != null) sayRight(right.get(i), x + rw - 8, top + 2, DqStyle.DIM);
        }
        if (n > fitN) {  // where in the list: a thin bar at the right
            float bar = Math.max(8f, rh * fitN / n), by = y + (rh - bar) * first / Math.max(1, n - fitN);
            DqStyle.gauge(canvas, X(x + rw - 2), Y(by), k, bar * k, 1);
        }
    }

    /** The row at view pixels, or -1. */
    int rowAt(float px, float py) {
        for (int i = 0; i < rows.size(); i++) if (rows.get(i).contains(px, py)) return first + i;
        return -1;
    }

    void moveRow(int by, int n) {
        if (n > 0) selected = (selected + n + by) % n;  // (the game's menus wrap)
    }
}
