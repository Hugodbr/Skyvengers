#include "entity_component_ids.hpp"
namespace sky {
	void register_entity_components(tasy::engine& engine) {
		(void)engine;
	}

	void register_components(tasy::engine& engine) {
		g_component_ids[PLAYER_TAG] = engine.register_component<player_tag>("TagPlayer", "tag_player", []([[maybe_unused]] auto& usertype) {});
		g_component_ids[ENEMY_TAG] = engine.register_component<enemy_tag>("TagEnemy", "tag_enemy", []([[maybe_unused]] auto& usertype) {});

		g_component_ids[PLAYER_MOVEMENT] = engine.register_component<player_movement>("MovementPlayer", "movement_player",
			[](auto& usertype) { usertype["speed"] = &player_movement::speed; });

		g_component_ids[ENEMY_MOVEMENT] = engine.register_component<enemy_movement>("MovementEnemy", "movement_enemy",
			[](auto& usertype) { usertype["speed"] = &enemy_movement::speed; });

		g_component_ids[MENU_TAG] = engine.register_component<menu_tag>("TagMenu", "menu_tag", []([[maybe_unused]] auto& usertype) {});
		g_component_ids[GAME_TAG] = engine.register_component<game_tag>("TagGame", "game_tag", []([[maybe_unused]] auto& usertype) {});

		//for (int i = 0; i < size_of_component_ids; ++i) g_component_ids[i] = engine.register_component();
		tasy::log(std::to_string(size_of_component_ids) + " components registered.");
	}

	void unregister_components(tasy::engine& engine) {
		for (int i = 0; i < size_of_component_ids; ++i) engine.unregister_component(g_component_ids[i]);
		tasy::log(std::to_string(size_of_component_ids) + " components unregistered.");
	}
}