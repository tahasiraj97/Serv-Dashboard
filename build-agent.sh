#!/bin/bash
set -e

if [[ ! "$1" =~ ^v[0-9]{2}\.[0-9]{2}$ ]]; then
    echo "Usage: $0 vXX.XX {test|build}"
    exit 1
fi

case "$2" in
    test)
        CHANNEL="test"
        ;;
    build)
        CHANNEL="agent"
        ;;
    *)
        echo "Usage: $0 vXX.XX {test|build}"
        exit 1
        ;;
esac

PACKAGE_VERSION="${1#v}"

TEMP=$(mktemp -d)
trap 'rm -rf "$TEMP"' EXIT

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

    sed -i -E "s@/build/(test|agent)(/|\")@/build/$CHANNEL\\2@g" \
        "$PACKAGE/usr/bin/serv-agent"

    install -Dm755 "$TEMP/core-$ARCH" \
        "$PACKAGE/usr/lib/serv-agent/core"

    dpkg-deb --build --root-owner-group "$PACKAGE" \
        "build/$CHANNEL/serv-agent_${PACKAGE_VERSION}_${ARCH}.deb"
done

if [ "$CHANNEL" = "test" ]; then
    find build/test -maxdepth 1 -type f \
        -name "serv-agent_*.deb" \
        ! -name "serv-agent_${PACKAGE_VERSION}_*.deb" \
        -delete
fi