#!/usr/bin/env python3
"""Stage desktop archives using only the executable, notices and runtime dependencies."""

import argparse
import os
import plistlib
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
THIRD = ROOT / "third_party"
GAME = "final-fantasy-vii-pc"
TITLE = "Final Fantasy VII"


def run(*args, **kwargs):
    subprocess.run(args, check=True, **kwargs)


def notices(build, dest):
    dest.mkdir()
    deps = build / "_deps"
    for name, path in {
        "FFVII-PC": ROOT / "LICENSE",
        "PsyZ": THIRD / "psyz/LICENSE",
        "MPL-2.0": THIRD / "psyz/psyz/src/platform/LICENSE",
        "FSR1": THIRD / "psyz/psyz/src/platform/fsr1/third_party/fsr1/LICENSE.txt",
        "SDL3": THIRD / "psyz/external/SDL/LICENSE.txt",
        "libchdr": THIRD / "libchdr/LICENSE.txt",
        "LZMA": THIRD / "libchdr/deps/lzma-26.02/LICENSE",
        "Zstandard": THIRD / "libchdr/deps/zstd-1.5.7/LICENSE",
        "cJSON": deps / "ff7_json-src/LICENSE",
        "miniz": deps / "ff7_zip-src/LICENSE",
        "WebP": deps / "psyz_webp-src/COPYING",
        "WebP-patents": deps / "psyz_webp-src/PATENTS",
    }.items():
        shutil.copyfile(path, dest / (name + ".txt"))
    mini = (THIRD / "libchdr/deps/miniz-3.1.2/miniz.c").read_text()
    (dest / "miniz-libchdr.txt").write_text(mini[mini.index("/*") : mini.index("*/") + 2])


def windows_deps(exe, licenses):
    """Follow imports inside the MSYS2 toolchain only. Never copy Windows system DLLs."""
    prefix = Path(sys.executable).resolve().parents[1]
    objdump = shutil.which("llvm-objdump") or "objdump"
    todo = [exe]
    while todo:
        output = subprocess.check_output([objdump, "-p", todo.pop()], text=True)
        for name in re.findall(r"DLL Name:\s+(\S+)", output):
            src = prefix / "bin" / name
            dst = exe.parent / name
            if not src.is_file() or dst.exists():
                continue
            shutil.copyfile(src, dst)
            todo.append(dst)
            pkg = subprocess.check_output(["pacman", "-Qqo", src.as_posix()], text=True).strip()
            for item in subprocess.check_output(["pacman", "-Qlq", pkg], text=True).splitlines():
                if "/share/licenses/" in item and not item.endswith("/"):
                    rel = item.split("/share/licenses/")[1]
                    out = licenses / pkg / rel
                    out.parent.mkdir(parents=True, exist_ok=True)
                    shutil.copyfile(prefix / "share/licenses" / rel, out)


