#!/bin/sh
# Gracefully stop Android Player and all dependencies.

# Kill system_server; everything else will die after that
echo shrink:-16 > /dev/android/lowmemorykiller
