// OpenAssault's launcher on Android: the shared launcher of the ports (org.portui, the same as the PC's lui.c) with the game's own
// settings. Everything goes to the game's settings file, SAVEGAME/OPENASSAULT.CFG in the game's folder (the app's external files),
// which the game reads at its start; the keys are the game's own (src/game/profile.cpp).
package hu.openassault.android;

import android.content.Context;
import android.content.Intent;
import android.database.Cursor;
import android.net.Uri;
import android.provider.DocumentsContract;
import android.provider.DocumentsContract.Document;
import android.widget.LinearLayout;
import android.widget.TextView;
import java.io.*;
import java.util.*;
import java.util.zip.*;
import org.portui.*;

public class LauncherActivity extends PortLauncher {
    /** What the game reads (names in the original's folder); nothing else is copied. */
    private static final List<String> WANTED = Arrays.asList("data", "data.sfx", "music", "hdtex", "init.cfg");
    private static final int[] TARGET = {30, 45, 60, 90, 120};
    /** The steps of the tuning, finest first: the same as kTune in src/main.cpp. */
    private static final int[][] TUNE = {{1, 300, 2}, {1, 200, 2}, {1, 150, 2}, {1, 100, 2}, {0, 100, 2}, {0, 100, 1}, {0, 70, 0}};
    private static final String[] DETAIL = {"Low", "Medium", "High"};
    private static final int IMPORT_FOLDER = 101, IMPORT_ZIP = 102;
    private String benchBefore;
    private int tuneStep = -1, tuneBest = -1;
    private double tuneBestFps;
    private boolean importing;

    static File dataDir(Context c) {
        File d = c.getExternalFilesDir(null);
        return d != null ? d : c.getFilesDir();
    }

    @Override protected File settingsFile() { return new File(dataDir(this), "SAVEGAME/OPENASSAULT.CFG"); }
    @Override protected String title() { return "OpenAssault"; }
    @Override protected String subtitle() { return "Extreme Assault (1997) - native port"; }
    @Override protected int accent() { return 0xFFF08C28; }
    @Override protected Intent game(String... args) { return new Intent(this, GameActivity.class).putExtra("args", args); }

    @Override protected void onCreate(android.os.Bundle b) {
        tables();
        super.onCreate(b);
    }

    private static File child(File d, String name) {
        File[] l = d.listFiles();
        if (l != null) for (File f : l) if (f.getName().equalsIgnoreCase(name)) return f;
        return null;
    }

    @Override protected boolean ready() {
        File d = child(dataDir(this), "DATA"), l = d == null ? null : child(d, "LEVEL01");
        return l != null && child(l, "OBJECT.TYP") != null;
    }

    @Override protected String status() {
        if (importing) return Ui.t("Copying the files ...");
        if (!ready()) return Ui.t("The game's files are missing: import them from your Extreme Assault");
        String b = lastBench();
        return Ui.t("Ready for take-off") + (b.isEmpty() ? "" : "\n\n" + Ui.t("Last benchmark") + ":\n" + b);
    }

    /** The original game's numbered text tables (lang/<CODE>/DATA/...) out of the APK into files/lang, after every update; the
     *  .txt files are copied by Lang.install. The game finds them through XA_LANGDIR (GameActivity). */
    private void tables() {
        try {
            long now = getPackageManager().getPackageInfo(getPackageName(), 0).lastUpdateTime;
            android.content.SharedPreferences p = getSharedPreferences("ui", MODE_PRIVATE);
            File lang = new File(getFilesDir(), "lang");
            if (p.getLong("tables", 0) == now && lang.isDirectory()) return;
            try (ZipInputStream z = new ZipInputStream(getAssets().open("lang.zip"))) {
                for (ZipEntry e; (e = z.getNextEntry()) != null; ) {
                    String n = e.getName().replace('\\', '/');
                    if (e.isDirectory() || n.startsWith("/") || n.contains("..")) continue;
                    File f = new File(lang, n);
                    f.getParentFile().mkdirs();
                    copy(z, f);
                }
            }
            p.edit().putLong("tables", now).apply();
        } catch (Exception ignored) { }
    }

