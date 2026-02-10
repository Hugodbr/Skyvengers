cmake_minimum_required(VERSION 3.30)

project(engine)
    if(MSVC)
        message(STATUS "Adding safety warnings to: MSVC")
        add_compile_options(
            /W4
            /WX
        )
    else()
        message(STATUS "Adding safety warnings to: GCC or Clang")
        add_compile_options(
            -Wall
            -Wextra 
            -Werror 
            -Wpedantic 
        )
    endif()
    
    add_executable(${PROJECT_NAME} main.cpp tasy_sparse_set.cpp ../tasy_any_vector/tasy_any_vector.cpp)


