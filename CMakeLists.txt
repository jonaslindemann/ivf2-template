cmake_minimum_required(VERSION 3.24)

# Optional ivf2 libraries. Each turns on the vcpkg feature of the same name in vcpkg.json,
# which builds ivf2 with that library. Choose them when configuring the first time
# (cmake --preset vs -DAPP_WITH_PHYSICS=ON); after changing them, delete the build directory.
option(APP_WITH_VIS "Scientific visualisation: data sets, colormaps, isosurfaces (ivf2::vis)" OFF)
option(APP_WITH_PHYSICS "Rigid body physics with ReactPhysics3D (ivf2::physics)" OFF)
option(APP_WITH_PROC "Procedural generation: noise, terrain, plants, WFC (ivf2::proc)" OFF)
option(APP_WITH_MUSIC "Scenes driven by a song (ivf2::music)" OFF)

set(_app_modules VIS PHYSICS PROC MUSIC)
foreach(_module IN LISTS _app_modules)
    if(APP_WITH_${_module})
        string(TOLOWER "${_module}" _feature)
        list(APPEND VCPKG_MANIFEST_FEATURES "${_feature}")
    endif()
endforeach()

project(ivf2_app VERSION 0.1.0 DESCRIPTION "An application built with ivf2" LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Programs next to their data: build/<preset>/bin (multi-config generators add <Config>/)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

find_package(ivf2 2.0 CONFIG REQUIRED)

add_executable(ivf2_app src/main.cpp)
target_link_libraries(ivf2_app PRIVATE ivf2::ivf2)

foreach(_module IN LISTS _app_modules)
    if(APP_WITH_${_module})
        string(TOLOWER "${_module}" _lib)
        target_link_libraries(ivf2_app PRIVATE ivf2::${_lib})
        target_compile_definitions(ivf2_app PRIVATE APP_WITH_${_module})
    endif()
endforeach()

if(MSVC)
    target_compile_options(ivf2_app PRIVATE /W4 /utf-8)
else()
    target_compile_options(ivf2_app PRIVATE -Wall -Wextra -Wpedantic)
endif()

# ivf2's shaders and fonts plus the assets/ folder, copied next to the program after each build
ivf2_copy_runtime_files(ivf2_app ASSETS "${CMAKE_CURRENT_SOURCE_DIR}/assets")

# Windows: Release builds open no console window (the log can go to IVF2_LOG_FILE=<path>)
ivf2_windows_gui_executable(ivf2_app)
