#!/bin/sh

echo "#include <imerge.h>"
echo "#include <stddef.h>"
echo
echo "struct plain_builtin_description builtin_service_plain_list[] = {"
awk -F, '!/^#/ && NF>4 { printf "    { \"%s\", \"%s\" },\n", $1, $5 }' "$1"
awk -F, '!/^#/ && NF && NF<5 { printf "    { \"%s\", NULL },\n", $1 }' "$1"
echo "    { NULL, NULL }"
echo "};"
