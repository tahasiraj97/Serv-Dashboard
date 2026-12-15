#!/bin/bash
set -e

VERSION="0002"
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

    sed -e "s/@VERSION@/$PACKAGE_VERSION/g" \
        -e "s/@ARCH@/$ARCH/g" \
        package/DEBIAN-Agent/control > "$PACKAGE/DEBIAN/control"

    install -Dm755 package/DEBIAN-Agent/postinst.sh \
        "$PACKAGE/DEBIAN/postinst"

    install -Dm755 package/DEBIAN-Agent/prerm.sh \
        "$PACKAGE/DEBIAN/prerm"

    install -Dm644 package/DEBIAN-Agent/serv-agent.service \
        "$PACKAGE/usr/lib/systemd/system/serv-agent.service"

    install -Dm755 package/bin/serv-agent.sh \
        "$PACKAGE/usr/bin/serv-agent"

    install -Dm755 "$TEMP/core-$ARCH" \
        "$PACKAGE/usr/lib/serv-agent/core"

    dpkg-deb --build --root-owner-group "$PACKAGE" \
        "build/test/serv-agent_${PACKAGE_VERSION}_${ARCH}.deb"
done

rm -rf "$TEMP"