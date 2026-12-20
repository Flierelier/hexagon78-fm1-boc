#!/usr/bin/env python3
"""
Build Hexagon-78 ULTIMATE (.fwsc) for M-VAVE FM-1 (JieLi AC791N / pi32v2)
Uses felucca-bsp hardware drivers, update loader, and fm1pkg.py packager.

Requirements:
  - JIELI_TOOLCHAIN (default: ~/.jieli/toolchain)
  - AC79_SDK        (default: ~/.jieli/ac79-sdk)
  - Docker OR Podman on macOS (native on Linux x86-64)
"""
import os
import platform
import re
import shutil
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
FW1  = ROOT / "firmware_fm1"
BASE = ROOT / "fm1_base"
BSP  = BASE / "firmware" / "bsp"
OUT  = ROOT / "build_fm1"
LDR  = OUT / "loader"

sys.path.insert(0, str(BASE / "tools"))
sys.path.insert(0, str(BSP / "tools"))
import fm1pkg  # noqa: E402
import lz4blk  # noqa: E402

APP_XIP     = 0x02000120
APP_SLOT    = fm1pkg.APP_SLOT
LOADER_LOAD = 0x01C0A800
LOADER_NAME = b"usb_hid_ota.bin"
PRODUCT     = "FM-1_778"
DOCKER_IMG  = os.environ.get("JIELI_DOCKER_IMAGE", "debian:bookworm-slim")


def get_toolchain():
    tc = Path(os.environ.get("JIELI_TOOLCHAIN", Path.home() / ".jieli" / "toolchain")).resolve()
    if not (tc / "pi32v2" / "bin" / "clang").exists():
        raise SystemExit(f"Toolchain not found at {tc}. Run fm1_base/tools/get_toolchain.sh first.")
    return tc


def get_sdk():
    sdk = Path(os.environ.get("AC79_SDK", Path.home() / ".jieli" / "ac79-sdk")).resolve()
    if not (sdk / "cpu" / "wl82" / "tools" / "uboot.boot").exists():
        raise SystemExit(f"AC79 SDK not found at {sdk}. Run fm1_base/firmware/bsp/tools/get_sdk.sh first.")
    return sdk


def container_cmd():
    if platform.system() == "Linux" and platform.machine() in ("x86_64", "AMD64"):
        return None
    for exe in ("docker", "podman"):
        if shutil.which(exe):
            return exe
    raise SystemExit("Neither docker nor podman found. Install Docker Desktop or Podman (brew install podman).")


def run_tc(tool, *args):
    rel = [str(Path(a).resolve().relative_to(ROOT)) if isinstance(a, Path) else a for a in args]
    if tool == "cc":
        tool, rel = "pi32v2/bin/clang", ["-target", "pi32v2", *rel]
    ct = container_cmd()
    tc = get_toolchain()
    if ct:
        cmd = [
            ct, "run", "--rm", "--platform", "linux/amd64",
            "-v", f"{ROOT}:/work",
            "-v", f"{tc}:/opt/jieli:ro",
            "-w", "/work",
            DOCKER_IMG, f"/opt/jieli/{tool}", *rel
        ]
    else:
        cmd = [str(tc / tool), *rel]
    r = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)
    if r.returncode != 0:
        sys.stderr.write(r.stdout + r.stderr)
        raise SystemExit(f"Toolchain step failed: {tool}")
    if r.stderr.strip():
        sys.stderr.write(r.stderr)
    return r.stdout


def crc16(d, c=0):
    for b in d:
        c ^= b << 8
        for _ in range(8):
            c = ((c << 1) ^ 0x1021) if c & 0x8000 else c << 1
        c &= 0xFFFF
    return c


def ldr_head(dcrc, a, b, attr, name):
    body = struct.pack("<HIIBBH16s", dcrc, a, b, attr, 0, 0, name)
    return struct.pack("<H", crc16(body)) + body


def ldr_wrap(image):
    blocks = bytearray()
    for i in range(0, len(image), 4096):
        raw = image[i:i + 4096]
        c = lz4blk.compress(raw)
        blocks += struct.pack("<II", len(c), len(raw)) + c
    inner = ldr_head(crc16(image), len(image), LOADER_LOAD, 0, LOADER_NAME)
    body = inner + bytes(blocks)
    return ldr_head(crc16(body), 0x20, len(body), 0x41, LOADER_NAME) + body


def build_loader():
    LDR.mkdir(parents=True, exist_ok=True)
    lsrc = BASE / "firmware" / "loader"
    inc = [
        f"-I{(BASE / 'firmware' / 'hal').relative_to(ROOT)}",
        f"-I{(BSP / 'chip').relative_to(ROOT)}",
        f"-I{(BSP / 'boards' / 'fm1').relative_to(ROOT)}",
        f"-I{(BASE / 'firmware' / 'src').relative_to(ROOT)}",
    ]
    flags = ["-Os", "-ffunction-sections", "-fno-builtin", "-Wall", "-Wno-unused-function", *inc]
    run_tc("cc", "-c", lsrc / "crt0_ldr.S", "-o", LDR / "crt0_ldr.o")
    run_tc("cc", *flags, "-c", lsrc / "loader.c", "-o", LDR / "loader.o")
    elf = LDR / "loader.elf"
    run_tc("pi32v2/bin/ld", "--gc-sections", "-e", "_start", "-T", lsrc / "loader.ld",
           LDR / "crt0_ldr.o", LDR / "loader.o", "-o", elf)
    run_tc("common/bin/objcopy", "-O", "binary", "-j", ".text", elf, LDR / "loader.bin")
    image = (LDR / "loader.bin").read_bytes()
    ota = ldr_wrap(image)
    (LDR / "ota.bin").write_bytes(ota)
    print(f"  [OK] ota.bin built ({len(ota)} bytes)")
    return ota


