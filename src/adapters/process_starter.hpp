#pragma once

#include <string>

#include "adapters/nats_bus.hpp"
#include "usecases/ports.hpp"

class PosixProcessStarter : public ProcessStarter {
 public:
  PosixProcessStarter(NatsBus &bus, const std::string &program);

  int start(int id) override;
  void stop(int pid) override;

 private:
  int spawn(int id);

  NatsBus &bus_;
  std::string program_;
};

void ignoreChildren();
void waitUntilParentExits(int parent);
