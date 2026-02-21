// Enable extensive safety checks for Sol2 (useful for debugging, disable in release for performance)
#define SOL_ALL_SAFETIES_ON 1
#include <sol/sol.hpp>

#include <iostream>
#include <string>
#include <vector>

struct Transform {
    float x = 0, y = 0, rot = 0;

    // Constructors required for Lua to create objects
    Transform() = default;
    Transform(float _x, float _y, float _rot) : x(_x), y(_y), rot(_rot) {}
};

struct Mesh {
    std::string id;
    
    Mesh() = default;
    Mesh(std::string _id) : id(_id) {}
};

int main() {
    std::cout << "[C++] Initializing Lua State..." << std::endl;

    sol::state lua;
    lua.open_libraries(sol::lib::base, sol::lib::math, sol::lib::table, sol::lib::os);

    // BINDING
    
    // Le enseñamos 'Transform' a Lua
    lua.new_usertype<Transform>("Transform",
        // Constructores: 1. Vacío, 2. Con 3 argumentos
        sol::constructors<Transform(), Transform(float, float, float)>(),
        "x", &Transform::x,
        "y", &Transform::y,
        "rot", &Transform::rot
    );

    // Le enseñamos 'Mesh' a Lua
    lua.new_usertype<Mesh>("Mesh",
        sol::constructors<Mesh(), Mesh(std::string)>(),
        "id", &Mesh::id
    );

    // FROM HERE ON LUA KNOWS THAT THOSE TYPES EXIST

    sol::load_result script = lua.load_file("script.lua");

    // Check for syntax or file loading errors
    if (!script.valid()) {
        sol::error err = script;
        std::cerr << "[Error] Lua: " << err.what() << std::endl;
        return -1;
    }

    sol::table entities = script();

    std::cout << "[C++] Script loaded successfully. Parsing entities...\n" << std::endl;

    for (auto& pair : entities) {
        sol::table entity_data = pair.second;
        std::string name = entity_data.get_or<std::string>("name", "Unknown");
        std::cout << "Entity: " << name << "\n";

        sol::table components = entity_data["components"];

        for (auto& comp_pair : components) {
            sol::object comp = comp_pair.second;

            // which component is it
            if (comp.is<Transform>()) {
                // We gain direct access to memory
                Transform& t = comp.as<Transform>();
                std::cout << "  - Transform: [" << t.x << ", " << t.y << "] Rot: " << t.rot << "\n";
            }
            else if (comp.is<Mesh>()) {
                Mesh& m = comp.as<Mesh>();
                std::cout << "  - Mesh: " << m.id << "\n";
            }
        }
        std::cout << "------------------------\n";
    }

    return 0;
}