#pragma once

#include <CLI/CLI.hpp>

#include "config/env.hpp"
#include "lib/printer.hpp"

namespace cli11cli::commands::example {

struct GlobalFlags {
  bool json = false;
  bool verbose = false;
  bool quiet = false;
  std::string config_path;
};

void register_example_command(CLI::App& app, const GlobalFlags& globals);

}  // namespace cli11cli::commands::example
