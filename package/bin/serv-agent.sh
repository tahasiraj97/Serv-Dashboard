#!/bin/bash

BINARY="/usr/lib/serv-agent/core"
METADATA="/usr/lib/serv-agent/metadata.conf"

if [ "$1" = "start" ]; then
    systemctl start serv-agent.service

elif [ "$1" = "stop" ]; then
    systemctl stop serv-agent.service

elif [ "$1" = "configure" ]; then
    OCTET='(25[0-5]|2[0-4][0-9]|1[0-9]{2}|[1-9]?[0-9])'

    if [[ "$2" =~ ^$OCTET\.$OCTET\.$OCTET\.$OCTET$ ]]; then
        sed -i "s/^DASHBOARD_IP=.*/DASHBOARD_IP=\"$2\"/" "$METADATA" || exit 1
        echo "Dashboard IP address updated to $2."
    else
        echo "Usage: serv-agent configure <IP_ADDRESS>"
        exit 1
    fi

elif [ "$1" = "uninstall" ]; then
    read -r -p "Uninstall Serv Agent? [y/N]: " CONFIRM

    if [[ "$CONFIRM" =~ ^([yY]|[yY][eE][sS])$ ]]; then
        apt-get purge -y serv-agent
    else
        echo "Uninstallation cancelled."
    fi

elif [ "$1" = "--version" ]; then
    VERSION=$(sed -n 's/^VERSION="\([^"]*\)"/\1/p' "$METADATA")
    echo "Serv Agent $VERSION"

elif [ "$1" = "update" ]; then
    REPO="https://api.github.com/repos/tahasiraj97/Serv-Dashboard/contents/build/test"
    TEMP=$(mktemp -d) || exit 1
    trap 'rm -rf "$TEMP"' EXIT
    chmod 711 "$TEMP"
    UPGRADE=false

    if /usr/lib/apt/apt-helper download-file "$REPO" "$TEMP/repo" >/dev/null 2>&1; then
        VERSION=$(sed -n 's/^VERSION="\([^"]*\)"/\1/p' /usr/lib/serv-agent/metadata.conf)
        ARCH=$(dpkg --print-architecture)
        LATEST=$(grep -oE "serv-agent_[0-9]+\.[0-9]+_${ARCH}\.deb" "$TEMP/repo" |
            cut -d '_' -f 2 |
            sort -V |
            tail -n 1)

        if [ -z "$LATEST" ]; then
            echo "Unable to retrieve the latest version."
            exit 1
        fi

        if [[ "$LATEST" > "$VERSION" ]]; then
            read -r -p "Current Version: $VERSION - Found Latest Version: $LATEST - Upgrade? [y/N]: " CONFIRM

            if [[ "$CONFIRM" =~ ^([yY]|[yY][eE][sS])$ ]]; then
                UPGRADE=true
            fi
        else
            echo "Serv Agent $VERSION is up to date."
        fi
    else
        echo "Unable to connect to repository."
        exit 1
    fi

    if [ "$UPGRADE" = true ]; then
        FILE="serv-agent_${LATEST}_${ARCH}.deb"
        URL="https://raw.githubusercontent.com/tahasiraj97/Serv-Dashboard/HEAD/build/test/$FILE"

        if /usr/lib/apt/apt-helper download-file "$URL" "$TEMP/$FILE"; then
            chmod 644 "$TEMP/$FILE"
            apt-get install -y "$TEMP/$FILE" || exit 1
            systemctl start serv-agent.service
        else
            echo "Failed to download Serv Agent $LATEST."
            exit 1
        fi
    fi

elif [ "$1" = "--help" ] || [ "$1" = "help" ]; then
    cat <<EOF
Serv Agent - System Monitoring Agent

Usage: serv-agent <command> [options]

Commands:
  start                 Start the monitoring agent in the background.
  stop                  Stop the running monitoring agent.
  update                Check for updates and prompt to upgrade.
  configure <IP>        Set the dashboard IPv4 address.
                        Use 0.0.0.0 to enable automatic discovery.
  uninstall             Remove Serv Agent after confirmation.
  --version             Display the installed version.
  --help, help          Display this help message.

Configuration changes take effect the next time the agent starts.
EOF

else
    echo "Usage: serv-agent <command> [options]"
    echo "Run 'serv-agent --help' for a list of available commands."
    exit 1
fi