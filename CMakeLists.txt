cmake_minimum_required(VERSION 3.30)

project(
    skyvengers
    VERSION 0.1.0
    DESCRIPTION "Skyvengers"
    LANGUAGES C CXX
)

    # TO DEACTIVATE ASAN! 
    option(ENABLE_ASAN "Enable AddressSanitizer" OFF) # <--- OFF

    message(STATUS "ENABLE_ASAN=${ENABLE_ASAN}")

    if (ENABLE_ASAN AND MSVC)
        message(WARNING "Activating ASAN")
        add_compile_options(
            $<$<CONFIG:Debug>:/fsanitize=address>
            $<$<CONFIG:Debug>:/Zi>
            # /RTC- disables MSVC runtime checks, which are incompatible with /fsanitize=address (error D8016)
            $<$<CONFIG:Debug>:/RTC->
        )

        add_link_options(
            $<$<CONFIG:Debug>:/DEBUG>
        )
    endif()

    set(ECSTASY_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/deps/ecstasy" CACHE PATH "ECStasy engine root directory")

    if(NOT EXISTS "${ECSTASY_ROOT}/sdk/cmake/ECStasyConfig.cmake")
        message(FATAL_ERROR
            "ECStasy engine is not built yet. Build it first:\n"
            "  cd ${ECSTASY_ROOT}\n"
            "  cmake --preset msvc-x64\n"
            "  cmake --build tmp/msvc-x64 --config Debug\n"
            "Then re-run cmake for this project."
        )
    endif()

    find_package(ECStasy REQUIRED PATHS "${ECSTASY_ROOT}/sdk/cmake" NO_DEFAULT_PATH)

    set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT ${PROJECT_NAME})

    add_library(${PROJECT_NAME} MODULE)
    set_target_properties(
        ${PROJECT_NAME}
        PROPERTIES
            OUTPUT_NAME "game_plugin"
            VS_DEBUGGER_COMMAND             "$<TARGET_FILE_DIR:${PROJECT_NAME}>/tasy_engine$<$<CONFIG:Debug>:_d>.exe"
            VS_DEBUGGER_WORKING_DIRECTORY   "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
    )
    target_compile_definitions(${PROJECT_NAME} PRIVATE TASY_API_IMPORT=true)
    target_link_libraries(${PROJECT_NAME} PRIVATE ECStasy::tasy_engine)
    # sol2 is header-only so the game's object files call Lua C API directly.
    # Lua is statically linked into the engine EXE, not exported, so the game DLL must also link it.
    target_link_libraries(${PROJECT_NAME} PRIVATE
        "$<$<CONFIG:Debug>:${ECSTASY_ROOT}/lib/x64/Debug/lua-5.4.4_d.lib>"
        "$<$<CONFIG:Release>:${ECSTASY_ROOT}/lib/x64/Release/lua-5.4.4.lib>"
    )

    target_sources(${PROJECT_NAME}
        PUBLIC
            src/game_export.cpp

            src/game_manager.cpp

            src/visual/ui_manager.cpp

            src/game_state/state_game_loop.cpp
            src/game_state/state_main_menu.cpp
            src/game_state/state_results.cpp
            src/game_state/level_selection.cpp

            src/systems/collision_system.cpp
            src/systems/camera_system.cpp
            src/systems/plane_movement_system.cpp
            src/systems/main_menu_system.cpp
	    src/systems/lap_system.cpp

        PUBLIC
            FILE_SET game_plugin_headers
            TYPE HEADERS
            BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/src
            FILES

            src/game_manager.hpp

            src/visual/ui_manager.hpp

            src/game_state/game_state.hpp
            src/game_state/state_game_loop.hpp
            src/game_state/state_main_menu.hpp
            src/game_state/state_results.hpp
            src/game_state/level_selection.hpp

            src/components/game_components.hpp
            src/components/constants.hpp

            src/systems/collision_system.hpp
            src/systems/camera_system.hpp
            src/systems/plane_movement_system.hpp
            src/systems/main_menu_system.hpp
	    src/systems/lap_system.hpp

    )
    source_group(
        TREE ${CMAKE_CURRENT_SOURCE_DIR}/src
        FILES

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


    # Copy engine runtime (exe, DLLs, base assets) into the game's bin dir
    add_custom_command(
        TARGET ${PROJECT_NAME}
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
            "${ECSTASY_ROOT}/bin/x64/$<CONFIG>"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
        COMMENT "Syncing engine runtime to game bin"
        USES_TERMINAL
    )

    # ASSETS---------------------------------------------------------------------

    install(
        DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/assets
        DESTINATION "${CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG}"
        CONFIGURATIONS Debug
        COMPONENT game_assets
    )
    install(
        DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/assets
        DESTINATION "${CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE}"
        CONFIGURATIONS Release
        COMPONENT game_assets
    )

    add_custom_command(
        TARGET ${PROJECT_NAME}
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} --install ${CMAKE_BINARY_DIR} --config $<CONFIG> --component game_assets
        COMMENT "Installing game assets"
        USES_TERMINAL
    )
