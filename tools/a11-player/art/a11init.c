/* a11init - entry point of the A11 container.
 *
 * Replaces the 4.3 player's system/bin/init.  The QNX-side android_launcher
 * execs us inside the sys.android app sandbox; we set up the A11 runtime
 * environment, start the A11 display server, start the A11 ART player, and
 * stay alive as "init" for the stock supervisor.
 *
 * The whole runtime lives inside the app tree (native/system/a11).  Only
 * mutable state (sockets, dropbox, caches) goes to the app's data dir.
 */
#include <fcntl.h>
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#define APP_ROOT "/apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns/native"
#define APP_DATA "/accounts/1000/appdata/sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data"
#define FALLBACK_DATA "/tmp/a11data"

#define LOG "/tmp/a11_init.log"

static void logf_(const char *fmt, ...)
{
    char b[1024];
    va_list ap;
    int fd, n;
    va_start(ap, fmt);
    n = vsnprintf(b, sizeof(b), fmt, ap);
    va_end(ap);
    if (n <= 0)
        return;
    fd = open(LOG, O_WRONLY | O_CREAT | O_APPEND, 0666);
    if (fd >= 0) {
        write(fd, b, (size_t)n);
        close(fd);
    }
}

static void mkdir_p(const char *path, mode_t mode)
{
    char tmp[512];
    size_t i, n;
    if (!path || !*path)
        return;
    n = strlen(path);
    if (n >= sizeof(tmp))
        return;
    memcpy(tmp, path, n + 1);
    for (i = 1; i < n; i++) {
        if (tmp[i] == '/') {
            tmp[i] = 0;
            mkdir(tmp, mode);
            tmp[i] = '/';
        }
    }
    mkdir(tmp, mode);
}

static void redirect(const char *path)
{
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (fd >= 0) {
        dup2(fd, 1);
        dup2(fd, 2);
        if (fd > 2)
            close(fd);
    }
}

static void setenvf(const char *name, const char *fmt, const char *a,
                    const char *b)
{
    char buf[2048];
    snprintf(buf, sizeof(buf), fmt, a, b);
    setenv(name, buf, 1);
}

