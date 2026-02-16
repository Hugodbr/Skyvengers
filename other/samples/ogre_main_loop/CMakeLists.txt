cmake_minimum_required(VERSION 3.30)

project(lanretxe)
    include(cmake/fetch_ogre.cmake)
    lanretxe_fetch_ogre()

    add_executable(${PROJECT_NAME})
    add_subdirectory(deps/ogre/shader_generator)
    
    # TODO: @Eric11195 Remove linking and fetching ogre directly. And instead link with tasy_rendering after adding it as a subdirectory
    target_link_libraries(${PROJECT_NAME} PRIVATE OgreMain)
    target_link_libraries(${PROJECT_NAME} PRIVATE OgreRTShaderSystem)

    target_sources(
        ${PROJECT_NAME}
        PRIVATE
            src/main.cpp

        PUBLIC
            FILE_SET ${PROJECT_NAME}_headers
            TYPE HEADERS
            BASE_DIRS src
            FILES
                src/main.hpp
    )
