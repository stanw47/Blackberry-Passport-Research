#!/bin/sh
#
# To be called directly from the Android "laucher" code.
#

# return an error on any failure
set -e

#both the wrapper script and the actual script MUST reside in the same directory.
path=`dirname $0`

#redirect both stdout and stderr. This avoids io redirection performance issues with QNX 
$path/restart-android-core.sh 2>/dev/null  1>/dev/null

