# App catalog for the Passport Linux player UI.
# Each entry: name, pkg, file, cmd, desc, size, deps (extra .apk filenames).
set apps {
    {
        name "X Terminal"
        pkg "xterm"
        file "xterm-391-r0.apk"
        cmd "xterm -fa Monospace -fs 12"
        desc "Lightweight X11 terminal emulator."
        size "319 KiB"
        deps {}
    }
    {
        name "X Eyes"
        pkg "xeyes"
        file "xeyes-1.3.0-r0.apk"
        cmd "xeyes"
        desc "Classic X11 demo; eyes follow the pointer."
        size "11 KiB"
        deps {}
    }
    {
        name "X Calculator"
        pkg "xcalc"
        file "xcalc-1.1.2-r0.apk"
        cmd "xcalc"
        desc "Scientific calculator for X11."
        size "20 KiB"
        deps {}
    }
    {
        name "X Font Selector"
        pkg "xfontsel"
        file "xfontsel-1.1.1-r0.apk"
        cmd "xfontsel"
        desc "Point-and-click X11 font browser."
        size "20 KiB"
        deps {libintl-0.22.5-r0.apk}
    }
    {
        name "X Message"
        pkg "xmessage"
        file "xmessage-1.0.6-r0.apk"
        cmd {xmessage "Hello from Linux on the Passport"}
        desc "Display a message or query in a window."
        size "9 KiB"
        deps {}
    }
    {
        name "Process Monitor"
        pkg "htop"
        file "htop-3.3.0-r0.apk"
        cmd "xterm -e htop"
        desc "Interactive process and CPU viewer."
        size "130 KiB"
        deps {}
    }
}
