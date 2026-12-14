#!/bin/bash
set -e

VERSION="$1"
MAJOR="${VERSION:0:2}"
MINOR="${VERSION:2:2}"
PACKAGE_VERSION="${MAJOR}.${MINOR}"

TEMP=$(mktemp -d)

# Compile AMD64
gcc src/serv-dash/*.c -o "$TEMP/core-amd64" \
    $(pkg-config --cflags --libs sdl3 sdl3-ttf fontconfig)

# Compile ARM64
aarch64-linux-gnu-gcc src/serv-dash/*.c -o "$TEMP/core-arm64" \
    $(PKG_CONFIG_LIBDIR=/usr/lib/aarch64-linux-gnu/pkgconfig:/usr/share/pkgconfig \
    pkg-config --cflags --libs sdl3 sdl3-ttf fontconfig)

for ARCH in amd64 arm64; do
    PACKAGE="$TEMP/$ARCH"

    mkdir -p "$PACKAGE/DEBIAN"
    mkdir -p "$PACKAGE/usr/bin"
    mkdir -p "$PACKAGE/usr/lib/serv-dashboard/bin"
    mkdir -p "$PACKAGE/usr/lib/serv-dashboard/data"
    mkdir -p "$PACKAGE/usr/lib/serv-dashboard/logs"

    sed -e "s/@VERSION@/$PACKAGE_VERSION/g" \
        -e "s/@ARCH@/$ARCH/g" \
        package/DEBIAN-Dashboard/control > "$PACKAGE/DEBIAN/control"

    sed "s/@VERSION@/$VERSION/g" \
        package/DEBIAN-Dashboard/postinst.sh > "$PACKAGE/DEBIAN/postinst"

    cp package/DEBIAN-Dashboard/prerm.sh "$PACKAGE/DEBIAN/prerm"
    cp package/bin/serv-dashboard.sh "$PACKAGE/usr/bin/serv-dashboard"
    cp "$TEMP/core-$ARCH" "$PACKAGE/usr/lib/serv-dashboard/bin/core"

    chmod 755 "$PACKAGE/DEBIAN/postinst"
    chmod 755 "$PACKAGE/DEBIAN/prerm"
    chmod 755 "$PACKAGE/usr/bin/serv-dashboard"
    chmod 755 "$PACKAGE/usr/lib/serv-dashboard/bin/core"

    dpkg-deb --build --root-owner-group "$PACKAGE" \
        "build/test/serv-dashboard_${PACKAGE_VERSION}_${ARCH}.deb"
done

rm -rf "$TEMP"