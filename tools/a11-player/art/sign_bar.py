#!/usr/bin/env python3
"""Sign a BB10 BAR with our P-521 RDK key.

Produces the stock RIM BarSigner layout:
  META-INF/MANIFEST.MF   (CRLF, Archive-Asset-* sections)
  META-INF/RDK.SF        (JAR-style signature file over the manifest)
  META-INF/RDK.EC        (PKCS#7 SignedData over RDK.SF)
and matching AUTHOR.SF/AUTHOR.EC copies for the installer.
"""
import argparse
import base64
import hashlib
import os
import re
import subprocess
import sys
import tempfile
import zipfile

OPENSSL = r"C:\Program Files\Git\usr\bin\openssl.exe"


def b64(data):
    return base64.urlsafe_b64encode(data).decode().rstrip("=")


def wrap(value, width=64):
    return "\r\n ".join(value[i:i + width] for i in range(0, len(value), width))


def parse_manifest(man):
    """Return (header_bytes, [(name, section_bytes)])."""
    first = man.find(b"Archive-Asset-Name:")
    if first < 0:
        raise ValueError("manifest has no asset sections")
    header = man[:first]
    rest = man[first:]
    sections = []
    for part in re.split(rb"\r?\n\r?\n", rest):
        if not part.strip():
            continue
        m = re.search(rb"Archive-Asset-Name: (.+)", part)
        if not m:
            continue
        name = m.group(1).decode("utf-8").strip()
        sections.append((name, part + b"\r\n\r\n"))
    return header, sections


def make_sf(header, manifest, sections):
    out = []
    out.append("Signature-Version: 1.0\r\n")
    out.append("SHA-512-Digest-Manifest-Main-Attributes: %s\r\n" %
               wrap(b64(hashlib.sha512(header).digest())))
    out.append("SHA-512-Digest-Manifest: %s\r\n" %
               wrap(b64(hashlib.sha512(manifest).digest())))
    out.append("Created-By: 1.0 (RIM BarSigner Tool)\r\n\r\n")
    for name, sec in sections:
        out.append("Name: %s\r\n" % name)
        out.append("SHA-512-Digest: %s\r\n\r\n" %
                   wrap(b64(hashlib.sha512(sec).digest())))
    return "".join(out).encode("ascii")


def sign_sf(sf_path, key, cert, ec_path):
    subprocess.check_call([
        OPENSSL, "cms", "-sign", "-binary", "-noattr", "-md", "sha512",
        "-signer", cert, "-inkey", key,
        "-in", sf_path, "-outform", "DER", "-out", ec_path,
    ])


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--bar", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--init", default=None,
                    help="replace native/system/bin/init with this ELF")
    ap.add_argument("--keydir", default=os.path.join(
        os.environ["TEMP"], "opencode", "bb", "a11sign"))
    args = ap.parse_args()

    key = os.path.join(args.keydir, "rdk_key.pem")
    cert = os.path.join(args.keydir, "rdk_cert.pem")
    if not os.path.exists(key) or not os.path.exists(cert):
        print("missing key/cert in", args.keydir)
        return 2

    zin = zipfile.ZipFile(args.bar)
    names = zin.namelist()
    if "META-INF/MANIFEST.MF" not in names:
        print("no manifest")
        return 2

    raw = zin.read("META-INF/MANIFEST.MF")
    # normalize to CRLF
    man = raw.replace(b"\r\n", b"\n").replace(b"\n", b"\r\n")

    # Point the manifest's author-certificate hash at our cert's TBS.  The
    # stock launcher compares Package-Author-Certificate-Hash with the SHA-512
    # of the signing certificate's TBS (verified against the stock BAR).
    try:
        from cryptography import x509
        der = open(os.path.join(args.keydir, "rdk_cert.der"), "rb").read()
        cert_obj = x509.load_der_x509_certificate(der)
        tbs_hash = b64(hashlib.sha512(cert_obj.tbs_certificate_bytes).digest())
        man = re.sub(rb"Package-Author-Certificate-Hash: [A-Za-z0-9_\-=]+",
                     b"Package-Author-Certificate-Hash: " +
                     tbs_hash.encode("ascii"), man)
    except Exception as e:
        print("certificate hash update skipped:", e)

    header, sections = parse_manifest(man)

    init_data = None
    if args.init:
        init_data = open(args.init, "rb").read()
        ih = b64(hashlib.sha512(init_data).digest()).encode("ascii")
        fixed = []
        for name, sec in sections:
            if name == "native/system/bin/init":
                sec = re.sub(
                    rb"Archive-Asset-SHA-512-Digest: [A-Za-z0-9_\-=]+",
                    b"Archive-Asset-SHA-512-Digest: " + ih, sec)
                body = sec.rstrip(b"\r\n")
                if b"Archive-Asset-Type:" not in body:
                    body += b"\r\nArchive-Asset-Type: qnx/elf"
                sec = body + b"\r\n\r\n"
            fixed.append((name, sec))
        sections = fixed

    # Rebuild the manifest so section bytes are exactly what we sign.
    manifest = header + b"".join(s for _, s in sections)
    sf = make_sf(header, manifest, sections)

    tmp = tempfile.mkdtemp(prefix="barsign_")
    sf_path = os.path.join(tmp, "RDK.SF")
    ec_path = os.path.join(tmp, "RDK.EC")
    open(sf_path, "wb").write(sf)
    sign_sf(sf_path, key, cert, ec_path)

    # Verify our own signature before packaging.
    subprocess.check_call([
        OPENSSL, "cms", "-verify", "-inform", "DER", "-in", ec_path,
        "-content", sf_path, "-noverify", "-binary", "-out", os.devnull,
    ])

    out = zipfile.ZipFile(args.out, "w", zipfile.ZIP_DEFLATED)
    # Preserve input entries and modes, replacing META-INF signatures.
    skip = {"META-INF/MANIFEST.MF", "META-INF/RDK.SF", "META-INF/RDK.EC",
            "META-INF/AUTHOR.SF", "META-INF/AUTHOR.EC"}
    init_written = False
    for info in zin.infolist():
        if info.filename in skip:
            continue
        if info.filename == "native/system/bin/init" and init_data is not None:
            zi = zipfile.ZipInfo(info.filename)
            zi.date_time = info.date_time
            zi.external_attr = (0o100755 << 16)
            zi.compress_type = info.compress_type
            out.writestr(zi, init_data)
            init_written = True
            continue
        out.writestr(info, zin.read(info.filename))

    if init_data is not None and not init_written:
        zi = zipfile.ZipInfo("native/system/bin/init")
        zi.date_time = (2026, 11, 15, 0, 0, 0)
        zi.external_attr = (0o100755 << 16)
        zi.compress_type = zipfile.ZIP_DEFLATED
        out.writestr(zi, init_data)

    def add(name, data, mode=0o644):
        zi = zipfile.ZipInfo(name)
        zi.date_time = (2026, 11, 15, 0, 0, 0)
        zi.external_attr = (mode & 0xFFFF) << 16
        zi.compress_type = zipfile.ZIP_DEFLATED
        out.writestr(zi, data)

    add("META-INF/MANIFEST.MF", manifest)
    add("META-INF/RDK.SF", sf)
    add("META-INF/RDK.EC", open(ec_path, "rb").read())
    add("META-INF/AUTHOR.SF", sf)
    add("META-INF/AUTHOR.EC", open(ec_path, "rb").read())
    out.close()
    zin.close()
    print("signed", args.out, os.path.getsize(args.out), "bytes;",
          len(sections), "assets")
    return 0


if __name__ == "__main__":
    sys.exit(main())
