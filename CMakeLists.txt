cmake_minimum_required(VERSION 3.15)

# Tell CMake this is your project
project(Pokemon)

# Use C++17
set(CMAKE_CXX_STANDARD 17)

# Vcpkg toolchain
set(CMAKE_TOOLCHAIN_FILE "C:\\Users\\annie\\Documents\\vcpkg\\scripts\\buildsystems\\vcpkg.cmake"
    CACHE STRING "Vcpkg toolchain file")

set(CMAKE_PREFIX_PATH "C:/Users/annie/Documents/vcpkg/installed/x64-windows")
# Find SFML using vcpkg-style CONFIG mode
find_package(SFML COMPONENTS Network Graphics Window Audio System CONFIG REQUIRED)

# Find CPR via vcpkg
find_package(cpr CONFIG REQUIRED)

# Your main file
add_executable(Pokemon src/main.cpp src/data.cpp src/pokemon.cpp src/map.cpp src/user.cpp src/render_map.cpp src/inventory.cpp)

# Tell CMake where to find headers
target_include_directories(Pokemon PRIVATE include)

# Link CPR
target_link_libraries(Pokemon PRIVATE 
    cpr::cpr
    SFML::Graphics
    SFML::Window
    SFML::System
    SFML::Audio
    SFML::Network
)
