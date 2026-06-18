#include <iostream>

#include "state_main_menu.hpp"
#include "game_manager.hpp"
#include "../systems/main_menu_system.hpp"
#include <tasy_game_api.hpp>


namespace sky 
{
	bool state_main_menu::init()
	{
		std::cout << "At MAIN MENU init" << std::endl;
		const std::string level_name = "assets/ui/main_menu.lua";
		if (!tasy::engine::get_engine().load_level_n_unload_prior_ok(level_name)) {
			tasy::log("Level " + level_name + " Could not be loaded. Game will not continue.");
			tasy::engine::get_engine().demand_exit();
			return false;
		}
		return true;
	}

	void state_main_menu::update(float delta_time)
	{
		(void)delta_time;

		main_menu_system::update();
 	}

	void state_main_menu::fixed_update(float fixed_delta_time)
	{
		(void)fixed_delta_time;
	}

	void state_main_menu::exit()
	{
		std::cout << "At MAIN MENU exit" << std::endl;
	}

	void state_main_menu::set_enabled(bool enabled)
	{
		(void)enabled;
	}
}