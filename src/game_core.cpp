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
		tasy::position& player_pos_cmp = engine.find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, sky::player);

		tasy::vec3_f32 player_pos = player_pos_cmp.pos;

		// Forward del player 
		auto& player_ori = engine.find_component<tasy::orientation>(tasy::ecs::ORIENTATION_CMP_ID, sky::player);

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
		auto& cam_pos_cmp = engine.find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, THE_CAMERA);

		cam_pos_cmp.pos = cam_pos;

		// Look at player
		engine.look_towards_point(
			THE_CAMERA,
			player_pos,
			tasy::vec3_f32{ 0, 1, 0 }
		);
	}

	struct tag_player { };
	extern "C" {
		__declspec(dllexport) void init_game() 
		{
			tasy::engine& engine = tasy::engine::get_engine();
			// TODO: Port game structure to game_manager states.
			//manager = game_manager();
			//manager.init();

			//EXAMPLE============================================================================================================================================
			sky::kinematic::init(&engine);
			sky::kinematic::create_map();
			sky::kinematic::create_waypoints();
			sky::kinematic::create_finish_line();

			/*
			bool passed = false;
			for (auto [id, cam] : engine.iter_leading<tasy::camera>(tasy::ecs::CAMERA_CMP_ID)) {
				tasy::debugbreak_fail_if(passed, "Should only be one camera at this point");
				passed = true;
				THE_CAMERA = id;
			}*/

			//CREATE CAMARA

			engine.add_component<tasy::camera>(THE_CAMERA = engine.create_entity_with_transform());

			auto& cam_d = engine.find_component<tasy::camera>(tasy::ecs::CAMERA_CMP_ID, THE_CAMERA);
			cam_d.fov = 45.0f;

			float point = 5.0f;
			engine.find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, THE_CAMERA).pos = tasy::vec3_f32{ point, point, point };
			engine.look_towards_point(THE_CAMERA, tasy::vec3_f32{ 0, 0, 0 }, tasy::vec3_f32{ 0, 1, 0 });
			engine.set_as_main_camera(THE_CAMERA);

			//==============================================================================================
			//CREATE LIGHT
			engine.add_component<tasy::light>(THE_CAMERA, tasy::light::LT_POINT, tasy::vec3_f32{ 1.0f,1.0f,1.0f }, 10000.0f);

			engine.set_sky_plane("assets/2D/towers.jpg", 1000, 1.0f, 1000, 1.0f, true, 100, 100);

			//ERASE THIS: MOVE THIS WHEREVER IT SHOULD BE SPAWNED. Everything on UI is erased with the ui_manager--------------------------------------------------------------------------------------------------
			ui_manager my_ui = ui_manager();
			my_ui.set_lap(1,3);
			my_ui.set_ranking(1);
			my_ui.set_time(0);
			//END ERASE THIS-----------------------------------------------------------------------------------------------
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

			sky::kinematic::acceleration::update_input();
			sky::kinematic::fixed_update(&engine);
			update_third_person_camera();
			//tasy::log("Fixed updating game...");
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