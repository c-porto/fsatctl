#include <memory>
#include <optional>
#include <utils/zmq/client.hpp>
#include <vector>

namespace fsatutils {

namespace zmq {

struct ZMQEngine {
  void* ctx;
  void* sub;
  void* pub;
};

class Client::impl {
 public:
  impl(std::string host);

  void cleanResources();

  bool sendCommand(Client::CommandRequest req);

  std::optional<std::string> sendDiscover();

 private:
  bool connectToEngineProxy();
  ZMQEngine engine_;
  std::string host_;
};

Client::Client(std::string host) : impl_{std::make_unique<impl>(host)} {}

Client::~Client() { impl_->cleanResources(); }

bool Client::sendCommand(Client::CommandRequest& req) {
  return impl_->sendCommand(req);
}

std::optional<std::string> Client::sendDiscover() {
  return impl_->sendDiscover();
}

Client::impl::impl(std::string host) : host_{std::move(host)} {}

void Client::impl::cleanResources() {}

bool Client::impl::sendCommand(Client::CommandRequest req) {}

std::optional<std::string> Client::impl::sendDiscover() {}

bool Client::impl::connectToEngineProxy() {}

}  // namespace zmq

}  // namespace fsatutils
