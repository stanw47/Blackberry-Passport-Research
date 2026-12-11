#!/bin/sh
{
    for p in 1 43 50 63 104; do
        echo "=== PID $p ==="
        grep -E '^(Name|State|Threads|VmRSS)' "/proc/$p/status" 2>&1
        echo "syscall: $(cat "/proc/$p/syscall" 2>&1)"
        echo "wchan: $(cat "/proc/$p/wchan" 2>&1)"
        echo "fds:"
        ls -l "/proc/$p/fd" 2>&1 | sed -n '1,25p'
        echo "stack:"
        cat "/proc/$p/stack" 2>&1 | sed -n '1,12p'
    done
    echo "=== LOADAVG ==="
    cat /proc/loadavg 2>&1
    echo "=== UPTIME ==="
    cat /proc/uptime 2>&1
    echo "=== MEMINFO ==="
    grep -E '^(MemTotal|MemFree|MemAvailable|SwapTotal|SwapFree)' /proc/meminfo 2>&1
} > /mnt/proc.txt 2>&1
