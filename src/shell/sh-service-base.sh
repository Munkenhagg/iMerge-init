if [ -z "$1" ]; then
	echo "program should not be ran manually or without imerge-init. Thiserror may occur if you ran the script directly in a sh service without sourcing it"
fi

readonly STARTED_BY_INIT=0
readonly STARTED_BY_USERSPACE=1
readonly STARTED_BY_DAEMON_EXITED=2
readonly STARTED_BY_ONESHOT_CRASH=3
