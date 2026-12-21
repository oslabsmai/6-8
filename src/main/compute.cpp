#include <unistd.h>

#include <iostream>
#include <string>

#include "adapters/nats_bus.hpp"
#include "adapters/process_starter.hpp"
#include "usecases/node_service.hpp"

int main(int argc, char *argv[]) {
  if (argc != 4) {
    std::cerr << "usage: " << argv[0] << " id url prefix\n";
    return 1;
  }
  int id = std::stoi(argv[1]);
  int parent = getppid();
  ignoreChildren();

  try {
    NatsBus bus(argv[2], argv[3]);
    PosixProcessStarter starter(bus, argv[0]);
    NodeService node(starter);

    bus.serve(id, [&node](const Request &request, Responder &responder) {
      node.handle(request, responder);
    });
    bus.announceReady(id);
    waitUntilParentExits(parent);
    bus.stopServing();
  } catch (const std::exception &error) {
    std::cerr << error.what() << "\n";
    return 1;
  }
  return 0;
}
