// The drop-down menu during the game: view distance, FPS, the Enhanced visuals, volumes, the touch buttons. The game stands still
// behind it and shows every change at once (src/main.cpp takes them through touch::nextSetting and saves them itself).
package hu.openassault.android;

import android.view.Gravity;
import java.util.HashMap;
import java.util.Map;
import org.portui.*;

class PlayMenu extends Ui.Panel {
    private final GameActivity game;
    private boolean edit;

    static PlayMenu open(GameActivity a) {
        Ini ini = GameActivity.settings(a);
        Lang.load(a, ini.str("language", ""));
        Map<String, Integer> now = new HashMap<>();
        Ui ui = new Ui(a, new Ui.Store() {
            @Override public int get(String k, int d) { Integer v = now.get(k); return v == null ? ini.get(k, d) : v; }
            @Override public String str(String k, String d) { return ini.str(k, d); }
            @Override public void set(String k, String v) {
                now.put(k, Integer.parseInt(v));
                if (k.startsWith("TOUCH")) ini.set(k, v);            // the touch buttons are the activity's own
                else GameActivity.nativeSetting(k, Integer.parseInt(v));
            }
        }, 0xFFF08C28);
        return new PlayMenu(a, ui);
    }

    private PlayMenu(GameActivity a, Ui ui) {
        super(ui, null);
        game = a;
        LauncherActivity.displaySettings(ui, body, false);
        LauncherActivity.enhancedVisuals(ui, body, false);
        ui.slider(body, "Music volume", null, "MUSICVOLUME", 70, 0, 100, 5, "%", null);
        ui.slider(body, "Effects volume", null, "SFXVOLUME", 100, 0, 100, 5, "%", null);
        LauncherActivity.touchSettings(ui, body, false);
        ui.button(body, "Move and resize the buttons", () -> { edit = true; dismiss(); });
        ui.button(body, "Back to the game", this::dismiss);
        ui.button(body, "Quit to the launcher", () -> { dismiss(); a.finish(); });
        place(Gravity.TOP | Gravity.END, ui.dp(390), 0, ui.dp(8));
        setOnDismissListener(d -> { GameActivity.nativeSetting("menu", 0); game.menuClosed(edit); });
    }

    @Override public void show() {
        super.show();
        scroll.setTranslationY(-scroll.getResources().getDisplayMetrics().heightPixels * 0.4f);      // drops down from the button
        scroll.setAlpha(0);
        scroll.animate().translationY(0).alpha(1).setDuration(160).start();
    }
}
