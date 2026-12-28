# Invaders

[![Linux](https://github.com/DanielContreras/Invaders/actions/workflows/linux.yml/badge.svg)](https://github.com/DanielContreras/Invaders/actions/workflows/linux.yml)
[![Windows](https://github.com/DanielContreras/Invaders/actions/workflows/windows.yml/badge.svg)](https://github.com/DanielContreras/Invaders/actions/workflows/windows.yml)
[![Checks](https://github.com/DanielContreras/Invaders/actions/workflows/checks.yml/badge.svg)](https://github.com/DanielContreras/Invaders/actions/workflows/checks.yml)
[![Release](https://img.shields.io/github/v/release/DanielContreras/Invaders)](https://github.com/DanielContreras/Invaders/releases/latest)

A Space Invaders-like game written in C++. For this project we use [SDL2](https://www.libsdl.org/) to handle the platform layer functions, such as audio and input. SDL2 will also handle the animations and rendering of the application. Using SDL2 allows the application to be built cross-platform with relative ease. We also use [spdlog](https://github.com/gabime/spdlog) for logging.

## Getting started

In the following steps we will go over the necessary programs required to build and run the project.

### Prerequisites

- A C++20 compiler: GCC 13+, Clang 17+, or Visual Studio 2019 16.10+ with the "Desktop development with C++" workload
- [CMake](https://cmake.org/download/) 3.16 or newer
- [Git](https://git-scm.com/downloads)
- [SDL2](https://www.libsdl.org/index.php)
- [SDL2_image](https://github.com/libsdl-org/SDL_image)
- [SDL2_mixer](https://github.com/libsdl-org/SDL_mixer)
- [SDL2_ttf](https://github.com/libsdl-org/SDL_ttf)

[spdlog](https://github.com/gabime/spdlog) is downloaded automatically by CMake during the first configure, so it does not need to be installed.
On Windows, the SDL2 libraries are installed automatically by vcpkg (see below).

## Installation

First, download the project

```shell
git clone https://github.com/DanielContreras/Invaders && cd Invaders
```

## Building and Running on Linux

The `CMakeLists.txt` file searches your system for `SDL2`; this means you should install the dependencies mentioned in the prerequisite section using your distributions respective package manager. For more information on installing these dependencies please visit their respective github pages.

On Arch Linux:

```shell
sudo pacman -S base-devel cmake git sdl2-compat sdl2_image sdl2_ttf sdl2_mixer
```

On Ubuntu or Debian:

```shell
sudo apt install build-essential cmake git libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev libsdl2-mixer-dev
```

With your dependencies resolved you can continue on to creating the build directory. You can do this by running

```shell
cmake -B build
```

The build defaults to Debug and writes `build/compile_commands.json` for `clangd` automatically. For an optimized build, use `cmake -B build -DCMAKE_BUILD_TYPE=Release`.

And then to build the project we run

```shell
cmake --build build/
```

You can also use the CMake presets: `cmake --preset linux` and `cmake --build --preset linux` (or `linux-release`). Each preset builds into its own folder, `build/linux/` or `build/linux-release/`, so switching between Debug and Release doesn't rebuild everything. The `.clangd` file points clangd at `build/linux/`, so configure that preset once for editor support.

Similarly, if you need to clean the build files you can run

```shell
cmake --build build/ --target clean
```

After building, this creates an executable that can be found in the `build/bin/` folder. You can run the program with

```shell
./build/bin/Invaders
```

Or build and run in one step with `cmake --build build --target run`.

To run the unit tests after building, use `ctest --test-dir build` (or `ctest --preset linux`). They use [Catch2](https://github.com/catchorg/Catch2), which CMake downloads the first time you configure.

### Checks

Every PR also runs these three checks. To find memory errors and undefined behavior, build and test with [AddressSanitizer](https://clang.llvm.org/docs/AddressSanitizer.html) and [UndefinedBehaviorSanitizer](https://clang.llvm.org/docs/UndefinedBehaviorSanitizer.html):

```shell
cmake --preset linux-sanitize
cmake --build --preset linux-sanitize
ctest --preset linux-sanitize
```

To format the code, use `clang-format`. CI uses version 23.1.8, and other versions can give slightly different results:

```shell
git ls-files '*.h' '*.cc' | xargs clang-format -i
```

To find likely bugs and outdated C++, use `clang-tidy`. The rules are in `.clang-tidy`, and clangd shows the same warnings in your editor:

```shell
cmake --preset linux
git ls-files '*.cc' | xargs -P4 -n1 clang-tidy -p build/linux --quiet
```

## Building and Running on Windows

Install [Visual Studio 2022 or newer](https://visualstudio.microsoft.com/) with the "Desktop development with C++" workload. It includes CMake and [vcpkg](https://vcpkg.io/), which installs the SDL2 libraries listed in `vcpkg.json` automatically the first time you configure.

Open **Developer PowerShell for VS**, go to the project folder, and run

```shell
cmake --preset windows
cmake --build --preset windows
```

The first configure takes a while because vcpkg builds the SDL2 libraries; later builds reuse them. For an optimized build use `cmake --build --preset windows-release`.

After building, the executable is in `build\windows\bin\Debug\` (or `build\windows\bin\Release\`). You can run it with

```shell
.\build\windows\bin\Debug\Invaders.exe
```

To run the unit tests after building, use `ctest --preset windows`.

You can also open the project folder in Visual Studio or VS Code, pick the `windows` preset, and build from there. If you use a standalone vcpkg instead of the one bundled with Visual Studio, set the `VCPKG_ROOT` environment variable to its folder first.

## Documentation

[Architecture](docs/architecture.md) explains how the game is put together, and how to add a component or a system.

The [API reference](https://danielcontreras.github.io/Invaders/) is generated from the comments in the headers with [Doxygen](https://www.doxygen.nl/), and updated on every change to `main`.

To build it yourself, install Doxygen with `sudo pacman -S doxygen` on Arch Linux, `sudo apt install doxygen` on Ubuntu or Debian, or `winget install DimitriVanHeesch.Doxygen` on Windows. Then configure again and build the `docs` target:

```shell
cmake --preset linux
cmake --build --preset linux --target docs
```

Open `build/linux/docs/html/index.html` in a browser to read it. On Windows, use the `windows` preset and folder instead.

## Credits

- Font: [Press Start 2P](https://fonts.google.com/specimen/Press+Start+2P) by CodeMan38, under the [SIL Open Font License](https://github.com/DanielContreras/Invaders/blob/main/res/fonts/PressStart2P-OFL.txt)
- Sound effects: made for this game
- Sprites: closely based on Taito's *Space Invaders* (1978)

## License

This project is licensed under the MIT License, except for the font and the sprites - See the [License](https://github.com/DanielContreras/Invaders/blob/main/LICENSE) file for details.
