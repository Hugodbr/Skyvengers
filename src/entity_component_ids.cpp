#include "entity_component_ids.hpp"
namespace sky {
	void register_components(tasy::engine& engine) {

		tasy::debugbreak_fail_if(components_has_been_registered, "This function must only be called once");
		components_has_been_registered = true;

		engine.register_component_with_scripting<player_tag>("TagPlayer", "tag_player", std::bind_front(&tasy::engine::emplace_component<player_tag, player_tag>, &engine));
		engine.register_component_with_scripting<enemy_tag>("TagEnemy", "tag_enemy",std::bind_front(&tasy::engine::emplace_component<enemy_tag, enemy_tag>, &engine));
		engine.register_component_with_scripting<ui_time_tag>("TagUITime", "tag_ui_time", std::bind_front(&tasy::engine::emplace_component<ui_time_tag, ui_time_tag>, &engine));
		engine.register_component_with_scripting<ui_laps_tag>("TagUILaps", "tag_ui_laps", std::bind_front(&tasy::engine::emplace_component<ui_laps_tag, ui_laps_tag>, &engine));
		engine.register_component_with_scripting<ui_ranking_tag>("TagUIRanking", "tag_ui_ranking", std::bind_front(&tasy::engine::emplace_component<ui_ranking_tag, ui_ranking_tag>, &engine));

		engine.register_component_with_scripting<player_movement>("PlayerMovement", "PlayerMovement",
			std::bind_front(&tasy::engine::emplace_component<player_movement, player_movement>, &engine),
			sol::constructors<player_movement(float speed)>(),
			"speed", &player_movement::speed
		);

		engine.register_component_with_scripting<enemy_movement>("EnemyMovement", "EnemyMovement",
			std::bind_front(&tasy::engine::emplace_component<enemy_movement, enemy_movement>, &engine),
			sol::constructors<enemy_movement(float speed)>(),
			"speed", &enemy_movement::speed
		);

		engine.register_component_with_scripting<menu_tag>("MenuTag", "menu_tag", std::bind_front(&tasy::engine::emplace_component<menu_tag, menu_tag>, &engine));
		engine.register_component_with_scripting<game_tag>("GameTag", "game_tag", std::bind_front(&tasy::engine::emplace_component<game_tag, game_tag>, &engine));


		engine.register_component_with_scripting<lap_point_tag>("LapPointTag", "lap_point_tag", std::bind_front(&tasy::engine::emplace_component<lap_point_tag, lap_point_tag>, &engine));
	}
}