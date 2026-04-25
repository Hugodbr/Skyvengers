cmake_minimum_required(VERSION 3.30)

# TODO: this project should invoke scr/Skyvengers/CMakeLists.txt
project(
    skyvengers
    VERSION 0.1.0
    DESCRIPTION "Skyvengers"
    LANGUAGES C CXX
)
    include(FetchContent)
    set(FETCHCONTENT_UPDATES_DISCONNECTED OFF)
    FetchContent_Declare(
        ecstasy
        # SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/dependencies/tasy_engine
        GIT_REPOSITORY https://github.com/Proyecto3-FDI-UCM/2526-Grupo04-ECStasy.git
        GIT_TAG ecsmigration
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
        GIT_REMOTE_UPDATE_STRATEGY CHECKOUT
    )
    FetchContent_MakeAvailable(ecstasy)
    FetchContent_GetProperties(ecstasy)
    message(STATUS "ecstasy source dir: ${ecstasy_SOURCE_DIR}")

    execute_process(
        COMMAND git switch ecsmigration
        WORKING_DIRECTORY ${ecstasy_SOURCE_DIR}
        COMMAND_ERROR_IS_FATAL ANY
    )
    execute_process(
        COMMAND git pull
        WORKING_DIRECTORY ${ecstasy_SOURCE_DIR}
        COMMAND_ERROR_IS_FATAL ANY
    )

    add_library(${PROJECT_NAME} MODULE)
    set_target_properties(
        ${PROJECT_NAME}
        PROPERTIES
            OUTPUT_NAME "game_plugin"
    )
    target_compile_definitions(${PROJECT_NAME} PRIVATE TASY_API_IMPORT=true)
    target_link_libraries(${PROJECT_NAME} PRIVATE tasy_engine)

    target_sources(
        ${PROJECT_NAME}
        PRIVATE
            src/skyvengers_sample.hpp

            src/game_manager.cpp

            src/game_state/state_game_loop.cpp
            src/game_state/state_main_menu.cpp
            src/game_state/state_pause.cpp

            src/game_core.cpp
            src/main_entry.cpp

            src/entity_component_ids.cpp
            src/game_components.hpp

            src/npcs.cpp
            src/player.cpp
            src/map.cpp
        # PUBLIC
        #     FILE_SET game_plugin_headers
        #     BASE_DIRS src/Skyvengers
        #     TYPE HEADERS
        #     FILES
            src/entity_component_ids.hpp
            src/game_components.hpp

            src/game_manager.hpp
            src/visual/ui_manager.hpp

            src/game_state/game_state.hpp
            src/game_state/state_game_loop.hpp
            src/game_state/state_main_menu.hpp
            src/game_state/state_pause.hpp
            src/game_state/state_results.hpp

            src/systems/collision_system.hpp

            src/game_manager.cpp
            src/visual/ui_manager.cpp
            
            src/entities/player.hpp
            src/entities/enemy.hpp
            src/game_state/state_game_loop.cpp
            src/game_state/state_main_menu.cpp
            src/game_state/state_pause.cpp
            src/game_state/state_results.cpp

            src/systems/collision_system.cpp
            src/npcs.hpp
            src/player.hpp
            src/map.hpp

            src/entities/player.cpp
            src/entities/enemy.cpp

            src/game_core.cpp
        # PUBLIC
        #     FILE_SET game_plugin_headers
        #     BASE_DIRS src/Skyvengers
        #     TYPE HEADERS
        #     FILES
    )
    source_group(
        TREE ${CMAKE_CURRENT_SOURCE_DIR}
        FILES

            src/skyvengers_sample.hpp

            src/game_manager.hpp
            src/visual/ui_manager.hpp

            src/game_state/game_state.hpp
            src/game_state/state_game_loop.hpp
            src/game_state/state_main_menu.hpp
            src/game_state/state_pause.hpp
            src/game_state/state_results.hpp

            src/entities/player.hpp
            src/entities/enemy.hpp

            src/systems/collision_system.hpp

            src/game_manager.cpp
            src/visual/ui_manager.cpp
            

            src/game_state/state_game_loop.cpp
            src/game_state/state_main_menu.cpp
            src/game_state/state_pause.cpp
            src/game_state/state_results.cpp

            src/systems/collision_system.cpp

            src/entities/player.cpp
            src/entities/enemy.cpp

            src/game_core.cpp
    )


    install(
        TARGETS ${PROJECT_NAME}
        LIBRARY DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
        COMPONENT ${PROJECT_NAME}_shared_lib
    )
    install(
        FILES $<TARGET_PDB_FILE:${PROJECT_NAME}> 
        DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
        OPTIONAL
        COMPONENT ${PROJECT_NAME}_pdb
    )

    add_custom_command(
        TARGET ${PROJECT_NAME}
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} --install ${CMAKE_BINARY_DIR} --config $<CONFIG> --component ${PROJECT_NAME}_shared_lib
        COMMAND ${CMAKE_COMMAND} --install ${CMAKE_BINARY_DIR} --config $<CONFIG> --component ${PROJECT_NAME}_pdb
        COMMENT "Installing ${PROJECT_NAME} dynamic library and PDB files"
        USES_TERMINAL
    )


    # ASSETS---------------------------------------------------------------------

    install(
        DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/assets
        DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
        COMPONENT game_assets
    )

    add_custom_command(
        TARGET ${PROJECT_NAME}
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} --install ${CMAKE_BINARY_DIR} --config $<CONFIG> --component game_assets
        COMMENT "Installing assets folder"
        USES_TERMINAL
    )