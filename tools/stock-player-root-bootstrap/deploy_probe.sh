#!/var/android/a11root/ksh
LOG=/var/android/deploy_probe.log
exec > $LOG 2>&1
APP=/apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns
echo "=== deploy probe ==="
/base/bin/__apps <<'EOF'
APP=/apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns
ls -l "$APP/native/scripts/start-android-core.sh" 2>&1
cp -f "$APP/native/scripts/start-android-core.sh" /var/android/start-android-core.backup.sh
cp -f /var/android/start_probe.sh "$APP/native/scripts/start-android-core.sh"
chmod 777 "$APP/native/scripts/start-android-core.sh"
rm -f /tmp/android_core_started_by_player
ls -l "$APP/native/scripts/start-android-core.sh" /var/android/start-android-core.backup.sh 2>&1
sed -n '1,3p' "$APP/native/scripts/start-android-core.sh" 2>&1
exit
EOF
rm -f /var/android/start_probe.log
ls -l /var/android/start_probe.sh 2>&1
echo done
exit 0
