#!/bin/bash
set -e

NAME="Serv Dash"
VERSION="0002"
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

    sed -e "s/@VERSION@/$PACKAGE_VERSION/g" \
        -e "s/@ARCH@/$ARCH/g" \
        package/DEBIAN-Dashboard/control > "$PACKAGE/DEBIAN/control"

    install -Dm755 package/DEBIAN-Dashboard/postinst.sh \
        "$PACKAGE/DEBIAN/postinst"

    install -Dm755 package/DEBIAN-Dashboard/prerm.sh \
        "$PACKAGE/DEBIAN/prerm"

    install -Dm755 package/bin/serv-dashboard.sh \
        "$PACKAGE/usr/bin/serv-dashboard"

    install -Dm644 package/bin/metadata.conf \
        "$PACKAGE/usr/lib/serv-dashboard/data/metadata.conf"

    sed -i \
        -e "s/@Name@/$NAME/g" \
        -e "s/@VERSION@/$PACKAGE_VERSION/g" \
        -e "s/@ARCH@/$ARCH/g" \
        "$PACKAGE/usr/lib/serv-dashboard/data/metadata.conf"

    install -Dm755 "$TEMP/core-$ARCH" \
        "$PACKAGE/usr/lib/serv-dashboard/bin/core"

    dpkg-deb --build --root-owner-group "$PACKAGE" \
        "build/test/serv-dashboard_${PACKAGE_VERSION}_${ARCH}.deb"
done

rm -rf "$TEMP"