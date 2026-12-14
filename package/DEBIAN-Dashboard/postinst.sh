#!/bin/bash
set -e

VERSION="@VERSION@"

if [ "$1" = "configure" ]; then
    echo "$VERSION" > /usr/lib/serv-dashboard/data/version
    runuser -u DASHBOARD_USER -- /usr/bin/serv-dashboard start
fi

exit 0