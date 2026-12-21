#pragma once

#include <mutex>
#include <string>

#include "domain/tree.hpp"
#include "usecases/ports.hpp"

class ClusterService {
 public:
  ClusterService(Broker &broker, ProcessStarter &starter);

  Result create(int id, int parent);
  Result ping(int id);
  Result search(int id, const std::string &text, const std::string &pattern);
  void stopAll();

 private:
  Result send(int id, Request request, int timeoutMs);
  bool contains(int id);

  Broker &broker_;
  ProcessStarter &starter_;
  std::mutex treeMutex_;
  Tree tree_;
};
