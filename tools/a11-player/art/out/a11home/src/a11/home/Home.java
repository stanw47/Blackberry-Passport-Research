package a11.home;

import android.app.Activity;
import android.os.Bundle;
import android.view.View;
import android.widget.TextView;

public class Home extends Activity {
    @Override
    protected void onCreate(Bundle b) {
        super.onCreate(b);
        System.err.println("A11HOME onCreate start");
        TextView tv = new TextView(this);
        tv.setText("Android 11 on QNX");
        tv.setTextSize(30);
        tv.setPadding(40, 80, 40, 40);
        setContentView(tv);
        try {
            Class<?> bridge = Class.forName("A11Bridge");
            bridge.getMethod("setHomeView", View.class).invoke(null, tv);
        } catch (Throwable t) {
            t.printStackTrace();
        }
    }
}