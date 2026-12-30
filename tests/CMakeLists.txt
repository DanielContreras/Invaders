# Unit tests for the parts of the game that don't need a window. Game sources that the tests
# exercise are compiled in directly, like movement_system.cc
add_executable(tests animation_system_test.cc animation_test.cc bonus_test.cc
  bounds_system_test.cc collision_system_test.cc ecs_test.cc fleet_system_test.cc formation_test.cc
  frame_stats_test.cc hud_test.cc input_test.cc invader_bullet_system_test.cc
  invader_fire_system_test.cc invader_test.cc
  lifetime_system_test.cc march_test.cc movement_system_test.cc off_screen_system_test.cc
  player_bullet_system_test.cc player_system_test.cc rect_test.cc shields_test.cc steps_test.cc
  utils_test.cc vec2_test.cc printers.h
  ${PROJECT_SOURCE_DIR}/src/game/shields.cc
  ${PROJECT_SOURCE_DIR}/src/systems/animation_system.cc
  ${PROJECT_SOURCE_DIR}/src/systems/bounds_system.cc
  ${PROJECT_SOURCE_DIR}/src/systems/collision_system.cc
  ${PROJECT_SOURCE_DIR}/src/systems/fleet_system.cc
  ${PROJECT_SOURCE_DIR}/src/systems/invader_bullet_system.cc
  ${PROJECT_SOURCE_DIR}/src/systems/invader_fire_system.cc
  ${PROJECT_SOURCE_DIR}/src/systems/lifetime_system.cc
  ${PROJECT_SOURCE_DIR}/src/systems/movement_system.cc
  ${PROJECT_SOURCE_DIR}/src/systems/off_screen_system.cc
  ${PROJECT_SOURCE_DIR}/src/systems/player_bullet_system.cc
  ${PROJECT_SOURCE_DIR}/src/systems/player_system.cc)

target_compile_features(tests PRIVATE cxx_std_20)

target_include_directories(tests PRIVATE ${PROJECT_SOURCE_DIR}/include)

target_compile_options(tests PRIVATE
  "$<$<CXX_COMPILER_ID:MSVC>:/W4;/permissive->"
  "$<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall;-Wextra;-Wpedantic;-Wshadow>")

# Catch2WithMain supplies main(), so test files only contain test cases. SDL2 is for its headers:
# components use SDL types like SDL_Rect, but the tests never open a window
target_link_libraries(tests PRIVATE Catch2::Catch2WithMain spdlog::spdlog SDL2::SDL2)

# Register every TEST_CASE with CTest, so `ctest` runs and reports each one separately
include(Catch)
catch_discover_tests(tests)
