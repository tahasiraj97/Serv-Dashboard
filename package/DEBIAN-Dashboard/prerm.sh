#!/bin/bash
set -e

if systemctl is-active --quiet serv-dashboard.service; then
    systemctl stop serv-dashboard.service
fi

exit 0