#pragma once

#include <string>

#include "commands/example/example_schemas.hpp"
#include "config/env.hpp"

namespace cli11cli::commands::example {

class ExampleService {
 public:
  [[nodiscard]] ExampleResult execute(const ExampleOptions& options,
                                      const config::AppConfig& app_config) const;
  [[nodiscard]] static std::string to_json(const ExampleResult& result);
};

}  // namespace cli11cli::commands::example
