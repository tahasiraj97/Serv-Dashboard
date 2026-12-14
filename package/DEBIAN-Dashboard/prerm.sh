#!/bin/bash
set -e

if pgrep -f '^/usr/lib/serv-dashboard/bin/core( |$)' >/dev/null; then
    /usr/bin/serv-dashboard stop
fi

exit 0