#!/bin/sh
# Guest-side touch/keyboard injection (XTEST via xdotool).
export DISPLAY=:0
touch /mnt/input.events 2>/dev/null
chmod 666 /mnt/input.events 2>/dev/null
tail -f /mnt/input.events | while read -r line; do
    set -- $line
    case "$1" in
        tap)  xdotool mousemove "$2" "$3" click 1 ;;
        move) xdotool mousemove "$2" "$3" ;;
        key)  shift; xdotool key "$@" ;;
    esac
done
