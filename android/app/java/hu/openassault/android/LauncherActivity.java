// Starts the game, imports the player's own copy of it into the app's folder, and holds the controls' settings.
package hu.openassault.android;

import android.app.*;
import android.content.*;
import android.database.Cursor;
import android.graphics.drawable.GradientDrawable;
import android.net.Uri;
import android.os.*;
import android.provider.DocumentsContract;
import android.provider.DocumentsContract.Document;
import android.view.*;
import android.widget.*;
import java.io.*;
import java.util.*;
import java.util.zip.*;

public class LauncherActivity extends Activity {
    private static final int GREEN = 0xFF1E8A52;
    /** What the game reads (names in the original's folder); nothing else is copied. */
    private static final List<String> WANTED = Arrays.asList("data", "data.sfx", "music", "hdtex", "init.cfg");

    static File dataDir(Context c) {
        File d = c.getExternalFilesDir(null);
        return d != null ? d : c.getFilesDir();
    }

    @Override protected void onResume() {
        super.onResume();
        prepare();
        build();
    }

    private static File child(File d, String name) {
        File[] l = d.listFiles();
        if (l != null) for (File f : l) if (f.getName().equalsIgnoreCase(name)) return f;
        return null;
    }

    private boolean ready() {
        File d = child(dataDir(this), "DATA"), l = d == null ? null : child(d, "LEVEL01");
        return l != null && child(l, "OBJECT.TYP") != null;
    }

    /** The translations out of the APK (after every update), (English; the player changes it in the game). */
    private void prepare() {
        try {
            long now = getPackageManager().getPackageInfo(getPackageName(), 0).lastUpdateTime;
            SharedPreferences p = getSharedPreferences("ui", MODE_PRIVATE);
            File dir = dataDir(this), lang = new File(dir, "lang"), cfg = new File(dir, "SAVEGAME/OPENASSAULT.CFG");
            if (p.getLong("lang", 0) != now || !lang.isDirectory()) {
                try (ZipInputStream z = new ZipInputStream(getAssets().open("lang.zip"))) {
                    for (ZipEntry e; (e = z.getNextEntry()) != null; ) {
                        File f = new File(lang, e.getName());
                        f.getParentFile().mkdirs();
                        copy(z, f);
                    }
                }
                p.edit().putLong("lang", now).apply();
            }
            if (!cfg.exists()) {
                cfg.getParentFile().mkdirs();
                try (OutputStream o = new FileOutputStream(cfg)) {
                    o.write(("LANGUAGE=EN\n").getBytes("US-ASCII"));
                }
            }
        } catch (Exception e) { toast(e.toString()); }
    }

    private int dp(float v) { return Math.round(v * getResources().getDisplayMetrics().density); }
    private void toast(String s) { Toast.makeText(this, s, Toast.LENGTH_LONG).show(); }

    private TextView text(String s, float sp, int color) {
        TextView t = new TextView(this);
        t.setText(s);
        t.setTextSize(sp);
        t.setTextColor(color);
        t.setGravity(Gravity.CENTER);
        return t;
    }

    private Button button(int s, boolean main, View.OnClickListener l) {
        Button b = new Button(this);
        b.setText(s);
        b.setAllCaps(false);
        b.setTextColor(0xFFFFFFFF);
        b.setTextSize(main ? 22 : 15);
        GradientDrawable g = new GradientDrawable();
        g.setCornerRadius(dp(12));
        g.setColor(main ? GREEN : 0xFF22302A);
        b.setBackground(g);
        b.setOnClickListener(l);
        return b;
    }

