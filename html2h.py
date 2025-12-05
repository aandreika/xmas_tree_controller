import os

SRC = "www/index.html"
DST = "include/web_ui.h"

print(">>> [html2h] Script loaded")

def generate_header():
    with open(SRC, "r", encoding="utf-8") as f:
        lines = f.read().split("\n")

    out = "static const char WEB_UI[] =\n"
    for line in lines:
        escaped = line.replace("\\", "\\\\").replace('"', '\\"')
        out += "    \"{}\\n\"\n".format(escaped)
    out += ";\n"
    return "// AUTO-GENERATED — DO NOT EDIT\n\n" + out


if not os.path.exists(SRC):
    print(">>> [html2h] ERROR: www/index.html not found")
else:
    new_content = generate_header()

    # If web_ui.h exists, compare
    if os.path.exists(DST):
        with open(DST, "r", encoding="utf-8") as f:
            old_content = f.read()

        if old_content == new_content:
            print(">>> [html2h] No change in HTML → skipping generation")
        else:
            with open(DST, "w", encoding="utf-8") as f:
                f.write(new_content)
            print(">>> [html2h] Updated:", DST)

    else:
        # File doesn't exist → create it
        with open(DST, "w", encoding="utf-8") as f:
            f.write(new_content)
        print(">>> [html2h] Generated:", DST)