def symv(syms, name):
    m = re.search(r"^([0-9a-f]+) .*\s" + name + r"$", syms, re.M)
    if not m:
        raise SystemExit(f"Missing linker symbol: {name}")
    return int(m.group(1), 16)


def build_app():
    OUT.mkdir(parents=True, exist_ok=True)
    inc = [
        f"-I{(BASE / 'firmware' / 'hal').relative_to(ROOT)}",
        f"-I{(BSP / 'chip').relative_to(ROOT)}",
        f"-I{(BSP / 'boards' / 'fm1').relative_to(ROOT)}",
        "-Isrc",
    ]
    cflags = [
        "-mcpu=r3", "-O3", "-fno-math-errno", "-fno-trapping-math",
        "-ffunction-sections", "-fno-builtin",
        "-Wall", "-Wno-unused-function", "-Wno-initializer-overrides",
        "-Wno-unused-parameter", *inc
    ]
    run_tc("cc", "-mcpu=r3", "-c", BSP / "chip" / "crt0.S",    "-o", OUT / "crt0.o")
    run_tc("cc", "-mcpu=r3", "-c", BSP / "chip" / "fm1_vec.S", "-o", OUT / "fm1_vec.o")
    run_tc("cc", "-mcpu=r3", "-c", BSP / "chip" / "fm1_isr.S", "-o", OUT / "fm1_isr.o")
    run_tc("cc", *cflags, "-c", FW1 / "hexagon78_fm1.c", "-o", OUT / "hexagon78_fm1.o")

    elf = OUT / "hexagon78.elf"
    rt_lib = str(get_toolchain() / "pi32v2" / "lib" / "r3" / "libcompiler_rt.a")
    if container_cmd():
        rt_lib = "/opt/jieli/pi32v2/lib/r3/libcompiler_rt.a"
    run_tc("pi32v2/bin/ld", "--gc-sections", "-T", FW1 / "app.ld",
           OUT / "crt0.o", OUT / "fm1_vec.o", OUT / "fm1_isr.o", OUT / "hexagon78_fm1.o",
           rt_lib, "-o", elf)

    run_tc("common/bin/objcopy", "-O", "binary", "-j", ".text",     elf, OUT / "text.bin")
    run_tc("common/bin/objcopy", "-O", "binary", "-j", ".data",     elf, OUT / "data.bin")
    run_tc("common/bin/objcopy", "-O", "binary", "-j", ".ram_text", elf, OUT / "ramtext.bin")
    syms = run_tc("common/bin/objdump", "-t", elf)
    rt   = run_tc("common/bin/objdump", "-d", "-mcpu=r3", "-j", ".ram_text", elf)
    # Audit: check if any slow software float/div helpers got pulled in from libcompiler_rt
    sw_helpers = sorted(set(re.findall(r"\s(__[a-z0-9_]+(?:sf3|df3|si3|di3))\b", syms)))
    if sw_helpers:
        print(f"  [INFO] compiler_rt helpers linked: {', '.join(sw_helpers)}")
    else:
        print("  [OK] ZERO software float/div helpers linked (100% hardware FPU!)")

    start = symv(syms, "_start")
    assert start == APP_XIP, f"_start={start:#x} != {APP_XIP:#x}"

    img = bytearray((OUT / "text.bin").read_bytes())
    for sect, lname in (("ramtext.bin", "_rt_load"), ("data.bin", "_data_load")):
        load = symv(syms, lname)
        blob = (OUT / sect).read_bytes() if (OUT / sect).exists() else b""
        if blob:
            assert load - APP_XIP >= len(img), f"{lname} overlaps image"
            img += b"\xff" * (load - APP_XIP - len(img)) + blob
    img += b"\xff" * (-len(img) % 4)
    (OUT / "hexagon78.bin").write_bytes(img)

    # Safety audits
    assert len(img) <= APP_SLOT, f"Image {len(img)} exceeds APP_SLOT {APP_SLOT}"
    assert not re.search(r"\bcall\b", rt), ".ram_text must not contain XIP calls!"
    ram_used  = symv(syms, "_bss_end")  - 0x01C08000
    pool_used = symv(syms, "_pool_end") - symv(syms, "_pool_start")
    print(f"  [OK] hexagon78.bin: {len(img)} B / {APP_SLOT} B XIP Flash ({len(img)*100.0/APP_SLOT:.1f}%)")
    print(f"  [OK] RAM (.data+.bss): {ram_used} B / 73728 B ({ram_used*100.0/73728:.1f}%)")
    print(f"  [OK] POOL (.pool):     {pool_used} B / 368640 B ({pool_used*100.0/368640:.1f}%)")
    return bytes(img)


def main():
    print("=== Building Hexagon-78 ULTIMATE (.fwsc) for M-VAVE FM-1 ===")
    sdk = get_sdk()
    fm1pkg.SDK = sdk
    ota = build_loader()
    img = build_app()
    pkg = fm1pkg.ufw(fm1pkg.flash_image(img, fm1pkg.KEY), ota, PRODUCT)
    out_fwsc = OUT / "hexagon78.fwsc"
    out_fwsc.write_bytes(pkg)
    print(f"\n  [SUCCESS] Flashable firmware ready: {out_fwsc} ({len(pkg)} bytes, ID={PRODUCT})")
    print("  Install via USB-MIDI:")
    print(f"    python3 {BSP / 'tools' / 'fm1_install.py'} {out_fwsc}")


if __name__ == "__main__":
    main()
