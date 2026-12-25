#!/bin/sh
# Трассировка управляющего узла и всех вычислительных узлов (только Linux).
# Брокер должен быть запущен. Итог: $BUILD/trace.log, строки всех процессов
# по времени; создание потоков (CLONE_THREAD) из него убрано.
BUILD=${1:-build}
URL=${2:-nats://127.0.0.1:4222}
CALLS=execve,clone,socket,connect,sendto,kill,write,exit_group

rm -f "$BUILD"/trace.*
{
  echo "create 10 -1"; sleep 1
  echo "create 20 10"; sleep 1
  printf 'exec 20\nabracadabra\nabra\n'; sleep 1
  echo "ping 20"; sleep 1
  echo "exit"
} | strace -ff --seccomp-bpf -tt -s 100 -e trace=$CALLS -o "$BUILD/trace" \
  "$BUILD/control" "$URL"
sleep 1  # узлы-потомки замечают выход родителя не сразу

strace-log-merge "$BUILD/trace" | grep -v CLONE_THREAD > "$BUILD/trace.log"
echo "--- $BUILD/trace.log ---"
cat "$BUILD/trace.log"