def macos(stage, build, binary, version, identity, profile, archive):
    app = stage / f"{TITLE}.app"
    contents = app / "Contents"
    mac = contents / "MacOS"
    mac.mkdir(parents=True)
    exe = mac / GAME
    shutil.copy(binary, exe)
    run("strip", "-S", exe)
    ver_src = build / "versions"
    ver_dst = mac / "versions"
    if ver_src.is_dir():
        ver_dst.mkdir(parents=True, exist_ok=True)
        for plugin in sorted(ver_src.glob("ff7_*.dylib")):
            dst = ver_dst / plugin.name
            shutil.copy(plugin, dst)
            run("strip", "-S", dst)
            run("codesign", "--force", "--options", "runtime", "--timestamp", "--sign", identity, dst)
    info = {
        "CFBundleName": TITLE,
        "CFBundleExecutable": GAME,
        "CFBundlePackageType": "APPL",
        "CFBundleIdentifier": "com.github.khasinski.final-fantasy-vii-pc",
        "CFBundleShortVersionString": version.split("-")[0],
        "CFBundleVersion": version.split("-")[0],
        "LSMinimumSystemVersion": "15.0",
        "NSHighResolutionCapable": True,
        # Keep portable data beside the signed bundle, outside Contents.
        "SDL_FILESYSTEM_BASE_DIR_TYPE": "parent",
    }
    icon = ROOT / "tools/release/icon.icns"
    if icon.is_file():
        res = contents / "Resources"
        res.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(icon, res / "icon.icns")
        info["CFBundleIconFile"] = "icon.icns"
    (contents / "Info.plist").write_bytes(plistlib.dumps(info))
    editor = ROOT / "save-editor/target/release/ff7-save-editor"
    if editor.is_file():
        ed_dst = stage / "ff7-save-editor"
        shutil.copy(editor, ed_dst)
        run("codesign", "--force", "--options", "runtime", "--timestamp", "--sign", identity, ed_dst)
    run("codesign", "--force", "--options", "runtime", "--timestamp", "--sign", identity, app)
    run("codesign", "--verify", "--strict", app)
    submission = stage.parent / "submission.zip"
    run("ditto", "-c", "-k", "--keepParent", app, submission)
    run("xcrun", "notarytool", "submit", submission, "--keychain-profile", profile, "--wait")
    run("xcrun", "stapler", "staple", app)
    run("xcrun", "stapler", "validate", app)
    run("codesign", "--verify", "--strict", app)
    run("spctl", "--assess", "--type", "execute", app)
    run("ditto", "-c", "-k", "--sequesterRsrc", "--keepParent", stage, archive)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("target", choices=["macos-arm64", "linux-arm64", "linux-x86_64", "windows-x86_64"])
    parser.add_argument("version")
    parser.add_argument("build", type=Path)
    parser.add_argument("out", type=Path)
    args = parser.parse_args()
    if not re.fullmatch(r"[0-9]+(?:\.[0-9]+)+(?:-[a-zA-Z0-9.]+)?", args.version):
        parser.error("Expected a release version such as 0.1-alpha")
    args.out.mkdir(parents=True, exist_ok=True)
    base = f"ff7-{args.target}-{args.version}"
    filename = GAME + (".exe" if args.target.startswith("windows") else "")
    binary = args.build / filename
    with tempfile.TemporaryDirectory(dir=args.out) as temp:
        stage = Path(temp) / base
        stage.mkdir()
        notices(args.build, stage / "licenses")
        shutil.copyfile(ROOT / "tools/release/PLAY.txt", stage / "PLAY.txt")
        if args.target == "macos-arm64":
            macos(
                stage,
                args.build,
                binary,
                args.version,
                os.environ["FF7_SIGN_IDENTITY"],
                os.environ["FF7_NOTARY_PROFILE"],
                stage.parent / (base + ".zip"),
            )
        else:
            exe = stage / filename
            shutil.copy(binary, exe)
            run("strip", "--strip-debug", exe)
            ver_src = args.build / "versions"
            if ver_src.is_dir():
                ver_dst = stage / "versions"
                ver_dst.mkdir(parents=True, exist_ok=True)
                ext = ".dll" if args.target.startswith("windows") else ".so"
                for plugin in sorted(ver_src.glob(f"ff7_*{ext}")):
                    dst = ver_dst / plugin.name
                    shutil.copy(plugin, dst)
                    run("strip", "--strip-debug", dst)
            ext_ed = ".exe" if args.target.startswith("windows") else ""
            editor = ROOT / f"save-editor/target/release/ff7-save-editor{ext_ed}"
            if editor.is_file():
                shutil.copy(editor, stage / editor.name)
            fmt = "gztar"
            if args.target.startswith("windows"):
                windows_deps(exe, stage / "licenses")
                fmt = "zip"
            shutil.make_archive(str(stage), fmt, root_dir=temp, base_dir=base)
        archive = Path(temp) / (base + (".tar.gz" if args.target.startswith("linux") else ".zip"))
        archive.replace(args.out / archive.name)
        print(args.out / archive.name)


if __name__ == "__main__":
    main()
