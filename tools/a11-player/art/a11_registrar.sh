#!/bin/sh
# a11_registrar.sh - answer the stock BB10 installer's Apk2Bar request by
# running the A11 on-device manifest/icon generator directly in the player
# domain.  Runs inside the stock sys.android player boundary (a11core).
LOG=/dev/shmem/a11_registrar.log
DIR=/pps/system/android/upd/current
REQ=/dev/shmem/a11_manifest_request
RESP=/dev/shmem/a11_manifest_response
SRC=/accounts/devuser/a11art

echo "=== a11 registrar start pid=$$ ===" >> "$LOG" 2>/dev/null

while true; do
    for f in "$DIR"/apk_manifest_*; do
        [ -f "$f" ] || continue
        /usr/bin/grep -q '^apk::create_manifest' "$f" 2>/dev/null || continue

        uri=`sed -n 's/^uri:://p' "$f" 2>/dev/null | sed -n '1p'`
        if [ -z "$uri" ]; then
            echo "$(date) $f missing uri" >> "$LOG" 2>/dev/null
            continue
        fi
        dir=${uri#file://}
        if [ "$dir" = "$uri" ]; then
            dir=$uri
        fi
        case "$dir" in
            /var/android/?*) ;;
            *)
                echo "$(date) $f bad dir $dir" >> "$LOG" 2>/dev/null
                continue
                ;;
        esac

        id="${f##*/}.$$.$(date +%s)"
        rm -f "$REQ" "$RESP" 2>/dev/null
        echo "id=$id" > "$REQ" 2>/dev/null
        echo "dir=$dir" >> "$REQ" 2>/dev/null
        chmod 666 "$REQ" 2>/dev/null
        echo "$(date) request $id dir=$dir" >> "$LOG" 2>/dev/null

        chmod -R a+rwX "$dir" 2>/dev/null

        /bin/sh "$SRC/a11_manifest_once.sh" \
            "$id" "$dir" >> "$LOG" 2>&1

        n=0
        result=""
        while [ $n -lt 120 ]; do
            rid=""
            if [ -f "$RESP" ]; then
                rid=`sed -n 's/^id=//p' "$RESP" 2>/dev/null | sed -n '1p'`
                if [ "$rid" = "$id" ]; then
                    result=`sed -n 's/^result=//p' "$RESP" 2>/dev/null | sed -n '1p'`
                    break
                fi
            fi
            sleep 1
            n=`expr $n + 1`
        done

        if [ -z "$result" ]; then
            result="failure 5"
            echo "$(date) request $id timeout" >> "$LOG" 2>/dev/null
        fi

        echo "apk::done_manifest" > "$f" 2>/dev/null
        echo "result::$result" >> "$f" 2>/dev/null
        echo "uri::$uri" >> "$f" 2>/dev/null
        echo "$(date) response $id result=$result" >> "$LOG" 2>/dev/null
        rm -f "$REQ" "$RESP" 2>/dev/null
    done

    for f in "$DIR"/apk_cleanup_*; do
        [ -f "$f" ] || continue
        /usr/bin/grep -q '^apk::cleanup_manifest' "$f" 2>/dev/null || continue
        uri=`sed -n 's/^uri:://p' "$f" 2>/dev/null | sed -n '1p'`
        dir=${uri#file://}
        case "$dir" in
            /var/android/?*)
                rm -rf "$dir" 2>/dev/null
                echo "$(date) cleanup $dir" >> "$LOG" 2>/dev/null
                ;;
        esac
        rm -f "$f" 2>/dev/null
    done

    sleep 1
done
