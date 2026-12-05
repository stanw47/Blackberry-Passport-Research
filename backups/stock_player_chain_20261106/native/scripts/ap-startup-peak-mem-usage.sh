##
## This script restarts android player and calculates the peak memory usage
## during startup and for the 60 seconds after boot complete.
##

# kill AP
echo "killing AP and sleeping 5 seconds"
slay init
slay shrimp
sleep 5

# get baseline free memory
freemem1=`pidin info | grep FreeMem | sed 's/.*FreeMem://' | sed 's/Mb.*//'`
minfree=$freemem1
echo "baseline free memory = $freemem1"

# start AP
starttime=`date -t`
echo "msg::start\ndat::sys.android.gYABgKAOw1czN6neiAT72SGO.ns,ORIENTATION=0\nid::blah" > /pps/services/launcher/control

# calculate the memory used while booting
while [ true ]; do
    freemem2=`pidin info | grep FreeMem | sed 's/.*FreeMem://' | sed 's/Mb.*//'`
    if [ freemem2 -lt minfree ]
    then
        now=`date -t`
        minfree=$freemem2
        echo "peak memory = $((freemem1 - minfree))Mb at $((now - starttime))s"
    fi
    if [ -a /pps/services/android/status ];
    then
        if [ `cat /pps/services/android/status | grep running` ]
        then
            echo "AP running"
            break
        fi
    fi
    sleep 0.2
done

minfreeBoot=$minfree
echo ""
echo "max memory used so far = $((freemem1 - minfree))Mb"
echo ""

# calculate the memory used for the next 60 seconds after booting
echo "Calculating memory usage for 60 seconds after booting"
t0=`date -t`
while [ true ]; do
    now=`date -t`
    freemem2=`pidin info | grep FreeMem | sed 's/.*FreeMem://' | sed 's/Mb.*//'`
    if [ freemem2 -lt minfree ]
    then
        minfree=$freemem2
        echo "peak memory = $((freemem1 - minfree))Mb at $((now - starttime))s"
    fi
    if [ $((now - t0)) -gt 60 ]
    then
        break
    fi
    sleep 0.1
done

echo ""
echo "peak memory during boot = $((freemem1 - minfreeBoot))Mb"
echo "peak memory = $((freemem1 - minfree))Mb"
echo ""

