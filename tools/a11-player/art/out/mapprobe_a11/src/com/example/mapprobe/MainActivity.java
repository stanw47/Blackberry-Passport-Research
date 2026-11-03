package com.example.mapprobe;

import android.app.Activity;
import android.os.Bundle;
import android.view.MotionEvent;
import android.view.View;
import android.widget.TextView;

public class MainActivity extends Activity {
    private TextView tv;

    @Override
    protected void onCreate(Bundle b) {
        super.onCreate(b);
        tv = new TextView(this);
        tv.setText("Map Probe on Android 11");
        tv.setTextSize(40);
        tv.setClickable(true);
        tv.setOnTouchListener(new View.OnTouchListener() {
            @Override
            public boolean onTouch(View v, MotionEvent e) {
                if (e.getActionMasked() == MotionEvent.ACTION_DOWN) {
                    tv.setText("Map Probe touched: "
                            + (int) e.getX() + "," + (int) e.getY());
                }
                return true;
            }
        });
        setContentView(tv);
    }
}
