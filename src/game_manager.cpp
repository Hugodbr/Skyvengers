#include "game_manager.hpp"

#include <tasy_engine.hpp>
#include "components/game_components.hpp"
#include <crtdbg.h>

//#ifdef _DEBUG
//// Redefine new en este TU para que registre fichero/linea
//#define DEBUG_NEW new(_NORMAL_BLOCK, __FILE__, __LINE__)
//#else
//#define DEBUG_NEW new
//#endif
//#define new DEBUG_NEW

namespace sky {

	game_manager* game_manager::_singleton = nullptr;

	game_manager& game_manager::get_game_manager() {
		assert(_singleton);
		return *_singleton;
	}

	void game_manager::register_components(tasy::engine& engine)
	{
		tasy::debugbreak_fail_if(components_has_been_registered, "This function must only be called once");
		components_has_been_registered = true;

		engine.register_component_with_scripting<player_tag>("TagPlayer", "tag_player", std::bind_front(&tasy::engine::emplace_component<player_tag, player_tag>, &engine));
		engine.register_component_with_scripting<enemy_tag>("TagEnemy", "tag_enemy", std::bind_front(&tasy::engine::emplace_component<enemy_tag, enemy_tag>, &engine));
		engine.register_component_with_scripting<ui_time_tag>("TagUITime", "tag_ui_time", std::bind_front(&tasy::engine::emplace_component<ui_time_tag, ui_time_tag>, &engine));
		engine.register_component_with_scripting<ui_laps_tag>("TagUILaps", "tag_ui_laps", std::bind_front(&tasy::engine::emplace_component<ui_laps_tag, ui_laps_tag>, &engine));
		engine.register_component_with_scripting<ui_ranking_tag>("TagUIRanking", "tag_ui_ranking", std::bind_front(&tasy::engine::emplace_component<ui_ranking_tag, ui_ranking_tag>, &engine));

		engine.register_component_with_scripting<dancing_sinbad_tag>("DancingSinbadTag", "dancing_sinbad_tag", std::bind_front(&tasy::engine::emplace_component<dancing_sinbad_tag, dancing_sinbad_tag>, &engine));

		engine.register_component_with_scripting<movement_descriptor_player>("MovementDescriptorPlayer", "movement_descriptor_player",
			std::bind_front(&tasy::engine::emplace_component<movement_descriptor_player, movement_descriptor_player>, &engine),
			sol::constructors<movement_descriptor_player(float linear_acc, float angular_acc_x, float angular_acc_y, float angular_acc_z, float linear_vel, float angular_vel_x, float angular_vel_z)>(),
			"linear_acc", &movement_descriptor_player::linear_acc,
			"angular_acc_x", &movement_descriptor_player::angular_acc_x,
			"angular_acc_y", &movement_descriptor_player::angular_acc_y,
			"angular_acc_z", &movement_descriptor_player::angular_acc_z,
			"linear_vel", &movement_descriptor_player::linear_vel,
			"angular_vel_x", &movement_descriptor_player::angular_vel_x,
			"angular_vel_z", &movement_descriptor_player::angular_vel_z
		);

		engine.register_component_with_scripting<movement_descriptor_enemy>("MovementDescriptorEnemy", "movement_descriptor_enemy",
			std::bind_front(&tasy::engine::emplace_component<movement_descriptor_enemy, movement_descriptor_enemy>, &engine),
			sol::constructors<movement_descriptor_enemy(float linear_acc, float angular_acc, float linear_vel, float angular_vel)>(),
			"linear_acc", &movement_descriptor_enemy::linear_acc,
			"angular_acc", &movement_descriptor_enemy::angular_acc,
			"linear_vel", &movement_descriptor_enemy::linear_vel,
			"angular_vel", &movement_descriptor_enemy::angular_vel
		);

		engine.register_component_with_scripting<bounce>("Bounce", "bounce",
			std::bind_front(&tasy::engine::emplace_component<bounce, bounce>, &engine),
			sol::constructors<bounce(float vel)>(),
			"vel", &bounce::vel
		);

		engine.register_component_with_scripting<menu_tag>("MenuTag", "menu_tag", std::bind_front(&tasy::engine::emplace_component<menu_tag, menu_tag>, &engine));
		engine.register_component_with_scripting<game_tag>("GameTag", "game_tag", std::bind_front(&tasy::engine::emplace_component<game_tag, game_tag>, &engine));

		engine.register_component_with_scripting<ui_menu_exit_button>("UIMenuExitButton", "ui_menu_exit_button", std::bind_front(&tasy::engine::emplace_component<ui_menu_exit_button, ui_menu_exit_button>, &engine));
		engine.register_component_with_scripting<ui_menu_start_button>("UIMenuStartButton", "ui_menu_start_button", std::bind_front(&tasy::engine::emplace_component<ui_menu_start_button, ui_menu_start_button>, &engine));
		engine.register_component_with_scripting<waypoint_tag>("WaypointTag", "waypoint_tag", std::bind_front(&tasy::engine::set_component<waypoint_tag>, &engine), sol::constructors<waypoint_tag(int)>(), "idx", &waypoint_tag::index);//std::bind_front(&tasy::engine::emplace_component<waypoint_tag, waypoint_tag>, &engine));
		engine.register_component_with_scripting<plane_tag>("PlaneTag", "plane_tag", std::bind_front(&tasy::engine::emplace_component<plane_tag, plane_tag>, &engine));
		engine.register_component_with_scripting<speaker_tag>("SpeakerTag", "speaker_tag", std::bind_front(&tasy::engine::emplace_component<speaker_tag, speaker_tag>, &engine));
		engine.register_component_with_scripting<race_progress>("RaceProgress", "race_progress", std::bind_front(&tasy::engine::emplace_component<race_progress, race_progress>, &engine), "MakeRaceProgressDefault", sol::factories(make_race_progress_default));

		engine.register_component_with_scripting<finish_line>("FinishLine", "finish_line",
			std::bind_front(&tasy::engine::emplace_component<finish_line, finish_line>, &engine),
			sol::constructors<finish_line(int num_laps)>(),
			"num_laps", &finish_line::num_laps,
			"curr_lap", &finish_line::curr_lap
		);
	}

