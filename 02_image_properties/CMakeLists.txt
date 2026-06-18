cmake_minimum_required(VERSION 3.20)

project(02ImageProperties)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)

add_executable(app main.cpp ../include/ImageIO.cpp)

target_include_directories(app PRIVATE ../include)
target_link_libraries(app PRIVATE ${OpenCV_LIBS})

