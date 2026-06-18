cmake_minimum_required(VERSION 3.20)

project(03Resize)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)

add_executable(app main.cpp)
add_executable(assignment assignment.cpp)

target_link_libraries(app PRIVATE ${OpenCV_LIBS})
target_link_libraries(assignment PRIVATE ${OpenCV_LIBS})