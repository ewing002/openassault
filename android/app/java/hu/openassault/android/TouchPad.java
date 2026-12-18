// The controls on the screen: two sticks that appear under the thumbs, and the buttons. The fire button is also the right
// stick: hold it and drag to aim while firing. In the menus the touches go through to the game as mouse clicks.
// The buttons can be moved and resized (edit mode: drag them, - / + for the one touched last, Default, Done); their places are kept
// in the settings file (TOUCH_<name>=x,y,size as fractions of the screen). TOUCHSHOW 0 off / 1 automatic (a controller hides them
// until the screen is touched again) / 2 always, TOUCHALPHA how visible they are.
package hu.openassault.android;

import android.content.*;
import android.graphics.*;
import android.os.*;
import android.view.*;
import java.util.*;
import org.libsdl.app.SDLActivity;
import org.portui.Ini;
import org.portui.Ui;

final class TouchPad extends View {
    private static final int MENU = 0, GAME = 1, TAP = 2, ASK = 3, TANK = 16;       // touch::Mode
    // enum Control (src/game/profile.h)
    private static final int FIRE = 8, WEAPON = 9, ROCKET = 10, BOMB = 11, THUNDER = 12, COCKPIT = 13, LOCK = 14;
    private static final int KEY = 1000;                                            // KEY + an Android key code
    private static final int OPEN_MENU = -1;

    private static final class Btn {
        final int mode, act;
        final String id, label;
        float x, y, r, dx, dy, dr, scale = 1;   // where it is; d*: its default place and size
        int pointer = -1;
        Btn(String i, int m, int a, String l) { id = i; mode = m; act = a; label = l; }
    }
    private static final class Stick {
        int pointer = -1;
        float ox, oy, x, y;     // where the thumb came down, and how far it is from there (-1..1)
        float hx, hy;           // where the idle ring is drawn
    }

    private final List<Btn> all = new ArrayList<>();
    private final Stick left = new Stick(), right = new Stick();
    private final Btn fire, rocket, bomb, thunder, weapon, lock, view, pause, menu, yes, no;
    private final Paint fill = new Paint(Paint.ANTI_ALIAS_FLAG), line = new Paint(Paint.ANTI_ALIAS_FLAG), text = new Paint(Paint.ANTI_ALIAS_FLAG);
    private final Path path = new Path();
    private final GameActivity game;
    private Ini ini;
    private int show, alpha;
    private boolean invert, turnLeftHand, padHidden;
    private double curve;
    private int mode = MENU;
    private float reach;
    // edit mode
    private boolean edit;
    private Btn chosen;
    private int dragPointer = -1;
    private float grabX, grabY;
    private final RectF[] bar = new RectF[4];               // - + Default Done

    TouchPad(GameActivity c, Ini settings) {
        super(c);
        game = c;
        fire = add("fire", GAME, FIRE, "");
        rocket = add("rocket", GAME, ROCKET, "");
        bomb = add("bomb", GAME, BOMB, "");
        thunder = add("thunder", GAME, THUNDER, "");
        weapon = add("weapon", GAME, WEAPON, "");
        lock = add("lock", GAME, LOCK, "");
        view = add("view", GAME, COCKPIT, "");
        pause = add("pause", GAME, KEY + KeyEvent.KEYCODE_ESCAPE, "");
        menu = add("menu", GAME, OPEN_MENU, "");
        yes = add("yes", ASK, KEY + KeyEvent.KEYCODE_Y, "YES");
        no = add("no", ASK, KEY + KeyEvent.KEYCODE_N, "NO");
        for (int i = 0; i < bar.length; i++) bar[i] = new RectF();
        line.setStyle(Paint.Style.STROKE);
        line.setStrokeCap(Paint.Cap.ROUND);
        text.setTextAlign(Paint.Align.CENTER);
        text.setTypeface(Typeface.DEFAULT_BOLD);
        reload(settings);
    }

    private Btn add(String id, int mode, int act, String label) {
        Btn b = new Btn(id, mode, act, label);
        all.add(b);
        return b;
    }

