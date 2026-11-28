#!/bin/bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/qt-free-poc" && pwd)"
BIN="$ROOT/OpenRGBQtFree"
LIB="$ROOT/lib"

rewrite_dylib() {
    local f="$1"; local name; name="$(basename "$f")"
    # strip all existing LC_RPATH entries
    while otool -l "$f" | grep -q "LC_RPATH"; do
        local rp
        rp="$(otool -l "$f" | awk '/LC_RPATH/{getline; getline; for(i=1;i<=NF;i++) if($i=="path"){print $(i+1); exit}}')"
        install_name_tool -delete_rpath "$rp" "$f"
    done
    install_name_tool -id "@rpath/$name" "$f"
    # rewrite any absolute /opt/homebrew dependency to @rpath
    local dep
    for dep in $(otool -L "$f" | awk 'NR>1{print $1}' | grep '^/opt/homebrew' || true); do
        local base; base="$(basename "$dep")"
        install_name_tool -change "$dep" "@rpath/$base" "$f"
    done
    install_name_tool -add_rpath "@loader_path" "$f"
}

for f in "$LIB"/*.dylib; do
    chmod u+w "$f"
    rewrite_dylib "$f"
done

# strip all LC_RPATH from the executable, then add @executable_path/lib
while otool -l "$BIN" | grep -q "LC_RPATH"; do
    rp="$(otool -l "$BIN" | awk '/LC_RPATH/{getline; getline; for(i=1;i<=NF;i++) if($i=="path"){print $(i+1); exit}}')"
    install_name_tool -delete_rpath "$rp" "$BIN"
done
for dep in $(otool -L "$BIN" | awk 'NR>1{print $1}' | grep '^/opt/homebrew' || true); do
    base="$(basename "$dep")"
    install_name_tool -change "$dep" "@rpath/$base" "$BIN"
done
install_name_tool -add_rpath "@executable_path/lib" "$BIN"

echo "done"
