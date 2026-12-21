#include "adapters/nats_bus.hpp"

#include <stdexcept>

#include "adapters/protocol.hpp"

static std::string textOf(natsMsg *message) {
  const char *data = natsMsg_GetData(message);
  if (data == nullptr)
    return "";
  return std::string(data, natsMsg_GetDataLength(message));
}

class NatsResponder : public Responder {
 public:
  NatsResponder(NatsBus &bus, const char *replyTo)
      : bus_(bus), replyTo_(replyTo) {}

  void forward(const Request &request) override {
    bus_.send(request, replyTo_);
  }

  void reply(const Result &result) override {
    std::string payload = encodeResult(result);
    natsConnection_Publish(bus_.connection_, replyTo_, payload.data(),
                           (int)payload.size());
  }

 private:
  NatsBus &bus_;
  const char *replyTo_;
};

NatsBus::NatsBus(const std::string &url, const std::string &prefix)
    : url_(url), prefix_(prefix) {
  natsStatus status = natsConnection_ConnectTo(&connection_, url.c_str());
  if (status != NATS_OK)
    throw std::runtime_error("NATS " + url + ": " +
                             natsStatus_GetText(status));
}

NatsBus::~NatsBus() {
  stopServing();
  natsConnection_Destroy(connection_);
}

std::string NatsBus::nodeSubject(int id) const {
  return prefix_ + ".node." + std::to_string(id);
}

std::string NatsBus::readySubject(int id) const {
  return prefix_ + ".ready." + std::to_string(id);
}

void NatsBus::send(const Request &request, const char *replyTo) {
  Request rest = request;
  rest.route.erase(rest.route.begin());
  std::string payload = encodeRequest(rest);
  natsConnection_PublishRequest(connection_,
                                nodeSubject(request.route.front()).c_str(),
                                replyTo, payload.data(), (int)payload.size());
}

Result NatsBus::request(const Request &request, int timeoutMs) {
  Request rest = request;
  rest.route.erase(rest.route.begin());
  std::string payload = encodeRequest(rest);

  natsMsg *message = nullptr;
  natsStatus status = natsConnection_Request(
      &message, connection_, nodeSubject(request.route.front()).c_str(),
      payload.data(), (int)payload.size(), timeoutMs);

  Result result;
  if (status == NATS_OK)
    result = decodeResult(textOf(message));
  else if (status == NATS_TIMEOUT || status == NATS_NO_RESPONDERS)
    result = errorResult(Status::Unavailable);
  else
    result = errorResult(Status::Failed, natsStatus_GetText(status));

  natsMsg_Destroy(message);
  return result;
}

void NatsBus::onMessage(natsConnection *, natsSubscription *,
                        natsMsg *message, void *closure) {
  NatsBus *bus = static_cast<NatsBus *>(closure);
  Request request;
  const char *replyTo = natsMsg_GetReply(message);
  if (replyTo != nullptr && decodeRequest(textOf(message), request)) {
    NatsResponder responder(*bus, replyTo);
    bus->handler_(request, responder);
  }
  natsMsg_Destroy(message);
}

void NatsBus::serve(int id, Handler handler) {
  handler_ = handler;
  natsConnection_Subscribe(&subscription_, connection_,
                           nodeSubject(id).c_str(), onMessage, this);
  natsConnection_Flush(connection_);
}

void NatsBus::stopServing() {
  if (subscription_ == nullptr)
    return;
  natsSubscription_Unsubscribe(subscription_);
  natsSubscription_Destroy(subscription_);
  subscription_ = nullptr;
}

void NatsBus::announceReady(int id) {
  natsConnection_PublishString(connection_, readySubject(id).c_str(), "ready");
  natsConnection_Flush(connection_);
}

ReadySignal::ReadySignal(NatsBus &bus, int id) {
  natsConnection_SubscribeSync(&subscription_, bus.connection_,
                               bus.readySubject(id).c_str());
  natsConnection_Flush(bus.connection_);
}

ReadySignal::~ReadySignal() { natsSubscription_Destroy(subscription_); }

bool ReadySignal::wait(int timeoutMs) {
  natsMsg *message = nullptr;
  natsStatus status =
      natsSubscription_NextMsg(&message, subscription_, timeoutMs);
  natsMsg_Destroy(message);
  return status == NATS_OK;
}
