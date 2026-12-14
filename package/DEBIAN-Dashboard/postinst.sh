#!/bin/bash
set -e

mkdir -p /usr/lib/serv-dashboard/data
mkdir -p /usr/lib/serv-dashboard/logs

if [ ! -e /usr/lib/serv-dashboard/data/devices ]; then
    touch /usr/lib/serv-dashboard/data/devices
fi

if [ ! -e /usr/lib/serv-dashboard/logs/logs ]; then
    touch /usr/lib/serv-dashboard/logs/logs
fi

exit 0