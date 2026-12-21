#include "usecases/cluster_service.hpp"

const int kPingTimeoutMs = 1000;
const int kSearchTimeoutMs = 2000;
const int kCreateTimeoutMs = 3000;

ClusterService::ClusterService(Broker &broker, ProcessStarter &starter)
    : broker_(broker), starter_(starter) {}

bool ClusterService::contains(int id) {
  std::lock_guard<std::mutex> lock(treeMutex_);
  return tree_.contains(id);
}

Result ClusterService::send(int id, Request request, int timeoutMs) {
  {
    std::lock_guard<std::mutex> lock(treeMutex_);
    request.route = tree_.routeTo(id);
  }
  if (request.route.empty())
    return errorResult(Status::NotFound);
  return broker_.request(request, timeoutMs);
}

Result ClusterService::create(int id, int parent) {
  if (id < 0)
    return errorResult(Status::InvalidInput, "Invalid id");
  if (contains(id))
    return errorResult(Status::AlreadyExists);

  Result result;
  if (parent == kNoParent) {
    result.pid = starter_.start(id);
    if (result.pid < 0)
      return errorResult(Status::Failed, "Cannot start node");
  } else {
    Request request;
    request.command = Command::Create;
    request.childId = id;
    result = send(parent, request, kCreateTimeoutMs);
    if (result.status != Status::Ok)
      return result;
  }

  std::lock_guard<std::mutex> lock(treeMutex_);
  tree_.add(id, parent, result.pid);
  return result;
}

Result ClusterService::ping(int id) {
  Request request;
  request.command = Command::Ping;
  return send(id, request, kPingTimeoutMs);
}

Result ClusterService::search(int id, const std::string &text,
                              const std::string &pattern) {
  Request request;
  request.command = Command::Search;
  request.text = text;
  request.pattern = pattern;
  return send(id, request, kSearchTimeoutMs);
}

void ClusterService::stopAll() {
  std::lock_guard<std::mutex> lock(treeMutex_);
  for (int pid : tree_.rootPids())
    starter_.stop(pid);
}
