#!/bin/bash

BINARY="/usr/lib/dashboard/dashboard-bin"

if [ "$1" = "start" ]; then
    DISPLAY=:0 nohup "$BINARY" >/dev/null 2>&1 &

elif [ "$1" = "stop" ]; then
    pkill -TERM -f "^$BINARY"

elif [ "$1" = "uninstall" ]; then
    read -r -p "Uninstall Serv Dashboard? [y/N]: " CONFIRM
    if [[ "$CONFIRM" =~ ^([yY]|[yY][eE][sS])$ ]]; then
        sudo apt-get purge -y serv-dashboard
    else
        echo "Uninstallation cancelled."
    fi

elif [ "$1" = "--version" ] || [ "$1" = "-v" ]; then
    VERSION=$(cat /usr/lib/serv-dashboard/data/version)
    MAJOR="${VERSION:0:2}"
    MINOR="${VERSION:2:2}"

    echo "Serv Dashboard ${MAJOR}.${MINOR}"

else
    echo "Usage: serv-dashboard start|stop|uninstall| --version"
fi