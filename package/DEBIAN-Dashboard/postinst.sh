#!/bin/bash
set -e

VERSION="@VERSION@"

echo "$VERSION" > /usr/lib/serv-dashboard/data/version

/usr/bin/serv-dashboard start

exit 0