	void game_manager::update_state()
	{
		if (queued_state != nullptr) {
			// switch to queued state
			previous_state = current_state;
			current_state = queued_state;
			queued_state = nullptr;
		}
	}

	void game_manager::queue_state(state s)
	{
		switch (s) {
		case GAME:
			queued_state = game_loop;
			break;
		case MENU:
			queued_state = main_menu;
			break;
		case LEVEL_SELECTION:
			queued_state = level_selection;
			break;
		case PAUSE:
			queued_state = pause;
			break;
		case RESULTS:
			queued_state = results;
			break;
		default:
			break;
		}
		queue_init_state(queued_state);
		if (current_state != nullptr) queue_exit_state(current_state);
	}

	void game_manager::queue_init_state(state s)
	{
		switch (s) {
		case GAME:
			states_to_init.push(game_loop);
			break;
		case MENU:
			states_to_init.push(main_menu);
			break;
		case LEVEL_SELECTION:
			states_to_init.push(level_selection);
			break;
		case PAUSE:
			states_to_init.push(pause);
			break;
		case RESULTS:
			states_to_init.push(results);
			break;
		case CURRENT_STATE:
			states_to_init.push(current_state);
			break;
		}
	}

	void game_manager::queue_init_state(game_state* s)
	{
		states_to_init.push(s);
	}

	void game_manager::queue_exit_state(state s)
	{
		switch (s) {
		case GAME:
			states_to_exit.push(game_loop);
			break;
		case MENU:
			states_to_exit.push(main_menu);
			break;
		case LEVEL_SELECTION:
			states_to_exit.push(level_selection);
			break;
		case PAUSE:
			states_to_exit.push(pause);
			break;
		case RESULTS:
			states_to_exit.push(results);
			break;
		case CURRENT_STATE:
			states_to_exit.push(current_state);
			break;
		}
	}

	void game_manager::queue_exit_state(game_state* s)
	{
		states_to_exit.push(s);
	}

	void game_manager::queue_restart_state(state s)
	{
		switch (s) {
		case GAME:
			states_to_init.push(game_loop);
			states_to_exit.push(game_loop);
			break;
		case MENU:
			states_to_init.push(main_menu);
			states_to_exit.push(main_menu);
			break;
		case LEVEL_SELECTION:
			states_to_init.push(level_selection);
			states_to_exit.push(level_selection);
			break;
		case PAUSE:
			states_to_init.push(pause);
			states_to_exit.push(pause);
			break;
		case RESULTS:
			states_to_init.push(results);
			states_to_exit.push(results);
			break;
		case CURRENT_STATE:
			states_to_init.push(current_state);
			states_to_exit.push(current_state);
			break;
		}
	}

	void game_manager::init_states()
	{
		while (!states_to_init.empty()) {
			states_to_init.front()->init();
			states_to_init.pop();
		}
	}

	void game_manager::init_camera()
	{
		auto& engine = tasy::engine::get_engine();
		camera_ent = engine.create_entity();
		engine.add_component<tasy::position>(camera_ent, tasy::position{ tasy::vec3_f32{0,0,0} });
		engine.add_component<tasy::orientation>(camera_ent, tasy::make_orientation_default());
		engine.add_component_bundle_camera(camera_ent, tasy::make_camera_descriptor_default());
		engine.set_as_main_camera(camera_ent);
	}

	void game_manager::exit_states()
	{
		while (!states_to_exit.empty()) {
			states_to_exit.front()->exit();
			states_to_exit.pop();
		}
	}

	void game_manager::init()
	{
		assert(!_singleton);
		_singleton = new game_manager();

		_singleton->register_components(tasy::engine::get_engine());

		_singleton->start();
	}

	void game_manager::release() {
		assert(_singleton);
		_singleton->exit();
		delete _singleton;
	}

	void game_manager::start() {

		game_loop = new state_game_loop();
		main_menu = new state_main_menu();
		pause = new state_pause();
		results = new state_results();
		level_selection = new state_level_selection();

		init_camera();

		queue_state(MENU);

		init_states();
		update_state();
		// queue_state(MENU);
		//update_state();
	}

	void game_manager::update(float delta_time)
	{
		current_state->update(delta_time);

		exit_states();
		init_states();
		update_state();
	}

	void game_manager::fixed_update(float fixed_delta_time)
	{
		current_state->fixed_update(fixed_delta_time);
	}

	void game_manager::exit()
	{
		//game_loop->exit();
		//main_menu->exit();
		//pause->exit();
		//results->exit();
		current_state->exit();

		delete game_loop;
		delete main_menu;
		delete pause;
		delete results;
		delete level_selection;
	}


	void game_manager::set_state_enabled(state s, bool enabled)
	{
		switch (s) {
		case GAME:
			game_loop->set_enabled(enabled);
			break;
		case MENU:
			main_menu->set_enabled(enabled);
			break;
		case LEVEL_SELECTION:
			level_selection->set_enabled(enabled);
			break;
		case PAUSE:
			pause->set_enabled(enabled);
			break;
		case RESULTS:
			results->set_enabled(enabled);
			break;
		case CURRENT_STATE:
			current_state->set_enabled(enabled);
			break;
		}
	}

	void game_manager::swap_state() {
		queued_state = previous_state;
	}
}