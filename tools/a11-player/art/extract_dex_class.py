#!/usr/bin/env python3
"""Stream a dexdump report and print the full text of selected classes.

Usage:
  extract_dex_class.py <dump> <class-descriptor> [<class-descriptor> ...]

Only one class is printed at a time.  The report is UTF-16LE from the
Windows dexdump; Python's 'utf-16' codec handles the BOM.  We stream so the
283 MB framework dump does not have to be held in memory.
"""
import re
import sys

CLASS_RE = re.compile(r"Class descriptor\s*:\s*'(L[^']+;)'")


def main():
    if len(sys.argv) < 3:
        print(__doc__)
        return 2
    dump = sys.argv[1]
    targets = set(sys.argv[2:])
    active = None
    found = set()
    with open(dump, encoding="utf-16") as f:
        for line in f:
            m = CLASS_RE.search(line)
            if m:
                name = m.group(1)
                if active is not None and name != active:
                    active = None
                if name in targets:
                    active = name
                    found.add(name)
                    print("\n### %s" % name)
            if active is not None:
                sys.stdout.write(line)
    missing = targets - found
    if missing:
        print("\n### NOT FOUND: %s" % ", ".join(sorted(missing)), file=sys.stderr)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
