# 6-8 (C++, чистая архитектура)

Вариант 23 на C++17: дерево общего вида, поиск подстроки, `ping id`, брокер NATS.

```sh
brew install cnats googletest
make            # build/control, build/compute
make server-docker  # NATS в Docker (или make server с локальным nats-server)
make run        # в другом терминале
make demo       # example/input.txt
make demo-kill  # kill -9 узла посреди сеанса
make test       # GoogleTest
make strace     # трассировка системных вызовов (Linux, нужен брокер)
make strace-docker  # то же в контейнере, для macOS
```

Если порт 4222 занят, добавьте `NATS_PORT=4223` ко всем командам:
`make server-docker NATS_PORT=4223`, `make demo NATS_PORT=4223`.

Команды: `create id parent` (parent = -1 — потомок управляющего узла),
`exec id`, затем строка текста и строка образца, `ping id`, `exit`.

## Слои

```
src/domain      Request, Result, Tree, findAll — без зависимостей
src/usecases    ClusterService (управляющий), NodeService (вычислительный)
                и интерфейсы Broker, ProcessStarter, Responder (ports.hpp)
src/adapters    NatsBus, протокол, PosixProcessStarter, Console
src/main        control.cpp, compute.cpp — собирают всё вместе
tests           тесты на самописных фейках
```

Зависимости направлены внутрь: `main → adapters → usecases → domain`.
Сервисы не знают про NATS и posix_spawn: им передаются интерфейсы,
поэтому в тестах вместо брокера и процессов подставляются фейки.

Запрос идёт по пути от корня к узлу: каждый узел убирает себя
из маршрута и пересылает запрос дальше, а адресат отвечает прямо
управляющему узлу.
