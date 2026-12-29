cmake_minimum_required(VERSION 3.16)
project(nbody_gravity LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release)
endif()

add_library(nbody src/gravity.cpp src/simulation.cpp src/systems.cpp src/svg.cpp)
target_include_directories(nbody PUBLIC include)
if(NOT MSVC)
  target_compile_options(nbody PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(orbits app/main.cpp)
target_link_libraries(orbits PRIVATE nbody)

enable_testing()
add_executable(nbody_tests tests/tests.cpp)
target_link_libraries(nbody_tests PRIVATE nbody)
foreach(name vec2 lone_body pull_strength pull_direction equal_and_opposite
             circular_orbit figure_eight energy_error)
  add_test(NAME ${name} COMMAND nbody_tests ${name})
endforeach()