int main(int argc, char **argv)
{
    const char *home = APP_ROOT "/system/a11";
    const char *data = getenv("A11_DATA");
    char run[512], boot[4096], libart[640];
    const char *probe;
    pid_t p;
    (void)argc;
    (void)argv;

    if (!data || !*data)
        data = APP_DATA;

    /* The app data dir must be writable.  Fall back to /tmp if the sandbox
     * path is not available (e.g. a manual root-side launch). */
    mkdir_p(data, 0777);
    mkdir_p(APP_DATA, 0777);
    if (access(data, W_OK) != 0) {
        data = FALLBACK_DATA;
        mkdir_p(data, 0777);
    }
    snprintf(run, sizeof(run), "%s/run", data);
    mkdir_p(run, 0777);
    mkdir_p(APP_ROOT "/system", 0755);

    setenv("A11_HOME", home, 1);
    setenv("A11_RUN", run, 1);
    setenv("A11_PLAYER", "1", 1);
    setenv("A11_EXTRA", "-Xint;-Xmx128m;-Xss1m;-Xverify:none;-XX:ThreadSuspendTimeout=120000", 1);
    setenv("A11_REG_ASSETS", "1", 1);
    setenv("A11_LAUNCH_DELAY", "0", 1);
    setenv("A11_TRACE_MAIN", "1", 1);
    setenv("A11_JNIPROBE", "1", 1);
    setenv("A11_NO_LOCAL_SCREEN", "1", 1);
    setenv("TMPDIR", "/tmp", 1);

    /* Build the full search path explicitly; the A11 shim must precede the
     * QNX libc so bionic entry points interpose correctly. */
    snprintf(boot, sizeof(boot),
             "%s/shim:%s/stubs:%s/libs:%s/androidlibs:%s/syslib:%s/servlibs:"
             "%s/apexroot/com.android.art/lib:/proc/boot:/lib:/usr/lib:/lib/dll",
             home, home, home, home, home, home, home);
    setenv("LD_LIBRARY_PATH", boot, 1);

    setenvf("ANDROID_ROOT", "%s/root", home, home);
    setenv("ANDROID_DATA", data, 1);
    /* Player mode needs the SQLite JNI table; libsqlite is preloaded and
     * the bionic pthread ABI is interposed in the probe before registering. */
    setenv("A11_SQLITE_REG", "1", 1);
    setenvf("ANDROID_TZDATA_ROOT", "%s/root/tzdata", home, home);
    setenvf("ANDROID_I18N_ROOT", "%s/root/i18n", home, home);
    setenv("ANDROID_ART_ROOT", "/apex/com.android.art", 1);
    setenvf("A11_APEX_ROOT", "%s/apexroot", home, home);
    setenv("A11_IMAGE", "/apex/com.android.art/javalib/boot.art", 1);

    snprintf(boot, sizeof(boot),
             "/apex/com.android.art/javalib/core-oj.jar:"
             "/apex/com.android.art/javalib/core-libart.jar:"
             "/apex/com.android.art/javalib/core-icu4j.jar:"
             "/apex/com.android.art/javalib/okhttp.jar:"
             "/apex/com.android.art/javalib/bouncycastle.jar:"
             "/apex/com.android.art/javalib/apache-xml.jar:"
             "%s/conscrypt.jar:%s/framework.jar:%s/ext.jar:"
             "%s/telephony-common.jar:%s/ims-common.jar:%s/voip-common.jar:"
             "%s/android.hidl.base-V1.0-java.jar:"
             "%s/android.hidl.manager-V1.0-java.jar:"
             "%s/android.test.base.jar:%s/android.test.mock.jar:"
             "%s/android.test.runner.jar:%s/org.apache.http.legacy.jar:"
             "%s/framework-atb-backward-compatibility.jar:"
             "%s/framework-tethering.jar:%s/framework-wifi.jar:"
             "%s/framework-statsd.jar:%s/android.net.ipsec.ike.jar:"
             "%s/faketest.jar",
             home, home, home, home, home, home, home, home, home, home, home,
             home, home, home, home, home, home, home);
    setenv("A11_BOOTCLASSPATH", boot, 1);

    snprintf(boot, sizeof(boot),
             "%s/services.jar:%s/ethernet-service.jar:"
             "%s/perm/framework-permission.jar:%s/perm/service-permission.jar",
             home, home, home, home);
    setenv("SYSTEMSERVERCLASSPATH", boot, 1);

    snprintf(boot, sizeof(boot), "%s/a11artprobe", home);
    probe = strdup(boot);
    setenv("A11_PROBE", probe, 1);
    snprintf(libart, sizeof(libart), "%s/libart.so", home);

    /* Mutable state directories used by DropBoxManagerService and the
     * fake installd socket relay. */
    snprintf(boot, sizeof(boot), "%s/system", data);
    mkdir_p(boot, 0777);
    snprintf(boot, sizeof(boot), "%s/system/dropbox", data);
    mkdir_p(boot, 0777);
    chmod(boot, 0777);
    snprintf(boot, sizeof(boot), "%s/cache", data);
    mkdir_p(boot, 0777);
    chmod(boot, 0777);

    logf_("=== a11 init pid=%d home=%s data=%s ===\n", (int)getpid(), home,
          data);
    logf_("probe=%s run=%s\n", probe, run);

    /* A11 display server owns the visible QNX window. */
    p = fork();
    if (p == 0) {
        redirect("/tmp/a11dispd.log");
        execl(APP_ROOT "/system/a11/a11dispd", "a11dispd", (char *)0);
        _exit(127);
    }
    logf_("a11dispd pid=%d\n", (int)p);
    sleep(2);

    /* A11 ART player.  argv[2] is the libart path; the probe hardcodes the
     * development payload only as a fallback. */
    p = fork();
    if (p == 0) {
        redirect("/tmp/zy_boot.txt");
        execl(probe, "a11artprobe", "player", libart, (char *)0);
        _exit(127);
    }
    logf_("player pid=%d\n", (int)p);

    /* Stay alive as init.  Reap children and log exits; a crashed player is
     * left for the supervisor so the failure is visible. */
    for (;;) {
        int st = 0;
        pid_t w = waitpid(-1, &st, WNOHANG);
        if (w > 0)
            logf_("child %d exited status=0x%x\n", (int)w, st);
        sleep(30);
    }
    return 0;
}