    @Override protected void settings() {
        LinearLayout d = page("Display");
        displaySettings(ui, d, true);

        LinearLayout s = page("Sound");
        ui.toggle(s, "Music", null, "MUSIC", 1, null);
        ui.slider(s, "Music volume", null, "MUSICVOLUME", 70, 0, 100, 5, "%", () -> ui.get("MUSIC", 1) != 0);
        ui.slider(s, "Effects volume", null, "SFXVOLUME", 100, 0, 100, 5, "%", null);
        ui.toggle(s, "Speech", "The spoken messages in the missions.", "SPEAK", 1, null);
        ui.choice(s, "Briefing", "How the briefings are given.", "BRIEFING", 1, new String[]{"Text", "Text and voice", "Voice"}, new int[]{0, 1, 2}, null);

        LinearLayout t = page("Touch controls");
        touchSettings(ui, t, true);
        ui.choice(t, "Sticks", "Which thumb turns the helicopter.", "TOUCHLAYOUT", 0, new String[]{"Left: fly, right: turn", "Left: fly and turn"}, new int[]{0, 1}, null);
        ui.choice(t, "Turning", "How quickly the stick turns.", "TOUCHSENSE", 1, new String[]{"Fine", "Medium", "Quick"}, new int[]{0, 1, 2}, null);
        ui.toggle(t, "Invert height", "Pushing the turning stick up descends.", "TOUCHINVERT", 0, null);
        ui.toggle(t, "Vibration", "Hits and explosions.", "VIBRATE", 1, null);
        ui.button(t, "Move and resize the buttons", () -> start("--touch-edit"));

        LinearLayout c = page("Controller");
        TextView who = ui.note(c, "");
        ui.watch(() -> { String n = Ui.controllerName(); who.setText(n.isEmpty() ? Ui.t("No controller found (it can be connected at any time)") : Ui.t("Connected") + ": " + n); });
        ui.padButton(c, "Fire", "PADN8", "righttrigger");
        ui.padButton(c, "Rocket", "PADN10", "lefttrigger");
        ui.padButton(c, "Next weapon", "PADN9", "y");
        ui.padButton(c, "Smart bomb", "PADN11", "b");
        ui.padButton(c, "Thunderbolt", "PADN12", "x");
        ui.padButton(c, "View", "PADN13", "back");
        ui.padButton(c, "Lock target 1", "PADN14", "rightstick");
        ui.padButton(c, "Lock target 2", "PADN15", "leftstick");
        ui.padButton(c, "Up", "PADN4", "rightshoulder");
        ui.padButton(c, "Down", "PADN5", "leftshoulder");
        ui.note(c, "Tap, then press the button. The sticks: Options > Controls in the game. The menu in the game: the Guide (Home) button.");
        ui.choice(c, "Rumble", null, "RUMBLE", 2, new String[]{"Off", "Low", "High"}, new int[]{0, 1, 2}, null);

        LinearLayout g = page("Game");
        ui.toggle(g, "Cheats", "The CHEATS page in the main menu.", "CHEATMENU", 0, null);
        ui.toggle(g, "Infinite shield", "Cheat: the shield never drops (no score).", "INFHEALTH", 0, () -> ui.get("CHEATMENU", 0) != 0);
        ui.toggle(g, "Infinite weapons", "Cheat: every weapon full (no score).", "INFAMMO", 0, () -> ui.get("CHEATMENU", 0) != 0);
        autostartSettings(g);
        String[] fps = new String[TARGET.length];
        for (int i = 0; i < fps.length; i++) fps[i] = TARGET[i] + " FPS";
        ui.list(g, "Target FPS", "What the button below aims at.", fps,
            () -> { for (int i = 0; i < TARGET.length; i++) if (TARGET[i] == ui.get("TARGETFPS", 60)) return i; return 2; }, i -> ui.set("TARGETFPS", TARGET[i]));
        ui.button(g, "Tune the settings to it", () -> { tuneStep = 0; tuneBest = -1; tuneBestFps = 0; tuneNext(); });
        commonButtons(g);
        ui.button(g, "Run benchmark", () -> { benchBefore = lastBench() + benchFile().length(); start("--benchmark"); });
        ui.button(g, "Open screenshots folder", () -> ui.ask("Open screenshots folder", Ui.t("The pictures are here:") + "\n" + new File(dataDir(this), "screenshots").getPath(), null, null));
        resetButton(g);

        LinearLayout e = page("Enhanced");
        ui.toggle(e, "Enhanced gameplay and visuals", "The main switch of the additions below. Off: as the original.", "ENERGYANIM", 0, null);
        ui.note(e, "Visuals");
        enhancedVisuals(ui, e, true);
        ui.note(e, "Gameplay");
        ui.toggle(e, "Hostages run to you", "Enhanced: the hostages run to the landed helicopter.", "ENH_HOSTAGES", 0, this::enhanced);
        ui.toggle(e, "Save at every mission", "Enhanced: also where the original does not save.", "ENH_SAVEALL", 0, this::enhanced);
        ui.toggle(e, "Extras are not targets", "Enhanced: the lock skips the extras.", "ENH_NOEXTRALOCK", 0, this::enhanced);

        languageSettings(page("Language"));

        LinearLayout f = page("Game files");
        TextView have = ui.note(f, "");
        ui.watch(() -> have.setText(Ui.t(ready() ? "The game's files are here" : "Choose your own Extreme Assault folder (the one with DATA and DATA.SFX), or a ZIP of it.")));
        ui.button(f, "Import from a folder", () -> pickImport(new Intent(Intent.ACTION_OPEN_DOCUMENT_TREE), IMPORT_FOLDER));
        ui.button(f, "Import from a ZIP", () -> pickImport(new Intent(Intent.ACTION_OPEN_DOCUMENT).setType("*/*").addCategory(Intent.CATEGORY_OPENABLE), IMPORT_ZIP));
        ui.note(f, "Only DATA, DATA.SFX, MUSIC, HDTEX and INIT.CFG are copied; the originals are not changed.");
    }

