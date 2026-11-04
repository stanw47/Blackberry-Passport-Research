#!/usr/bin/env python3
"""Generate a stub libandroid_servers.so.

The real library pulls in ~230 HIDL/AIDL libraries and crashes while loading
them.  For bring-up we only need the JNI method tables so that calls like
VibratorService.vibratorInit() and InputManagerService.nativeInit() resolve.
This script parses services.jar, finds every native method declared by a
class under com/android/server/, and emits a JNI_OnLoad that registers each
of them against a generic stub with the correct return type.
"""
import struct
import sys
import zipfile

ACC_NATIVE = 0x0100

PRIM = {
    "V": "V", "Z": "Z", "B": "B", "C": "C", "S": "S",
    "I": "I", "J": "J", "F": "F", "D": "D",
}


class Dex:
    def __init__(self, d):
        self.d = d

    def u32(self, off):
        return struct.unpack_from("<I", self.d, off)[0]

    def u16(self, off):
        return struct.unpack_from("<H", self.d, off)[0]

    def uleb(self, off):
        r = 0
        sh = 0
        while True:
            b = self.d[off]
            off += 1
            r |= (b & 0x7f) << sh
            if not (b & 0x80):
                break
            sh += 7
        return r, off

    def string(self, idx):
        off = self.u32(self.u32(60) + 4 * idx)
        n, off = self.uleb(off)
        end = self.d.index(b"\0", off)
        return self.d[off:end].decode("utf-8", "replace")

    def type_str(self, idx):
        return self.string(self.u32(self.u32(68) + 4 * idx))

    def proto_sig(self, idx):
        base = self.u32(76)
        ret_idx = self.u32(base + 12 * idx + 4)
        params_off = self.u32(base + 12 * idx + 8)
        ret = self.type_str(ret_idx)
        parts = []
        if params_off:
            n = self.u32(params_off)
            for i in range(n):
                t = self.u16(params_off + 4 + 2 * i)
                parts.append(self.type_str(t))
        return "(" + "".join(parts) + ")" + ret

    def classes(self):
        base = self.u32(100)
        n = self.u32(96)
        for i in range(n):
            off = base + 32 * i
            cls_idx = self.u32(off)
            data_off = self.u32(off + 24)
            yield cls_idx, data_off


def type_to_java(t):
    if t.startswith("L") and t.endswith(";"):
        return t[1:-1]
    return t


def ret_fn(sig):
    ret = sig[sig.rindex(")") + 1:]
    if ret == "V":
        return "j_void"
    if ret == "Z":
        return "j_bool"
    if ret == "J":
        return "j_long"
    if ret in ("F",):
        return "j_float"
    if ret in ("D",):
        return "j_double"
    if ret.startswith("L") or ret.startswith("["):
        return "j_obj"
    return "j_int"


def parse(path):
    z = zipfile.ZipFile(path)
    out = {}
    for name in z.namelist():
        if not (name.startswith("classes") and name.endswith(".dex")):
            continue
        dex = Dex(z.read(name))
        for cls_idx, data_off in dex.classes():
            desc = dex.type_str(cls_idx)
            if not desc.startswith("Lcom/android/server/"):
                continue
            if not data_off:
                continue
            o = data_off
            sf, o = dex.uleb(o)
            inf, o = dex.uleb(o)
            dm, o = dex.uleb(o)
            vm, o = dex.uleb(o)
            for _ in range(sf + inf):
                _, o = dex.uleb(o)
                _, o = dex.uleb(o)
            methods = []
            for _ in range(dm + vm):
                diff, o = dex.uleb(o)
                acc, o = dex.uleb(o)
                code, o = dex.uleb(o)
                methods.append((acc, code))
            # method_idx_diff is relative; need the running base per class
            # (restart the numbering for direct and virtual separately).
            # Re-parse because the diff base resets for virtual methods.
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
                if not (acc & ACC_NATIVE):
                    continue
                mo = dex.u32(92) + 8 * midx
                cls_i = dex.u16(mo)
                proto_i = dex.u16(mo + 2)
                name_i = dex.u32(mo + 4)
                mname = dex.string(name_i)
                msig = dex.proto_sig(proto_i)
                out.setdefault(desc, []).append((mname, msig))
    return out


def main():
    jar = sys.argv[1]
    dst = sys.argv[2]
    classes = parse(jar)
    total = sum(len(v) for v in classes.values())
    print("classes=%d methods=%d" % (len(classes), total))
    lines = []
    lines.append("#include <time.h>")
    lines.append("extern int nanosleep(const struct timespec *, struct timespec *);")
    lines.append("typedef struct { const char *name; const char *sig; void *fn; } JM;")
    lines.append("static void j_void(void) {}")
    lines.append("static int j_int(void) { return 0; }")
    lines.append("static int j_wait_alarm(void) {")
    lines.append("  struct timespec ts;")
    lines.append("  ts.tv_sec = 0;")
    lines.append("  ts.tv_nsec = 200 * 1000 * 1000;")
    lines.append("  nanosleep(&ts, 0);")
    lines.append("  return 0;")
    lines.append("}")
    lines.append("static long long j_long(void) { return 1; }")
    lines.append("static int j_bool(void) { return 0; }")
    lines.append("static float j_float(void) { return 0.0f; }")
    lines.append("static double j_double(void) { return 0.0; }")
    lines.append("static void *j_obj(void) { return 0; }")
    regs = []
    idx = 0
    for desc, methods in sorted(classes.items()):
        java = type_to_java(desc)
        arr = "m%d" % idx
        idx += 1
        lines.append("static const JM %s[] = {" % arr)
        for mname, msig in methods:
            fn = "j_wait_alarm" if mname == "waitForAlarm" else ret_fn(msig)
            lines.append('  {"%s","%s",(void*)&%s},' % (mname, msig, fn))
        lines.append("};")
        regs.append((java, arr, len(methods)))
    lines.append("static void *(*FindClass)(void*,const char*);")
    lines.append("static int (*RegisterNatives)(void*,void*,const void*,int);")
    lines.append("static void (*ExceptionClear)(void*);")
    lines.append("int JNI_OnLoad(void *vm, void *reserved) {")
    lines.append("  void ***vt = *(void ****)vm;")
    lines.append("  void *(*GetEnv)(void*,void**,int) = (void*(*)(void*,void**,int))vt[6];")
    lines.append("  void *env = 0;")
    lines.append("  (void)reserved;")
    lines.append("  if (GetEnv(vm, &env, 0x00010006) != 0 || !env) return 0x00010006;")
    lines.append("  void **t = *(void ***)env;")
    lines.append("  FindClass = (void*(*)(void*,const char*))t[6];")
    lines.append("  RegisterNatives = (int(*)(void*,void*,const void*,int))t[215];")
    lines.append("  ExceptionClear = (void(*)(void*))t[17];")
    for java, arr, n in regs:
        # avoid the descriptor form; FindClass wants the internal name
        lines.append('  { void *c = FindClass(env, "%s"); if (c) { RegisterNatives(env, c, %s, %d); } if (ExceptionClear) ExceptionClear(env); }'
                     % (java, arr, n))
    lines.append("  return 0x00010006;")
    lines.append("}")
    open(dst, "w").write("\n".join(lines) + "\n")
    print("wrote", dst)


if __name__ == "__main__":
    main()
