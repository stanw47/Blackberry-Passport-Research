import re, sys, os, collections

d = sys.argv[1]
out = sys.argv[2]

def blocks(path):
    """top-level (non-indented, non-comment, non-empty) lines = block names"""
    names = []
    for line in open(path, encoding="utf-8", errors="replace"):
        if not line.strip() or line[0] in " \t#":
            continue
        names.append(line.split()[0])
    return names

acl = blocks(os.path.join(d, "sys.acl"))
res = blocks(os.path.join(d, "sys.res"))
res_lines = open(os.path.join(d, "sys.res"), encoding="utf-8", errors="replace").read().splitlines()
allow = [l for l in res_lines if l.strip().startswith("allow")]
deny = [l for l in res_lines if l.strip().startswith("deny")]
prompt = [l for l in res_lines if l.strip().startswith("prompt")]
acl_lines = open(os.path.join(d, "sys.acl"), encoding="utf-8", errors="replace").read().splitlines()
inherit = [l for l in acl_lines if "inherit" in l]

def block_text(path, name, n=14):
    lines = open(path, encoding="utf-8", errors="replace").read().splitlines()
    start = None
    for i, l in enumerate(lines):
        if l.strip() == name and not l.startswith(" "):
            start = i
            break
    if start is None:
        return ""
    outl = [lines[start]]
    for l in lines[start + 1:]:
        if l and not l.startswith((" ", "\t")):
            break
        outl.append(l)
    return "\n".join(outl[:n])

mac = open(os.path.join(d, "mac_permissions.xml"), encoding="utf-8", errors="replace").read()
signers = re.findall(r"<signer\b", mac)
perms = re.findall(r'name="android\.permission\.[A-Z_]+"', mac)

lines = []
lines.append("# QNX / Android policy surface")
lines.append("")
lines.append("Pulled from the live device (`/etc/authman/*`, `/etc/system/config/*`, the")
lines.append("player's `system/etc/security`).")
lines.append("")
lines.append("## authman (QNX capability MAC) — the real gate")
lines.append("")
lines.append(f"- `sys.acl`: **{len(acl)} capability definitions**, {len(inherit)} `inherit` ability lines")
lines.append(f"- `sys.res`: **{len(res)} capability allow-lists**; {len(allow)} `allow`, {len(deny)} `deny`, {len(prompt)} `prompt` rules")
lines.append(f"- `authman.cfg`: PPS control whitelist (username → commands) + privileged dnames")
lines.append(f"- `launcher_caps`: {len(open(os.path.join(d,'launcher_caps')).read().splitlines())} lines mapping capability → supplementary group offset")
lines.append("")
lines.append("### `android_player` in sys.acl")
lines.append("")
lines.append("```")
lines.append(block_text(os.path.join(d, "sys.acl"), "android_player"))
lines.append("```")
lines.append("")
lines.append("### `android_player` in sys.res")
lines.append("")
lines.append("```")
lines.append(block_text(os.path.join(d, "sys.res"), "android_player"))
lines.append("```")
lines.append("")
lines.append("## Android-side security")
lines.append("")
lines.append("`system/etc/security/` contains:")
lines.append("")
lines.append("- `mac_permissions.xml` — %d `<signer>` blocks, %d permission names" % (len(signers), len(set(perms))))
lines.append("- `cacerts/`, `otacerts.zip`")
lines.append("- **no `system/etc/selinux/` directory and no `sepolicy` file** → the Android")
lines.append("  userland in the player runs **without an SELinux policy**; access control")
lines.append("  is imposed by QNX authman abilities, not by Android SELinux.")
lines.append("")
lines.append("`sud.cfg`:")
lines.append("")
lines.append("```")
lines.append(open(os.path.join(d, "sud.cfg")).read().strip())
lines.append("```")
lines.append("")
lines.append("## Implication for a replacement player")
lines.append("")
lines.append("A replacement runs under the same `android_player` capability; the")
lines.append("authority it receives is exactly the sys.acl block above, and the only")
lines.append("per-name gate is the one-line `allow` in sys.res.")

open(out, "w", encoding="utf-8").write("\n".join(lines) + "\n")
print("acl blocks:", len(acl), "res blocks:", len(res), "allow:", len(allow), "deny:", len(deny))
print("signers:", len(signers), "perms:", len(set(perms)))
