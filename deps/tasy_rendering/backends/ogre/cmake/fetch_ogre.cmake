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


    # FIXME: there is an option here that we HAVE TO ENABLE and POSSIBLY LINK WITH to get all of Media/ folder when we install 

    set(OGRE_BUILD_RENDERSYSTEM_D3D11 OFF CACHE BOOL "Disable D3D11" FORCE)
    set(OGRE_BUILD_RENDERSYSTEM_D3D9 OFF CACHE BOOL "Disable D3D9" FORCE)
    set(OGRE_BUILD_RENDERSYSTEM_GL OFF CACHE BOOL "Disable Legacy GL" FORCE)
    set(OGRE_BUILD_RENDERSYSTEM_GLES2 OFF CACHE BOOL "Disable GLES2" FORCE)
    set(OGRE_BUILD_RENDERSYSTEM_VULKAN OFF CACHE BOOL "Disable Vulkan" FORCE)
    set(OGRE_BUILD_RENDERSYSTEM_METAL OFF CACHE BOOL "Disable Metal" FORCE)

    # ESTE ES EL ÚNICO QUE SE QUEDA EN ON
    set(OGRE_BUILD_RENDERSYSTEM_GL3PLUS ON CACHE BOOL "Enable GL3+" FORCE)


    # UI y Texto (Overlay)
    set(OGRE_BUILD_COMPONENT_OVERLAY OFF CACHE BOOL "Disable Overlay" FORCE)

    # Gestión de ventanas e Input (Si tenéis vuestro propio bucle, fuera) # FIXME: REMOVE BITES
    set(OGRE_BUILD_COMPONENT_BITES ON CACHE BOOL "Enable Bites" FORCE)

    # Terreno, Paginación y Volúmenes (Cosas avanzadas de exteriores)
    set(OGRE_BUILD_COMPONENT_TERRAIN OFF CACHE BOOL "Disable Terrain" FORCE)
    set(OGRE_BUILD_COMPONENT_PAGING OFF CACHE BOOL "Disable Paging" FORCE)
    set(OGRE_BUILD_COMPONENT_VOLUME OFF CACHE BOOL "Disable Volume" FORCE)

    # Sistema de propiedades general
    set(OGRE_BUILD_COMPONENT_PROPERTY OFF CACHE BOOL "Disable Property" FORCE)

    # Generador automático de LODs (Niveles de detalle)
    set(OGRE_BUILD_COMPONENT_MESHLODGENERATOR OFF CACHE BOOL "Disable MeshLod" FORCE)

    # Bindings de lenguajes (Java, Python, C#)
    set(OGRE_BUILD_COMPONENT_JAVA OFF CACHE BOOL "Disable Java" FORCE)
    set(OGRE_BUILD_COMPONENT_PYTHON OFF CACHE BOOL "Disable Python" FORCE)
    set(OGRE_BUILD_COMPONENT_CSHARP OFF CACHE BOOL "Disable CSharp" FORCE)


    # Mapas de Quake (BSP)
    set(OGRE_BUILD_PLUGIN_BSP OFF CACHE BOOL "Disable BSP" FORCE)

    # Octree (Es el gestor de escena estándar). Se puede quitar y usar el Default, 
    # pero suele recomendarse dejarlo. Si queréis lo mínimo, OFF.
    set(OGRE_BUILD_PLUGIN_OCTREE OFF CACHE BOOL "Disable Octree" FORCE)

    # Portal Connected Zones (PCZ)
    set(OGRE_BUILD_PLUGIN_PCZ OFF CACHE BOOL "Disable PCZ" FORCE)

    # Sistema de Partículas (Fuego, humo, etc.)
    set(OGRE_BUILD_PLUGIN_PARTICLEFX OFF CACHE BOOL "Disable Particles" FORCE)

    # Carga de escenas .scene (DotScene)
    set(OGRE_BUILD_PLUGIN_DOT_SCENE OFF CACHE BOOL "Disable DotScene" FORCE)

    # Importador de modelos (Assimp). Si convertís los .obj a .mesh offline, fuera.
    set(OGRE_BUILD_PLUGIN_ASSIMP OFF CACHE BOOL "Disable Assimp" FORCE)
    # FreeImage (Texturas raras). Ogre ya carga PNG/JPG nativamente o con stbi.
    set(OGRE_BUILD_PLUGIN_FREEIMAGE OFF CACHE BOOL "Disable FreeImage" FORCE)


    # Ejemplos y Demos # SÍ QUEREMOS MALLAS DE EJEMPLO PARA PROTOTIPAR RÁPIDO 
    set(OGRE_BUILD_SAMPLES ON CACHE BOOL "Enable Samples" FORCE)
    set(OGRE_INSTALL_SAMPLES ON CACHE BOOL "Enable Samples Install" FORCE)

    # Tests Unitarios
    set(OGRE_BUILD_TESTS OFF CACHE BOOL "Disable Tests" FORCE)

    # Herramientas de línea de comandos (XMLConverter, MeshUpgrader)
    # Útiles para desarrollo, pero no para el runtime del juego.
    set(OGRE_BUILD_TOOLS OFF CACHE BOOL "Disable Tools" FORCE)

    # Documentación
    set(OGRE_INSTALL_DOCS OFF CACHE BOOL "Disable Docs" FORCE)

    cmake_policy(SET CMP0148 NEW)
    FetchContent_Declare(
        ogre
        GIT_REPOSITORY https://github.com/OGRECave/ogre.git
        GIT_TAG master
        SYSTEM
        ${_ogre_patch_args}
    )

    FetchContent_MakeAvailable(ogre)
endfunction()
