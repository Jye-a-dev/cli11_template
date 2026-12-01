#pragma once

#include <string>

namespace cli11cli::lib {

class PromptAdapter {
 public:
  static bool confirm(const std::string& message, bool default_yes, bool non_interactive);
};

}  // namespace cli11cli::lib
