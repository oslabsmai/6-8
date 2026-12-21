#pragma once

#include "domain/request.hpp"
#include "domain/result.hpp"

class Broker {
 public:
  virtual ~Broker() = default;
  virtual Result request(const Request &request, int timeoutMs) = 0;
};

class ProcessStarter {
 public:
  virtual ~ProcessStarter() = default;
  virtual int start(int id) = 0;
  virtual void stop(int pid) = 0;
};

class Responder {
 public:
  virtual ~Responder() = default;
  virtual void forward(const Request &request) = 0;
  virtual void reply(const Result &result) = 0;
};
