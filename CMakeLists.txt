cmake_minimum_required(VERSION 3.16...4.0)
project(Invaders LANGUAGES CXX)

# Default to a Debug build when no build type is given (single-config generators only)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# Write build/compile_commands.json for clangd and other tools
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Use -std=c++20, not -std=gnu++20
set(CMAKE_CXX_EXTENSIONS OFF)

if(UNIX)
  # Add SDL2 CMake modules
  list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/dep/cmake/sdl2)
endif()

# Add SDL2 library
find_package(SDL2 REQUIRED)
if(WIN32)
  find_package(SDL2-image REQUIRED)
endif()
if(UNIX)
  find_package(SDL2_image REQUIRED)
endif()
find_package(SDL2_ttf REQUIRED)
find_package(SDL2_mixer REQUIRED)

# Look for spdlog package (has to be installed on system)
if(NOT TARGET spdlog)
  find_package(spdlog REQUIRED)
endif()

# Put the executable in build/bin
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# All .cc files under src/; CONFIGURE_DEPENDS re-globs when files are added or removed
file(GLOB_RECURSE SOURCE_FILES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cc")

add_executable(${PROJECT_NAME} ${SOURCE_FILES})

target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_20)

target_include_directories(${PROJECT_NAME} PRIVATE include)
# SYSTEM: don't show warnings from inside third-party Eigen headers
target_include_directories(${PROJECT_NAME} SYSTEM PRIVATE dep/Eigen)

target_compile_options(${PROJECT_NAME} PRIVATE
  "$<$<CXX_COMPILER_ID:MSVC>:/W4;/permissive->"
  "$<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall;-Wextra;-Wpedantic;-Wshadow>")

if(WIN32)
  target_link_libraries(
    ${PROJECT_NAME}
    PRIVATE spdlog::spdlog
    PRIVATE SDL2::SDL2
    PRIVATE SDL2::SDL2main
    PRIVATE SDL2::SDL2_image
    PRIVATE
      $<IF:$<TARGET_EXISTS:SDL2_ttf::SDL2_ttf>,SDL2_ttf::SDL2_ttf,SDL2_ttf::SDL2_ttf-static>
    PRIVATE
      $<IF:$<TARGET_EXISTS:SDL2_mixer::SDL2_mixer>,SDL2_mixer::SDL2_mixer,SDL2_mixer::SDL2_mixer-static>
  )
elseif(UNIX)
  target_link_libraries(
    ${PROJECT_NAME}
    PRIVATE spdlog::spdlog
    PRIVATE SDL2::Main
    PRIVATE SDL2::Image
    PRIVATE SDL2::TTF
    PRIVATE SDL2::Mixer)
endif()

# `cmake --build build --target run` builds the game, then runs it from the repo root
add_custom_target(run
  COMMAND $<TARGET_FILE:${PROJECT_NAME}>
  DEPENDS ${PROJECT_NAME}
  WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
  USES_TERMINAL)
