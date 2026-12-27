cmake_minimum_required(VERSION 3.16...4.0)
project(Invaders VERSION 0.6.0 LANGUAGES CXX)

# Default to a Debug build when no build type is given (single-config generators only)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# Write build/compile_commands.json for clangd and other tools
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Use -std=c++20, not -std=gnu++20
set(CMAKE_CXX_EXTENSIONS OFF)

# SDL2 and its extension libraries, via the CMake config files they install
find_package(SDL2 CONFIG REQUIRED)
find_package(SDL2_image CONFIG REQUIRED)
find_package(SDL2_ttf CONFIG REQUIRED)
find_package(SDL2_mixer CONFIG REQUIRED)

# spdlog: downloaded and built with the project, pinned to a release tag
include(FetchContent)
FetchContent_Declare(
  spdlog
  GIT_REPOSITORY https://github.com/gabime/spdlog.git
  GIT_TAG v1.17.0
  GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(spdlog)

# Keep spdlog's own sources out of compile_commands.json, so clangd only borrows
# compile flags from project files when it opens a header
set_target_properties(spdlog PROPERTIES EXPORT_COMPILE_COMMANDS OFF)

# Put the executable in build/bin
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# All .cc files under src/; CONFIGURE_DEPENDS re-globs when files are added or removed
file(GLOB_RECURSE SOURCE_FILES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cc")

add_executable(${PROJECT_NAME} ${SOURCE_FILES})

target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_20)

target_include_directories(${PROJECT_NAME} PRIVATE include)

# Log calls below this level are compiled out: debug and up in Debug builds, info and up otherwise
target_compile_definitions(${PROJECT_NAME} PRIVATE
  SPDLOG_ACTIVE_LEVEL=$<IF:$<CONFIG:Debug>,SPDLOG_LEVEL_DEBUG,SPDLOG_LEVEL_INFO>)

target_compile_options(${PROJECT_NAME} PRIVATE
  "$<$<CXX_COMPILER_ID:MSVC>:/W4;/permissive->"
  "$<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall;-Wextra;-Wpedantic;-Wshadow>")

# vcpkg can provide static-only builds, so fall back to the -static targets when needed
target_link_libraries(
  ${PROJECT_NAME}
  PRIVATE spdlog::spdlog
          SDL2::SDL2
          $<IF:$<TARGET_EXISTS:SDL2_image::SDL2_image>,SDL2_image::SDL2_image,SDL2_image::SDL2_image-static>
          $<IF:$<TARGET_EXISTS:SDL2_ttf::SDL2_ttf>,SDL2_ttf::SDL2_ttf,SDL2_ttf::SDL2_ttf-static>
          $<IF:$<TARGET_EXISTS:SDL2_mixer::SDL2_mixer>,SDL2_mixer::SDL2_mixer,SDL2_mixer::SDL2_mixer-static>)

# SDL2main supplies the platform entry point (WinMain on Windows); not every install ships it
if(TARGET SDL2::SDL2main)
  target_link_libraries(${PROJECT_NAME} PRIVATE SDL2::SDL2main)
endif()

# Tests: on by default, turn off with -DINVADERS_BUILD_TESTS=OFF
option(INVADERS_BUILD_TESTS "Build the unit tests" ON)
if(INVADERS_BUILD_TESTS)
  FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.16.1
    GIT_SHALLOW TRUE)
  FetchContent_MakeAvailable(Catch2)
  set_target_properties(Catch2 Catch2WithMain PROPERTIES EXPORT_COMPILE_COMMANDS OFF)

  enable_testing()
  add_subdirectory(tests)
endif()

# `cmake --build build --target run` builds the game, then runs it from the repo root
add_custom_target(run
  COMMAND $<TARGET_FILE:${PROJECT_NAME}>
  DEPENDS ${PROJECT_NAME}
  WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
  USES_TERMINAL)

# `cmake --build build --target docs` generates the API reference in build/docs/html. Doxygen is
# optional: without it, there's just no docs target
find_package(Doxygen QUIET)
if(DOXYGEN_FOUND)
  set(DOXYGEN_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/docs)
  set(DOXYGEN_PROJECT_BRIEF "A Space Invaders-like game written in C++")
  set(DOXYGEN_USE_MDFILE_AS_MAINPAGE README.md)
  # The first sentence of a comment is its summary, like in Javadoc
  set(DOXYGEN_JAVADOC_AUTOBRIEF YES)
  # Only print warnings, not every step
  set(DOXYGEN_QUIET YES)
  # Show paths the way #include spells them
  set(DOXYGEN_STRIP_FROM_PATH include .)
  set(DOXYGEN_STRIP_FROM_INC_PATH include)
  doxygen_add_docs(docs README.md docs include COMMENT "Generating the API reference")
else()
  message(STATUS "Doxygen not found, so there is no docs target")
endif()
