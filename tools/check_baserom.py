"""Checks that the retail executable in baserom/ is the expected one (SCUS_975.01, or the version named in VERSION)."""
import hashlib
import os
import pathlib
import sys

EXPECTED = {
    "SCUS_975.01": "475f5225b1be4890e114063ece0578baa3dce89d",  # NTSC-U
    "SCES_536.42": "1820c036efc563dc05a69f142f99cbfa2a44d54d",  # PAL (En, Fr, De, Es, It)
    "SCPS_150.96": "07a3711c8a7785b663c6094ffe32371ee659410e",  # NTSC-J (Japan and Asia)
}
version = os.environ.get("VERSION") or "SCUS_975.01"
if version not in EXPECTED:
    sys.exit(f"unknown version {version}: one of {', '.join(EXPECTED)}")
path = pathlib.Path(__file__).resolve().parent.parent / "baserom" / version
if not path.exists():
    sys.exit(f"missing: {path} (copy the executable from your own disc)")
sha1 = hashlib.sha1(path.read_bytes()).hexdigest()
if sha1 != EXPECTED[version]:
    sys.exit(f"SHA-1 {sha1} does not match {EXPECTED[version]}: wrong version or modified file")
print(f"baserom OK: {version} {sha1}")