    private void build() {
        boolean ok = ready();
        LinearLayout root = new LinearLayout(this), bar = new LinearLayout(this);
        root.setOrientation(LinearLayout.VERTICAL);
        root.setGravity(Gravity.CENTER);
        root.setPadding(dp(40), dp(16), dp(40), dp(16));
        root.setBackgroundColor(0xFF0C1612);
        root.addView(text(getString(R.string.app_name), 34, 0xFFFFFFFF));
        root.addView(text(getString(ok ? R.string.ready : R.string.missing), 15, ok ? 0xFF8FC98F : 0xFFE0B090));
        Button play = button(R.string.play, true, v -> startActivity(new Intent(this, GameActivity.class)));
        play.setEnabled(ok);
        play.setAlpha(ok ? 1 : .35f);
        LinearLayout.LayoutParams lp = new LinearLayout.LayoutParams(dp(280), dp(72));
        lp.setMargins(0, dp(22), 0, dp(26));
        root.addView(play, lp);
        bar.setGravity(Gravity.CENTER);
        Button[] bs = {
            button(R.string.import_folder, false, v -> pick(new Intent(Intent.ACTION_OPEN_DOCUMENT_TREE).putExtra(
                    DocumentsContract.EXTRA_INITIAL_URI, DocumentsContract.buildDocumentUri(
                    "com.android.externalstorage.documents", "primary:Download")), 1)),
            button(R.string.import_zip, false, v -> pick(new Intent(Intent.ACTION_OPEN_DOCUMENT).setType("application/zip")
                    .putExtra(Intent.EXTRA_MIME_TYPES, new String[]{"application/zip", "application/x-zip-compressed"})
                    .addCategory(Intent.CATEGORY_OPENABLE), 2)),
            button(R.string.settings, false, v -> settings()),
            button(R.string.help, false, v -> new AlertDialog.Builder(this).setTitle(R.string.help)
                    .setMessage(R.string.helptext).setPositiveButton(R.string.ok, null).show())};
        for (Button b : bs) {
            LinearLayout.LayoutParams p = new LinearLayout.LayoutParams(-2, dp(50));
            p.setMargins(dp(6), 0, dp(6), 0);
            b.setPadding(dp(18), 0, dp(18), 0);
            bar.addView(b, p);
        }
        root.addView(bar);
        setContentView(root);
    }

    private void pick(Intent i, int code) {
        try { startActivityForResult(i, code); } catch (ActivityNotFoundException e) { toast(e.toString()); }
    }

    // ---- the settings (the picture's and the sound's are in the game's own menus) --------------------------------
    private void settings() {
        SharedPreferences pref = getSharedPreferences("ui", MODE_PRIVATE);
        LinearLayout l = new LinearLayout(this);
        l.setOrientation(LinearLayout.VERTICAL);
        l.setPadding(dp(24), dp(8), dp(24), 0);
        Spinner layout = spinner(l, R.string.s_layout, pref.getInt("layout", 0), R.string.s_layout_a, R.string.s_layout_b);
        Spinner sense = spinner(l, R.string.s_sense, pref.getInt("sense", 1), R.string.s_low, R.string.s_mid, R.string.s_high);
        Switch invert = sw(l, R.string.s_invert, pref.getBoolean("invert", false));
        Switch buttons = sw(l, R.string.s_buttons, pref.getBoolean("buttons", true));
        Switch vibrate = sw(l, R.string.s_vibrate, pref.getBoolean("vibrate", true));
        ScrollView s = new ScrollView(this);
        s.addView(l);
        // commit: the game runs in a process of its own and reads the file
        new AlertDialog.Builder(this).setTitle(R.string.settings).setView(s).setPositiveButton(R.string.ok, (d, w) ->
            pref.edit().putInt("layout", layout.getSelectedItemPosition()).putInt("sense", sense.getSelectedItemPosition())
                .putBoolean("invert", invert.isChecked()).putBoolean("buttons", buttons.isChecked())
                .putBoolean("vibrate", vibrate.isChecked()).commit()).show();
    }

    private Spinner spinner(LinearLayout l, int title, int now, int... values) {
        LinearLayout r = new LinearLayout(this);
        r.setGravity(Gravity.CENTER_VERTICAL);
        TextView t = new TextView(this);
        t.setText(title);
        t.setTextSize(16);
        Spinner s = new Spinner(this);
        String[] names = new String[values.length];
        for (int i = 0; i < names.length; i++) names[i] = getString(values[i]);
        s.setAdapter(new ArrayAdapter<>(this, android.R.layout.simple_spinner_dropdown_item, names));
        s.setSelection(now);
        r.addView(t, new LinearLayout.LayoutParams(0, -2, 1));
        r.addView(s);
        l.addView(r, new LinearLayout.LayoutParams(-1, dp(48)));
        return s;
    }