    /** the settings again (after the menu or the launcher changed them) */
    void reload(Ini settings) {
        ini = settings;
        show = ini.get("TOUCHSHOW", 1);
        alpha = Math.max(20, Math.min(100, ini.get("TOUCHALPHA", 100))) * 255 / 100;
        invert = ini.get("TOUCHINVERT", 0) != 0;
        turnLeftHand = ini.get("TOUCHLAYOUT", 0) == 1;
        curve = new double[]{2.2, 1.6, 1.15}[Math.max(0, Math.min(2, ini.get("TOUCHSENSE", 1)))];
        if (getWidth() > 0) place(getWidth(), getHeight());
        invalidate();
    }

    void show(int m) {
        if (m == mode) return;
        if ((m & 15) != (mode & 15)) releaseAll();
        mode = m;
        invalidate();
    }

    void controllerUsed() {
        if (show == 1 && !padHidden && !edit) { padHidden = true; releaseAll(); invalidate(); }
    }

    private boolean visible() { return edit || (show != 0 && !padHidden); }

    private boolean on(Btn b) {
        if (edit) return b.mode == GAME;
        return b.mode == (mode & 15) && (b != view || (mode & TANK) == 0) && (b.mode != GAME || visible());
    }

    private static void at(Btn b, float x, float y, float r) { b.dx = x; b.dy = y; b.dr = r; }

    /** Clear of the game's own panels: weapons top left, rockets top right, radar bottom right, time bottom left. */
    @Override protected void onSizeChanged(int w, int h, int ow, int oh) { place(w, h); }

    private void place(int w, int h) {
        reach = h * .17f;
        left.hx = h * .36f; left.hy = h * .60f;
        right.hx = w - h * .78f; right.hy = h * .74f;
        at(fire, w - h * .40f, h * .56f, h * .115f);
        at(rocket, w - h * .14f, h * .56f, h * .085f);
        at(lock, w - h * .645f, h * .50f, h * .07f);
        at(weapon, w - h * .53f, h * .33f, h * .07f);
        at(thunder, w - h * .33f, h * .30f, h * .07f);
        at(bomb, w - h * .14f, h * .33f, h * .07f);
        at(pause, w * .5f - h * .40f, h * .065f, h * .05f);
        at(view, w * .5f + h * .40f, h * .065f, h * .05f);
        at(menu, w * .5f + h * .53f, h * .065f, h * .05f);         // the drop-down menu, in the row of the top buttons
        at(yes, w * .5f - h * .28f, h * .74f, h * .12f);
        at(no, w * .5f + h * .28f, h * .74f, h * .12f);
        for (Btn b : all) {
            b.x = b.dx; b.y = b.dy; b.scale = 1;
            String[] v = ini.str("TOUCH_" + b.id.toUpperCase(Locale.ROOT), "").split(",");
            if (v.length == 3) try {
                b.x = Float.parseFloat(v[0]) * w; b.y = Float.parseFloat(v[1]) * h; b.scale = Math.max(0.5f, Math.min(2f, Float.parseFloat(v[2])));
            } catch (NumberFormatException ignored) { }
            b.r = b.dr * b.scale;
        }
    }

    // ---- drawing ------------------------------------------------------------------------------------------------
    @Override protected void onDraw(Canvas c) {
        if (edit) c.drawColor(0x66000000);
        int save = c.saveLayerAlpha(0, 0, getWidth(), getHeight(), edit ? 255 : alpha);
        if ((mode & 15) == GAME && visible() && !edit) { draw(c, left); draw(c, right); }
        for (Btn b : all) if (on(b)) draw(c, b);
        c.restoreToCount(save);
        if (edit) drawEdit(c);
    }

    private void draw(Canvas c, Stick s) {
        boolean lit = s.pointer >= 0;
        if (s == right && fire.pointer >= 0) return;                // (the fire button shows it)
        float x = lit ? s.ox : s.hx, y = lit ? s.oy : s.hy;
        line.setColor(lit ? 0x60F0A060 : 0x30F0A060);
        line.setStrokeWidth(getHeight() * .005f);
        c.drawCircle(x, y, reach * .9f, line);
        fill.setColor(lit ? 0x70F0A060 : 0x28F0A060);
        c.drawCircle(x + s.x * reach * .9f, y + s.y * reach * .9f, reach * .38f, fill);
    }

