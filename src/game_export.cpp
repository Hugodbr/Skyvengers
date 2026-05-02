#include <tasy_engine.hpp>
#include <tasy_game_api.hpp>

#include <filesystem>


#include "game_manager.hpp"
#include "skyvengers_sample.hpp"
#include "game_manager.hpp"

//ERASE THIS
#include "visual/ui_manager.hpp"
//END ERASE THIS

namespace sky {

	extern "C" {
		//ui_manager my_ui;
		__declspec(dllexport) bool init_game() 
		{
			//tasy::engine& engine = tasy::engine::get_engine();

			std::cout << std::filesystem::current_path() << std::endl;
			game_manager::init();

			//EXAMPLE============================================================================================================================================
			 //sky::kinematic::init(&engine); //This creates the player
			 //sky::kinematic::create_map();
			// //sky::kinematic::create_waypoints();
			// //sky::kinematic::create_finish_line();

			// //CREATE CAMARA
			// create_camera(engine);

			//ERASE THIS: MOVE THIS WHEREVER IT SHOULD BE SPAWNED. Everything on UI is erased with the ui_manager--------------------------------------------------------------------------------------------------
			//my_ui = ui_manager();
			//my_ui.set_lap(1,3);
			//my_ui.set_ranking(1);
			//my_ui.set_time(0);
			//END ERASE THIS-----------------------------------------------------------------------------------------------
			//tasy::debugbreak_fail_message("Portar esto a Lua bonito :)");
			return true;
		}
		__declspec(dllexport) bool update_game() {
			tasy::engine& engine = tasy::engine::get_engine();
			game_manager::get_game_manager().update(engine.get_current_delta_time());
			
			//tasy::log("Updating game...");
			return true;
		}

		__declspec(dllexport) bool fixed_update_game() {
			tasy::engine& engine = tasy::engine::get_engine();
			game_manager::get_game_manager().fixed_update(engine.get_fixed_delta_time());
			return true;
		}

		__declspec(dllexport) bool end_game() {
			tasy::engine& engine = tasy::engine::get_engine();
			(void)engine;
			game_manager::get_game_manager().exit();

			tasy::log("Goodbye world!");
			return true;
		}

	}

}