#!/bin/sh
CONTROL=${1:-build/control}
URL=${2:-nats://127.0.0.1:4222}

FIFO=$(mktemp -u)
mkfifo "$FIFO"
"$CONTROL" "$URL" < "$FIFO" &
CTL=$!
exec 3> "$FIFO"
rm "$FIFO"

send() {
  delay=$1
  shift
  for line in "$@"; do
    echo "> $line"
    printf '%s\n' "$line" >&3
  done
  sleep "$delay"
}

send 0.3 "create 10 -1"
send 0.3 "create 20 10"
send 0.3 "create 30 10"
send 0.3 "create 40 20"
send 0.3 "create 50 -1"
send 0.3 "ping 40"

PID=$(pgrep -f "compute 20 $URL lab68.$CTL\$")
echo "\$ kill -9 $PID"
kill -9 "$PID"
sleep 0.5

send 1.3 "ping 20"
send 1.3 "ping 40"
send 2.3 "exec 40" "abracadabra" "abra"
send 3.3 "create 70 20"
send 0.3 "ping 10"
send 0.3 "exec 30" "abracadabra" "cad"
send 0.3 "create 70 10"
send 0.3 "exec 70" "mississippi" "issi"
send 0.3 "exit"
exec 3>&-
wait "$CTL"
