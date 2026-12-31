# SPDX-License-Identifier: GPL-3.0-only
"""Compare public Pages responses with the final packaged site."""
import hashlib
import json
import os
from pathlib import Path
import re
import time
from urllib.request import Request, urlopen

FILES = {"emu/": "emu/index.html", "manager/": "manager/index.html",
         "cheatsheet.pdf": "cheatsheet.pdf"}


def digest(route, data, tag):
    if route.endswith("/"):
        versions = re.findall(rb"\bv\d+\.\d+\.\d+\b", data)
        if tag.encode() not in versions:
            raise ValueError(f"{route}: expected {tag}, found {versions[:3]}")
    elif not data.startswith(b"%PDF-"):
        raise ValueError(f"{route}: missing PDF header")
    return hashlib.sha256(data).hexdigest()


def verify(site, tag, expected):
    if set(expected) != set(FILES):
        raise ValueError("Missing packaged file checksums")
    deadline = time.monotonic() + 720
    pending = set(FILES)
    while pending:
        for route in sorted(pending):
            try:
                request = Request(site.rstrip("/") + "/" + route,
                                  headers={"Cache-Control": "no-cache"})
                with urlopen(request, timeout=15) as response:
                    actual = digest(route, response.read(), tag)
                if actual != expected[route]:
                    raise ValueError(f"SHA-256 {actual} differs from package")
                print(f"Verified {route} for {tag}: {actual}", flush=True)
                pending.remove(route)
            except (OSError, ValueError) as error:
                print(f"Waiting for {route}: {error}", flush=True)
        if pending:
            if time.monotonic() >= deadline:
                raise SystemExit(f"Pages still differs from {tag}: {sorted(pending)}")
            time.sleep(20)


if __name__ == "__main__":
    tag = os.environ["EXPECTED_TAG"]
    if "SITE_URL" in os.environ:
        verify(os.environ["SITE_URL"], tag, json.loads(os.environ["EXPECTED_HASHES"]))
    else:
        hashes = {route: digest(route, Path("build/pages", name).read_bytes(), tag)
                  for route, name in FILES.items()}
        with open(os.environ["GITHUB_OUTPUT"], "a") as out:
            print("hashes=" + json.dumps(hashes), file=out)
