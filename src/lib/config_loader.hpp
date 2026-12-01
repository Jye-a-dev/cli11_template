#pragma once

#include <string>
#include <unordered_map>

namespace cli11cli::lib {

class ConfigLoader {
 public:
  [[nodiscard]] static std::unordered_map<std::string, std::string> parse_key_value_file(
      const std::string& path);
};

}  // namespace cli11cli::lib
