#!/bin/bash

BINARY="/usr/lib/serv-agent/bin/core"

if [ "$1" = "start" ]; then
    nohup "$BINARY" >/dev/null 2>&1 &

elif [ "$1" = "stop" ]; then
    pkill -TERM -f "^${BINARY}( |$)"

elif [ "$1" = "uninstall" ]; then
    read -r -p "Uninstall Serv Agent? [y/N]: " CONFIRM

    if [[ "$CONFIRM" =~ ^([yY]|[yY][eE][sS])$ ]]; then
        sudo apt-get purge -y serv-agent
    else
        echo "Uninstallation cancelled."
    fi

elif [ "$1" = "--version" ]; then
    VERSION=$(dpkg-query -W -f='${Version}' serv-agent)
    echo "Serv Agent $VERSION"

else
    echo "Usage: serv-agent start|stop|uninstall|--version"
fi