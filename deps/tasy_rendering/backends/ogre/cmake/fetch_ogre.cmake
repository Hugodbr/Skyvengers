include(CMakeParseArguments)
include(FetchContent)

set(
    OGRE_PATCH_FILE
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/patch/0001-ogre-instantiation-const-uninit-cpp17.patch"
    CACHE
    FILEPATH
    "Optional patch file to apply to Ogre source before configure"
)

function(tasy_fetch_ogre)
    set(options PATCH_OFF)
    set(oneValueArgs PATCH_FILE)
    set(multiValueArgs)
    cmake_parse_arguments(
        ARG_FETCH_OGRE
        "${options}" "${oneValueArgs}" "${multiValueArgs}"
        ${ARGN}
    )
    
    if(NOT ARG_FETCH_OGRE_PATCH_OFF)
        set(_ogre_patch_args)
        set(_ogre_patch_file "${OGRE_PATCH_FILE}")
        message(STATUS "OGRE patching is enabled. Patch file: ${_ogre_patch_file}")
    
        if(ARG_FETCH_OGRE_PATCH_FILE)
            message(STATUS "Using custom OGRE patch file: ${_ogre_patch_file}")
            set(_ogre_patch_file "${ARG_FETCH_OGRE_PATCH_FILE}")
        else()
            message(STATUS "Using default OGRE patch file: ${_ogre_patch_file}")
        endif()


        get_filename_component(_ogre_patch_file_abs "${_ogre_patch_file}" ABSOLUTE BASE_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
        if(NOT EXISTS "${_ogre_patch_file_abs}")
            message(FATAL_ERROR "OGRE patch file not found: ${_ogre_patch_file_abs}")
        endif()

        find_package(Git REQUIRED)
        list(APPEND _ogre_patch_args
            PATCH_COMMAND
                ${CMAKE_COMMAND} -E chdir <SOURCE_DIR>
                ${GIT_EXECUTABLE} apply --whitespace=fix "${_ogre_patch_file_abs}"
        )
    else()
        message(STATUS "OGRE patching is disabled.")
    endif()

    set(OGRE_BUILD_RENDERSYSTEM_D3D9 OFF CACHE BOOL "Disable building D3D9 render system")
    set(OGRE_BUILD_RENDERSYSTEM_D3D11 OFF CACHE BOOL "Disable building D3D11 render system")
    FetchContent_Declare(
        ogre
        GIT_REPOSITORY https://github.com/OGRECave/ogre.git
        GIT_TAG master
        SYSTEM
        ${_ogre_patch_args}
    )

    FetchContent_MakeAvailable(ogre)
endfunction()
