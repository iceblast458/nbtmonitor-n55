# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 HUCraft
# build NBTmonitor and put its files where the installer takes them from: build/payload/
# usage: python tools/build/build.py [--hmi-libs local/hmi-libs]
import argparse
from datetime import datetime, timezone
from hashlib import sha256
import json
from pathlib import Path
import shutil
import subprocess
import sys

REPOSITORY = Path(__file__).resolve().parents[2]
PAYLOAD = REPOSITORY / "build" / "payload"
FILES = ("libDpf.so", "Dpf.xml", "Dpf_ALL_Texts.zip", "Dpf_ALL_Images.zip", "nbt_sport", "nbt_dpf", "dids.cfg",
         "Dpf.manifest", "symbols.txt")
# the sizes above which iDrive leaves a page out
LIMITS = {"Dpf.xml": 100000, "Dpf_ALL_Images.zip": 900000}


def collect(built):
    """Copies the built files and writes the list the installer checks them against."""
    shutil.rmtree(PAYLOAD, ignore_errors=True)
    PAYLOAD.mkdir(parents=True)
    sums = {}
    for name in FILES:
        data = (built / name).read_bytes()
        if not data or len(data) >= LIMITS.get(name, len(data) + 1):
            raise SystemExit("%s is empty or too large for iDrive: %d bytes" % (name, len(data)))
        (PAYLOAD / name).write_bytes(data)
        sums[name] = sha256(data).hexdigest()
    version = json.loads((REPOSITORY / "package.json").read_text(encoding="utf-8"))["version"]
    built_at = datetime.now(timezone.utc).isoformat(timespec="seconds")
    listing = {"version": version, "built": built_at, "files": sums}
    (PAYLOAD / "payload.json").write_text(json.dumps(listing, indent=2) + "\n", encoding="utf-8")


def main():
    parser = argparse.ArgumentParser(description="Build NBTmonitor for the installer.")
    parser.add_argument("--hmi-libs", type=Path, default=REPOSITORY / "local" / "hmi-libs",
                        help="folder with libAppFramework.A.so and libCoreFramework.A.so from the head unit")
    args = parser.parse_args()
    command = [sys.executable, "-B", str(REPOSITORY / "apps" / "dpf" / "build.py"), "--fw", str(args.hmi_libs)]
    subprocess.run(command, cwd=REPOSITORY, check=True)
    collect(REPOSITORY / "build" / "dpf" / "page" / "payload")
    print("Done: %s\nNow start the installer with: npm start" % PAYLOAD)


if __name__ == "__main__":
    main()
