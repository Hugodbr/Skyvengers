cmake_minimum_required(VERSION 3.30)

project(identifier_allocator)
    include(compile_options.cmake)
    set(TASY_SOURCE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../../..)
    set(TASY_IDENTIFIER_ALLOCATOR_SET_SOURCE_DIRECTORY ${TASY_SOURCE_DIRECTORY}/deps/tasy_utility)
    add_subdirectory(${TASY_IDENTIFIER_ALLOCATOR_SET_SOURCE_DIRECTORY} ${CMAKE_BINARY_DIR}/deps/tasy_utility)
    
    add_executable(${PROJECT_NAME})
    target_link_libraries(${PROJECT_NAME} PRIVATE tasy_utility)

    target_sources(
        ${PROJECT_NAME}
        PRIVATE
            main.cpp
    )