    private boolean enhanced() { return ui.get("ENERGYANIM", 0) != 0; }

    /** Shared with the menu in the game (PlayMenu): what can change while the game runs. */
    static void displaySettings(Ui ui, LinearLayout d, boolean launcher) {
        if (launcher) {
            ui.toggle(d, "HD textures", "Upscaled textures from the HDTEX folder, and your own edited ones. Off: the original 256 x 256 pages.", "HDTEXTURES", 1, null);
            ui.choice(d, "Detail", "The original's detail level (DETAILSIGHT).", "DETAILSIGHT", 2, DETAIL, new int[]{0, 1, 2}, null);
        }
        ui.slider(d, "View distance", launcher ? "100% is the original's." : null, "VIEWDISTANCE", 100, 50, 500, 10, "%", null);
        ui.toggle(d, "Show FPS", launcher ? "Frames per second in the corner." : null, "FPS", 0, null);
        if (launcher) ui.note(d, "Most of this can be changed during the game too: the small button at the top right.");
    }

    /** The Enhanced visual additions; they work only with the main switch on (Enhanced page). */
    static void enhancedVisuals(Ui ui, LinearLayout d, boolean launcher) {
        java.util.function.BooleanSupplier on = () -> ui.get("ENERGYANIM", 0) != 0;
        ui.toggle(d, "Rippling water", launcher ? "Enhanced: waves, sun glitter and foam on the rivers and seas." : null, "ENH_WATER", 0, on);
        ui.toggle(d, "Sky into the fog", launcher ? "Enhanced: the lower sky blends into the fog colour." : null, "ENH_SKY", 0, on);
        ui.toggle(d, "Energy walls shimmer", launcher ? "Enhanced: bright bands run up the energy barriers." : null, "ENH_BARRIER", 0, on);
        ui.toggle(d, "Soft texture seams", launcher ? "Enhanced: blurs the edges where two landscape pages meet." : null, "ENH_SEAMS", 0, on);
    }

    static void touchSettings(Ui ui, LinearLayout t, boolean hints) {
        ui.choice(t, "Touch buttons", hints ? "Automatic: they disappear while a controller is used." : null,
            "TOUCHSHOW", 1, new String[]{"Off", "Automatic", "Always"}, new int[]{0, 1, 2}, null);
        ui.slider(t, "Visibility of the buttons", null, "TOUCHALPHA", 100, 20, 100, 5, "%", () -> ui.get("TOUCHSHOW", 1) != 0);
    }

