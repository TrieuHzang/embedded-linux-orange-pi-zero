#!/bin/sh
set -eu

BOARD_DIR=$(dirname "$0")
TARGET="$1"

DTB=sun8i-h2-plus-orangepi-zero.dtb
DTBO="$BUILD_DIR/opi-platform.dtbo"
FINAL_DTB="$BUILD_DIR/opi-platform-final.dtb"

echo "OPI: Compiling Device Tree Overlay"

"$HOST_DIR/bin/dtc" -@ -I dts -O dtb \
    -o "$DTBO" \
    "$BOARD_DIR/opi-platform-overlay.dts"

echo "OPI: Applying Device Tree Overlay"

"$HOST_DIR/bin/fdtoverlay" \
    -i "$BINARIES_DIR/$DTB" \
    -o "$FINAL_DTB" \
    "$DTBO"

install -m 0644 "$FINAL_DTB" "$TARGET/boot/$DTB"

echo "OPI: Device Tree Overlay installed successfully"
