#include "log.h"

#include <spdlog/cfg/env.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>

#include <memory>

namespace logging {

void init() {
  auto console = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
  // truncate = true: start a fresh file every run
  auto file = std::make_shared<spdlog::sinks::basic_file_sink_mt>("invaders.log", true);

  auto logger =
    std::make_shared<spdlog::logger>("invaders", spdlog::sinks_init_list{console, file});
  spdlog::set_default_logger(logger);

  // [time] [level] [file:line] message
  spdlog::set_pattern("[%H:%M:%S.%e] [%^%l%$] [%s:%#] %v");

  // Show everything the build compiled in (debug in Debug builds, info in Release)
  spdlog::set_level(static_cast<spdlog::level::level_enum>(SPDLOG_ACTIVE_LEVEL));
  // Override at run time with an environment variable, e.g. SPDLOG_LEVEL=warn
  spdlog::cfg::load_env_levels();
  // Errors are written to the file straight away, in case the game crashes next
  spdlog::flush_on(spdlog::level::err);
}

} // namespace logging
