"""Reject non-UTF-8 text and common UTF-8/Windows-1252 decoding damage."""
# Dave Williams, DitroniX 2019-2026 (ditronix.net)
# IPEM S3-AI DMA example suite version: 0.1.0-wip.1
# Project: https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor
# Guides: https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Mode
import argparse
import html
from pathlib import Path
import re

TEXT_SUFFIXES = {".md", ".html", ".htm", ".txt", ".yaml", ".yml", ".json", ".py", ".ini", ".h", ".cpp", ".css", ".js", ".mjs", ".xml"}
SKIP = {".git", ".pio", ".esphome", "node_modules", "__pycache__", "local-session", "references"}
# Escapes keep the checker itself free of the damaged character sequences.
BAD = re.compile(r"\u00c2[\u00a0-\u00bf]|\u00e2\u20ac|\u00c3[\u0080-\u00bf]|\ufffd")


def scan(root):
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


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("paths", nargs="+", type=Path)
    args = parser.parse_args()
    total, errors = 0, []
    for path in args.paths:
        count, found = scan(path)
        total += count
        errors += found
    print(f"Checked {total} text files; {len(errors)} encoding errors.")
    for error in errors:
        print(error)
    raise SystemExit(bool(errors))


if __name__ == "__main__":
    main()
