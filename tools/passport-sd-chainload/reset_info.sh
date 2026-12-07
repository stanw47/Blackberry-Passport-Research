echo DATE
/base/usr/bin/python3.2 -c 'import time; print(time.time(), time.ctime())' 2>&1
echo LOG_MTIME
/base/usr/bin/python3.2 -c 'import os,time; s=os.stat("/accounts/devuser/haret/go.log"); print(s.st_mtime, time.ctime(s.st_mtime))' 2>&1
echo RESET_BUFFERS
ls /dev/shmem/slogger2 2>&1 | grep -i reset 2>&1
echo RESET_LOG
/base/bin/slog2info 2>/dev/null | grep -i -e 'hard reset' -e 'soft reset' -e watchdog 2>&1 | tail -30 2>&1
echo SLOG_ENDS
/base/bin/slog2info 2>/dev/null | sed -n '1p;$p' 2>&1
echo DONE
exit 0
