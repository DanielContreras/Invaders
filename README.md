# Invaders

A Space Invaders-like game written in C++. For this project we use [SDL2](https://www.libsdl.org/) to handle the platform layer functions, such as audio and input. SDL2 will also handle the animations and rendering of the application. Using SDL2 allows the application to be built cross-platform with relative ease. We also use [spdlog](https://github.com/gabime/spdlog) for logging and [Eigen](https://eigen.tuxfamily.org/index.php?title=Main_Page) for a simple math library.

## Getting started

In the following steps we will go over the necessary programs required to build and run the project.

### Prerequisites

- A C++20 compiler: GCC 10+, Clang 12+, or Visual Studio 2019 16.10+ with the "Desktop development with C++" workload
- [CMake](https://cmake.org/download/) 3.16 or newer
- [Git](https://git-scm.com/downloads)
- [SDL2](https://www.libsdl.org/index.php)
- [SDL2_image](https://github.com/libsdl-org/SDL_image)
- [SDL2_mixer](https://github.com/libsdl-org/SDL_mixer)
- [SDL2_ttf](https://github.com/libsdl-org/SDL_ttf)

[spdlog](https://github.com/gabime/spdlog) is downloaded automatically by CMake during the first configure, so it does not need to be installed.

## Installation

First, we download the project and install the git-submodules, with the following command

```shell
git clone --recurse-submodules https://github.com/DanielContreras/Invaders && cd Invaders
```

If you cloned the repository without `recurse-submodules` you can run

```shell
git submodule init && git submodule update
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

Similarly, if you need to clean the build files you can run

```shell
cmake --build build/ --target clean
```

After building, this creates an executable that can be found in the `build/bin/` folder. You can run the program with

```shell
./build/bin/Invaders
```

Or build and run in one step with `cmake --build build --target run`.

## Building and Running on Windows

If you are on Windows it is recommended that you use the [vcpkg](https://vcpkg.io/en/index.html) package manager to easily install the prerequisite packages. For more information on installing packages and setting up `vcpkg`, please visit their [getting started](https://vcpkg.io/en/getting-started.html) page. The `CMakeLists.txt` file currently searches your system for the necessary libraries. If you do not plan on using `vcpkg` then you will need to re-configure the build files yourself.

Assuming you are using `vcpkg`, we begin by installing `vcpkg` from the project root directory

```shell
git clone https://github.com/Microsoft/vcpkg.git
```

Then we run the bootstrap script to build `vcpkg`

```shell
.\vcpkg\bootstrap-vcpkg.bat
```

Followed by installing the prerequisite packages necessary for building the project

```shell
.\vcpkg\vcpkg.exe install sdl2:x64-windows sdl2-ttf:x64-windows sdl2-image:x64-windows sdl2-mixer:x64-windows
```

Assuming you have installed the packages using `vcpkg` the next step is to build the project. To do this we first create the build files with

```shell
cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=vcpkg/scripts/buildsystems/vcpkg.cmake
```

If you installed `vcpkg` somewhere else, replace `vcpkg/` with the path to your `vcpkg` folder. Next, we actually build the project using

```shell
cmake --build build/
```

Visual Studio chooses the build type when building rather than when configuring, so for an optimized build use `cmake --build build/ --config Release`.

Similarly, if you need to clean the build files you can run

```shell
cmake --build build/ --target clean
```

After building, this creates an executable that can be found in the `build/bin/Debug/` folder. You can run the program with

```shell
.\build\bin\Debug\Invaders.exe
```

## License

This project is licensed under the MIT License - See the [License](LICENSE) file for details.
