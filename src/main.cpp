#include <utils/cli/arg_handler.hpp>
#include <utils/log/log.hpp>

int main(int argc, char** argv) {
  logs::global_log_level = INFO;
  logs::coloredLogs = true;
  logs::disableFileLogs = true;
}
