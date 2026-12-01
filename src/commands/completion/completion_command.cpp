#include "commands/completion/completion_command.hpp"

#include <iostream>
#include <memory>
#include <string>

#include "config/env.hpp"

namespace cli11cli::commands::completion {

void register_completion_command(CLI::App& app) {
  auto shell = std::make_shared<std::string>("bash");
  auto* cmd = app.add_subcommand("completion",
                                 "Generate shell completion script (bash|zsh|fish|powershell)");
  cmd->add_option("shell", *shell, "Target shell: bash, zsh, fish, powershell")->required();

  cmd->callback([shell]() {
    if (*shell == "bash") {
      std::cout << "_cli11cli_completions() {\n"
                   "  local cur=\"${COMP_WORDS[COMP_CWORD]}\"\n"
                   "  COMPREPLY=($(compgen -W \"example completion --help --version --json "
                   "--verbose --quiet --config\" -- \"$cur\"))\n"
                   "}\n"
                   "complete -F _cli11cli_completions cli11cli\n";
    } else if (*shell == "zsh") {
      std::cout
          << "#compdef cli11cli\n"
             "_cli11cli() {\n"
             "  local -a commands\n"
             "  commands=('example:Run example command' 'completion:Generate completion script')\n"
             "  _describe 'command' commands\n"
             "}\n"
             "compdef _cli11cli cli11cli\n";
    } else if (*shell == "fish") {
      std::cout << "complete -c cli11cli -f -n '__fish_use_subcommand' -a 'example' -d 'Run "
                   "example command'\n"
                   "complete -c cli11cli -f -n '__fish_use_subcommand' -a 'completion' -d "
                   "'Generate completion script'\n";
    } else if (*shell == "powershell") {
      std::cout
          << "Register-ArgumentCompleter -Native -CommandName cli11cli -ScriptBlock {\n"
             "  param($wordToComplete, $commandAst, $cursorPosition)\n"
             "  @('example','completion','--help','--version','--json','--verbose','--quiet') | "
             "Where-Object { $_ -like \"$wordToComplete*\" }\n"
             "}\n";
    } else {
      throw config::ValidationError("Unsupported shell '" + *shell +
                                    "'. Choose one of: bash, zsh, fish, powershell.");
    }
  });
}

}  // namespace cli11cli::commands::completion