    @Override protected void original() {
        String[] k = {"HDTEXTURES", "ENERGYANIM", "ENH_BARRIER", "ENH_WATER", "ENH_HOSTAGES", "ENH_SKY", "ENH_SEAMS", "ENH_SAVEALL", "ENH_NOEXTRALOCK", "FPS", "CHEATMENU", "INFHEALTH", "INFAMMO", "VIEWDISTANCE"};
        for (String key : k) ui.set(key, key.equals("VIEWDISTANCE") ? 100 : 0);
    }
    @Override protected void reset() { ini.reset("language"); }

    // ---- benchmark and tuning (the game's --benchmark; the tuning is a row of short benchmarks with --preset, one after the other)
    private File benchFile() { return new File(dataDir(this), "benchmark.txt"); }
    private File stepFile() { return new File(dataDir(this), "tune_step.txt"); }
    private String lastBench() { String[] l = Files.read(benchFile()).trim().split("\n"); return l[l.length - 1].trim(); }

    private void tuneNext() {
        stepFile().delete();
        start("--benchmark", "--bench-secs", "8", "--preset", "" + tuneStep, "--benchout", stepFile().getPath());
    }

    @Override protected void back() {
        if (tuneStep >= 0) {
            String[] r = Files.read(stepFile()).trim().split(" ");
            stepFile().delete();
            if (r.length < 2) { tuneStep = -1; ui.ask("Tune the settings to it", "The benchmark was stopped before its end.", null, null); return; }
            double avg = Double.parseDouble(r[0]), low = Double.parseDouble(r[1]);
            int target = ui.get("TARGETFPS", 60);
            boolean ok = avg >= target && low >= target * 0.75;
            if (avg > tuneBestFps) { tuneBestFps = avg; tuneBest = tuneStep; }
            if (!ok && tuneStep + 1 < TUNE.length) { tuneStep++; tuneNext(); return; }
            int k = ok ? tuneStep : tuneBest;
            tuneStep = -1;
            ui.set("HDTEXTURES", TUNE[k][0]); ui.set("VIEWDISTANCE", TUNE[k][1]); ui.set("DETAILSIGHT", TUNE[k][2]);
            ui.ask("Tune the settings to it", Ui.t(ok ? "Set" : "The target cannot be reached; the fastest is set") + ": " + Ui.t("HD textures") + " "
                + Ui.t(TUNE[k][0] != 0 ? "on" : "off") + ", " + Ui.t("View distance") + " " + TUNE[k][1] + "%, " + Ui.t("Detail") + " " + Ui.t(DETAIL[TUNE[k][2]])
                + " (" + Math.round(ok ? avg : tuneBestFps) + " FPS)", null, null);
            return;
        }
        if (benchBefore == null) return;
        boolean done = !benchBefore.equals(lastBench() + benchFile().length());
        benchBefore = null;
        ui.ask("Run benchmark", done ? lastBench() : "The benchmark was stopped before its end.", null, null);
    }

    // ---- importing the game's files: a folder (any depth up to 3 below the chosen one) or a ZIP with the game's folder in it
    private void pickImport(Intent in, int what) {
        if (importing) return;
        try { startActivityForResult(in, what); } catch (android.content.ActivityNotFoundException e) { ui.ask("Game files", e.toString(), null, null); }
    }

    @Override protected void onActivityResult(int req, int res, Intent in) {
        if (req != IMPORT_FOLDER && req != IMPORT_ZIP) { super.onActivityResult(req, res, in); return; }
        if (res != RESULT_OK || in == null || in.getData() == null) return;
        final Uri uri = in.getData();
        importing = true;
        ui.changed();
        new Thread(() -> {
            String msg;
            try {
                boolean got = req == IMPORT_FOLDER ? scan(uri, DocumentsContract.getTreeDocumentId(uri), 0) : importZip(uri);
                msg = got ? "The game's files were imported" : "Extreme Assault was not found there (a folder with DATA and DATA.SFX in it).";
            } catch (Exception e) { msg = e.toString(); }
            final String m = msg;
            runOnUiThread(() -> {
                importing = false;
                if (isFinishing()) return;
                ui.changed();
                ui.ask("Game files", m, null, null);
            });
        }).start();
    }

