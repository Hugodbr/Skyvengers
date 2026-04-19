#pragma once
#include <array>
#include <tasy_engine.hpp>
#include <tasy_game_api.hpp>

// Definiciones
#include "game_components.hpp"

//namespace game_ecs {

// --- COMPONENTS ---

enum COMPONENT_IDS {
	PLAYER_TAG,
	ENEMY_TAG,
	PLAYER_MOVEMENT,
	ENEMY_MOVEMENT,
	MENU_TAG,
	GAME_TAG,
	size_of_component_ids
};

// Array de componentes de tamano size_of_component_ids
inline std::array<tasy::component, size_of_component_ids> g_component_ids{};

void register_components() {
	g_component_ids[PLAYER_TAG] = engine.register_component<player_tag>("TagPlayer", "tag_player", []([[maybe_unused]]auto& usertype) {});
	g_component_ids[ENEMY_TAG] = engine.register_component<enemy_tag>("TagEnemy", "tag_enemy", []([[maybe_unused]]auto& usertype) {});
	
	g_component_ids[PLAYER_MOVEMENT] = engine.register_component<player_movement>("MovementPlayer", "movement_player",
		[](auto& usertype) { usertype["speed"] = &player_movement::speed; });
		
	g_component_ids[ENEMY_MOVEMENT] = engine.register_component<enemy_movement>("MovementEnemy", "movement_enemy",
		[](auto& usertype) { usertype["speed"] = &enemy_movement::speed; });

	g_component_ids[MENU_TAG] = engine.register_component<menu_tag>("TagMenu", "menu_tag", []([[maybe_unused]] auto& usertype) {});
	g_component_ids[GAME_TAG] = engine.register_component<game_tag>("TagGame", "game_tag", []([[maybe_unused]] auto& usertype) {});

	//for (int i = 0; i < size_of_component_ids; ++i) g_component_ids[i] = engine.register_component();
	tasy::log(std::to_string(size_of_component_ids) + " components registered.");
}

void unregister_components() {
	for (int i = 0; i < size_of_component_ids; ++i) engine.unregister_component(g_component_ids[i]);
	tasy::log(std::to_string(size_of_component_ids) + " components unregistered.");
}

tasy::component get_cmp_id(COMPONENT_IDS cmp_id) {
	return g_component_ids[cmp_id];
}


// --- ENTITIES ---

enum ENTITY_IDS {
	PLAYER,
	ENEMY,
	size_of_entity_ids
};

// Array de entidades de tamano size_of_entity_ids
inline std::array<tasy::entity, size_of_entity_ids> g_entity_ids;

void register_entity(tasy::entity entity, ENTITY_IDS ent_id) {
	tasy::log("register_entity ent_id is " + std::to_string(ent_id));
	g_entity_ids[ent_id] = entity;
}

tasy::entity get_entity(ENTITY_IDS ent_id) {
	return g_entity_ids[ent_id];
}

void unregister_entities() {
	for (int i = 0; i < size_of_entity_ids; ++i) engine.erase_entity(g_entity_ids[i]);
	tasy::log(std::to_string(size_of_entity_ids) + " entities unregistered.");
}