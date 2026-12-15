#!/bin/bash
set -e

METADATA="/usr/lib/serv-agent/metadata.conf"

if [ "$1" = "configure" ]; then
    VERSION=$(dpkg-query -W -f='${Version}' serv-agent)
    ARCH=$(dpkg-query -W -f='${Architecture}' serv-agent)

    if [ ! -f "$METADATA" ]; then
        cat > "$METADATA" <<EOF
NAME="Serv Agent"
VERSION="$VERSION"
ARCHITECTURE="$ARCH"
PORT=5500
ID=""
DASHBOARD_IP="0.0.0.0"
EOF
    else
        sed -i "s/^VERSION=.*/VERSION=\"$VERSION\"/" "$METADATA"
    fi

    systemctl daemon-reload
    systemctl enable serv-agent.service
fi

exit 0