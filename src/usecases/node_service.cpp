#include "usecases/node_service.hpp"

#include "domain/search.hpp"

NodeService::NodeService(ProcessStarter &starter) : starter_(starter) {}

void NodeService::handle(const Request &request, Responder &responder) {
  if (!request.route.empty()) {
    responder.forward(request);
    return;
  }

  switch (request.command) {
  case Command::Ping:
    responder.reply(okResult());
    break;
  case Command::Create:
    responder.reply(createChild(request.childId));
    break;
  case Command::Search:
    responder.reply(search(request.text, request.pattern));
    break;
  }
}

Result NodeService::createChild(int childId) {
  Result result;
  result.pid = starter_.start(childId);
  if (result.pid < 0)
    return errorResult(Status::Failed, "Cannot start node");
  return result;
}

Result NodeService::search(const std::string &text,
                           const std::string &pattern) {
  if (pattern.empty())
    return errorResult(Status::InvalidInput, "Empty pattern");
  Result result;
  result.positions = findAll(text, pattern);
  return result;
}
