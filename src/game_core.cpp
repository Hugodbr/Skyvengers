#include <tasy_engine.hpp>
#include <tasy_game_api.hpp>
#include "entity_component_ids.hpp"

#include "game_manager.hpp"
#include "skyvengers_sample.hpp"
#include "game_manager.hpp"

//ERASE THIS
#include "visual/ui_manager.hpp"
//END ERASE THIS

namespace sky {

	tasy::entity THE_CAMERA;

	void update_third_person_camera()
	{
		tasy::engine& engine = tasy::engine::get_engine();
		// Posicion
		tasy::position& player_pos_cmp = engine.find_component<tasy::position>(sky::player);

		tasy::vec3_f32 player_pos = player_pos_cmp.pos;

		// Forward del player 
		auto& player_ori = engine.find_component<tasy::orientation>(sky::player);

		// Convertimos orientacion a forward (siendo el frontal -z)
		tasy::versor_f32 q = tasy::versor_f32::from(player_ori.ori);
		tasy::vec3_f32 forward = versor_rotate(q, { 0, 0, -1 });

		// Parametros de camara
		float distance = 10.0f;
		float height = 5.0f;

		// Camera Position
		tasy::vec3_f32 cam_pos =
			player_pos                       //X
			+ tasy::vec3_f32{ 0, height, 0 } //Y
		+ forward * distance;            //Z

		// Apply Camera Position
		auto& cam_pos_cmp = engine.find_component<tasy::position>(THE_CAMERA);

		cam_pos_cmp.pos = cam_pos;

		// Look at player
		engine.look_towards_point(
			THE_CAMERA,
			player_pos,
			tasy::vec3_f32{ 0, 1, 0 }
		);
	}

	void create_camera(tasy::engine& eng) {
		THE_CAMERA = eng.create_entity();
		eng.add_component<tasy::position>(THE_CAMERA, tasy::position{ tasy::vec3_f32{0,0,0} });
		tasy::camera_descriptor cam_desc{};
		cam_desc.fov = 90;
		cam_desc.far_plane_distance = 100000;
		cam_desc.near_plane_distance = 0.1f;
		eng.add_component_bundle_camera(THE_CAMERA, cam_desc);
		eng.set_as_main_camera(THE_CAMERA);
	}

	struct tag_player { };
	extern "C" {
		//ui_manager my_ui;
		__declspec(dllexport) void init_game() 
		{
			tasy::engine& engine = tasy::engine::get_engine();
			// TODO: Port game structure to game_manager states.
			register_components(engine);

			//EXAMPLE============================================================================================================================================
			sky::kinematic::init(&engine); //This creates the player
			sky::kinematic::create_map();
			sky::kinematic::create_waypoints();
			sky::kinematic::create_finish_line();

			//CREATE CAMARA
			create_camera(engine);

			//ERASE THIS: MOVE THIS WHEREVER IT SHOULD BE SPAWNED. Everything on UI is erased with the ui_manager--------------------------------------------------------------------------------------------------
			//my_ui = ui_manager();
			//my_ui.set_lap(1,3);
			//my_ui.set_ranking(1);
			//my_ui.set_time(0);
			//END ERASE THIS-----------------------------------------------------------------------------------------------
			//tasy::debugbreak_fail_message("Portar esto a Lua bonito :)");
		}
		__declspec(dllexport) void update_game() {
			tasy::engine& engine = tasy::engine::get_engine();
			(void)engine;
			//manager.update();
			
			//tasy::log("Updating game...");
		}
		__declspec(dllexport) void end_game() {
			tasy::engine& engine = tasy::engine::get_engine();
			(void)engine;
			//manager.exit();

			tasy::log("Goodbye world!");
		}
		__declspec(dllexport) void fixed_update_game() {
			tasy::engine& engine = tasy::engine::get_engine();
			(void)engine;
			//manager.fixed_update();

			/*
			sky::kinematic::acceleration::update_input();
			sky::kinematic::fixed_update(&engine);
			update_third_person_camera();
			*/
		}
	//Esto es lo nuevo
	// void init(tasy::engine& engine) {
	// 	(void)engine;
	// 	tasy::log("Hello world from Skyvengers!");
	// }

	// void update(tasy::engine& engine) {
	// 	(void)engine;
	// 	manager.update();
	// }

	// void fixed_update(tasy::engine& engine) {
	// 	(void)engine;
	// 	manager.fixed_update();
	// }

	// void end(tasy::engine& engine) {
	// 	(void)engine;
	// 	tasy::log("Goodbye world from Skyvengers!");
	}

}