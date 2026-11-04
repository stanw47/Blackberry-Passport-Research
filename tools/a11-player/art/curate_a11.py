#!/usr/bin/env python3
"""Curate the A11 minimal manifest and audit numbers from the raw outputs."""
import os
import re

HERE = os.path.dirname(os.path.abspath(__file__))
PRIV = os.path.normpath(os.path.join(
    HERE, "..", "..", "..", "notes", "private", "runtime-audit"))
INV = os.path.join(PRIV, "a11_tree_inventory.txt")
MAN = os.path.join(PRIV, "a11_minimal_manifest.txt")
TOP = os.path.join(HERE, "out", "a11player_top")


def load_inv():
    rows = []
    for line in open(INV, encoding="utf-8"):
        if line.startswith("source|"):
            continue
        p = line.rstrip("\n").split("|")
        if len(p) < 6:
            continue
        rows.append({"source": p[0], "path": p[1], "size": int(p[2]),
                     "manifest": p[3] == "1", "loaded": p[4] == "1"})
    return rows


def load_manifest_top():
    top, section = [], ""
    for line in open(MAN, encoding="utf-8"):
        s = line.rstrip("\n")
        if s.startswith("["):
            section = s
        elif section == "[top]" and s:
            top.append(s)
    return top


def main():
    rows = load_inv()
    top_manifest = load_manifest_top()
    top = {r["path"]: r for r in rows if r["source"] == "top"}
    root = {r["path"]: r for r in rows if r["source"] == "root"}
    src = {r["path"]: r for r in rows if r["source"] == "src"}
    # top required from the existing manifest entries
    top_req = set()
    top_arm = set()
    top_ignore = set()
    for line in top_manifest:
        if "|source=?" in line:
            p = line.split("|")[0]
            if p.startswith("apexroot/") and "/arm/" in p:
                top_arm.add(p)
            else:
                top_ignore.add(p)
            continue
        p = line.split("|")[0]
        top_req.add(p)
    # runtime tools/scripts that are not libraries
    tools = ["a11artprobe", "a11dispd", "faketest.jar", "run_zygote.sh",
             "a11_boot.sh", "a11boot_start.sh", "a11_incoming.sh",
             "a11_restore_43.sh"]
    cond_tools = ["a11shell", "resttest.jar"]
    for t in tools:
        if t in top:
            top_req.add(t)
    for t in cond_tools:
        if t in top:
            pass  # conditional; listed separately
    top_full = sum(r["size"] for r in top.values())
    top_req_size = sum(top[r]["size"] for r in top_req if r in top)
    top_req_src = sum(src[os.path.basename(r)]["size"] for r in top_req
                      if r not in top and os.path.basename(r) in src)
    top_unused = sum(r["size"] for r in top.values() if r["path"] not in top_req)
    # root required
    root_req = set()
    for p, r in root.items():
        rr = p[5:] if p.startswith("root/") else p
        if rr.startswith("app/A11Home/") and not rr.endswith(".old"):
            root_req.add(p)
        elif rr.startswith("app/MapProbe/"):
            root_req.add(p)
        elif rr.startswith("etc/permissions/"):
            root_req.add(p)
        elif rr == "framework/framework-res.apk":
            root_req.add(p)
        elif rr.startswith("i18n/"):
            root_req.add(p)
        elif rr.startswith("data/"):
            root_req.add(p)
        elif rr.startswith("tzdata/"):
            root_req.add(p)
        elif rr.startswith("system_ext/"):
            root_req.add(p)
        elif "/" not in rr and rr != "root":
            root_req.add(p)
    root_cond = set()
    for p, r in root.items():
        rr = p[5:] if p.startswith("root/") else p
        if rr == "framework/org.lineageos.platform-res.apk":
            root_cond.add(p)
        elif rr.startswith("fonts/"):
            root_cond.add(p)
    root_unused = set(root) - root_req - root_cond
    root_full = sum(r["size"] for r in root.values())
    root_req_size = sum(root[r]["size"] for r in root_req)
    root_cond_size = sum(root[r]["size"] for r in root_cond)
    root_unused_size = sum(root[r]["size"] for r in root_unused)
    # write curated manifest
    with open(os.path.join(PRIV, "a11_minimal_manifest_curated.txt"), "w",
              encoding="utf-8") as f:
        f.write("[top_required]\n")
        for r in sorted(top_req):
            if r in top:
                f.write("%s|%d\n" % (r, top[r]["size"]))
            else:
                f.write("%s|source-fix\n" % r)
        f.write("\n[top_required_arm_layout]\n")
        for r in sorted(top_arm):
            f.write("%s|source=out/image/%s\n" % (
                r, os.path.basename(r)))
        f.write("\n[top_conditional]\n")
        for r in sorted(cond_tools):
            if r in top:
                f.write("%s|%d\n" % (r, top[r]["size"]))
        f.write("\n[root_required]\n")
        for r in sorted(root_req):
            f.write("%s|%d\n" % (r, root[r]["size"]))
        f.write("\n[root_conditional]\n")
        for r in sorted(root_cond):
            f.write("%s|%d\n" % (r, root[r]["size"]))
    with open(os.path.join(PRIV, "a11_minimal_root_curated.txt"), "w",
              encoding="utf-8") as f:
        for r in sorted(root_req):
            f.write("%s|%d|required\n" % (r, root[r]["size"]))
        for r in sorted(root_cond):
            f.write("%s|%d|conditional\n" % (r, root[r]["size"]))
        for r in sorted(root_unused):
            f.write("%s|%d|unused\n" % (r, root[r]["size"]))
    total_full = top_full + root_full
    total_req = top_req_size + top_req_src + root_req_size
    total_cond = root_cond_size
    total_unused = total_full - total_req - total_cond
    with open(os.path.join(PRIV, "a11_audit_numbers.txt"), "w",
              encoding="utf-8") as f:
        f.write("A11 audit numbers\n")
        f.write("top_full_bytes=%d files=%d\n" % (top_full, len(top)))
        f.write("top_required_bytes=%d files=%d\n" % (
            top_req_size + top_req_src, len(top_req)))
        f.write("top_unused_bytes=%d files=%d\n" % (
            top_unused, len([r for r in top if r not in top_req])))
        f.write("top_tools_required_bytes=%d\n" % sum(
            top[t]["size"] for t in tools if t in top))
        f.write("apex_arm_layout_files=%d\n" % len(top_arm))
        f.write("root_full_bytes=%d files=%d\n" % (
            root_full, len(root)))
        f.write("root_required_bytes=%d files=%d\n" % (
            root_req_size, len(root_req)))
        f.write("root_conditional_bytes=%d files=%d\n" % (
            root_cond_size, len(root_cond)))
        f.write("root_unused_bytes=%d files=%d\n" % (
            root_unused_size, len(root_unused)))
        f.write("total_full_bytes=%d\n" % total_full)
        f.write("total_required_bytes=%d\n" % total_req)
        f.write("total_conditional_bytes=%d\n" % total_cond)
        f.write("total_unused_bytes=%d\n" % total_unused)
        f.write("required_pct=%.1f unused_pct=%.1f\n" % (
            100.0 * total_req / total_full,
            100.0 * total_unused / total_full))
    print("top req=%d unused=%d root req=%d cond=%d unused=%d total=%d req=%d unused=%d" % (
        top_req_size + top_req_src, top_unused, root_req_size,
        root_cond_size, root_unused_size, total_full, total_req,
        total_unused))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
