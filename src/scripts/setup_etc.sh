#!/bin/sh

mkdir -p "/etc/imerge-init.d/init"
if [ -f "/etc/imerge-init.d/init/default.conf" ]; then
	mv "/etc/imerge-init.d/init/default.conf" "/etc/imerge-init.d/init/default.conf.old"
	echo "Moved old /etc/imerge-init.d/init/default.conf to default.conf.old"
fi
cp "props/init/default.conf" "/etc/imerge-init.d/init/default.conf"
echo "/etc setup done! Edit /etc/imerge-init.d/init/default.conf before attempting to use the init."
