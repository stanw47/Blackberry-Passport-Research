#!/usr/bin/env python3
"""Extract one method body from a dexdump -d report.

Usage:
  extract_method.py <dump> <class-descriptor> <method-name> [out]

Streams the UTF-16 report, finds the class, then prints the method block from
its `name :` line to the next method/class boundary.
"""
import re
import sys

CLASS_RE = re.compile(r"Class descriptor\s*:\s*'(L[^']+;)'")
METHOD_RE = re.compile(r"name\s*:\s*'([^']+)'")


def main():
    if len(sys.argv) < 4:
        print(__doc__)
        return 2
    dump, target_class, target_method = sys.argv[1:4]
    out_path = sys.argv[4] if len(sys.argv) > 4 else None
    out = open(out_path, "w", encoding="utf-8") if out_path else sys.stdout

    in_class = False
    in_method = False
    found = False
    try:
        with open(dump, encoding="utf-16") as f:
            for line in f:
                m = CLASS_RE.search(line)
                if m:
                    if in_method:
                        in_method = False
                    in_class = m.group(1) == target_class
                    if in_class:
                        out.write("\n### %s\n" % target_class)
                if in_class:
                    m = METHOD_RE.search(line)
                    if m:
                        if in_method and m.group(1) != target_method:
                            in_method = False
                        if m.group(1) == target_method:
                            in_method = True
                            found = True
                            out.write("\n#### %s\n" % target_method)
                    if in_method:
                        out.write(line)
        if not found:
            out.write("\n### NOT FOUND %s :: %s\n" % (target_class, target_method))
    finally:
        if out_path:
            out.close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
