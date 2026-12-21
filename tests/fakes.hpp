#pragma once

#include <vector>

#include "usecases/ports.hpp"

class FakeBroker : public Broker {
 public:
  Result request(const Request &request, int) override {
    sent.push_back(request);
    return answer;
  }

  Result answer;
  std::vector<Request> sent;
};

class FakeStarter : public ProcessStarter {
 public:
  int start(int id) override {
    started.push_back(id);
    return fails ? -1 : 100 + id;
  }
  void stop(int pid) override { stopped.push_back(pid); }

  bool fails = false;
  std::vector<int> started;
  std::vector<int> stopped;
};

class FakeResponder : public Responder {
 public:
  void forward(const Request &request) override {
    forwarded = true;
    forwardedRoute = request.route;
  }
  void reply(const Result &result) override {
    replied = true;
    reply_ = result;
  }

  bool forwarded = false;
  Route forwardedRoute;
  bool replied = false;
  Result reply_;
};
