#!/bin/bash
set -e

VERSION="$1"
MAJOR="${VERSION:0:2}"
MINOR="${VERSION:2:2}"
PACKAGE_VERSION="${MAJOR}.${MINOR}"

TEMP=$(mktemp -d)

# Compile AMD64
gcc src/serv-agent/main.c -o "$TEMP/core-amd64" -pthread

# Compile ARM64
aarch64-linux-gnu-gcc src/serv-agent/main.c -o "$TEMP/core-arm64" -pthread

for ARCH in amd64 arm64; do
    PACKAGE="$TEMP/$ARCH"

    mkdir -p "$PACKAGE/DEBIAN"
    mkdir -p "$PACKAGE/usr/bin"
    mkdir -p "$PACKAGE/usr/lib/serv-agent/bin"

    sed -e "s/@VERSION@/$PACKAGE_VERSION/g" \
        -e "s/@ARCH@/$ARCH/g" \
        package/DEBIAN-Agent/control > "$PACKAGE/DEBIAN/control"

    cp package/DEBIAN-Agent/prerm.sh "$PACKAGE/DEBIAN/prerm"
    cp package/bin/serv-agent.sh "$PACKAGE/usr/bin/serv-agent"
    cp "$TEMP/core-$ARCH" "$PACKAGE/usr/lib/serv-agent/bin/core"

    chmod 755 "$PACKAGE/DEBIAN/prerm"
    chmod 755 "$PACKAGE/usr/bin/serv-agent"
    chmod 755 "$PACKAGE/usr/lib/serv-agent/bin/core"

    dpkg-deb --build --root-owner-group "$PACKAGE" \
        "build/test/serv-agent_${PACKAGE_VERSION}_${ARCH}.deb"
done

rm -rf "$TEMP"