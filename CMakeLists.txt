cmake_minimum_required(VERSION 3.16)

project(WebServer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY
    "${CMAKE_BINARY_DIR}/artifacts")

add_executable(WebServer
    source/main.cpp
    source/server.cpp
)

