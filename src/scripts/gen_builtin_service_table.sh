echo '#include <imerge.h>'
echo '#include <stddef.h>'
echo '#include <generated/generated_builtin_headers.h>'
echo
echo 'const struct imerge_builtin_service_table service_builtin_table[] = {'
awk -F, '!/^#/ && NF>3 { printf "    { \"%s\", %s },\n", $1, $3 }' "$1"
echo '    { NULL, NULL }'
echo '};'
