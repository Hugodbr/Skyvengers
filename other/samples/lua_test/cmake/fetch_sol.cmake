include(FetchContent) # Tells Cmake that we're going to want to download things from the internet.

# --- 1. Official Lua (Manual Build) ---
# We build Lua manually because the official repo does not include CMake support.
FetchContent_Declare(
    lua_source
    GIT_REPOSITORY https://github.com/lua/lua.git
    GIT_TAG        v5.4.6
)

# Download and populate source code
FetchContent_GetProperties(lua_source)
if(NOT lua_source_POPULATED)
    FetchContent_Populate(lua_source)
endif()

# Gather all source files
file(GLOB LUA_SOURCES "${lua_source_SOURCE_DIR}/*.c")

# Exclude standalone interpreter (lua.c) and compiler (luac.c) entry points
# to avoid 'main' symbol collision with the host application.
list(FILTER LUA_SOURCES EXCLUDE REGEX "lua\\.c")
list(FILTER LUA_SOURCES EXCLUDE REGEX "luac\\.c")

# Define static library target
add_library(lua_lib STATIC ${LUA_SOURCES})
target_include_directories(lua_lib PUBLIC "${lua_source_SOURCE_DIR}")

# Suppress MSVC unsafe CRT warnings (e.g., sprintf, strcpy)
if(MSVC)
    target_compile_definitions(lua_lib PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()


# --- 2. Sol2 (C++ Binding) ---
# Header-only library for C++ <-> Lua interoperability
FetchContent_Declare(
    sol2
    GIT_REPOSITORY https://github.com/ThePhD/sol2.git
    GIT_TAG        v3.3.0 
)
FetchContent_MakeAvailable(sol2)