#pragma once

#include <istream>
#include <mutex>
#include <ostream>
#include <string>
#include <thread>
#include <vector>

#include "usecases/cluster_service.hpp"

class Console {
 public:
  Console(ClusterService &cluster, std::istream &in, std::ostream &out);

  void run();

 private:
  bool runLine(const std::string &line);
  void create(int id, int parent);
  void ping(int id);
  void exec(int id);
  void print(const std::string &line);

  ClusterService &cluster_;
  std::istream &in_;
  std::ostream &out_;
  std::mutex outMutex_;
  std::vector<std::thread> execThreads_;
};
