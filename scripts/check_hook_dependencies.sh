#!/usr/bin/env bash
set -euo pipefail
binary="${1:-out/RROImGui.dylib}"
xcrun otool -L "$binary" | tee out/dependencies.txt
if grep -Ei 'CydiaSubstrate|libsubstrate|libdobby.*dylib' out/dependencies.txt; then
  echo "Unexpected external hook backend dependency" >&2
  exit 1
fi
xcrun nm -arch arm64 build/dobby/libdobby.a | awk '$NF == "_DobbyHook" && $(NF-1) != "U" { found = 1 } END { exit !found }'
