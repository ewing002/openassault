// The engine on SDL's surface, with the touch controls over it.
package hu.openassault.android;

import android.content.Context;
import android.content.SharedPreferences;
import android.os.*;
import android.system.Os;
import android.view.*;
import java.io.*;
import java.util.*;
import org.libsdl.app.SDLActivity;

public class GameActivity extends SDLActivity {
    private TouchPad pad;
    private Vibrator vibrator;

    // src/game/touch.cpp: the sticks (forward, turn left, drift right, up: -1..1) and a button (enum Control)
    static native void nativeSticks(float forward, float turn, float drift, float height);
    static native void nativeButton(int control, boolean down);

    @Override protected String[] getLibraries() { return new String[]{"SDL2", "main"}; }

    @Override protected String[] getArguments() {
        File dir = LauncherActivity.dataDir(this);
        List<String> a = new ArrayList<>(Arrays.asList("--game", dir.getPath()));
        try {
            Os.setenv("XA_BASE", dir.getPath() + "/", true);       // lang/, SAVEGAME/, screenshots/ (src/core/appdir.h)
            Os.setenv("XA_LOG", dir.getPath() + "/log.txt", true);
            // (tests: args.txt in the app's folder, an argument a line; NAME=VALUE lines after "env" set the environment)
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
        SharedPreferences p = getSharedPreferences("ui", MODE_PRIVATE);
        pad = new TouchPad(this, p);
        mLayout.addView(pad, new ViewGroup.LayoutParams(-1, -1));
        if (p.getBoolean("vibrate", true)) vibrator = (Vibrator) getSystemService(Context.VIBRATOR_SERVICE);
    }

    @Override protected void onPause() {
        if (pad != null) pad.releaseAll();
        super.onPause();
    }

    /** Closed: the engine has had its time to end (SDLActivity waits for it), and nothing of it may play on. */
    @Override protected void onDestroy() {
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

    /** Back is the game's Esc. */
    @Override public boolean dispatchKeyEvent(KeyEvent e) {
        if (e.getKeyCode() == KeyEvent.KEYCODE_BACK && (e.getSource() & InputDevice.SOURCE_GAMEPAD) != InputDevice.SOURCE_GAMEPAD && !mBrokenLibraries) {
            if (e.getAction() == KeyEvent.ACTION_DOWN && e.getRepeatCount() == 0) TouchPad.tap(KeyEvent.KEYCODE_ESCAPE);
            return true;
        }
        return super.dispatchKeyEvent(e);
    }
}
