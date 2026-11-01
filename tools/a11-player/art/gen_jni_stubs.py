#!/usr/bin/env python3
"""Generate JNI stub tables for selected framework classes.

Usage: gen_jni_stubs.py <jar> <out.h> <descriptor> [<descriptor> ...]

Emits per-class JNINativeMethod tables whose implementations are generic
return-type stubs, plus install_extra_jni(JNIEnv*).  Used to fake the
SurfaceControl/SurfaceControl$Transaction native surface at the Java
boundary when there is no SurfaceFlinger.
"""
import os
import sys
import zipfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gen_servers_stub as g


def ret_fn(sig):
    ret = sig[sig.rindex(")") + 1:]
    if ret == "V":
        return "j_void"
    if ret == "Z":
        return "j_bool"
    if ret == "J":
        return "j_long"
    if ret == "F":
        return "j_float"
    if ret == "D":
        return "j_double"
    if ret.startswith("L") or ret.startswith("["):
        return "j_obj"
    return "j_int"


def parse(jar, wanted):
    z = zipfile.ZipFile(jar)
    out = {w: [] for w in wanted}
    for name in z.namelist():
        if not (name.startswith("classes") and name.endswith(".dex")):
            continue
        dex = g.Dex(z.read(name))
        base = dex.u32(100)
        n = dex.u32(96)
        for i in range(n):
            off = base + 32 * i
            cls_idx = dex.u32(off)
            data_off = dex.u32(off + 24)
            if not data_off:
                continue
            desc = dex.type_str(cls_idx)
            if desc not in out:
                continue
            o = data_off
            sf, o = dex.uleb(o)
            inf, o = dex.uleb(o)
            dm, o = dex.uleb(o)
            vm, o = dex.uleb(o)
            for _ in range(sf + inf):
                _, o = dex.uleb(o)
                _, o = dex.uleb(o)
            mid_base = 0
            entries = []
            for _ in range(dm):
                diff, o = dex.uleb(o)
                mid_base += diff
                acc, o = dex.uleb(o)
                _, o = dex.uleb(o)
                entries.append((mid_base, acc))
            mid_base = 0
            for _ in range(vm):
                diff, o = dex.uleb(o)
                mid_base += diff
                acc, o = dex.uleb(o)
                _, o = dex.uleb(o)
                entries.append((mid_base, acc))
            for midx, acc in entries:
                if not (acc & 0x100):
                    continue
                mo = dex.u32(92) + 8 * midx
                proto = dex.u16(mo + 2)
                mname = dex.string(dex.u32(mo + 4))
                msig = dex.proto_sig(proto)
                out[desc].append((mname, msig))
    return out


def main():
    jar, dst = sys.argv[1], sys.argv[2]
    wanted = sys.argv[3:]
    classes = parse(jar, wanted)
    lines = []
    lines.append("static void j_void(void) {}")
    lines.append("static int j_int(void) { return 0; }")
    lines.append("static long long j_long(void) { return 0x1000; }")
    lines.append("static int j_bool(void) { return 0; }")
    lines.append("static float j_float(void) { return 0.0f; }")
    lines.append("static double j_double(void) { return 0.0; }")
    lines.append("static void *j_obj(void) { return 0; }")
    tables = []
    idx = 0
    for desc in wanted:
        methods = classes.get(desc) or []
        if not methods:
            continue
        arr = "jx%d" % idx
        idx += 1
        lines.append("static const struct { const char *name; const char *sig; void *fn; } %s[] = {" % arr)
        for m, s in methods:
            lines.append('  {"%s","%s",(void*)&%s},' % (m, s, ret_fn(s)))
        lines.append("};")
        java = desc[1:-1] if desc.startswith("L") and desc.endswith(";") else desc
        tables.append((java, arr, len(methods)))
    lines.append("static void install_extra_jni(void *env) {")
    lines.append("  void **t = *(void ***)env;")
    lines.append("  void *(*FindClass)(void*,const char*) = (void*(*)(void*,const char*))t[6];")
    lines.append("  int (*RegisterNatives)(void*,void*,const void*,int) = (int(*)(void*,void*,const void*,int))t[215];")
    lines.append("  void (*ExceptionClear)(void*) = (void(*)(void*))t[17];")
    for java, arr, n in tables:
        # One method at a time: a single signature mismatch must not prevent
        # the rest (notably nativeCreate) from being registered.
        lines.append('  { void *c = FindClass(env, "%s"); int i, ok = 0, bad = 0;' % java)
        lines.append('    if (c) { for (i = 0; i < %d; i++) { if (RegisterNatives(env, c, &%s[i], 1) == 0) ok++; else { bad++; ExceptionClear(env); } } }' % (n, arr))
        lines.append('    else { bad = -1; }')
        lines.append('    { char b[96]; int k = snprintf(b, sizeof(b), "JX %s ok=%%d bad=%%d\\n", ok, bad); if (k > 0) write(2, b, (size_t)k); }' % java)
        lines.append('    ExceptionClear(env); }')
    lines.append("}")
    open(dst, "w").write("\n".join(lines) + "\n")
    total = sum(len(v) for v in classes.values())
    print("classes=%d methods=%d -> %s" % (len(tables), total, dst))


if __name__ == "__main__":
    main()
