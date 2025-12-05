#!/usr/bin/env python3
# html2h.py — Convert www/index.html + www/logo.svg → include/web_ui.h

import os, hashlib

Import("env")

proj = env.subst("$PROJECT_DIR")
if not proj:
    print("[html2h] ERROR: PROJECT_DIR not set by PlatformIO!")
    raise SystemExit(1)

SRC_HTML = os.path.join(proj, "www", "index.html")
SRC_LOGO = os.path.join(proj, "www", "logo.svg")
OUT = os.path.join(proj, "include", "web_ui.h")

def load_file(path):
    if not os.path.exists(path):
        print(f"[html2h] ERROR: {path} missing!")
        raise SystemExit(1)
    with open(path, "rb") as f:
        return f.read()

html_bytes = load_file(SRC_HTML)
logo_bytes = load_file(SRC_LOGO)

def make_h():
    return (
        "// Auto-generated. Do not edit.\n"
        "#pragma once\n\n"
        "static const char INDEX_HTML[] = R\"HTML(\n" +
        html_bytes.decode("utf-8") +
        "\n)HTML\";\n\n"
        "static const char LOGO_SVG[] = R\"SVG(\n" +
        logo_bytes.decode("utf-8") +
        "\n)SVG\";\n"
    ).encode("utf-8")

new_data = make_h()

# def sha256(data):
#     h = hashlib.sha256()
#     h.update(data)
#     return h.hexdigest()

# if os.path.exists(OUT):
#     with open(OUT, "rb") as f:
#         old = f.read()
#     if sha256(old) == sha256(new_data):
#         print("[html2h] No changes → web_ui.h unchanged.")
#         raise SystemExit(0)

os.makedirs(os.path.dirname(OUT), exist_ok=True)
with open(OUT, "wb") as f:
    f.write(new_data)

print("[html2h] Generated include/web_ui.h")
