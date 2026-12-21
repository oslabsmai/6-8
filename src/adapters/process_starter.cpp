#include "adapters/process_starter.hpp"

#include <signal.h>
#include <spawn.h>
#include <unistd.h>

extern char **environ;

const int kReadyTimeoutMs = 2000;

PosixProcessStarter::PosixProcessStarter(NatsBus &bus,
                                         const std::string &program)
    : bus_(bus), program_(program) {}

int PosixProcessStarter::spawn(int id) {
  std::string idText = std::to_string(id);
  char *argv[] = {(char *)program_.c_str(), (char *)idText.c_str(),
                  (char *)bus_.url().c_str(), (char *)bus_.prefix().c_str(),
                  nullptr};
  pid_t pid;
  if (posix_spawn(&pid, program_.c_str(), nullptr, nullptr, argv, environ) != 0)
    return -1;
  return pid;
}

int PosixProcessStarter::start(int id) {
  ReadySignal ready(bus_, id);
  int pid = spawn(id);
  if (pid < 0)
    return -1;
  if (!ready.wait(kReadyTimeoutMs)) {
    kill(pid, SIGKILL);
    return -1;
  }
  return pid;
}

void PosixProcessStarter::stop(int pid) { kill(pid, SIGTERM); }

void ignoreChildren() { signal(SIGCHLD, SIG_IGN); }

void waitUntilParentExits(int parent) {
  while (getppid() == parent)
    usleep(200000);
}
