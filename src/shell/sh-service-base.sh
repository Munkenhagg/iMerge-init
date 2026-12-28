readonly action="$1"
readonly starter="$2"


readonly STARTED_BY_INIT=0
readonly STARTED_BY_USERSPACE=1
readonly STARTED_BY_DAEMON_EXITED=2
readonly STARTED_BY_ONESHOT_CRASH=3

readonly SERVICE_NOT_STOPPING=2
readonly REQUEST_START=0
readonly REQUEST_STOP=1

log_msg() {
	printf $@
	printf $@ >> "$IMERGE_LOG_FILE"
}

SUCCESS() {
	exit 0;
}
FAILURE() {
	f="$1"
	shift
	printf "$f" $@
	exit 1
}
DIE_RETURN() {
	exit 3
}
SAFE_FAILURE() {
	f="$1"
	shift
	printf "$f" $@
	exit 0;
}
