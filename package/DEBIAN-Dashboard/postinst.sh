#!/bin/bash
set -e

DATA="/usr/lib/serv-dashboard/data"
LOGS="/usr/lib/serv-dashboard/logs"
METADATA="$DATA/metadata.conf"

if [ "$1" = "configure" ]; then
    VERSION=$(dpkg-query -W -f='${Version}' serv-dashboard)
    ARCH=$(dpkg-query -W -f='${Architecture}' serv-dashboard)

    mkdir -p "$DATA"
    mkdir -p "$LOGS"

    if [ ! -f "$METADATA" ]; then
        cat > "$METADATA" <<EOF
NAME="Serv Dash"
VERSION="$VERSION"
ARCHITECTURE="$ARCH"
PORT=5500
IP=""
EOF
    else
        sed -i "s/^VERSION=.*/VERSION=\"$VERSION\"/" "$METADATA"
        sed -i "s/^ARCHITECTURE=.*/ARCHITECTURE=\"$ARCH\"/" "$METADATA"

        if ! grep -q '^IP=' "$METADATA"; then
            echo 'IP=""' >> "$METADATA"
        fi
    fi

    if [ ! -f "$DATA/devices" ]; then
        touch "$DATA/devices"
    fi

    if [ ! -f "$LOGS/logs" ]; then
        touch "$LOGS/logs"
    fi

    systemctl daemon-reload
    systemctl enable serv-dashboard.service
fi

exit 0