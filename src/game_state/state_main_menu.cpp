#include <iostream>

#include "state_main_menu.hpp"
#include "game_manager.hpp"
#include "../systems/main_menu_system.hpp"
#include "../leak_detection.hpp"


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
		//std::cout << "At MAIN MENU update" << std::endl;

		//tasy::engine& engine = tasy::engine::get_engine();

		//if (engine.get_key(tasy::input::Key::Space)) {
		//	game_manager::get_game_manager().queue_state(state::GAME);
		//}
		main_menu_system::update();
 	}

	void state_main_menu::fixed_update(float fixed_delta_time)
	{
		(void)fixed_delta_time;
		//std::cout << "At MAIN MENU fixed update" << std::endl;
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