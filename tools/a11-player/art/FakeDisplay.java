import android.os.Binder;
import android.os.IBinder;
import android.view.Display;
import android.view.SurfaceControl;

/**
 * Synthetic physical display so LocalDisplayAdapter creates a default display
 * without SurfaceFlinger.  Called from the SurfaceControl JNI overrides.
 */
public class FakeDisplay {
    private static final IBinder TOKEN = new Binder();

    public static long[] ids() {
        return new long[] { 0 };
    }

    public static IBinder token() {
        return TOKEN;
    }

    public static SurfaceControl.DisplayInfo info() {
        SurfaceControl.DisplayInfo i = new SurfaceControl.DisplayInfo();
        i.isInternal = true;
        // DisplayInfo.density is a *scale*; the framework multiplies it by
        // 160 to get densityDpi.  2.0f -> 320 dpi, 1280x720 -> 640x360 dp.
        i.density = 2.0f;
        i.secure = false;
        return i;
    }

    public static SurfaceControl.DisplayConfig[] configs() {
        SurfaceControl.DisplayConfig c = new SurfaceControl.DisplayConfig();
        c.width = 1280;
        c.height = 720;
        c.xDpi = 320f;
        c.yDpi = 320f;
        c.refreshRate = 60f;
        c.appVsyncOffsetNanos = 0;
        c.presentationDeadlineNanos = 0;
        c.configGroup = 0;
        return new SurfaceControl.DisplayConfig[] { c };
    }

    public static int activeConfig() {
        return 0;
    }

    public static int activeColorMode() {
        return Display.COLOR_MODE_NATIVE;
    }

    public static SurfaceControl.DesiredDisplayConfigSpecs desired() {
        SurfaceControl.DesiredDisplayConfigSpecs d =
                new SurfaceControl.DesiredDisplayConfigSpecs();
        d.defaultConfig = 0;
        d.primaryRefreshRateMin = 60f;
        d.primaryRefreshRateMax = 60f;
        d.appRequestRefreshRateMin = 60f;
        d.appRequestRefreshRateMax = 60f;
        return d;
    }

    public static int[] colorModes() {
        return new int[] { Display.COLOR_MODE_NATIVE };
    }

    public static Display.HdrCapabilities hdr() {
        return null;
    }
}
