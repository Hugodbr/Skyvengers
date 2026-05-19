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
			game_manager::init();
			//set_up_cenital_camera_for_debugging(eng);
			(void)eng;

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