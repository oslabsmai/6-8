#include <unistd.h>

#include <iostream>
#include <string>

#include "adapters/console.hpp"
#include "adapters/nats_bus.hpp"
#include "adapters/process_starter.hpp"
#include "usecases/cluster_service.hpp"

static std::string computePath(const std::string &controlPath) {
  size_t slash = controlPath.rfind('/');
  if (slash == std::string::npos)
    return "compute";
  return controlPath.substr(0, slash + 1) + "compute";
}

int main(int argc, char *argv[]) {
  std::string url = argc > 1 ? argv[1] : "nats://127.0.0.1:4222";
  ignoreChildren();

  try {
    NatsBus bus(url, "lab68." + std::to_string(getpid()));
    PosixProcessStarter starter(bus, computePath(argv[0]));
    ClusterService cluster(bus, starter);
    Console console(cluster, std::cin, std::cout);

    console.run();
    cluster.stopAll();
  } catch (const std::exception &error) {
    std::cerr << error.what() << "\n";
    return 1;
  }
  return 0;
}
