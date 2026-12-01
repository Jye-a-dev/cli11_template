cmake_minimum_required(VERSION 3.24)

project(
  cli11_template
  VERSION 1.0.0
  DESCRIPTION "Production-ready CLI11 C++20 CLI template"
  LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)
set(FETCHCONTENT_UPDATES_DISCONNECTED ON)

FetchContent_Declare(
  CLI11
  URL https://github.com/CLIUtils/CLI11/archive/refs/tags/v2.7.2.tar.gz)

set(CLI11_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(CLI11_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(CLI11_BUILD_DOCS OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(CLI11)

add_executable(
  cli11cli
  src/main.cpp
  src/config/env.cpp
  src/lib/config_loader.cpp
  src/lib/fs.cpp
  src/lib/printer.cpp
  src/lib/prompt.cpp
  src/commands/example/example_schemas.cpp
  src/commands/example/example_service.cpp
  src/commands/example/example_command.cpp
  src/commands/completion/completion_command.cpp)

target_include_directories(cli11cli PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_compile_definitions(cli11cli PRIVATE CLI11CLI_VERSION="${PROJECT_VERSION}")
target_link_libraries(cli11cli PRIVATE CLI11::CLI11)

if(MSVC)
  target_compile_options(cli11cli PRIVATE /W4 /WX /permissive-)
else()
  target_compile_options(cli11cli PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

if(MINGW)
  target_link_options(cli11cli PRIVATE -static)
endif()

install(TARGETS cli11cli RUNTIME DESTINATION bin)

enable_testing()

add_test(NAME help_flag COMMAND cli11cli --help)
add_test(NAME version_flag COMMAND cli11cli --version)
add_test(NAME example_json COMMAND cli11cli example --json --yes)
set_tests_properties(
  example_json
  PROPERTIES PASS_REGULAR_EXPRESSION "\"status\"[ \t]*:[ \t]*\"ok\"")

add_test(NAME example_no_color COMMAND ${CMAKE_COMMAND} -E env NO_COLOR=1 $<TARGET_FILE:cli11cli> example --yes)
add_test(NAME completion_bash COMMAND cli11cli completion bash)
add_test(NAME invalid_flag COMMAND cli11cli --invalid-flag)
set_tests_properties(invalid_flag PROPERTIES WILL_FAIL TRUE)
