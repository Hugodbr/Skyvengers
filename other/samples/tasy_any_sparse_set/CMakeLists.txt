cmake_minimum_required(VERSION 3.30)

# TODO: this should go in a preset file. I.e. `CMake[User]Presets.json`
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED YES)

project(any_sparse_set)
    include(compile_options.cmake)
    set(TASY_SOURCE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../../..)
    set(TASY_ANY_SPARSE_SET_SOURCE_DIRECTORY ${TASY_SOURCE_DIRECTORY}/deps/tasy_utility)
    add_subdirectory(${TASY_ANY_SPARSE_SET_SOURCE_DIRECTORY} ${CMAKE_BINARY_DIR}/tasy_utility)
    
    add_executable(${PROJECT_NAME})
    target_link_libraries(${PROJECT_NAME} PRIVATE tasy_utility)

    target_sources(
        ${PROJECT_NAME}
        PRIVATE
            main.cpp
    )
