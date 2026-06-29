cmake_minimum_required(VERSION 3.18)

project(
    modern_embedded_cpp_experiments
    LANGUAGES CXX
)

include(CTest)

add_subdirectory(concepts-spi-device)
