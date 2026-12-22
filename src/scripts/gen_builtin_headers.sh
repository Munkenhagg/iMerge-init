#!/bin/sh
echo '#ifndef GENERATED_BUILTIN_HEADERS_H'
echo '#define GENERATED_BUILTIN_HEADERS_H'
echo
echo '#include <imerge.h>'
echo
awk -F, '!/^#/ && NF==4 { printf "#include \"../../%s\"\n", $2 }' "$1"
echo
echo '#endif'
