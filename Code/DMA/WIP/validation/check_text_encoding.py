"""Reject non-UTF-8 text and common UTF-8/Windows-1252 decoding damage."""
# Dave Williams, DitroniX 2019-2026 (ditronix.net)
# IPEM S3-AI DMA example suite version: 0.1.0-wip.1
# Project: https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor
# Guides: https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Mode
import argparse
import html
import json
from pathlib import Path
import re

# Publication scan scope: inspect text/source files, leaving binary downloads
# unchanged. Skip build caches and private/local-session evidence directories.
TEXT_SUFFIXES = {".md", ".html", ".htm", ".txt", ".yaml", ".yml", ".json", ".py", ".ini", ".h", ".cpp", ".css", ".js", ".mjs", ".xml"}
SKIP = {".git", ".pio", ".esphome", "node_modules", "__pycache__", "local-session", "references"}
# Escapes keep the checker itself free of the damaged character sequences.
CONTINUATIONS = "".join(bytes([n]).decode("cp1252", errors="ignore") for n in range(0x80, 0xC0))
CONT = "[" + re.escape(CONTINUATIONS) + "]"
BAD = re.compile(r"[\u00c2-\u00df]" + CONT + r"|[\u00e0-\u00ef]" + CONT + r"{2}|[\u00f0-\u00f4]" + CONT + r"{3}|\u00e2\u20ac|\ufffd")


# Return (number checked, findings) for one file or directory. Decode as UTF-8
# with an optional BOM, then inspect HTML-unescaped text so entity-encoded
# mojibake cannot pass by hiding behind otherwise valid UTF-8 bytes.
def scan(root):
    if not root.exists():
        raise FileNotFoundError(root)
    errors, checked = [], 0
    paths = [root] if root.is_file() else root.rglob("*")
    for path in paths:
        if not path.is_file() or path.suffix.lower() not in TEXT_SUFFIXES or SKIP.intersection(path.parts):
            continue
        checked += 1
        try:
            text = path.read_text(encoding="utf-8-sig")
        except UnicodeError:
            errors.append(f"{path}: not valid UTF-8")
            continue
        for number, line in enumerate(text.splitlines(), 1):
            if BAD.search(html.unescape(line)):
                errors.append(f"{path}:{number}: possible character-encoding damage")
    return checked, errors


# Normal mode fails publication on findings. --report-only records the wider,
# separately scoped audit; missing paths and unexpected read errors still fail.
def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("paths", nargs="+", type=Path)
    parser.add_argument("--report", type=Path)
    parser.add_argument("--report-only", action="store_true", help="Record findings for a separately scoped audit without blocking publication")
    args = parser.parse_args()
    total, errors = 0, []
    for path in args.paths:
        count, found = scan(path)
        total += count
        errors += found
    print(f"Checked {total} text files; {len(errors)} encoding errors.")
    for error in errors:
        print(error)
    if args.report:
        args.report.parent.mkdir(parents=True, exist_ok=True)
        args.report.write_text(json.dumps({"checked_files": total, "errors": errors}, indent=2, ensure_ascii=False), encoding="utf-8")
    raise SystemExit(bool(errors) and not args.report_only)


if __name__ == "__main__":
    main()
