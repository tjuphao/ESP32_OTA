# Passes OTA_PASSWORD from include/secrets.h to the OTA uploader,
# so the password is only stored in one place.
import re
from pathlib import Path

Import("env")

secrets = Path(env.subst("$PROJECT_INCLUDE_DIR")) / "secrets.h"
text = secrets.read_text(encoding="utf-8") if secrets.exists() else ""
match = re.search(r'^\s*#define\s+OTA_PASSWORD\s+"([^"]*)"', text, re.MULTILINE)
if not match:
    raise SystemExit("OTA_PASSWORD not found. Copy include/secrets.example.h to include/secrets.h")

# PlatformIO adds --debug by default, which prints the password during the upload.
flags = [flag for flag in env["UPLOADERFLAGS"] if flag != "--debug"]
env.Replace(UPLOADERFLAGS=flags + ["--auth=" + match.group(1)])
