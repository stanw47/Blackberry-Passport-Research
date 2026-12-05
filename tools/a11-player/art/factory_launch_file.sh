#!/bin/sh
program=$0
scripts_dir=`dirname $program`
export PATH=/sbin:/bin:/usr/bin
if [ x$1 = x ]; then
  echo Usage : $program android-package-name
  exit 1
fi
package=$1

echo msg::invoke\\ndat::android://$package > /accounts/devuser/a11art/factory_msg.bin
