cmake_minimum_required(VERSION 3.30)

# TODO: this should go in a preset file. I.e. `CMake[User]Presets.json`
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED YES)

project(sparse_set)
    include(compile_options.cmake)
    add_executable(${PROJECT_NAME} main.cpp tasy_sparse_set.cpp ../tasy_any_vector/tasy_any_vector.cpp)


