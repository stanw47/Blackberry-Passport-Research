package a11.home;

import android.app.Activity;
import android.os.Bundle;
import android.graphics.Color;
import android.view.Gravity;
import android.view.View;
import android.widget.Button;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.TextView;

import java.io.BufferedReader;
import java.io.FileReader;

public class Home extends Activity {
    private LinearLayout list;
    private Button firstApp;

    @Override
    protected void onCreate(Bundle b) {
        super.onCreate(b);
        System.err.println("A11HOME onCreate start");

        LinearLayout content = new LinearLayout(this);
        content.setOrientation(LinearLayout.VERTICAL);
        content.setBackgroundColor(0xFFF2F2F2);

        TextView title = new TextView(this);
        title.setText("Android 11 on QNX");
        title.setTextSize(30);
        title.setTextColor(Color.rgb(32, 32, 32));
        title.setPadding(40, 36, 40, 12);
        content.addView(title);

        TextView subtitle = new TextView(this);
        subtitle.setText("Staged apps");
        subtitle.setTextSize(18);
        subtitle.setTextColor(Color.rgb(96, 96, 96));
        subtitle.setPadding(40, 0, 40, 8);
        content.addView(subtitle);

        list = new LinearLayout(this);
        list.setOrientation(LinearLayout.VERTICAL);
        list.setPadding(24, 0, 24, 24);
        content.addView(list);
        loadApps();

        ScrollView scroll = new ScrollView(this);
        scroll.setBackgroundColor(0xFFF2F2F2);
        scroll.addView(content);
        setContentView(scroll);

        try {
            Class<?> bridge = Class.forName("A11Bridge");
            bridge.getMethod("setHomeView", View.class).invoke(null, scroll);
            System.err.println("A11HOME home view set");
        } catch (Throwable t) {
            t.printStackTrace();
        }

        if ("1".equals(System.getenv("A11_TESTTOUCH"))) {
            new android.os.Handler(android.os.Looper.getMainLooper())
                    .postDelayed(new Runnable() {
                @Override
                public void run() {
                    try {
                        System.err.println("A11HOME click begin");
                        if (firstApp != null) {
                            boolean ok = firstApp.performClick();
                            System.err.println("A11HOME click first app ok=" + ok);
                        } else {
                            System.err.println("A11HOME click no button");
                        }
                    } catch (Throwable t) {
                        t.printStackTrace();
                    }
                }
            }, 3000);
        }
        if ("1".equals(System.getenv("A11_TESTCLICK"))) {
            new android.os.Handler(android.os.Looper.getMainLooper())
                    .postDelayed(new Runnable() {
                @Override
                public void run() {
                    openApp("com.example.mapprobe",
                            "com.example.mapprobe.MainActivity");
                }
            }, 3000);
        }
    }

    private void openApp(String pkg, String act) {
        System.err.println("A11HOME launch " + pkg + "/" + act);
        try {
            Class<?> bridge = Class.forName("A11Bridge");
            bridge.getMethod("launchApp", String.class, String.class)
                    .invoke(null, pkg, act);
        } catch (Throwable t) {
            t.printStackTrace();
        }
    }

    private void loadApps() {
        int count = 0;
        java.util.HashSet<String> seen = new java.util.HashSet<String>();
        try {
            BufferedReader br = new BufferedReader(new FileReader(
                    "/accounts/devuser/a11art/root/app/index.txt"));
            String line;
            while ((line = br.readLine()) != null) {
                String[] p = line.trim().split("\\|");
                if (p.length < 3 || p[0].length() == 0
                        || p[1].length() == 0 || "a11.home".equals(p[0]))
                    continue;
                String key = p[0].trim() + "|" + p[1].trim();
                if (!seen.add(key))
                    continue;
                addAppButton(p[0].trim(), p[1].trim());
                count++;
            }
            br.close();
        } catch (Throwable t) {
            System.err.println("A11HOME index: " + t);
        }
        if (count == 0) {
            /* Keep the first app test reachable even if index.txt is empty. */
            addAppButton("com.example.mapprobe",
                    "com.example.mapprobe.MainActivity");
            TextView none = new TextView(this);
            none.setText("No index entries; showing MapProbe fallback.");
            none.setTextSize(14);
            none.setPadding(16, 12, 16, 12);
            list.addView(none);
        }
    }

    private void addAppButton(final String pkg, final String act) {
        Button b = new Button(this);
        b.setText(pkg);
        b.setAllCaps(false);
        b.setTextSize(20);
        b.setGravity(Gravity.CENTER_VERTICAL);
        b.setPadding(24, 8, 24, 8);
        b.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                openApp(pkg, act);
            }
        });
        list.addView(b);
        if (firstApp == null) {
            firstApp = b;
        }
    }
}
