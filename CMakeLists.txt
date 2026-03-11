cmake_minimum_required(VERSION 3.30)

# TODO: this project should invoke scr/Skyvengers/CMakeLists.txt
project(
    skyvengers
    VERSION 0.1.0
    DESCRIPTION "Skyvengers"
    LANGUAGES C CXX
)
    include(FetchContent)
    FetchContent_Declare(
        tasy_engine
        # SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/dependencies/tasy_engine
        GIT_REPOSITORY https://github.com/Proyecto3-FDI-UCM/2526-Grupo04-ECStasy.git
        GIT_TAG cdev
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
    )
    FetchContent_MakeAvailable(tasy_engine)

    add_library(game_plugin MODULE)
    target_compile_definitions(game_plugin PRIVATE TASY_API_IMPORT=true)
    target_link_libraries(game_plugin PRIVATE tasy_engine)

    target_sources(
        game_plugin
        PRIVATE
            src/Skyvengers/game_core.cpp
        # PUBLIC
        #     FILE_SET game_plugin_headers
        #     BASE_DIRS src/Skyvengers
        #     TYPE HEADERS
        #     FILES
    )


    install(
        TARGETS game_plugin
        LIBRARY DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
        COMPONENT game_plugin_shared_lib
    )
    install(
        FILES $<TARGET_PDB_FILE:game_plugin> 
        DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
        OPTIONAL
        COMPONENT game_plugin_pdb
    )

    add_custom_command(
        TARGET game_plugin
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} --install ${CMAKE_BINARY_DIR} --config $<CONFIG> --component game_plugin_shared_lib
        COMMAND ${CMAKE_COMMAND} --install ${CMAKE_BINARY_DIR} --config $<CONFIG> --component game_plugin_pdb
        COMMENT "Installing game_plugin dynamic library and PDB files"
        USES_TERMINAL
    )

    
    # set(angry_balls_solution_link_dst "${CMAKE_SOURCE_DIR}/${PROJECT_NAME}.sln")
    # set(angry_balls_solution_link_src "${CMAKE_BINARY_DIR}/${PROJECT_NAME}.sln")
    # if (UNIX)
    #     execute_process(COMMAND "${CMAKE_COMMAND}" -E create_symlink "${angry_balls_solution_link_src}" "${angry_balls_solution_link_dst}")
    # else()
    #     file(TO_NATIVE_PATH "${angry_balls_solution_link_dst}" _dstDir)
    #     file(TO_NATIVE_PATH "${angry_balls_solution_link_src}" _srcDir)
    #     execute_process(COMMAND runas.exe /user:Administrator "cmd.exe /c mklink "${_dstDir}" "${_srcDir}"")
    # endif()