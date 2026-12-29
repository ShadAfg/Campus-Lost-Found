"""Generate the C++ fallback header from the editable HTML/CSS frontend."""

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "WebAssets.h"
SOURCES = {
    "LAYOUT_HTML": ROOT / "web" / "layout.html",
    "STYLES_CSS": ROOT / "web" / "styles.css",
}


def embedded_values(header):
    result = {}
    for name, body in re.findall(
        r"inline const std::string (\w+) = \[\]\{(.*?)\}\(\);", header, re.S
    ):
        result[name] = "".join(re.findall(r'R"~~\((.*?)\)~~"', body, re.S))
    return result


def generate():
    lines = [
        "#pragma once",
        "// Generated from web/layout.html and web/styles.css. Run python tools/embed_assets.py after edits.",
        "#include <string>",
        "",
    ]
    for name, path in SOURCES.items():
        value = path.read_text(encoding="utf-8")
        if ')~~"' in value:
            raise ValueError("Asset contains the C++ raw string delimiter")
        lines.append(f"inline const std::string {name} = []{{")
        lines.append("    std::string s;")
        for start in range(0, len(value), 3500):
            lines.append(f'    s += R"~~({value[start:start + 3500]})~~";')
        lines.extend(["    return s;", "}();", ""])
    return "\n".join(lines)


if __name__ == "__main__":
    if sys.argv[1:] == ["--check"]:
        expected = {name: path.read_text(encoding="utf-8") for name, path in SOURCES.items()}
        actual = embedded_values(HEADER.read_text(encoding="utf-8"))
        if actual != expected:
            sys.exit("WebAssets.h differs from web sources. Run python tools/embed_assets.py")
        print("Embedded HTML/CSS matches web sources")
    elif len(sys.argv) == 1:
        HEADER.write_text(generate(), encoding="utf-8", newline="\n")
        print("Updated WebAssets.h")
    else:
        sys.exit("Usage: python tools/embed_assets.py [--check]")
