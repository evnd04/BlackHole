cmake_minimum_required(VERSION 3.20)
project(blackhole_cpu CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED sdl2)

add_executable(blackhole_cpu
  src/app/main.cpp
  src/app/Camera.cpp
  src/ray/RayTracer.cpp
  src/render/SDLRenderer.cpp
  src/physics/AccretionDisk.cpp
)

target_include_directories(blackhole_cpu PRIVATE
  src
  ${SDL2_INCLUDE_DIRS}
)

target_link_directories(blackhole_cpu PRIVATE
  ${SDL2_LIBRARY_DIRS}
)

target_link_libraries(blackhole_cpu PRIVATE
  ${SDL2_LIBRARIES}
)

target_compile_options(blackhole_cpu PRIVATE
  ${SDL2_CFLAGS_OTHER}
)