    private void draw(Canvas c, Btn b) {
        boolean lit = b.pointer >= 0 || (edit && b == chosen);
        int ink = lit ? 0xF0FFFFFF : 0xA0FFF0E0;
        float x = b.x, y = b.y, s = b.r * .5f;
        if (b == fire && lit && !edit) { x += right.x * b.r * .5f; y += right.y * b.r * .5f; }
        fill.setColor(lit ? 0x80C86414 : 0x38201006);
        c.drawCircle(x, y, b.r, fill);
        line.setColor(lit ? 0xC0FFB060 : 0x60F0A060);
        line.setStrokeWidth(getHeight() * .005f);
        c.drawCircle(x, y, b.r, line);
        fill.setColor(ink);
        line.setColor(ink);
        line.setStrokeWidth(s * .2f);
        path.rewind();
        if (b == fire) {                // a sight
            c.drawCircle(x, y, s * .75f, line);
            c.drawLine(x - s * 1.15f, y, x - s * .4f, y, line);
            c.drawLine(x + s * .4f, y, x + s * 1.15f, y, line);
            c.drawLine(x, y - s * 1.15f, x, y - s * .4f, line);
            c.drawLine(x, y + s * .4f, x, y + s * 1.15f, line);
        } else if (b == rocket) {
            path.moveTo(x, y - s * 1.2f); path.lineTo(x + s * .38f, y - s * .5f); path.lineTo(x + s * .38f, y + s * .5f);
            path.lineTo(x + s * .85f, y + s); path.lineTo(x - s * .85f, y + s); path.lineTo(x - s * .38f, y + s * .5f);
            path.lineTo(x - s * .38f, y - s * .5f); path.close();
            c.drawPath(path, fill);
        } else if (b == bomb) {         // a bomb with its fuse
            c.drawCircle(x - s * .12f, y + s * .22f, s * .78f, fill);
            c.drawLine(x + s * .42f, y - s * .42f, x + s * .85f, y - s * .95f, line);
        } else if (b == thunder) {      // a bolt
            path.moveTo(x + s * .35f, y - s * 1.15f); path.lineTo(x - s * .65f, y + s * .2f); path.lineTo(x - s * .05f, y + s * .2f);
            path.lineTo(x - s * .35f, y + s * 1.15f); path.lineTo(x + s * .65f, y - s * .2f); path.lineTo(x + s * .05f, y - s * .2f); path.close();
            c.drawPath(path, fill);
        } else if (b == weapon) {       // round to the next gun
            c.drawArc(x - s * .8f, y - s * .8f, x + s * .8f, y + s * .8f, -60, 285, false, line);
            path.moveTo(x + s * .05f, y - s * 1.2f); path.lineTo(x + s * .9f, y - s * .75f); path.lineTo(x + s * .2f, y - s * .15f); path.close();
            c.drawPath(path, fill);
        } else if (b == lock) {         // a target's corners
            for (int i = 0; i < 4; i++) {
                float a = i % 2 == 0 ? -1 : 1, d = i < 2 ? -1 : 1;
                c.drawLine(x + a * s * .9f, y + d * s * .9f, x + a * s * .35f, y + d * s * .9f, line);
                c.drawLine(x + a * s * .9f, y + d * s * .9f, x + a * s * .9f, y + d * s * .35f, line);
            }
            c.drawCircle(x, y, s * .22f, fill);
        } else if (b == pause) {
            c.drawRect(x - s * .65f, y - s * .8f, x - s * .2f, y + s * .8f, fill);
            c.drawRect(x + s * .2f, y - s * .8f, x + s * .65f, y + s * .8f, fill);
        } else if (b == view) {         // a camera
            c.drawRect(x - s, y - s * .6f, x + s * .4f, y + s * .6f, line);
            path.moveTo(x + s * .5f, y); path.lineTo(x + s * 1.1f, y - s * .6f); path.lineTo(x + s * 1.1f, y + s * .6f); path.close();
            c.drawPath(path, fill);
        } else if (b == menu) {         // three lines
            for (int i = -1; i <= 1; i++) c.drawLine(x - s * .75f, y + i * s * .55f, x + s * .75f, y + i * s * .55f, line);
        } else {
            text.setColor(ink);
            text.setTextSize(b.r * .5f);
            c.drawText(Ui.t(b.label), x, y + b.r * .18f, text);
        }
    }

