from pathlib import Path
Import("env")

project_dir = Path(env["PROJECT_DIR"])
web_dir = project_dir / "web"

# output folder where generated headers go
include_dir = project_dir / "include" / "web"

include_dir.mkdir(parents=True, exist_ok=True)

for html_file in web_dir.glob("*.html"):
    h_name = include_dir / (html_file.stem + ".h")
    content = html_file.read_text(encoding="utf-8")

    env.Execute(f'echo "const char* {html_file.stem}_html = R\"({content})\";" > {h_name}')
    print(f"[html2h] Generated {h_name}")
