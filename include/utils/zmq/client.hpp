#ifndef CLIENT_HPP_
#define CLIENT_HPP_

#include <memory>
#include <optional>
#include <vector>

namespace fsatutils {

namespace zmq {

class Client {
 public:
  struct CommandArg {
    std::string name;
    std::string type;
    std::string value;
  };

  struct CommandRequest {
    std::string name;
    std::vector<CommandArg> args;
  };

  Client(std::string host);
  ~Client();

  bool sendCommand(CommandRequest &req);
  std::optional<std::string> sendDiscover();

 private:
  class impl;
  std::unique_ptr<impl> impl_;
};

}  // namespace zmq

}  // namespace fsatutils

#endif
