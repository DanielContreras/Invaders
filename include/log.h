#ifndef LOG_H_
#define LOG_H_

// SPDLOG_ACTIVE_LEVEL comes from CMake. Calls below it are removed at compile time,
// so LOG_DEBUG costs nothing in a Release build.
#include <spdlog/spdlog.h>

namespace logging {

// Sets up spdlog's default logger: colored console output plus invaders.log.
// Call once, at the top of main().
void init();

} // namespace logging

// The SPDLOG_ macros also record the file and line of each call
#define LOG_TRACE(...)    SPDLOG_TRACE(__VA_ARGS__)
#define LOG_DEBUG(...)    SPDLOG_DEBUG(__VA_ARGS__)
#define LOG_INFO(...)     SPDLOG_INFO(__VA_ARGS__)
#define LOG_WARN(...)     SPDLOG_WARN(__VA_ARGS__)
#define LOG_ERROR(...)    SPDLOG_ERROR(__VA_ARGS__)
#define LOG_CRITICAL(...) SPDLOG_CRITICAL(__VA_ARGS__)

#endif // LOG_H_
