#include "state_results.hpp"

#include <tasy_engine.hpp>
#include <tasy_game_api.hpp>
#include "../systems/main_menu_system.hpp"


#include "../game_manager.hpp"
namespace sky {
	void state_results::init()
	{
		tasy::log("RESULTS_MENU");
		auto &eng = tasy::engine::get_engine();

		eng.load_level("assets/ui/results_ui_menu.lua");

	}

	void state_results::update(float delta_time)
	{
		(void)delta_time;
		sky::main_menu_system::update();
	}

	void state_results::fixed_update(float fixed_delta_time)
	{
		(void)fixed_delta_time;
	}

	void state_results::exit()
	{
		//manager.queue_exit_state(game::CURRENT_STATE);
	}
}