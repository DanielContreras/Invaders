#ifndef LOG_H_
#define LOG_H_

/// @file
/// Logging for the whole game, through spdlog.
///
/// Every message has a level, from trace (the least important) to critical. The arguments are a
/// format string and its values, like `LOG_INFO("Score: {}", score)`.
///
/// A Debug build leaves out trace, and a Release build leaves out debug too. They're removed at
/// compile time, so they cost nothing. The SPDLOG_LEVEL environment variable can hide more of them.

// SPDLOG_ACTIVE_LEVEL comes from CMake. Calls below it are removed at compile time
#include <spdlog/spdlog.h>

/// Sets up the logger that the LOG_ macros use.
namespace logging {

/// Sends the messages to the console, in color, and to invaders.log.
///
/// Call it once, at the top of main(). Every run starts a new invaders.log.
void init();

} // namespace logging

// The SPDLOG_ macros also record the file and line of each call
#define LOG_TRACE(...)    SPDLOG_TRACE(__VA_ARGS__) ///< For details that would flood the log.
#define LOG_DEBUG(...)    SPDLOG_DEBUG(__VA_ARGS__) ///< For details that help while developing.
#define LOG_INFO(...)     SPDLOG_INFO(__VA_ARGS__)  ///< For normal events worth knowing about.
#define LOG_WARN(...)     SPDLOG_WARN(__VA_ARGS__)  ///< For something odd that the game can handle.
#define LOG_ERROR(...)    SPDLOG_ERROR(__VA_ARGS__) ///< For something that failed.
#define LOG_CRITICAL(...) SPDLOG_CRITICAL(__VA_ARGS__) ///< For a failure that ends the game.

#endif // LOG_H_
