cmake_minimum_required(VERSION 3.20)
project(SimpleWebServer)

set(CMAKE_CXX_STANDARD 17)

add_executable(SimpleWebServer main.cpp)

target_link_libraries(SimpleWebServer ws2_32)