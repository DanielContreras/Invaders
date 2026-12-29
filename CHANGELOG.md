# Changelog

All notable changes to this project are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

## [Unreleased]

### Added

- A bonus ship that crosses the top of the screen now and then, worth 50 to 300 points ([#77](https://github.com/DanielContreras/Invaders/issues/77))
- Four shields that bullets chip away from both sides, and that invaders trample ([#76](https://github.com/DanielContreras/Invaders/issues/76))

### Fixed

- The window fits on small screens, and can be resized ([#139](https://github.com/DanielContreras/Invaders/issues/139))
- Bullets can't skip an invader or a shield after a slow frame ([#135](https://github.com/DanielContreras/Invaders/issues/135))

## [0.6.0] - 2026-12-27

### Added

- CI checks the code with clang-tidy ([#129](https://github.com/DanielContreras/Invaders/issues/129))
- CI checks the formatting, and runs the tests with sanitizers ([#125](https://github.com/DanielContreras/Invaders/issues/125), [#126](https://github.com/DanielContreras/Invaders/issues/126))
- Dependabot keeps the GitHub Actions up to date ([#127](https://github.com/DanielContreras/Invaders/issues/127))
- The score, the high score and the lives on screen ([#75](https://github.com/DanielContreras/Invaders/issues/75))
- The API reference is [online](https://danielcontreras.github.io/Invaders/), and CI checks it for missing comments ([#114](https://github.com/DanielContreras/Invaders/issues/114))
- An [architecture page](docs/architecture.md) that explains how the game is put together ([#113](https://github.com/DanielContreras/Invaders/issues/113))
- Documentation comments in every header ([#112](https://github.com/DanielContreras/Invaders/issues/112))
- An API reference generated with Doxygen by the `docs` target, starting with the ECS ([#111](https://github.com/DanielContreras/Invaders/issues/111))

### Changed

- The font and the sound effects are now ones we can share ([#43](https://github.com/DanielContreras/Invaders/issues/43))
- Redrawn sprites and icons, based on the original game ([#108](https://github.com/DanielContreras/Invaders/issues/108))

### Removed

- The unused `Gravity` component and placeholder assets ([#116](https://github.com/DanielContreras/Invaders/issues/116))

## [0.5.0] - 2026-12-25

### Added

- Three types of invader bullets, animated as they fall: squiggly, plunger and rolling ([#106](https://github.com/DanielContreras/Invaders/issues/106))
- Three lives: the ship explodes and comes back when a bullet hits it, and the game ends with no lives left or when the fleet reaches the ship ([#73](https://github.com/DanielContreras/Invaders/issues/73))
- Invaders shoot back: about once a second, the lowest invader of a random column drops a bullet ([#72](https://github.com/DanielContreras/Invaders/issues/72))
- The player can only fire again once the explosion of the last hit is gone ([#103](https://github.com/DanielContreras/Invaders/issues/103))
- Bullets destroy the invaders they hit, with a short explosion and 10, 20 or 30 points for the score ([#71](https://github.com/DanielContreras/Invaders/issues/71))
- Collision detection: `CollisionSystem` finds which entities with a `Collider` overlap ([#70](https://github.com/DanielContreras/Invaders/issues/70))

## [0.4.0] - 2026-12-24

### Added

- The invaders walk: an `Animation` component switches between their two frames with every step of the fleet ([#68](https://github.com/DanielContreras/Invaders/issues/68))
- The fleet marches sideways in steps, drops and turns around at the edges, and speeds up as invaders are destroyed ([#67](https://github.com/DanielContreras/Invaders/issues/67))
- A formation of 55 invaders in five rows, with squids at the top, crabs in the middle and octopuses at the bottom ([#66](https://github.com/DanielContreras/Invaders/issues/66))

## [0.3.0] - 2026-12-24

### Added

- Bullets are destroyed once they leave the screen, through a `DestroyOffScreen` component that works for any entity ([#64](https://github.com/DanielContreras/Invaders/issues/64))
- Space fires a bullet from the player's ship, one on screen at a time ([#63](https://github.com/DanielContreras/Invaders/issues/63))

## [0.2.0] - 2026-12-24

### Added

- The player's ship stops at the left and right edges of the window ([#61](https://github.com/DanielContreras/Invaders/issues/61))
- The player's ship moves left and right with the keyboard ([#60](https://github.com/DanielContreras/Invaders/issues/60))
- `MovementSystem`, which moves entities with a `Transform` and a `RigidBody` by their velocity each frame ([#59](https://github.com/DanielContreras/Invaders/issues/59))
- Keyboard input: the arrow keys or A/D move and Space fires, read once per frame into an `InputState` ([#58](https://github.com/DanielContreras/Invaders/issues/58))
- `.git-blame-ignore-revs`, so `git blame` skips the formatting-only commit ([#44](https://github.com/DanielContreras/Invaders/issues/44))

### Changed

- Each CMake preset builds into its own folder under `build/`, and a `.clangd` file points clangd at the Debug build ([#45](https://github.com/DanielContreras/Invaders/issues/45))

## [0.1.0] - 2026-12-21

### Added

- The player's ship is drawn near the bottom of the screen: `Renderable` holds a texture and source rectangle, and `RenderSystem` draws every entity that has one ([#41](https://github.com/DanielContreras/Invaders/issues/41))
- Unit tests for the ECS and `Vec2` with Catch2, run by `ctest` and in CI ([#39](https://github.com/DanielContreras/Invaders/issues/39))
- Windows build through a vcpkg manifest and CMake presets ([#11](https://github.com/DanielContreras/Invaders/pull/11))
- Linux and Windows CI builds on every pull request, with warnings treated as errors ([#9](https://github.com/DanielContreras/Invaders/pull/9), [#12](https://github.com/DanielContreras/Invaders/pull/12), [#13](https://github.com/DanielContreras/Invaders/pull/13), [#15](https://github.com/DanielContreras/Invaders/pull/15))
- clang-format configuration ([#3](https://github.com/DanielContreras/Invaders/pull/3))
- `SDLWrap::Error`, thrown when SDL fails to initialize or load something ([#16](https://github.com/DanielContreras/Invaders/pull/16))
- Log file (`invaders.log`), source file and line in log messages, and a run-time log level through `SPDLOG_LEVEL` ([#17](https://github.com/DanielContreras/Invaders/pull/17))
- `Coordinator::make_signature` ([#19](https://github.com/DanielContreras/Invaders/pull/19))

### Changed

- The game loop passes the real frame time to `update` and logs the average and worst frame time and work time every second ([#40](https://github.com/DanielContreras/Invaders/issues/40))
- Game code lives in an `invaders` namespace, read-only member functions are `const`, and compile-time constants are `constexpr` ([#38](https://github.com/DanielContreras/Invaders/issues/38))
- Replaced Eigen with a small `Vec2` type, and components are now 2D ([#51](https://github.com/DanielContreras/Invaders/issues/51))
- Raised the CMake minimum version to 3.16 and moved to target-based CMake ([#1](https://github.com/DanielContreras/Invaders/pull/1), [#4](https://github.com/DanielContreras/Invaders/pull/4))
- Find SDL2 and its extensions through their official CMake packages ([#5](https://github.com/DanielContreras/Invaders/pull/5))
- Download spdlog with FetchContent instead of vendoring it ([#8](https://github.com/DanielContreras/Invaders/pull/8))
- SDL wrappers own their resources with `std::unique_ptr` and can no longer be copied ([#14](https://github.com/DanielContreras/Invaders/pull/14))
- Logging uses spdlog's default logger, and the `CORE_*` macros are now `LOG_*` ([#17](https://github.com/DanielContreras/Invaders/pull/17))
- Systems are registered together with their signature, and the ECS uses `std::type_index` keys and `unique_ptr` ownership ([#19](https://github.com/DanielContreras/Invaders/pull/19))
- Expanded the README build instructions for Arch, Ubuntu and Windows ([#2](https://github.com/DanielContreras/Invaders/pull/2), [#10](https://github.com/DanielContreras/Invaders/pull/10))

### Fixed

- Memory leaks and double frees in the SDL wrappers, and SDL_ttf never shutting down ([#14](https://github.com/DanielContreras/Invaders/pull/14))
- `ComponentArray` reading an uninitialized size on its first insert ([#19](https://github.com/DanielContreras/Invaders/pull/19))
- Compiler warnings under `-Wall -Wextra -Wpedantic -Wshadow` ([#7](https://github.com/DanielContreras/Invaders/pull/7))
- False errors in headers when using clangd ([#18](https://github.com/DanielContreras/Invaders/pull/18))

### Removed

- `utils::LTimer`, replaced by `std::chrono::steady_clock` ([#40](https://github.com/DanielContreras/Invaders/issues/40))
- The Eigen submodule ([#51](https://github.com/DanielContreras/Invaders/issues/51))
- Platform-specific SDL include blocks ([#6](https://github.com/DanielContreras/Invaders/pull/6))
- The vendored SDL2 CMake find modules ([#5](https://github.com/DanielContreras/Invaders/pull/5))

[Unreleased]: https://github.com/DanielContreras/Invaders/compare/v0.6.0...HEAD
[0.6.0]: https://github.com/DanielContreras/Invaders/compare/v0.5.0...v0.6.0
[0.5.0]: https://github.com/DanielContreras/Invaders/compare/v0.4.0...v0.5.0
[0.4.0]: https://github.com/DanielContreras/Invaders/compare/v0.3.0...v0.4.0
[0.3.0]: https://github.com/DanielContreras/Invaders/compare/v0.2.0...v0.3.0
[0.2.0]: https://github.com/DanielContreras/Invaders/compare/v0.1.0...v0.2.0
[0.1.0]: https://github.com/DanielContreras/Invaders/releases/tag/v0.1.0
