#!/bin/bash

if [ "$1" = "start" ]; then
    systemctl start serv-dashboard.service

elif [ "$1" = "stop" ]; then
    systemctl stop serv-dashboard.service

elif [ "$1" = "uninstall" ]; then
    read -r -p "Uninstall Serv Dashboard and delete all data and logs? [y/N]: " CONFIRM
    if [[ "$CONFIRM" =~ ^([yY]|[yY][eE][sS])$ ]]; then
        systemctl disable --now serv-dashboard.service &&
        apt-get purge -y serv-dashboard &&
        rm -rf /usr/lib/serv-dashboard &&
        systemctl daemon-reload
    else
        echo "Uninstallation cancelled."
    fi

elif [ "$1" = "--version" ]; then
    VERSION=$(sed -n 's/^VERSION="\([^"]*\)"/\1/p' /usr/lib/serv-dashboard/data/metadata.conf)
    echo "Serv Dashboard $VERSION"

elif [ "$1" = "update" ]; then
    REPO="https://api.github.com/repos/tahasiraj97/Serv-Dashboard/contents/build/test"
    TEMP=$(mktemp -d) || exit 1
    trap 'rm -rf "$TEMP"' EXIT
    chmod 711 "$TEMP"
    UPGRADE=false

    if /usr/lib/apt/apt-helper download-file "$REPO" "$TEMP/repo" >/dev/null 2>&1; then
        VERSION=$(sed -n 's/^VERSION="\([^"]*\)"/\1/p' /usr/lib/serv-dashboard/data/metadata.conf)
        ARCH=$(dpkg --print-architecture)
        LATEST=$(grep -oE "serv-dashboard_[0-9]+\.[0-9]+_${ARCH}\.deb" "$TEMP/repo" |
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
            echo "Serv Dashboard $VERSION is up to date."
        fi
    else
        echo "Unable to connect to repository."
        exit 1
    fi

    if [ "$UPGRADE" = true ]; then
        FILE="serv-dashboard_${LATEST}_${ARCH}.deb"
        URL="https://raw.githubusercontent.com/tahasiraj97/Serv-Dashboard/HEAD/build/test/$FILE"
        if /usr/lib/apt/apt-helper download-file "$URL" "$TEMP/$FILE"; then
            chmod 644 "$TEMP/$FILE"
            apt-get install -y "$TEMP/$FILE" || exit 1
            systemctl start serv-dashboard.service
        else
            echo "Failed to download Serv Dashboard $LATEST."
            exit 1
        fi
    fi
elif [ "$1" = "--help" ] || [ "$1" = "help" ]; then
    cat <<EOF
Serv Dashboard - Log & Metric Dashboard

Usage: serv-dashboard <command>

Commands:
  start          Start the dashboard service.
  stop           Stop the dashboard service.
  update         Check for updates and prompt to upgrade.
  uninstall      Remove Serv Dashboard and all associated data and logs.
  --version      Display the installed version.
  --help, help   Display this help message.
EOF

else
    echo "Usage: serv-dashboard <command>"
    echo "Run 'serv-dashboard --help' for a list of available commands."
    exit 1
fi