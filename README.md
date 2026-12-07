# ivf2 application template

A starting point for applications built with [ivf2](https://github.com/jonaslindemann/ivf2), the
Interactive Visualisation Framework 2: a C++23 scene graph library for OpenGL with creative
coding, scientific visualisation, physics and procedural generation.

Click **Use this template** on GitHub to make a new repository from it, or download it as a ZIP.

Or let the script `ivf2_new_project.py` from ivf2 make the project: it downloads this template,
puts your project name in everything and switches on the optional libraries you choose. It
needs only Python 3.9 or newer, opens a window if Qt for Python is installed and asks in the
terminal otherwise; `--help` lists its options, such as `--ivf2-source` for building ivf2 from a
clone of its repository:

```
curl -O https://raw.githubusercontent.com/jonaslindemann/ivf2/main/tools/ivf2_new_project.py
python ivf2_new_project.py
```

## What you need

- CMake 3.24 or newer and a C++23 compiler: Visual Studio 2022 or newer, GCC 13+, Clang 17+ or
  Xcode 16+.
- [vcpkg](https://vcpkg.io), with the environment variable `VCPKG_ROOT` pointing at it:

  ```
  git clone https://github.com/microsoft/vcpkg
  ./vcpkg/bootstrap-vcpkg.sh        # or bootstrap-vcpkg.bat on Windows
  export VCPKG_ROOT=$PWD/vcpkg      # PowerShell: $env:VCPKG_ROOT = "$PWD\vcpkg"
  ```

- On Linux, Ninja and the development packages the dependencies need, for example on Ubuntu:

  ```
  sudo apt install ninja-build pkg-config autoconf autoconf-archive automake libtool \
      libgl1-mesa-dev libglu1-mesa-dev libopengl-dev \
      xorg-dev libxinerama-dev libxcursor-dev libxi-dev libxrandr-dev \
      libwayland-dev libxkbcommon-dev wayland-protocols extra-cmake-modules libasound2-dev
  ```

The first configure builds ivf2 and its dependencies with vcpkg, which takes a while; later
builds reuse vcpkg's binary cache.

## Build and run

Windows (Visual Studio):

```
cmake --preset vs
cmake --build --preset vs-release
build\vs\bin\Release\ivf2_app.exe
```

Linux and macOS (Ninja):

```
cmake --preset release
cmake --build --preset release
./build/release/bin/ivf2_app
```

The program finds its data next to itself: ivf2's shaders and fonts, and the `assets/` folder,
are copied there after each build. Opening the folder in Visual Studio, VS Code (CMake Tools)
or CLion picks up the presets.

## What is in it

| Path | What it is |
|------|-----------|
| `src/main.cpp` | The application: a `GLFWSceneWindow` with lit primitives, a custom shader and an ImGui panel |
| `assets/` | Your data (shaders, textures, models), copied next to the program |
| `CMakeLists.txt` | The build, with options for the optional ivf2 libraries |
| `vcpkg.json` | Dependencies: ivf2, and the features the options turn on |
| `vcpkg-configuration.json` | Where vcpkg finds ivf2 (see "Updating ivf2") |
| `CMakePresets.json` | Presets `vs`, `debug` and `release` |

The sphere's shader in `assets/shaders/` is reloaded when you save it, so you can edit it while
the program runs.

## Optional libraries

ivf2's optional libraries are switched on with CMake options when configuring the first time:

| Option | Library | Header |
|--------|---------|--------|
| `APP_WITH_VIS` | Scientific visualisation (`ivf2::vis`) | `<ivfvis/ivfvis.h>` |
| `APP_WITH_PHYSICS` | Rigid body physics (`ivf2::physics`) | `<ivfphysics/ivfphysics.h>` |
| `APP_WITH_PROC` | Procedural generation (`ivf2::proc`) | `<ivfproc/ivfproc.h>` |
| `APP_WITH_MUSIC` | Scenes driven by a song (`ivf2::music`) | `<ivfmusic/ivfmusic.h>` |

```
cmake --preset vs -DAPP_WITH_PHYSICS=ON -DAPP_WITH_PROC=ON
```

Each option turns on the vcpkg feature of the same name, which builds ivf2 with that library,
links it and defines `APP_WITH_<NAME>` for the code. After changing an option, delete the build
directory (`build/<preset>`) so vcpkg installs the new features. To always use a library,
change the option's default in `CMakeLists.txt`.

## Updating ivf2

ivf2 is not in vcpkg's official registry yet. `vcpkg-configuration.json` takes it from the ivf2
repository, which is a vcpkg registry of its own; the `baseline` of that registry is the commit
whose ivf2 version you get. To move to a newer release, set `baseline` to the latest commit of
ivf2's `main` branch:

```
git ls-remote https://github.com/jonaslindemann/ivf2 refs/heads/main
```

The other `baseline` (the default registry) chooses the versions of all other libraries from
[microsoft/vcpkg](https://github.com/microsoft/vcpkg); keep it at the one ivf2 uses (`builtin-baseline`
in ivf2's `vcpkg.json`) unless you need newer packages.

## Making it yours

- Rename the project and the program: `project(ivf2_app ...)` and the `ivf2_app` target in
  `CMakeLists.txt`, and `name` in `vcpkg.json`.
- Replace `LICENSE` with your own licence.
- More examples: the ivf2 repository has about ninety in `examples/`, and many of them
  [run in the browser](https://jonaslindemann.github.io/ivf2/web/).

## Documentation

- [User guide](https://interactive-visualisation-framework-2.readthedocs.io/)
- [ivf2 on GitHub](https://github.com/jonaslindemann/ivf2)