    private void drawEdit(Canvas c) {
        int w = getWidth(), h = getHeight();
        text.setTextSize(h * .04f);
        text.setColor(0xFFFFFFFF);
        c.drawText(Ui.t("DRAG THE BUTTONS WHERE YOU WANT THEM"), w * .5f, h * .62f, text);
        text.setTextSize(h * .03f);
        text.setColor(0xFFD0D0D0);
        c.drawText(Ui.t("- AND +: THE SIZE OF THE ONE TOUCHED LAST"), w * .5f, h * .68f, text);
        String[] names = {"-", "+", Ui.t("DEFAULT"), Ui.t("DONE")};
        float bw = h * .19f, bh = h * .10f, gap = h * .03f, x0 = w * .5f - (4 * bw + 3 * gap) / 2, y0 = h * .74f;
        for (int i = 0; i < 4; i++) {
            bar[i].set(x0 + i * (bw + gap), y0, x0 + i * (bw + gap) + bw, y0 + bh);
            fill.setColor(i == 3 ? 0xE0F08C28 : 0xC0303030);
            c.drawRoundRect(bar[i], bh * .25f, bh * .25f, fill);
            text.setColor(i == 3 ? 0xFF181008 : 0xFFFFFFFF);
            text.setTextSize(h * (i < 2 ? .06f : .035f));
            c.drawText(names[i], bar[i].centerX(), bar[i].centerY() + text.getTextSize() * .35f, text);
        }
    }

    // ---- edit mode --------------------------------------------------------------------------------------------------
    boolean editing() { return edit; }

    void edit(boolean on) {
        if (edit == on) return;
        if (!on) save();
        edit = on;
        chosen = null;
        GameActivity.nativeSetting("menu", on ? 1 : 0);          // the game stands while the buttons are moved
        releaseAll();
        invalidate();
        if (!on && getContext() instanceof GameActivity && ((GameActivity) getContext()).getIntent().getStringArrayExtra("args") != null
                && Arrays.asList(((GameActivity) getContext()).getIntent().getStringArrayExtra("args")).contains("--touch-edit")) game.finish();   // started for this from the launcher
    }

    private void save() {
        int w = getWidth(), h = getHeight();
        if (w <= 0) return;
        for (Btn b : all) {
            if (b.mode != GAME) continue;
            String k = "TOUCH_" + b.id.toUpperCase(Locale.ROOT);
            boolean moved = Math.abs(b.x - b.dx) > 1 || Math.abs(b.y - b.dy) > 1 || Math.abs(b.scale - 1) > 0.01f;
            ini.set(k, moved ? String.format(Locale.ROOT, "%.4f,%.4f,%.2f", b.x / w, b.y / h, b.scale) : "");
        }
    }

    private boolean editTouch(MotionEvent e) {
        int i = e.getActionIndex();
        float x = e.getX(i), y = e.getY(i);
        switch (e.getActionMasked()) {
            case MotionEvent.ACTION_DOWN:
            case MotionEvent.ACTION_POINTER_DOWN:
                for (int k = 0; k < 4; k++) if (bar[k].contains(x, y)) {
                    performHapticFeedback(HapticFeedbackConstants.VIRTUAL_KEY);
                    if (k < 2 && chosen != null) { chosen.scale = Math.max(0.5f, Math.min(2f, chosen.scale + (k == 0 ? -0.1f : 0.1f))); chosen.r = chosen.dr * chosen.scale; }
                    if (k == 2) for (Btn b : all) { b.x = b.dx; b.y = b.dy; b.scale = 1; b.r = b.dr; }
                    if (k == 3) edit(false);
                    invalidate();
                    return true;
                }
                Btn b = find(x, y);
                if (b != null) { chosen = b; dragPointer = e.getPointerId(i); grabX = x - b.x; grabY = y - b.y; invalidate(); }
                return true;
            case MotionEvent.ACTION_MOVE:
                for (int k = 0; k < e.getPointerCount(); k++)
                    if (e.getPointerId(k) == dragPointer && chosen != null) {
                        chosen.x = Math.max(0, Math.min(getWidth(), e.getX(k) - grabX));
                        chosen.y = Math.max(0, Math.min(getHeight(), e.getY(k) - grabY));
                        invalidate();
                    }
                return true;
            case MotionEvent.ACTION_UP:
            case MotionEvent.ACTION_POINTER_UP:
            case MotionEvent.ACTION_CANCEL:
                if (e.getPointerId(i) == dragPointer) dragPointer = -1;
                return true;
        }
        return true;
    }

    // ---- the touches --------------------------------------------------------------------------------------------
    static void tap(int key) {
        SDLActivity.onNativeKeyDown(key);
        new Handler(Looper.getMainLooper()).postDelayed(() -> SDLActivity.onNativeKeyUp(key), 70);
    }

