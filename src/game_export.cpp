#include <tasy_engine.hpp>
#include <tasy_game_api.hpp>

#include <filesystem>
#include <crtdbg.h>


#include "game_manager.hpp"
#include "skyvengers_sample.hpp"
#include "game_manager.hpp"

//ERASE THIS
#include "visual/ui_manager.hpp"
//END ERASE THIS
#include "leak_detection.hpp"

namespace sky {

	void set_up_cenital_camera_for_debugging(tasy::engine* eng) {
		auto ent = eng->create_entity();
		eng->add_component<tasy::position>(ent, tasy::position{0, 400, 0});
		eng->add_component<tasy::orientation>(ent, tasy::make_orientation_default());
		tasy::camera_descriptor cam{
			90,
			0.1f,
			10000.0f
		};
		eng->add_component_bundle_camera(ent,cam);
		eng->set_as_main_camera(ent);
		eng->look_towards_direction(ent, tasy::vec3_f32{ 0.02f, -0.98f, 0.02f });
	}


	extern "C" {
		//ui_manager my_ui;
		__declspec(dllexport) bool init_game(tasy::engine* eng)
		{
#ifdef _DEBUG
			_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
			_CrtSetReportMode(_CRT_WARN,  _CRTDBG_MODE_FILE);
			_CrtSetReportFile(_CRT_WARN,  _CRTDBG_FILE_STDERR);
			_CrtSetReportMode(_CRT_ERROR, _CRTDBG_MODE_FILE);
			_CrtSetReportFile(_CRT_ERROR, _CRTDBG_FILE_STDERR);
			//_CrtSetBreakAlloc(0); // set allocation number here to break on it in the debugger
#endif
			//tasy::engine& engine = tasy::engine::get_engine();

			std::cout << std::filesystem::current_path() << std::endl;
			game_manager::init();
			//set_up_cenital_camera_for_debugging(eng);
			(void)eng;

			//EXAMPLE============================================================================================================================================
			 //sky::kinematic::init(&engine); //This creates the player
			 //sky::kinematic::create_map();
			// //sky::kinematic::create_waypoints();
			// //sky::kinematic::create_finish_line();

			// //CREATE CAMARA
			//create_camera(engine);

			//ERASE THIS: MOVE THIS WHEREVER IT SHOULD BE SPAWNED. Everything on UI is erased with the ui_manager--------------------------------------------------------------------------------------------------
			//my_ui = ui_manager();
			//my_ui.set_lap(1,3);
			//my_ui.set_ranking(1);
			//my_ui.set_time(0);
			//END ERASE THIS-----------------------------------------------------------------------------------------------
			//tasy::debugbreak_fail_message("Portar esto a Lua bonito :)");
			return true;
		}
		__declspec(dllexport) bool update_game(tasy::engine* eng) {
			(void)eng;
			tasy::engine& engine = tasy::engine::get_engine();
			(void) engine;
			game_manager::get_game_manager().update(engine.get_current_delta_time());
			
			//tasy::log("Updating game...");
			return true;
		}

		__declspec(dllexport) bool fixed_update_game(tasy::engine* eng) {
			(void)eng;
			tasy::engine& engine = tasy::engine::get_engine();
			game_manager::get_game_manager().fixed_update(engine.get_fixed_delta_time());
			return true;
		}

		__declspec(dllexport) bool end_game(tasy::engine* eng) {
			(void)eng;
			game_manager::release();

			tasy::log("Goodbye world!");
			return true;
		}

	}

}