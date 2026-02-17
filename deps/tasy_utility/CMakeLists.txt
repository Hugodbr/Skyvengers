cmake_minimum_required(VERSION 3.30)

project(tasy_utility)
    add_library(${PROJECT_NAME} STATIC)
    
    target_sources(
        ${PROJECT_NAME}
        PRIVATE
            src/tasy_any_vector.cpp
            src/tasy_any_sparse_set.cpp
            src/tasy_error.cpp
        
        PUBLIC
            FILE_SET ${PROJECT_NAME}_headers
            TYPE HEADERS
            BASE_DIRS src
            FILES
                src/tasy_any_vector.hpp
                src/tasy_any_sparse_set.hpp
                src/tasy_identifier.hpp
                src/tasy_identifier_allocator.hpp
                src/tasy_error.hpp
    )