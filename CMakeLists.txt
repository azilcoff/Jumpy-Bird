cmake_minimum_required(VERSION 3.17)
project("Jumpy-Bird")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

add_subdirectory("raylib")
add_executable(${PROJECT_NAME} "src/main.cpp" "src/player.cpp" "src/pipe.cpp")

target_include_directories(${PROJECT_NAME} PRIVATE "include/")
target_link_libraries(${PROJECT_NAME} PRIVATE raylib)
