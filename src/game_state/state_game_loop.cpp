/*

	Esto es lo que había en game_core.cpp. Estoy reestructurando todo un poco.

*/

//namespace game {
//	tasy::entity THE_CAMERA;
//
//	void update_third_person_camera()
//	{
//		// Posicion
//		tasy::position& player_pos_cmp = tasy::engine::find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, sky::player);
//
//		tasy::vec3_f32 player_pos = player_pos_cmp.pos;
//
//		// Forward del player 
//		auto& player_ori = tasy::engine::find_component<tasy::orientation>(tasy::ecs::ORIENTATION_CMP_ID, sky::player);
//
//		// Convertimos orientacion a forward (siendo el frontal -z)
//		tasy::versor_f32 q = tasy::versor_f32::from(player_ori.ori);
//		tasy::vec3_f32 forward = versor_rotate(q, { 0, 0, -1 });
//
//		// Parametros de camara
//		float distance = 10.0f;
//		float height = 5.0f;
//
//		// Camera Position
//		tasy::vec3_f32 cam_pos =
//			player_pos                       //X
//			+ tasy::vec3_f32{ 0, height, 0 } //Y
//		- forward * distance;            //Z
//
//		// Apply Camera Position
//		auto& cam_pos_cmp = tasy::engine::find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, THE_CAMERA);
//
//		cam_pos_cmp.pos = cam_pos;
//
//		// Look at player
//		engine.look_towards_point(
//			THE_CAMERA,
//			player_pos,
//			tasy::vec3_f32{ 0, 1, 0 }
//		);
//	}
//
//	struct tag_player {};
//	extern "C" {
//		__declspec(dllexport) void init_game(tasy::engine* engine) {
//			//EXAMPLE============================================================================================================================================
//			sky::kinematic::init(engine);
//
//			/*
//			bool passed = false;
//			for (auto [id, cam] : engine->iter_leading<tasy::camera>(tasy::ecs::CAMERA_CMP_ID)) {
//				tasy::debugbreak_fail_if(passed, "Should only be one camera at this point");
//				passed = true;
//				THE_CAMERA = id;
//			}*/
//
//			//CREATE CAMARA
//			engine->add_component<tasy::camera>(THE_CAMERA = engine->create_entity_with_transform());
//
//			auto& cam_d = engine->find_component<tasy::camera>(tasy::ecs::CAMERA_CMP_ID, THE_CAMERA);
//			cam_d.fov = 45.0f;
//
//			float point = 5.0f;
//			engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, THE_CAMERA).pos = tasy::vec3_f32{ point, point, point };
//			engine->look_towards_point(THE_CAMERA, tasy::vec3_f32{ 0, 0, 0 }, tasy::vec3_f32{ 0, 1, 0 });
//			engine->set_as_main_camera(THE_CAMERA);
//
//			//==============================================================================================
//			//CREATE LIGHT
//			engine->add_component<tasy::light>(THE_CAMERA, tasy::light::LT_POINT, tasy::vec3_f32{ 1.0f,1.0f,1.0f }, 10000.0f);
//
//			//==============================================================================================
//			//CREATE SKYPLANE
//			engine->set_sky_plane("assets/2D/towers.jpg", 1000, 1.0f, 1000, 1.0f, true, 100, 100);
//		}
//		__declspec(dllexport) void update_game(tasy::engine* engine) {
//			sky::kinematic::acceleration::update_input(engine);
//			update_third_person_camera();
//			//tasy::log("Updating game...");
//		}
//		__declspec(dllexport) void end_game(tasy::engine* engine) {
//			(void)engine;
//			tasy::log("Goodbye world!");
//		}
//		__declspec(dllexport) void fixed_update_game(tasy::engine* engine) {
//			sky::kinematic::fixed_update(engine);
//			//tasy::log("Fixed updating game...");
//		}
//	}
//}

#include "state_game_loop.hpp"

#include <tasy_engine.hpp>
#include <tasy_game_api.hpp>

#include "../game_manager.hpp"

#include "../player.hpp"
#include "../npcs.hpp"
#include "../map.hpp"
namespace sky {
	void state_game_loop::init()
	{
		try {
			//ecstasy.load_level("assets/nivel_1.lua");
		}
		catch (const std::exception& e) {
			tasy::log(std::string("ERROR FATAL DE LUA: ") + e.what());
		}

	}

	void state_game_loop::enter()
	{
		//Cargar archivo de Lua con el estado de la escena
		tasy::log("GAME_LOOP");

		init();

	}

	void state_game_loop::update()
	{
		//Cosas

		///Para hacer esto hay que hacerlo con un mensaje o algo por el estilo
		//if (ecstasy.get_key_down(tasy::input::Esc)) {
		//	manager.queue_init_state(game::MENU);
		//}


	}

	void state_game_loop::fixed_update()
	{

	}

	void state_game_loop::exit()
	{
		///Por ahora lo dejo asi
		//manager.queue_exit_state(game::CURRENT_STATE);
	}
	void state_game_loop::set_enabled(bool enabled)

	{
		(void)enabled;
	}
}

