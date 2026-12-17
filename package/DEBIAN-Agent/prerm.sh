#!/bin/bash
set -e

# Stop current agent
if pgrep -f '^/usr/lib/serv-agent/core( |$)' >/dev/null; then
    /usr/bin/serv-agent stop
fi

# Stop legacy v0.1 agent
if pgrep -f '^/usr/local/lib/agent/agent-bin( |$)' >/dev/null; then
    pkill -TERM -f '^/usr/local/lib/agent/agent-bin( |$)' || true
    sleep 2
    pkill -KILL -f '^/usr/local/lib/agent/agent-bin( |$)' || true
fi

# Remove legacy v0.1 files
rm -f /usr/local/bin/agent
rm -rf /usr/local/lib/agent

exit 0