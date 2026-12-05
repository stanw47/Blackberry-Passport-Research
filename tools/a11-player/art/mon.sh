#!/bin/sh
# mon.sh - start the ART probe and sample its state for 60 seconds.
cd /accounts/devuser/a11art
export LD_LIBRARY_PATH=/accounts/devuser/a11art/shim:/accounts/devuser/a11art/libs
export ANDROID_ROOT=/accounts/devuser/a11art/root
export A11_BOOTCLASSPATH=/accounts/devuser/a11art/jars/core-oj.jar:/accounts/devuser/a11art/jars/core-libart.jar:/accounts/devuser/a11art/jars/core-icu4j.jar:/accounts/devuser/a11art/jars/okhttp.jar:/accounts/devuser/a11art/jars/bouncycastle.jar:/accounts/devuser/a11art/jars/apache-xml.jar:/accounts/devuser/a11art/jars/framework.jar:/accounts/devuser/a11art/jars/ext.jar:/accounts/devuser/a11art/jars/telephony-common.jar:/accounts/devuser/a11art/jars/voip-common.jar:/accounts/devuser/a11art/jars/ims-common.jar:/accounts/devuser/a11art/jars/framework-atb-backward-compatibility.jar
ulimit -c 0
rm -f mon.txt runmon.txt
./a11artclean create > runmon.txt 2>&1 &
p=$!
echo "started pid=$p" > mon.txt
n=0
while [ $n -lt 20 ]
do
  sleep 3
  echo "--- t=$((n*3)) ---" >> mon.txt
  if [ -d /proc/$p ]
  then
    /bin/pidin -p $p >> mon.txt 2>&1
  else
    echo "gone rc=unknown" >> mon.txt
    break
  fi
  n=$((n+1))
done
echo "=== final log ===" >> mon.txt
tail -10 runmon.txt >> mon.txt
