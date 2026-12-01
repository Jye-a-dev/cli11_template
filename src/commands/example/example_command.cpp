#include "commands/example/example_command.hpp"

#include <memory>

#include "commands/example/example_schemas.hpp"
#include "commands/example/example_service.hpp"
#include "lib/prompt.hpp"

namespace cli11cli::commands::example {

void register_example_command(CLI::App& app, const GlobalFlags& globals) {
  auto options = std::make_shared<ExampleOptions>();
  auto* cmd = app.add_subcommand(
      "example", "Run example command (e.g. cli11cli example --name alice --count 2 --json)");

  cmd->add_option("-n,--name", options->name, "Target name to greet")->default_val("world");
  cmd->add_option("-c,--count", options->count, "Number of greetings (1-100)")->default_val(1);
  cmd->add_flag("-y,--yes", options->yes, "Skip interactive confirmation");
  cmd->add_flag("--no-input", options->no_input, "Disable interactive prompts (CI mode)");

  cmd->callback([options, &globals]() {
    validate_example_options(*options);

    config::CliConfigOverrides overrides;
    if (!globals.config_path.empty()) {
      overrides.config_path = globals.config_path;
    }
    const auto cfg = config::load_and_validate_config(overrides);

    const lib::Printer printer(lib::PrinterOptions{
        .json = globals.json,
        .verbose = globals.verbose,
        .quiet = globals.quiet,
    });

    printer.debug("Resolved APP_ENV=" + cfg.app_env + ", API_BASE_URL=" + cfg.api_base_url);

    const bool non_interactive = options->yes || options->no_input || globals.json;
    if (!lib::PromptAdapter::confirm("Proceed with example execution?", true, non_interactive)) {
      printer.warn("Execution cancelled by user.");
      return;
    }

    const ExampleService service;
    const auto result = service.execute(*options, cfg);

    if (globals.json) {
      printer.out(ExampleService::to_json(result));
    } else {
      printer.success("Executed example for '" + result.name +
                      "' (count=" + std::to_string(result.count) + ")");
      for (int i = 1; i <= result.count; ++i) {
        printer.out("[" + std::to_string(i) + "] Hello, " + result.name + " (" + result.env + ")");
      }
    }
  });
}

}  // namespace cli11cli::commands::example