    private Switch sw(LinearLayout l, int title, boolean on) {
        Switch s = new Switch(this);
        s.setText(title);
        s.setTextSize(16);
        s.setChecked(on);
        l.addView(s, new LinearLayout.LayoutParams(-1, dp(48)));
        return s;
    }

    // ---- the import ---------------------------------------------------------------------------------------------
    @Override protected void onActivityResult(int req, int res, Intent in) {
        if ((req != 1 && req != 2) || res != RESULT_OK || in == null || in.getData() == null) return;
        final Uri uri = in.getData();
        final ProgressDialog pd = new ProgressDialog(this);
        pd.setCancelable(false);
        pd.setMessage("…");
        pd.show();
        new Thread(() -> {
            String msg;
            try {
                boolean got = req == 1 ? scan(uri, DocumentsContract.getTreeDocumentId(uri), 0, pd) : importZip(uri, pd);
                msg = getString(got ? R.string.found : R.string.none);
            } catch (Exception e) { msg = getString(R.string.failed, e.toString()); }
            final String m = msg;
            runOnUiThread(() -> {
                if (isDestroyed()) return;
                pd.dismiss();
                build();
                toast(m);
            });
        }).start();
    }

    /** rel: a name relative to the game's folder. */
    private static boolean wanted(String rel) {
        int cut = rel.indexOf('/');
        return WANTED.contains((cut < 0 ? rel : rel.substring(0, cut)).toLowerCase(Locale.ROOT));
    }

    /** The name with / separators, or null when it would leave the game's folder. */
    private static String safeName(ZipEntry e) {
        String n = e.getName().replace('\\', '/');
        return n.startsWith("/") || n.contains("../") || n.endsWith("..") || n.contains(":") ? null : n;
    }

    /** A zip with the game's folder at any depth: the folder that has DATA/LEVEL01/OBJECT.TYP in it. */
    private boolean importZip(Uri uri, ProgressDialog pd) throws IOException {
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
                if (n == null || e.isDirectory() || n.endsWith("/") || !n.startsWith(root) || !wanted(n.substring(root.length()))) continue;
                File f = new File(dataDir(this), n.substring(root.length()));
                f.getParentFile().mkdirs();
                write(z, f, pd);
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

    private void write(InputStream i, File f, ProgressDialog pd) throws IOException {
        runOnUiThread(() -> pd.setMessage(getString(R.string.copying, f.getName())));
        copy(i, f);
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

    private boolean scan(Uri tree, String id, int depth, ProgressDialog pd) throws IOException {
        List<Doc> l = list(tree, id);
        Doc data = find(l, "DATA", true), level = data == null ? null : find(list(tree, data.id), "LEVEL01", true);
        if (level != null && find(list(tree, level.id), "OBJECT.TYP", false) != null) {
            List<Doc> w = new ArrayList<>();
            for (Doc d : l) if (wanted(d.name)) w.add(d);
            copy(tree, w, dataDir(this), 0, pd);
            return true;
        }
        if (depth < 3) for (Doc d : l) if (d.dir && scan(tree, d.id, depth + 1, pd)) return true;
        return false;
    }

    private void copy(Uri tree, List<Doc> l, File to, int depth, ProgressDialog pd) throws IOException {
        if (!to.isDirectory() && !to.mkdirs()) throw new IOException(to.getPath());
        for (Doc d : l) {
            File f = new File(to, d.name);
            if (d.dir) {
                if (depth < 6) copy(tree, list(tree, d.id), f, depth + 1, pd);
            } else {
                try (InputStream i = getContentResolver().openInputStream(DocumentsContract.buildDocumentUriUsingTree(tree, d.id))) {
                    write(i, f, pd);
                }
            }
        }
    }
}
