#pragma once

#include <string>

namespace cli11cli::lib {

struct PrinterOptions {
  bool json = false;
  bool verbose = false;
  bool quiet = false;
  bool no_color = false;
};

class Printer {
 public:
  explicit Printer(PrinterOptions options);

  void out(const std::string& text) const;
  void info(const std::string& message) const;
  void success(const std::string& message) const;
  void warn(const std::string& message) const;
  void error(const std::string& message) const;
  void debug(const std::string& message) const;

  [[nodiscard]] bool use_color() const;
  [[nodiscard]] const PrinterOptions& options() const { return options_; }

 private:
  PrinterOptions options_;
  [[nodiscard]] std::string colorize(const std::string& code, const std::string& text) const;
};

}  // namespace cli11cli::lib
