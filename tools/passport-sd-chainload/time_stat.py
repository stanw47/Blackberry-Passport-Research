import os
import time

p = '/accounts/devuser/haret/go.log'
s = os.stat(p)
print('log_mtime', s.st_mtime, time.ctime(s.st_mtime))
print('now      ', time.time(), time.ctime())
