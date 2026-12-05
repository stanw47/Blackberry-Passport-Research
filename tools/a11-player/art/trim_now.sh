#!/bin/sh
base=/accounts/devuser/a11art
mkdir -p "$base/unused_root/app" "$base/unused_root/priv-app" \
         "$base/unused_root/priv-app-disabled"

keep_app="A11Home MapProbe mapprobe ExtShared KeyChain CertInstaller PacProcessor"
keep_priv="PermissionController SettingsProvider Shell NetworkStack ExtServices TeleService Telecom TelephonyProvider LineageSettingsProvider FusedLocation MtpService MediaProviderLegacy ExternalStorageProvider PackageInstaller NetworkPermissionConfig StatementService DynamicSystemInstallationService"

for d in "$base"/root/app/*; do
    [ -d "$d" ] || continue
    b=${d##*/}
    case " $keep_app " in
        *" $b "*) ;;
        *) mv "$d" "$base/unused_root/app/" ;;
    esac
done

for d in "$base"/root/priv-app/*; do
    [ -d "$d" ] || continue
    b=${d##*/}
    case " $keep_priv " in
        *" $b "*) ;;
        *) mv "$d" "$base/unused_root/priv-app/" ;;
    esac
done

if [ -d "$base/root/priv-app-disabled/SystemUI" ]; then
    mv "$base/root/priv-app-disabled/SystemUI" \
       "$base/unused_root/priv-app-disabled/"
fi

# Keep the staged MapProbe path stable after trimming.
if [ -f "$base/root/app/mapprobe/mapprobe.apk" ]; then
    echo "com.example.mapprobe|com.example.mapprobe.MainActivity|$base/root/app/mapprobe/mapprobe.apk" \
        > "$base/root/app/index.txt"
fi

echo "KEPT_APP"
ls -1 "$base/root/app"
echo "KEPT_PRIV"
ls -1 "$base/root/priv-app"
echo "UNUSED_COUNT"
ls -1 "$base/unused_root/app" 2>/dev/null | wc -l
ls -1 "$base/unused_root/priv-app" 2>/dev/null | wc -l
echo DONE
