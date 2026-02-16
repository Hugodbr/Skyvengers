cmake_minimum_required(VERSION 3.30)

project(tasy_rendering_ogre)
    include(cmake/fetch_ogre.cmake)
    tasy_fetch_ogre()

    add_library(${PROJECT_NAME})
    set(OGRE_SHADER_GENERATOR_TARGET ${PROJECT_NAME})
    add_subdirectory(deps/ogre_shader_generator)
    
    target_link_libraries(${PROJECT_NAME} PRIVATE OgreMain)
    target_link_libraries(${PROJECT_NAME} PRIVATE OgreRTShaderSystem)

    add_library(${PROJECT_NAME})

    target_sources(
        PRIVATE
            src/tasy_rendering_backend_ogre.cpp

        PUBLIC
            FILE_SET ${PROJECT_NAME}_headers
            TYPE HEADERS
            BASE_DIRS src
            FILES
                src/tasy_rendering_backend_ogre.hpp
    )