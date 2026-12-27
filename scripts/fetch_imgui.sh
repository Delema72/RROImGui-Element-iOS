#!/bin/bash
set -e
# macOS may resolve src/imgui to the project-specific src/ImGui folder.
# Fetch the library when its source is missing, even if that folder exists.
if [ ! -f src/imgui/imgui_widgets.cpp ]; then
    curl -fL https://github.com/ocornut/imgui/archive/refs/tags/v1.90.9.tar.gz -o /tmp/imgui.tgz
    tar -xzf /tmp/imgui.tgz -C /tmp
    mkdir -p src/imgui
    cp -r /tmp/imgui-1.90.9/* src/imgui/
    rm -rf src/imgui/examples src/imgui/docs src/imgui/misc/cpp
fi

# ImGui 1.90.9 passes this address with a zero length. Initialize it
# explicitly for newer Clang's -Wuninitialized-const-pointer diagnostic.
python3 - <<'PY'
from pathlib import Path
p = Path("src/imgui/imgui_widgets.cpp")
text = p.read_text()
old = "IMSTB_TEXTEDIT_CHARTYPE empty_string;"
new = "IMSTB_TEXTEDIT_CHARTYPE empty_string = 0;"
if old in text:
    p.write_text(text.replace(old, new))
elif new not in text:
    raise SystemExit("Unexpected ImGui source; review the compatibility patch")
PY
echo "imgui fetched and compatibility patch applied"
