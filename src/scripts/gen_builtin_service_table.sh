echo '#include <imerge.h>'
echo '#include <stddef.h>'
echo
echo 'const struct imerge_builtin_service_table service_builtin_table[] = {'
awk -F, '!/^#/ && NF==4 { printf "    { \"%s\", %s },\n", $1, $3 }' "$1"
echo '    { NULL, NULL }'
echo '};'
