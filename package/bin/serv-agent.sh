#!/bin/bash

BINARY="/usr/lib/serv-agent/core"
METADATA="/usr/lib/serv-agent/metadata.conf"

if [ "$1" = "start" ]; then
    sudo systemctl start serv-agent.service

elif [ "$1" = "stop" ]; then
    sudo systemctl stop serv-agent.service

elif [ "$1" = "configure" ]; then
    OCTET='(25[0-5]|2[0-4][0-9]|1[0-9]{2}|[1-9]?[0-9])'

    if [[ "$2" =~ ^$OCTET\.$OCTET\.$OCTET\.$OCTET$ ]]; then
        sed -i "s/^DASHBOARD_IP=.*/DASHBOARD_IP=\"$2\"/" "$METADATA" || exit 1
        echo "Dashboard IP address updated to $2."
    else
        echo "Usage: sudo serv-agent configure <IP_ADDRESS>"
        exit 1
    fi

elif [ "$1" = "uninstall" ]; then
    read -r -p "Uninstall Serv Agent? [y/N]: " CONFIRM

    if [[ "$CONFIRM" =~ ^([yY]|[yY][eE][sS])$ ]]; then
        sudo apt-get purge -y serv-agent
    else
        echo "Uninstallation cancelled."
    fi

elif [ "$1" = "--version" ]; then
    VERSION=$(sed -n 's/^VERSION="\([^"]*\)"/\1/p' "$METADATA")
    echo "Serv Agent $VERSION"

elif [ "$1" = "--help" ] || [ "$1" = "help" ]; then
    cat <<EOF
Serv Agent - System Monitoring Agent

Usage: serv-agent <command> [options]

Commands:
  start                 Start the monitoring agent in the background.
  stop                  Stop the running monitoring agent.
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