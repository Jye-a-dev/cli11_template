#include <CLI/CLI.hpp>
#include <atomic>
#include <csignal>
#include <exception>
#include <iostream>

#include "commands/completion/completion_command.hpp"
#include "commands/example/example_command.hpp"
#include "config/env.hpp"
#include "lib/printer.hpp"

#ifndef CLI11CLI_VERSION
#define CLI11CLI_VERSION "1.0.0"
#endif

namespace {
std::atomic<bool> g_interrupted{false};

void handle_sigint(int /*signal*/) { g_interrupted.store(true); }
}  // namespace

int main(int argc, char** argv) {
  std::signal(SIGINT, handle_sigint);

  CLI::App app{"cli11cli - Production-ready CLI11 C++20 template", "cli11cli"};
  app.set_version_flag("-V,--version", CLI11CLI_VERSION);
  app.require_subcommand(1);
  app.fallthrough();

  cli11cli::commands::example::GlobalFlags globals;
  app.add_flag("--json", globals.json, "Output structured JSON to stdout");
  app.add_flag("-v,--verbose", globals.verbose, "Enable verbose diagnostics to stderr");
  app.add_flag("-q,--quiet", globals.quiet, "Suppress non-error stderr messages");
  app.set_config("--config", "", "Read local configuration file (.cli11clirc / INI / TOML)", false);

  cli11cli::commands::example::register_example_command(app, globals);
  cli11cli::commands::completion::register_completion_command(app);

  try {
    app.parse(argc, argv);
    if (g_interrupted.load()) {
      return 130;
    }
    return 0;
  } catch (const CLI::ParseError& e) {
    const int code = app.exit(e);
    if (code == 0) {
      return 0;
    }
    return 2;
  } catch (const cli11cli::config::ValidationError& e) {
    const cli11cli::lib::Printer printer({.json = globals.json, .quiet = globals.quiet});
    printer.error(e.what());
    return 2;
  } catch (const std::exception& e) {
    const cli11cli::lib::Printer printer({.json = globals.json, .quiet = globals.quiet});
    printer.error(e.what());
    return 1;
  }
}
