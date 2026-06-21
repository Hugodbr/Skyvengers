#include <filesystem>

#include <tasy_engine.hpp>
#include <tasy_game_api.hpp>

#include "game_manager.hpp"

namespace sky {

	extern "C" {
		__declspec(dllexport) bool init_game(tasy::engine* eng) 
		{
			game_manager::init();
			(void)eng;

			tasy::log("Enter from Skyvengers");

			return true;
		}
		
		__declspec(dllexport) bool update_game(tasy::engine* eng) {
			(void)eng;
			tasy::engine& engine = tasy::engine::get_engine();
			(void) engine;
			game_manager::get_game_manager().update(engine.get_current_delta_time());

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

			tasy::log("Exit from Skyvengers");
			return true;
		}

	}

}