    /** rel: a name relative to the game's folder */
    private static boolean wantedPath(String rel) {
        int cut = rel.indexOf('/');
        return WANTED.contains((cut < 0 ? rel : rel.substring(0, cut)).toLowerCase(Locale.ROOT));
    }

    /** The name with / separators, or null when it would leave the game's folder. */
    private static String safeName(ZipEntry e) {
        String n = e.getName().replace('\\', '/');
        return n.startsWith("/") || n.contains("../") || n.endsWith("..") || n.contains(":") ? null : n;
    }

    private boolean importZip(Uri uri) throws IOException {
        String root = null, tail = "data/level01/object.typ";
        try (ZipInputStream z = new ZipInputStream(new BufferedInputStream(getContentResolver().openInputStream(uri), 1 << 17))) {
            for (ZipEntry e; root == null && (e = z.getNextEntry()) != null; ) {
                String n = safeName(e), low = n == null ? "" : n.toLowerCase(Locale.ROOT);
                if (low.equals(tail) || low.endsWith("/" + tail)) root = n.substring(0, n.length() - tail.length());
            }
        }
        if (root == null) return false;
        try (ZipInputStream z = new ZipInputStream(new BufferedInputStream(getContentResolver().openInputStream(uri), 1 << 17))) {
            for (ZipEntry e; (e = z.getNextEntry()) != null; ) {
                String n = safeName(e);
                if (n == null || e.isDirectory() || n.endsWith("/") || !n.startsWith(root) || !wantedPath(n.substring(root.length()))) continue;
                File f = new File(dataDir(this), n.substring(root.length()));
                f.getParentFile().mkdirs();
                copy(z, f);
            }
        }
        return true;
    }

    private static void copy(InputStream i, File f) throws IOException {
        byte[] buf = new byte[1 << 17];
        try (OutputStream o = new FileOutputStream(f)) {
            for (int k; (k = i.read(buf)) > 0; ) o.write(buf, 0, k);
        }
    }

    private static final class Doc { String id, name; boolean dir; }

    private List<Doc> list(Uri tree, String id) {
        List<Doc> out = new ArrayList<>();
        try (Cursor c = getContentResolver().query(DocumentsContract.buildChildDocumentsUriUsingTree(tree, id),
                new String[]{Document.COLUMN_DOCUMENT_ID, Document.COLUMN_DISPLAY_NAME, Document.COLUMN_MIME_TYPE}, null, null, null)) {
            while (c != null && c.moveToNext()) {
                Doc d = new Doc();
                d.id = c.getString(0);
                d.name = c.getString(1);
                d.dir = Document.MIME_TYPE_DIR.equals(c.getString(2));
                // a provider's name is only a file name here, never a path
                if (d.name != null && !d.name.contains("/") && !d.name.equals("..") && !d.name.equals(".")) out.add(d);
            }
        }
        return out;
    }

    private static Doc find(List<Doc> l, String name, boolean dir) {
        for (Doc d : l) if (d.dir == dir && d.name.equalsIgnoreCase(name)) return d;
        return null;
    }

    private boolean scan(Uri tree, String id, int depth) throws IOException {
        List<Doc> l = list(tree, id);
        Doc data = find(l, "DATA", true), level = data == null ? null : find(list(tree, data.id), "LEVEL01", true);
        if (level != null && find(list(tree, level.id), "OBJECT.TYP", false) != null) {
            List<Doc> w = new ArrayList<>();
            for (Doc d : l) if (WANTED.contains(d.name.toLowerCase(Locale.ROOT))) w.add(d);
            copyDocs(tree, w, dataDir(this), 0);
            return true;
        }
        if (depth < 3) for (Doc d : l) if (d.dir && scan(tree, d.id, depth + 1)) return true;
        return false;
    }

    private void copyDocs(Uri tree, List<Doc> l, File to, int depth) throws IOException {
        if (!to.isDirectory() && !to.mkdirs()) throw new IOException(to.getPath());
        for (Doc d : l) {
            File f = new File(to, d.name);
            if (d.dir) {
                if (depth < 6) copyDocs(tree, list(tree, d.id), f, depth + 1);
            } else {
                try (InputStream i = getContentResolver().openInputStream(DocumentsContract.buildDocumentUriUsingTree(tree, d.id))) { copy(i, f); }
            }
        }
    }
}
