#pragma once

#include "usecases/ports.hpp"

class NodeService {
 public:
  explicit NodeService(ProcessStarter &starter);

  void handle(const Request &request, Responder &responder);

 private:
  Result createChild(int childId);
  Result search(const std::string &text, const std::string &pattern);

  ProcessStarter &starter_;
};
