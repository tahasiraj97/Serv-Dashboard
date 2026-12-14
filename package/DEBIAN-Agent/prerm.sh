#!/bin/bash
set -e

if pgrep -f '^/usr/lib/serv-agent/bin/core( |$)' >/dev/null; then
    /usr/bin/serv-agent stop
fi

exit 0