#include <fsatctl/arg_parser.h>

#include <fsatutils/cli/arg_handler.hpp>
#include <fsatutils/log/log.hpp>
#include <fsatutils/zmq/client.hpp>
#include <version.hpp>

using namespace fsatutils;

int main(int argc, char **argv) {
  logs::global_log_level = INFO;
  logs::coloredLogs = false;
  logs::disableFileLogs = true;

  ArgpHandler::Config config{};

  config.program_name = "fsatctl";
  config.doc = "FlatSat2 command line test suite control";
  config.flags = 0;
  config.parser = nullptr;
  config.program_version = PROJECT_VERSION;

  ArgpHandler handler(config);

  auto cmds = fsatctl::get_fsatctl_subcommands();

  for (auto &cmd : cmds) {
    handler.register_subcommand(cmd);
  }

  if (handler.run_with_subcommands(argc, argv) != 0) {
    logs::log(ERR, "Failed to parse command line options! Terminating...\n");
    exit(1);
  }

  if (fsatctl::cli_args.cmd == fsatctl::args::NONE) {
    exit(1);
  }

  auto engine_client = std::make_unique<zmq::Client>("0.0.0.0");

  if (fsatctl::cli_args.cmd == fsatctl::args::DISCOVER) {
    if (!engine_client->sendDiscover()) {
      logs::log(ERR, "Failed to send discover message! Terminating...\n");
      exit(1);
    }

    if (!engine_client->recvAndLogResponses()) {
      logs::log(ERR, "Failed to receive discover messages! Terminating...\n");
      exit(1);
    }
  } else if (fsatctl::cli_args.cmd == fsatctl::args::COMMAND) {
    if (!engine_client->sendCommand(fsatctl::cli_args.service,
                                    fsatctl::cli_args.req)) {
      logs::log(ERR, "Failed to send command to service [%s]! Terminating...\n",
                fsatctl::cli_args.req.name.c_str());
      exit(1);
    }
  }

  logs::log(DEBUG, "Terminating...");

  return 0;
}
