#ifndef ARG_PARSER_H
#define ARG_PARSER_H

#include <fsatutils/cli/arg_handler.hpp>
#include <fsatutils/log/log.hpp>
#include <fsatutils/zmq/client.hpp>
#include <ranges>
#include <string>
#include <vector>

namespace fsatctl {

inline std::vector<std::string> split(const std::string &s, char delimiter) {
  std::vector<std::string> tokens;
  for (auto &&part : s | std::views::split(delimiter)) {
    tokens.emplace_back(part.begin(), part.end());
  }
  return tokens;
}

struct args {
  enum { NONE, DISCOVER, COMMAND } cmd{NONE};
  fsatutils::zmq::Client::CommandRequest req;
  std::string service;
};

inline args cli_args;

constexpr argp_option command_opt[] = {
    {.name = "service",
     .key = 's',
     .arg = "name",
     .flags = 0,
     .doc = "Service name -> read-sensors",
     .group = 0},
    {.name = "arg",
     .key = 'a',
     .arg = "name:value",
     .flags = 0,
     .doc = "Argument & value(key-value) -> channel:temperature0",
     .group = 0},
    {.name = nullptr,
     .key = 0,
     .arg = nullptr,
     .flags = 0,
     .doc = nullptr,
     .group = 0},
    {},
};

static int command_parser(int key, char *arg, argp_state *state) {
  auto *scmd = static_cast<fsatutils::ArgpHandler::Subcommand *>(state->input);

  auto *cli = static_cast<fsatctl::args *>(scmd->data);

  cli->cmd = fsatctl::args::COMMAND;

  switch (key) {
    case 's':
      cli->service = arg;
      break;
    case 'a': {
      auto splited_arg = split(arg, ':');
      cli->req.args.push_back({splited_arg[0], splited_arg[1]});
      break;
    }
    case ARGP_KEY_ARG:
      if (arg != nullptr) {
        cli->req.name = arg;
      }
      break;
    case ARGP_KEY_END:
      return 0;
    default:
      return ARGP_ERR_UNKNOWN;
  }
  return 0;
}

static int list_parser(int key, char *arg, argp_state *state) {
  auto *scmd = static_cast<fsatutils::ArgpHandler::Subcommand *>(state->input);

  auto *cli = static_cast<fsatctl::args *>(scmd->data);

  cli->cmd = args::DISCOVER;

  return 0;
}

inline std::vector<fsatutils::ArgpHandler::Subcommand>
get_fsatctl_subcommands() {
  std::vector<fsatutils::ArgpHandler::Subcommand> cmds;

  fsatutils::ArgpHandler::Subcommand discover{
      "fsatctl",   "discover", "List all discoverable services on Engine",
      list_parser, "",         &cli_args};

  fsatutils::ArgpHandler::Subcommand list{
      "fsatctl",   "list", "Alias for discover command",
      list_parser, "",     &cli_args};

  fsatutils::ArgpHandler::Subcommand command{
      "fsatctl",
      "command",
      "Sends a command to service registered on Engine",
      command_parser,
      "COMMAND [COMMAND OPTS]",
      &cli_args};

  command.sub_argp.options = command_opt;

  cmds.push_back(command);

  cmds.push_back(discover);

  cmds.push_back(list);

  return cmds;
}

}  // namespace fsatctl

#endif
