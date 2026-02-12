// Enable extensive safety checks for Sol2 (useful for debugging, disable in release for performance)
#define SOL_ALL_SAFETIES_ON 1
#include <sol/sol.hpp>

#include <iostream>
#include <string>
#include <vector>

// Component stub for demonstration
struct Transform {
    float x, y, rot;
};

int main() {
    std::cout << "[C++] Initializing Lua State..." << std::endl;

    sol::state lua;
    lua.open_libraries(sol::lib::base, sol::lib::math, sol::lib::table, sol::lib::os);

    // 1. Load the file without executing it immediately.
    // 'sol::load_result' allows checking for syntax errors before execution.
    sol::load_result script = lua.load_file("script.lua");

    // 2. Check for syntax or file loading errors
    if (!script.valid()) {
        sol::error err = script;
        std::cerr << "[Error] Failed to load Lua script: " << err.what() << std::endl;
        return -1;
    }

    // 3. Execute the script (bytecode) and retrieve the return value (the entities table)
    sol::table entities = script();

    std::cout << "[C++] Script loaded successfully. Parsing entities...\n" << std::endl;

    // 4. Iterate over the main table returned by Lua
    for (auto& pair : entities) {
        sol::table entity_data = pair.second; 
        
        // Use .get_or() to safely retrieve optional fields with a default fallback
        std::string name = entity_data.get_or<std::string>("name", "UnknownEntity");
        std::cout << "Entity: " << name << "\n";

        sol::table components = entity_data["components"];

        // 5. Parse components for the current entity
        for (auto& comp_pair : components) {
            sol::table comp = comp_pair.second;
            std::string type = comp["type"];

            // Simple factory logic to map string types to C++ structures
            if (type == "Transform") {
                float x = comp["x"];
                float y = comp["y"];
                std::cout << "  - Transform: [" << x << ", " << y << "]\n";
            }
            else if (type == "Mesh") {
                std::string id = comp["id"]; 
                std::cout << "  - Mesh: " << id << "\n";
            }
        }
        std::cout << "------------------------\n";
    }

    return 0;
}