#!/bin/sh

if [ -z "$1" ]; then
	echo "Please pass the path to builtins.conf as argument 1"
	exit 1
fi

awk -F, '!/^#/ && NF==4 { printf "%s - No info\n", $1 }' "$1"
awk -F, '!/^#/ && NF>4 { printf "%s - %s \n", $1, $5 }' "$1"
