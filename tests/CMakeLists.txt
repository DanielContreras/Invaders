# Unit tests for the parts of the game that don't need a window: the ECS and the math types
add_executable(tests ecs_test.cc vec2_test.cc printers.h)

target_compile_features(tests PRIVATE cxx_std_20)

target_include_directories(tests PRIVATE ${PROJECT_SOURCE_DIR}/include)

target_compile_options(tests PRIVATE
  "$<$<CXX_COMPILER_ID:MSVC>:/W4;/permissive->"
  "$<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall;-Wextra;-Wpedantic;-Wshadow>")

# Catch2WithMain supplies main(), so test files only contain test cases
target_link_libraries(tests PRIVATE Catch2::Catch2WithMain spdlog::spdlog)

# Register every TEST_CASE with CTest, so `ctest` runs and reports each one separately
include(Catch)
catch_discover_tests(tests)