    void releaseAll() {
        for (Btn b : all) up(b);
        left.pointer = right.pointer = -1;
        left.x = left.y = right.x = right.y = 0;
        send();
        invalidate();
    }

    private void down(Btn b, int id) {
        b.pointer = id;
        performHapticFeedback(HapticFeedbackConstants.VIRTUAL_KEY);
        if (b.act == OPEN_MENU) game.openMenu();
        else if (b.act >= KEY) tap(b.act - KEY);
        else GameActivity.nativeButton(b.act, true);
    }

    private void up(Btn b) {
        if (b.pointer < 0) return;
        b.pointer = -1;
        if (b.act >= 0 && b.act < KEY) GameActivity.nativeButton(b.act, false);
    }

    private static void grab(Stick s, int id, float x, float y) { s.pointer = id; s.ox = x; s.oy = y; s.x = s.y = 0; }

    private void drag(Stick s, float x, float y) {
        float dx = (x - s.ox) / reach, dy = (y - s.oy) / reach, l = (float) Math.hypot(dx, dy);
        if (l > 1) {                    // the ring follows a thumb that goes past it
            s.ox += (dx - dx / l) * reach;
            s.oy += (dy - dy / l) * reach;
            dx /= l;
            dy /= l;
        }
        s.x = dx;
        s.y = dy;
    }

    private static float bend(float v, double curve) {
        float dead = .12f, m = Math.max(0, Math.abs(v) - dead) / (1 - dead);
        return Math.signum(v) * (float) Math.pow(m, curve);
    }

    private void send() {
        float f = bend(-left.y, 1), side = bend(left.x, turnLeftHand ? curve : 1);
        float turn = bend(right.x, turnLeftHand ? 1 : curve), up = bend(-right.y, 1.3) * (invert ? -1 : 1);
        if (turnLeftHand) GameActivity.nativeSticks(f, -side, turn, up); else GameActivity.nativeSticks(f, -turn, side, up);
    }

    /** The button at the place, or the nearest within half a finger's width. */
    private Btn find(float x, float y) {
        Btn best = null;
        float d = getHeight() * .03f;
        for (Btn b : all) if (on(b)) {
            float g = (float) Math.hypot(x - b.x, y - b.y) - b.r;
            if (g < d) { d = g; best = b; }
        }
        return best;
    }

    @Override public boolean onTouchEvent(MotionEvent e) {
        if (edit) return editTouch(e);
        if (padHidden && e.getActionMasked() == MotionEvent.ACTION_DOWN) { padHidden = false; invalidate(); }
        int kind = mode & 15, i = e.getActionIndex(), id = e.getPointerId(i);
        if (kind == MENU) return false;
        float x = e.getX(i), y = e.getY(i);
        switch (e.getActionMasked()) {
            case MotionEvent.ACTION_DOWN:
            case MotionEvent.ACTION_POINTER_DOWN: {
                if (kind == TAP) { tap(KeyEvent.KEYCODE_ENTER); return true; }
                if (kind == GAME && !visible()) return true;
                Btn b = find(x, y);
                if (b != null) {
                    if (b.pointer < 0) {
                        down(b, id);
                        if (b == fire && right.pointer < 0) grab(right, id, x, y);
                    }
                } else if (kind == GAME) {
                    if (x < getWidth() * .45f) { if (left.pointer < 0) grab(left, id, x, y); }
                    else if (right.pointer < 0) grab(right, id, x, y);
                }
                break;
            }
            case MotionEvent.ACTION_MOVE:
                for (int k = 0; k < e.getPointerCount(); k++) {
                    int p = e.getPointerId(k);
                    if (p == left.pointer) drag(left, e.getX(k), e.getY(k));
                    if (p == right.pointer) drag(right, e.getX(k), e.getY(k));
                }
                break;
            case MotionEvent.ACTION_UP:
            case MotionEvent.ACTION_POINTER_UP:
                for (Btn b : all) if (b.pointer == id) up(b);
                if (left.pointer == id) { left.pointer = -1; left.x = left.y = 0; }
                if (right.pointer == id) { right.pointer = -1; right.x = right.y = 0; }
                break;
            case MotionEvent.ACTION_CANCEL:
                releaseAll();
                return true;
        }
        send();
        invalidate();
        return true;
    }
}
