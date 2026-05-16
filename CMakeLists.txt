cmake_minimum_required(VERSION 3.30)

# TODO: this project should invoke scr/Skyvengers/CMakeLists.txt
project(
    skyvengers
    VERSION 0.1.0
    DESCRIPTION "Skyvengers"
    LANGUAGES C CXX
)

    # option(ENABLE_ASAN "Enable AddressSanitizer" ON)

    set(ENABLE_ASAN OFF CACHE BOOL "Enable AddressSanitizer" FORCE)

    message(STATUS "ENABLE_ASAN=${ENABLE_ASAN}")

    if (ENABLE_ASAN AND MSVC)
        message(WARNING "Activating ASAN")
        add_compile_options(
            /fsanitize=address
            /Zi
        )

        add_link_options(
            /DEBUG
        )
    endif()

    include(FetchContent)
    set(FETCHCONTENT_UPDATES_DISCONNECTED OFF)
    FetchContent_Declare(
        ecstasy
        # SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/dependencies/tasy_engine
        GIT_REPOSITORY https://github.com/Proyecto3-FDI-UCM/2526-Grupo04-ECStasy.git
        GIT_TAG ML_emergency_fix
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
        GIT_REMOTE_UPDATE_STRATEGY CHECKOUT
    )
    FetchContent_MakeAvailable(ecstasy)
    FetchContent_GetProperties(ecstasy)
    message(STATUS "ecstasy source dir: ${ecstasy_SOURCE_DIR}")

    execute_process(
        COMMAND git switch ML_emergency_fix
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

    target_sources(${PROJECT_NAME}
        PUBLIC
            src/game_export.cpp

            src/game_manager.cpp

            src/visual/ui_manager.cpp

            src/game_state/state_game_loop.cpp
            src/game_state/state_main_menu.cpp
            src/game_state/state_pause.cpp
            src/game_state/state_results.cpp
            src/game_state/level_selection.cpp

            src/systems/collision_system.cpp
            src/systems/camera_system.cpp
            src/systems/plane_movement_system.cpp
            src/systems/main_menu_system.cpp
	    src/systems/lap_system.cpp

            src/helper_systems/move_all_system.cpp

        PUBLIC
            FILE_SET game_plugin_headers
            TYPE HEADERS
            BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/src
            FILES

            src/skyvengers_sample.hpp # temporary

            src/leak_detection.hpp
            src/game_manager.hpp

            src/visual/ui_manager.hpp

            src/game_state/game_state.hpp
            src/game_state/state_game_loop.hpp
            src/game_state/state_main_menu.hpp
            src/game_state/state_pause.hpp
            src/game_state/state_results.hpp
            src/game_state/level_selection.hpp

            src/components/game_components.hpp
            src/components/constants.hpp

            src/systems/collision_system.hpp
            src/systems/camera_system.hpp
            src/systems/plane_movement_system.hpp
            src/systems/main_menu_system.hpp
	    src/systems/lap_system.hpp

            src/helper_systems/move_all_system.hpp
    )
    source_group(
        TREE ${CMAKE_CURRENT_SOURCE_DIR}/src
        FILES

            src/skyvengers_sample.hpp # temporary

            src/game_export.cpp

            src/game_manager.hpp
            src/game_manager.cpp

            src/visual/ui_manager.hpp
            src/visual/ui_manager.cpp

            src/game_state/game_state.hpp
            src/game_state/state_game_loop.hpp
            src/game_state/state_game_loop.cpp
            src/game_state/state_main_menu.hpp
            src/game_state/state_main_menu.cpp
            src/game_state/state_pause.hpp
            src/game_state/state_pause.cpp
            src/game_state/state_results.hpp
            src/game_state/state_results.cpp

            src/components/game_components.hpp
            src/components/constants.hpp

            src/systems/collision_system.hpp
            src/systems/collision_system.cpp
            src/systems/camera_system.hpp
            src/systems/camera_system.cpp
            src/systems/plane_movement_system.hpp
            src/systems/plane_movement_system.cpp
	    src/systems/lap_system.hpp
	    src/systems/lap_system.cpp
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