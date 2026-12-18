// The engine on SDL's surface, with the touch controls over it and the drop-down menu (PlayMenu). Started by LauncherActivity in a
// process of its own, so that every start is a clean one.
package hu.openassault.android;

import android.content.Context;
import android.os.*;
import android.system.Os;
import android.view.*;
import java.io.*;
import java.util.*;
import org.libsdl.app.SDLActivity;
import org.portui.Ini;
import org.portui.Ui;

public class GameActivity extends SDLActivity {
    private TouchPad pad;
    private Vibrator vibrator;
    private PlayMenu menu;
    private boolean edit;

    // src/game/touch.cpp: the sticks (forward, turn left, drift right, up: -1..1), a button (enum Control), a setting of the menu
    static native void nativeSticks(float forward, float turn, float drift, float height);
    static native void nativeButton(int control, boolean down);
    static native void nativeSetting(String key, int value);

    static Ini settings(Context c) { return new Ini(new File(LauncherActivity.dataDir(c), "SAVEGAME/OPENASSAULT.CFG")); }

    @Override protected String[] getLibraries() { return new String[]{"SDL2", "main"}; }

    @Override protected String[] getArguments() {
        File dir = LauncherActivity.dataDir(this);
        List<String> a = new ArrayList<>(Arrays.asList("--game", dir.getPath()));
        try {
            Os.setenv("XA_BASE", dir.getPath() + "/", true);       // SAVEGAME/, screenshots/, benchmark.txt (src/core/appdir.h)
            Os.setenv("XA_LANGDIR", new File(getFilesDir(), "lang").getPath(), true);     // the texts, put there by the launcher
            Os.setenv("XA_LOG", dir.getPath() + "/log.txt", true);
            // the launcher's: --benchmark [--bench-secs N --preset N --benchout FILE], --touch-edit
            String[] in = getIntent().getStringArrayExtra("args");
            if (in != null) for (int i = 0; i < in.length; i++) {
                if (in[i].equals("--touch-edit")) edit = true;
                else if (in[i].equals("--benchout") && i + 1 < in.length) Os.setenv("XA_BENCHOUT", in[++i], true);
                else a.add(in[i]);
            }
            // (tests: args.txt in the game's folder, an argument a line; NAME=VALUE lines after "env" set the environment)
            File f = new File(dir, "args.txt");
            if (f.exists()) try (BufferedReader r = new BufferedReader(new FileReader(f))) {
                boolean env = false;
                for (String s; (s = r.readLine()) != null; ) {
                    s = s.trim();
                    if (s.isEmpty()) continue;
                    if (s.equals("env")) env = true;
                    else if (!env) a.add(s);
                    else Os.setenv(s.substring(0, s.indexOf('=')), s.substring(s.indexOf('=') + 1), true);
                }
            }
        } catch (Exception e) { android.util.Log.e("OpenAssault", "arguments", e); }
        return a.toArray(new String[0]);
    }

    @Override protected void onCreate(Bundle b) {
        super.onCreate(b);
        if (mLayout == null) return;
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        Ui.hideBars(getWindow());
        Ini ini = settings(this);
        pad = new TouchPad(this, ini);
        mLayout.addView(pad, new ViewGroup.LayoutParams(-1, -1));
        if (ini.get("VIBRATE", 1) != 0) vibrator = (Vibrator) getSystemService(Context.VIBRATOR_SERVICE);
        if (edit) pad.post(() -> pad.edit(true));
    }

    /* the status and navigation bars would lie over the HUD; a swipe from the edge shows them for a moment */
    @Override public void onWindowFocusChanged(boolean hasFocus) {
        super.onWindowFocusChanged(hasFocus);
        if (hasFocus) Ui.hideBars(getWindow());
    }

    @Override protected void onPause() {
        if (pad != null) pad.releaseAll();
        super.onPause();
    }

    /** Closed: the engine has had its time to end (SDLActivity waits for it), and nothing of it may play on. */
    @Override protected void onDestroy() {
        if (menu != null) menu.dismiss();
        super.onDestroy();
        android.os.Process.killProcess(android.os.Process.myPid());  // (the game's own process)
    }

    /** From the engine (its thread): the controls for what is on (touch::Mode). */
    public void showControls(int mode) {
        runOnUiThread(() -> { if (pad != null) pad.show(mode); });
    }

    /** From the engine: a hit, an explosion. */
    public void rumble(int strength, int ms) {
        if (vibrator != null) vibrator.vibrate(VibrationEffect.createOneShot(ms, strength));
    }

    /** The small button at the top right, or the controller's Guide button: the drop-down menu. The game stands while it is open. */
    public void openMenu() {
        runOnUiThread(() -> {
            if (isFinishing() || menu != null) return;
            nativeSetting("menu", 1);
            if (pad != null) pad.releaseAll();
            menu = PlayMenu.open(this);
            menu.show();
        });
    }
    void menuClosed(boolean editButtons) {
        menu = null;
        if (pad != null) { pad.reload(settings(this)); if (editButtons) pad.edit(true); }
    }

    /** Text for the game's picture (FPS, messages) in the system's typeface, Roboto: {width, height, ARGB pixels ...}. Called from the game's thread (src/ui/osd.cpp). */
    public int[] renderText(String s, int size) {
        android.graphics.Paint p = new android.graphics.Paint(android.graphics.Paint.ANTI_ALIAS_FLAG | android.graphics.Paint.SUBPIXEL_TEXT_FLAG);
        p.setTypeface(android.graphics.Typeface.create("sans-serif-medium", android.graphics.Typeface.NORMAL));
        p.setTextSize(size);
        p.setColor(0xFFFFFFFF);
        android.graphics.Paint.FontMetrics m = p.getFontMetrics();
        int w = (int) Math.ceil(p.measureText(s)) + 8, h = (int) Math.ceil(m.descent - m.ascent) + 8;
        android.graphics.Bitmap b = android.graphics.Bitmap.createBitmap(w, h, android.graphics.Bitmap.Config.ARGB_8888);
        new android.graphics.Canvas(b).drawText(s, 4, 4 - m.ascent, p);
        int[] r = new int[2 + w * h];
        r[0] = w; r[1] = h;
        b.getPixels(r, 2, w, 0, 0, w, h);
        b.recycle();
        return r;
    }

    /** Back is the game's Esc; the controller's Guide button opens the menu; a controller hides the touch buttons (Automatic). */
    @Override public boolean dispatchKeyEvent(KeyEvent e) {
        boolean fromPad = (e.getSource() & InputDevice.SOURCE_GAMEPAD) == InputDevice.SOURCE_GAMEPAD;
        if (fromPad && pad != null) pad.controllerUsed();
        if (e.getKeyCode() == KeyEvent.KEYCODE_BUTTON_MODE) { if (e.getAction() == KeyEvent.ACTION_UP) openMenu(); return true; }
        if (e.getKeyCode() == KeyEvent.KEYCODE_BACK && !fromPad && !mBrokenLibraries) {
            if (pad != null && pad.editing()) { if (e.getAction() == KeyEvent.ACTION_UP) pad.edit(false); return true; }
            if (e.getAction() == KeyEvent.ACTION_DOWN && e.getRepeatCount() == 0) TouchPad.tap(KeyEvent.KEYCODE_ESCAPE);
            return true;
        }
        return super.dispatchKeyEvent(e);
    }

    @Override public boolean dispatchGenericMotionEvent(MotionEvent e) {
        if (e.isFromSource(InputDevice.SOURCE_JOYSTICK) && pad != null) pad.controllerUsed();
        return super.dispatchGenericMotionEvent(e);
    }
}
