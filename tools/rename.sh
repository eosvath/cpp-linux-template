#!/bin/sh
# SPDX-License-Identifier: Apache-2.0
#
# Gives the template your project's name: in its files, its directories and its options.
#
#     tools/rename.sh weather_station
#
# To be run once, before anything else, in a clean checkout.
set -eu
new=${1:-}
case $new in
  '' | *[!a-z0-9_]* | [0-9_]*)
    echo "usage: $0 NAME, of small letters, digits and _, as it becomes a C++ namespace" >&2
    exit 2 ;;
esac
cd "$(dirname "$0")/.."
if [ ! -d src/myproject ]; then
  echo "this has been done already" >&2
  exit 1
fi
upper=$(printf %s "$new" | tr '[:lower:]' '[:upper:]')
find . -type f ! -path './.git/*' ! -path './build*' ! -path ./tools/rename.sh -exec grep -lIi myproject {} + |
  xargs sed -i "s/myproject/$new/g; s/MYPROJECT/$upper/g"
mv src/myproject "src/$new"
echo "This is $new now. Next: cmake --preset plain && cmake --build --preset plain && ctest --preset plain"
