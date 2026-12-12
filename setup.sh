#!/bin/sh
# One-shot build environment setup for pokeemerald-jp.
#
#   sh setup.sh
#
# Prepares: host tools (make_tools.mk), arm-none-eabi binutils links,
# and a locally built agbcc (cloned to tools/agbcc-src, installed to
# tools/agbcc).  Requires a Japanese Emerald ROM named baserom_jp.gba in
# the project root.
set -e

cd "$(dirname "$0")"
ROOT=$(pwd)

echo "==> 1/5  Checking system tools"
MISSING=""
for t in gcc g++ make git cpp bash pkg-config arm-none-eabi-as arm-none-eabi-ar arm-none-eabi-ld arm-none-eabi-objcopy; do
    if ! command -v "$t" >/dev/null 2>&1; then
        MISSING="$MISSING $t"
    fi
done
if [ -n "$MISSING" ]; then
    echo "Missing tools:$MISSING"
    echo
    echo "Debian/Ubuntu (including WSL):"
    echo "  sudo apt install gcc g++ make git pkg-config libpng-dev gcc-arm-none-eabi"
    echo
    echo "macOS (Homebrew):"
    echo "  brew install gcc make git pkg-config libpng arm-none-eabi-gcc"
    echo
    echo "Install the missing tools, then run: sh setup.sh"
    exit 1
fi
if ! make --version | awk '$1 == "GNU" && $2 == "Make" {
    split($3, version, ".");
    usable = version[1] > 4 || (version[1] == 4 && version[2] >= 3)
} END { exit !usable }'; then
    echo "GNU make 4.3 or newer must be available as make." >&2
    exit 1
fi
if ! pkg-config --exists libpng; then
    echo "pkg-config could not find the libpng development files." >&2
    exit 1
fi
if command -v sha1sum >/dev/null 2>&1; then
    check_sha1() { sha1sum -c -; }
elif command -v shasum >/dev/null 2>&1; then
    check_sha1() { shasum -a 1 -c -; }
else
    echo "Missing a SHA-1 checksum tool. Install sha1sum or shasum." >&2
    exit 1
fi
echo "    all required tools found"

echo "==> 2/5  Checking baserom_jp.gba"
if [ ! -f baserom_jp.gba ]; then
    echo "baserom_jp.gba not found. Place the Japanese Emerald ROM in the"
    echo "project root named baserom_jp.gba, then re-run: sh setup.sh"
    exit 1
fi
if ! printf 'd7cf8f156ba9c455d164e1ea780a6bf1945465c2  baserom_jp.gba\n' | check_sha1 >/dev/null 2>&1; then
    echo "baserom_jp.gba has the wrong SHA1 (expected"
    echo "d7cf8f156ba9c455d164e1ea780a6bf1945465c2)."
    exit 1
fi
echo "    baserom_jp.gba OK"

echo "==> 3/5  Building host tools"
make -f make_tools.mk tools

echo "==> 4/5  Linking arm-none-eabi binutils"
mkdir -p tools/binutils/bin
for t in as ar ld objcopy nm objdump; do
    destination="tools/binutils/bin/arm-none-eabi-$t"
    if { [ -f "$destination" ] && [ -x "$destination" ]; } || ! source=$(command -v "arm-none-eabi-$t"); then
        continue
    fi
    if [ -e "$destination" ] && [ ! -L "$destination" ]; then
        echo "Cannot replace the non-executable file $destination." >&2
        exit 1
    fi
    ln -sfn "$source" "$destination"
done
echo "    binutils linked"

echo "==> 5/5  Building and installing agbcc"
missing_agbcc_sources() {
    for path in tools/agbcc-src/build.sh tools/agbcc-src/install.sh \
        tools/agbcc-src/libc/include/_ansi.h tools/agbcc-src/libc/include/reent.h \
        tools/agbcc-src/libc/stdlib/mprec.h tools/agbcc-src/ginclude/stdarg.h \
        tools/agbcc-src/ginclude/stddef.h
    do
        if [ ! -f "$path" ] || [ ! -r "$path" ]; then printf '%s\n' "$path"; fi
    done
}

missing_agbcc_installation() {
    for path in tools/agbcc/bin/agbcc tools/agbcc/bin/agbcc_arm tools/agbcc/bin/old_agbcc; do
        if [ ! -f "$path" ] || [ ! -x "$path" ]; then printf '%s\n' "$path"; fi
    done
    for path in tools/agbcc/lib/libgcc.a tools/agbcc/lib/libc.a \
        tools/agbcc/include/_ansi.h tools/agbcc/include/reent.h \
        tools/agbcc/include/stdarg.h tools/agbcc/include/stddef.h
    do
        if [ ! -f "$path" ] || [ ! -r "$path" ]; then printf '%s\n' "$path"; fi
    done
}

if [ ! -e tools/agbcc-src ] && [ ! -L tools/agbcc-src ]; then
    if ! git clone https://github.com/pret/agbcc tools/agbcc-src; then
        echo "Failed to clone pret/agbcc. Place an agbcc checkout at tools/agbcc-src." >&2
        exit 1
    fi
fi
missing=$(missing_agbcc_sources)
if [ -n "$missing" ]; then
    printf 'Missing files from the agbcc checkout:\n%s\n' "$missing" >&2
    exit 1
fi

missing=$(missing_agbcc_installation)
if [ -n "$missing" ]; then
    # The upstream installer writes through existing links. Preserve linked SDKs.
    if [ -L tools/agbcc ] || { [ -d tools/agbcc ] && [ -n "$(find tools/agbcc -type l -print)" ]; }; then
        printf 'Repair these missing files in the linked agbcc installation:\n%s\n' "$missing" >&2
        exit 1
    fi
    (cd tools/agbcc-src && ./build.sh && ./install.sh "$ROOT")
    missing=$(missing_agbcc_installation)
    if [ -n "$missing" ]; then
        printf 'The agbcc installation still lacks:\n%s\n' "$missing" >&2
        exit 1
    fi
    echo "    agbcc installed to tools/agbcc"
else
    echo "    agbcc installation and source headers already present"
fi

echo
echo "Environment ready. Build and verify with:"
echo "  make -j16"
echo "  make compare"
