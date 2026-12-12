#!/bin/sh
# Run one touch/key/scroll line from the player.  The player writes
# /mnt/input.line.  Every X call is wrapped in timeout: a wedged X server or
# slow app must never leave the guest serial shell blocked.
export DISPLAY=:0
line=$(cat /mnt/input.line 2>/dev/null)
set -- $line
case "$1" in
    tap)
        timeout 5 xdotool mousemove "$2" "$3" click 1
        ;;
    move)
        timeout 5 xdotool mousemove "$2" "$3"
        ;;
    key)
        shift
        for k in "$@"; do
            case "$k" in
                0xff51) timeout 5 xdotool key Left ;;
                0xff52) timeout 5 xdotool key Up ;;
                0xff53) timeout 5 xdotool key Right ;;
                0xff54) timeout 5 xdotool key Down ;;
                0xff0d) timeout 5 xdotool key Return ;;
                0xff09) timeout 5 xdotool key Tab ;;
                0xff08) timeout 5 xdotool key BackSpace ;;
                0xff1b) timeout 5 xdotool key Escape ;;
                0x20)   timeout 5 xdotool key space ;;
                0x*)
                    dec=$((k))
                    if [ "$dec" -ge 32 ] && [ "$dec" -le 126 ]; then
                        oct=$(printf '%03o' "$dec")
                        ch=$(printf "\\$oct")
                        timeout 5 xdotool type --clearmodifiers "$ch"
                    fi
                    ;;
                *) timeout 5 xdotool key "$k" 2>/dev/null ;;
            esac
        done
        ;;
    scroll)
        if [ $# -ge 4 ]; then
            timeout 5 xdotool mousemove "$2" "$3"
            dy=$4
        else
            dy=$3
        fi
        if [ "$dy" -gt 0 ]; then
            timeout 5 xdotool click 5
        elif [ "$dy" -lt 0 ]; then
            timeout 5 xdotool click 4
        fi
        ;;
esac
