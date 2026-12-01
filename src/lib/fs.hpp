#pragma once

#include <string>
#include <unordered_map>

namespace cli11cli::lib {

class FsAdapter {
 public:
  [[nodiscard]] static bool exists(const std::string& path);
  [[nodiscard]] static std::string read_text(const std::string& path);
  static void write_text(const std::string& path, const std::string& content);
};

}  // namespace cli11cli::lib
