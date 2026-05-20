#include <iostream>

#include "state_main_menu.hpp"
#include "game_manager.hpp"
#include "../systems/main_menu_system.hpp"


namespace sky 
{
	void state_main_menu::init()
	{
		std::cout << "At MAIN MENU init" << std::endl;
		tasy::engine::get_engine().load_level_n_unload_prior("assets/ui/main_menu.lua");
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