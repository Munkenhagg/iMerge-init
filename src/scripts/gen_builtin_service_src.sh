#!/bin/sh
awk -F, '!/^#/ && NF>3 { printf "INIT_SRC += %s\n", $4 }' "$1"
