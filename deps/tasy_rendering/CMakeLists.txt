cmake_minimum_required(VERSION 3.30)

project(tasy_rendering)
    add_library(${PROJECT_NAME})

    # XXX: if we had more rendering backends here we would choose which
    add_subdirectory(backends/ogre)
    target_link_libraries(${PROJECT_NAME} PRIVATE tasy_rendering_ogre)

    target_sources(
        ${PROJECT_NAME}
        PRIVATE
            src/tasy_rendering_frontend.cpp

        PUBLIC
            FILE_SET ${PROJECT_NAME}_headers
            TYPE HEADERS
            BASE_DIRS src
            FILES
                src/tasy_rendering_frontend.hpp
    )