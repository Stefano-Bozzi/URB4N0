cmake_minimum_required(VERSION 3.15)

# project name
project(urb4n0)

# set standard C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# find SFML version 3, these components are required
find_package(SFML 3 COMPONENTS Graphics Window System REQUIRED)

# create the executable
add_executable(urb4n0 main.cpp map.cpp graph.cpp)

# link executable to libraries
target_link_libraries(urb4n0 PRIVATE SFML::Graphics SFML::Window SFML::System)