#!/usr/bin/env python3
"""Decode the ANDROID_URI handoff captured from BB10's navigatorshell.

BB10 passes the URI with the tail encoded as %26dname%3D...%26perimeter%3D.
The A11 runtime shell must unquote it, then use package/activity-name to
launch the requested app directly.
"""
import re
import sys
import urllib.parse


def main(path):
    text = open(path, encoding="utf-8", errors="replace").read()
    uris = re.findall(r"ANDROID_URI=(\S+)", text)
    seen = set()
    for raw in uris:
        if raw in seen:
            continue
        seen.add(raw)
        decoded = urllib.parse.unquote(raw)
        u = urllib.parse.urlparse(decoded)
        params = urllib.parse.parse_qs(u.query, keep_blank_values=True)
        print("raw      :", raw)
        print("decoded  :", decoded)
        print("scheme   :", u.scheme)
        print("package  :", u.netloc)
        print("activity :", (params.get("activity-name") or [""])[0])
        print("dname    :", (params.get("dname") or [""])[0])
        print("perimeter:", (params.get("perimeter") or [""])[0])
        print()


if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else "out/a11shell.log")
