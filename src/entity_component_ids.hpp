#pragma once
#include <array>
#include <tasy_engine.hpp>
#include <tasy_game_api.hpp>

// Definiciones
#include "game_components.hpp"

//namespace game_ecs {

// --- COMPONENTS ---
namespace sky {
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
	inline std::array<tasy::component, size_of_component_ids> g_component_ids;

	void register_entity_components(tasy::engine& engine);
	void register_components(tasy::engine& engine);

	void unregister_components(tasy::engine& engine);
	inline tasy::component get_cmp_id(COMPONENT_IDS cmp_id) {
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

	inline void register_entity(tasy::entity entity, ENTITY_IDS ent_id) {
		tasy::log("register_entity ent_id is " + std::to_string(ent_id));
		g_entity_ids[ent_id] = entity;
	}

	inline tasy::entity get_entity(ENTITY_IDS ent_id) {
		return g_entity_ids[ent_id];
	}

	inline void unregister_entities(tasy::engine& engine) {
		for (int i = 0; i < size_of_entity_ids; ++i) engine.erase_entity(g_entity_ids[i]);
		tasy::log(std::to_string(size_of_entity_ids) + " entities unregistered.");
	}
}