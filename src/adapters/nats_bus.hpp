#pragma once

#include <nats/nats.h>

#include <functional>
#include <string>

#include "usecases/ports.hpp"

class NatsBus : public Broker {
 public:
  using Handler = std::function<void(const Request &, Responder &)>;

  NatsBus(const std::string &url, const std::string &prefix);
  ~NatsBus() override;

  const std::string &url() const { return url_; }
  const std::string &prefix() const { return prefix_; }

  Result request(const Request &request, int timeoutMs) override;

  void serve(int id, Handler handler);
  void stopServing();
  void announceReady(int id);

 private:
  friend class NatsResponder;
  friend class ReadySignal;

  std::string nodeSubject(int id) const;
  std::string readySubject(int id) const;
  void send(const Request &request, const char *replyTo);
  static void onMessage(natsConnection *, natsSubscription *, natsMsg *message,
                        void *closure);

  std::string url_;
  std::string prefix_;
  natsConnection *connection_ = nullptr;
  natsSubscription *subscription_ = nullptr;
  Handler handler_;
};

class ReadySignal {
 public:
  ReadySignal(NatsBus &bus, int id);
  ~ReadySignal();

  bool wait(int timeoutMs);

 private:
  natsSubscription *subscription_ = nullptr;
};
